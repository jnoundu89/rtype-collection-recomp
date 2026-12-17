/*
 * frontal : le tableau des scores gardé (voir scores.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le fichier est du texte : l'adresse, la taille, puis les octets en hexadécimal, 16 par ligne. Il est écrit à côté
 * (.tmp) puis renommé, pour ne jamais rester à moitié écrit.
 */
#include "frontal/scores.h"

#include "frontal/reglages.h"
#include "frontal/textes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TABLEAU 4096

static const frontal_machine *machine;
static frontal_fiche fiche;
static char dossier_donnees[1024], marque_partie[128], fichier[1200];
static uint8_t garde[MAX_TABLEAU];
static int garde_valide;              /* le tableau de la RAM a été remis ou relu, et peut être gardé */
static int rejeu;                     /* mode rejeu : remettre seulement */
static uint8_t a_remettre[MAX_TABLEAU];
static int remettre;

static void nommer(void)
{
	snprintf(fichier, sizeof(fichier), "%s/scores%s%s.txt", dossier_donnees, marque_partie[0] ? "-" : "", marque_partie);
}

static int lire_fichier(const char *chemin, uint8_t *octets)
{
	FILE *f = fopen(chemin, "r");
	char ligne[512];
	uint32_t debut = 0, taille = 0, n = 0;
	if (!f)
		return 1;
	while (fgets(ligne, sizeof(ligne), f))
	{
		if (ligne[0] == '#')
			continue;
		if (sscanf(ligne, "debut = %x", &debut) == 1 || sscanf(ligne, "taille = %u", &taille) == 1)
			continue;
		for (char *p = ligne; *p;)
		{
			char *fin = NULL;
			const unsigned long v = strtoul(p, &fin, 16);
			if (fin == p)
				break;
			if (n < MAX_TABLEAU)
				octets[n++] = (uint8_t)v;
			p = fin;
		}
	}
	fclose(f);
	if (debut != fiche.scores.debut || taille != fiche.scores.taille || n != taille)
	{
		fprintf(stderr, "scores : %s ne correspond pas à la fiche (adresse %X, %u octets attendus), ignoré\n", chemin,
			(unsigned)fiche.scores.debut, (unsigned)fiche.scores.taille);
		return 1;
	}
	return 0;
}

static int ecrire_fichier(const uint8_t *octets)
{
	char tmp[1300];
	snprintf(tmp, sizeof(tmp), "%s.tmp", fichier);
	if (creer_dossiers(fichier) != 0)
		return 1;
	FILE *f = fopen(tmp, "w");
	if (!f)
		return 1;
	fprintf(f, "# Tableau des scores de %s, gardé par le frontal d'ArcRecomp (la RAM de la borne, pas sa ROM).\n"
		"# Partie : %s\ndebut = %X\ntaille = %u\n", fiche.nom, marque_partie[0] ? marque_partie : "jeu d'origine",
		(unsigned)fiche.scores.debut, (unsigned)fiche.scores.taille);
	for (uint32_t i = 0; i < fiche.scores.taille; i++)
		fprintf(f, "%02x%s", octets[i], (i % 16 == 15 || i + 1 == fiche.scores.taille) ? "\n" : " ");
	const int erreur = ferror(f);
	if (fclose(f) != 0 || erreur)
		return 1;
	remove(fichier);                  /* Windows : rename ne remplace pas */
	return rename(tmp, fichier) != 0;
}

void scores_brancher(const frontal_machine *m, const frontal_fiche *f, const char *dossier)
{
	machine = m;
	fiche = *f;
	rejeu = 0;
	snprintf(dossier_donnees, sizeof(dossier_donnees), "%s", dossier);
	if (fiche.scores.taille > MAX_TABLEAU)
		fiche.scores.present = 0;
}

void scores_mise_sous_tension(const char *marque)
{
	snprintf(marque_partie, sizeof(marque_partie), "%s", marque ? marque : "");
	nommer();
	garde_valide = 0;
	remettre = fiche.scores.present && lire_fichier(fichier, a_remettre) == 0;
}

void scores_marquer(const char *marque)
{
	if (!marque || !*marque || strstr(marque_partie, marque))
		return;
	scores_garder();
	snprintf(marque_partie + strlen(marque_partie), sizeof(marque_partie) - strlen(marque_partie), "%s%s",
		marque_partie[0] ? "-" : "", marque);
	nommer();
	/* le tableau en RAM reste celui de la partie ; il ira dans le fichier de la nouvelle marque s'il change */
	if (garde_valide)
		memset(garde, 0xFF, fiche.scores.taille);
}

static void relire(uint8_t *octets)
{
	for (uint32_t i = 0; i < fiche.scores.taille; i++)
	{
		const int v = machine->lire(machine->contexte, fiche.scores.debut + i);
		octets[i] = (uint8_t)(v < 0 ? 0 : v);
	}
}

void scores_trame(uint32_t numero)
{
	if (!fiche.scores.present || !machine)
		return;
	if (numero == fiche.scores.trame)
	{
		if (remettre)
		{
			for (uint32_t i = 0; i < fiche.scores.taille; i++)
				machine->ecrire(machine->contexte, fiche.scores.debut + i, a_remettre[i]);
			for (uint32_t i = 0; i < fiche.scores.taille_meilleur && i < fiche.scores.taille; i++)
				machine->ecrire(machine->contexte, fiche.scores.meilleur + i, a_remettre[i]);
		}
		relire(garde);
		garde_valide = !rejeu;
	}
	else if (garde_valide && numero % 64 == 0)
		scores_garder();
}

void scores_garder(void)
{
	uint8_t maintenant[MAX_TABLEAU];
	if (!garde_valide || rejeu)
		return;
	relire(maintenant);
	if (!memcmp(maintenant, garde, fiche.scores.taille))
		return;
	if (ecrire_fichier(maintenant) == 0)
		memcpy(garde, maintenant, fiche.scores.taille);
	else
		fprintf(stderr, TX("scores : impossible d'écrire %s\n", "scores: can't write %s\n"), fichier);
}

const char *scores_marque(void)
{
	return marque_partie;
}

void scores_reprise(const char *marque)
{
	snprintf(marque_partie, sizeof(marque_partie), "%s", marque ? marque : "");
	nommer();
	remettre = 0;
	if (!fiche.scores.present || !machine)
		return;
	/* le tableau est celui de l'état repris : il est gardé à partir de là, sous la marque de cette partie */
	relire(garde);
	garde_valide = !rejeu;
}

int scores_rejeu(const frontal_machine *m, const frontal_fiche *f, const char *chemin)
{
	machine = m;
	fiche = *f;
	rejeu = 1;
	garde_valide = 0;
	if (!fiche.scores.present)
		return 1;
	remettre = lire_fichier(chemin, a_remettre) == 0;
	return remettre ? 0 : 1;
}
