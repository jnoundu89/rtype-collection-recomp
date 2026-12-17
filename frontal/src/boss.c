/*
 * frontal : les départs du boss rush (voir boss.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/boss.h"

#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "frontal/coeur.h"
#include "frontal/etat.h"
#include "frontal/fiche_f4.h"
#include "frontal/processus.h"
#include "frontal/recettes.h"
#include "frontal/reglages.h"

#define APPUI 6u                        /* la pièce et Départ, en trames */
#define TIR_APRES 140u                  /* le tir commence tant de trames après Départ, le vaisseau en jeu */
#define TIR_AVANT_FIN 20u               /* et cesse avant le départ : aucun tir en vol */
#define GESTES_AVANT 130u               /* le placement commence tant de trames avant le départ */
#define GESTES 2
#define FINS 4
#define RAPPEL_AVANT 400u               /* la Force est rappelée tant de trames avant le départ, si elle est détachée, */
#define RAPPEL_PAS 60u                  /* et encore toutes les RAPPEL_PAS trames tant qu'elle n'est pas accrochée */

typedef struct depart {
	char recette[96], equipement[96], nom[2][64];
	uint32_t vblank;
	int n_gestes;
	struct { uint32_t bouton, duree; } gestes[GESTES];
} depart;

static const frontal_machine *machine;
static depart departs[BOSS_MAX];
static int n_departs;
static uint32_t piece, start, dsw;
static char preparation[128], reposer[64];
static frontal_moment fins[FINS], rappel;
static int n_fins;
static char dossier[1024], roms[1024];
static int prets[BOSS_MAX];
static Uint32 relu;

/* ---- la fiche ---- */

void boss_oublier(void)
{
	n_departs = 0;
	preparation[0] = reposer[0] = 0;
	n_fins = 0;
	memset(&rappel, 0, sizeof(rappel));
	memset(prets, 0, sizeof(prets));
	relu = 0;
	dsw = 0;
}

/* « 7909, droite 40, haut 25 » */
static int lire_vblank(depart *d, char *texte)
{
	static const struct { const char *nom; uint32_t bouton; } SENS[4] = { { "haut", FRONTAL_HAUT },
		{ "bas", FRONTAL_BAS }, { "gauche", FRONTAL_GAUCHE }, { "droite", FRONTAL_DROITE } };
	char *p = strtok(texte, ",");
	if (!p || fiche_f4_nombre(fiche_f4_rogner(p), &d->vblank) != 0)
		return 1;
	while ((p = strtok(NULL, ",")) != NULL)
	{
		char *nom = fiche_f4_rogner(p), *duree = strchr(nom, ' ');
		if (!duree || d->n_gestes >= GESTES)
			return 1;
		*duree++ = 0;
		for (int k = 0; k < 4; k++)
			if (!strcmp(nom, SENS[k].nom))
				d->gestes[d->n_gestes].bouton = SENS[k].bouton;
		if (!d->gestes[d->n_gestes].bouton || fiche_f4_nombre(duree, &d->gestes[d->n_gestes].duree) != 0)
			return 1;
		d->n_gestes++;
	}
	return 0;
}

int boss_lire_ligne(const frontal_machine *m, const char *cle, char *valeur)
{
	char *parts[6];
	machine = m;
	if (!strcmp(cle, "boss"))
	{
		depart *d = &departs[n_departs];
		if (n_departs >= BOSS_MAX || fiche_f4_morceaux(valeur, parts, 6) != 5)
			return -1;
		memset(d, 0, sizeof(*d));
		snprintf(d->recette, sizeof(d->recette), "%s", parts[0]);
		snprintf(d->equipement, sizeof(d->equipement), "%s", parts[1]);
		snprintf(d->nom[0], sizeof(d->nom[0]), "%s", parts[3]);
		snprintf(d->nom[1], sizeof(d->nom[1]), "%s", parts[4]);
		if (lire_vblank(d, parts[2]) != 0)
			return -1;
		n_departs++;
		return 1;
	}
	if (!strcmp(cle, "preparation"))
		snprintf(preparation, sizeof(preparation), "%s", valeur);
	else if (!strcmp(cle, "reposer"))
		snprintf(reposer, sizeof(reposer), "%s", valeur);
	else if (!strcmp(cle, "preparation_dip"))
	{
		dsw = m->dsw_repos;
		return fiche_f4_interrupteurs(m, valeur, &dsw) == 0 ? 1 : -1;
	}
	else if (!strcmp(cle, "preparation_fin"))
		return n_fins < FINS && fiche_moment_lire(valeur, &fins[n_fins++]) == 0 ? 1 : -1;
	else if (!strcmp(cle, "rappel"))
		return fiche_moment_lire(valeur, &rappel) == 0 ? 1 : -1;
	else
		return 0;
	return 1;
}

/* Les recettes d'un départ ; rend 0, ou 1 si une clé ou une valeur est refusée */
static int recettes_du(const depart *d, frontal_recettes_choix *c)
{
	static frontal_reglages r;
	char liste[400];
	recettes_defaut(&r.entrainement);
	snprintf(liste, sizeof(liste), "%s,%s%s%s", d->recette, d->equipement, preparation[0] ? "," : "", preparation);
	for (char *p = strtok(liste, ","); p; p = strtok(NULL, ","))
	{
		char *egal = strchr(p, '=');
		if (!egal)
			return 1;
		*egal = 0;
		if (reglages_lire_entrainement(&r, fiche_f4_rogner(p), fiche_f4_rogner(egal + 1)) != 0)
			return 1;
	}
	*c = r.entrainement;
	return 0;
}

int boss_verifier(uint32_t p, uint32_t d)
{
	frontal_recettes_choix c;
	piece = p;
	start = d;
	for (int i = 0; i < n_departs; i++)
		if (recettes_du(&departs[i], &c) != 0 || departs[i].vblank < start + TIR_APRES + GESTES_AVANT)
			return i + 1;
	return 0;
}

int boss_nombre(void)
{
	return n_departs;
}

const char *boss_nom(int i, int langue)
{
	return i >= 0 && i < n_departs ? departs[i].nom[langue ? 1 : 0] : "";
}

/* ---- les états ---- */

void boss_brancher(const char *dossier_donnees, const char *chemin_roms)
{
	snprintf(dossier, sizeof(dossier), "%s", dossier_donnees);
	snprintf(roms, sizeof(roms), "%s", chemin_roms);
	memset(prets, 0, sizeof(prets));
	relu = 0;
}

static void chemin_de(int i, char *chemin, size_t taille)
{
	snprintf(chemin, taille, "%s/apercus/boss_%02d.etat", dossier, i + 1);
}

/* La clé d'un état, gardée dans son en-tête : tout ce qui le change (FNV-1a de la fiche et des ROM) */
static void cle_de(int i, char *cle, size_t taille)
{
	const depart *d = &departs[i];
	char t[700];
	struct stat s;
	const int vu = stat(roms, &s) == 0;
	int n = snprintf(t, sizeof(t), "%s|%s|%s|%s|%u|%u|%u|%u|%u|%lld|%lld", d->recette, d->equipement, preparation,
		reposer, d->vblank, piece, start, dsw, rappel.adresse, vu ? (long long)s.st_size : 0LL,
		vu ? (long long)s.st_mtime : 0LL);
	for (int k = 0; k < d->n_gestes; k++)
		n += snprintf(t + n, sizeof(t) - (size_t)n, "|%u %u", d->gestes[k].bouton, d->gestes[k].duree);
	for (int k = 0; k < n_fins; k++)
		n += snprintf(t + n, sizeof(t) - (size_t)n, "|%X=%X", fins[k].adresse, fins[k].valeur);
	uint64_t h = 0xCBF29CE484222325u;
	for (const char *p = t; *p; p++)
		h = (h ^ (uint8_t)*p) * 0x100000001B3u;
	snprintf(cle, taille, "boss %d %08x%08x", i + 1, (unsigned)(h >> 32), (unsigned)(h & 0xFFFFFFFFu));
}

static int a_jour(int i, const frontal_etat_entete *e)
{
	char cle[64];
	cle_de(i, cle, sizeof(cle));
	return !strcmp(e->jeu, machine->cle) && e->version_machine == machine->version_disque && !strcmp(e->lieu, cle);
}

int boss_prets(void)
{
	int n = 0;
	const int relire = !relu || SDL_GetTicks() - relu > 1000;
	for (int i = 0; i < n_departs; i++)
	{
		char chemin[1100], erreur[128];
		frontal_etat_entete e;
		if (!prets[i] && relire)
		{
			chemin_de(i, chemin, sizeof(chemin));
			prets[i] = etat_fichier_entete(chemin, &e, NULL, erreur, sizeof(erreur)) == 0 && a_jour(i, &e);
		}
		n += prets[i];
	}
	if (relire)
		relu = SDL_GetTicks() | 1u;
	return n;
}

int boss_pret(int i)
{
	boss_prets();
	return i >= 0 && i < n_departs && prets[i];
}

uint8_t *boss_etat(int i, size_t *taille, char *erreur, size_t taille_erreur)
{
	char chemin[1100];
	frontal_etat_entete e;
	chemin_de(i, chemin, sizeof(chemin));
	uint8_t *bloc = etat_fichier_lire(chemin, machine->cle, &e, taille, erreur, taille_erreur);
	if (bloc && !a_jour(i, &e))
	{
		snprintf(erreur, taille_erreur, "%s : départ d'une autre version", chemin);
		free(bloc);
		return NULL;
	}
	return bloc;
}

/* ---- l'équipement choisi avant un boss ---- */

static int choisis[BOSS_MAX][FICHE_CHOIX], conseils[BOSS_MAX][FICHE_CHOIX];

void boss_choix_oublier(void)
{
	for (int i = 0; i < n_departs; i++)
	{
		frontal_recettes_choix c;
		recettes_du(&departs[i], &c);
		memcpy(choisis[i], c.choix, sizeof(choisis[i]));
		memcpy(conseils[i], c.choix, sizeof(conseils[i]));
	}
}

/* La plus petite valeur permise : les compteurs que le jeu ne sait pas reprendre (la Force, les Bits) ne baissent pas */
static int plancher(int i, int choix)
{
	return strstr(reposer, recettes_choix(choix)->cle) ? 0 : conseils[i][choix];
}

int boss_choix(int i, int k, int *valeur, int *conseil)
{
	const frontal_choix_fiche *f;
	for (int j = 0; i >= 0 && i < n_departs && (f = recettes_choix(j)) != NULL; j++)
		if (f->en_jeu && plancher(i, j) < f->n_valeurs - 1 && k-- == 0)
		{
			*valeur = choisis[i][j];
			*conseil = conseils[i][j];
			return j;
		}
	return -1;
}

void boss_choix_changer(int i, int k, int sens)
{
	int valeur, conseil;
	const int j = boss_choix(i, k, &valeur, &conseil);
	if (j < 0)
		return;
	const int bas = plancher(i, j), n = recettes_choix(j)->n_valeurs - bas;
	choisis[i][j] = bas + (valeur - bas + sens + n) % n;
}

void boss_equiper(int i)
{
	const frontal_choix_fiche *f;
	for (int j = 0; i >= 0 && i < n_departs && (f = recettes_choix(j)) != NULL; j++)
		if (choisis[i][j] >= 0 && choisis[i][j] != conseils[i][j])
			fiche_ecrire(machine, f->adresse, f->taille, f->valeurs[choisis[i][j]]);
}

/* ---- côté enfant ---- */

static uint32_t entrees_du(const depart *d, uint32_t n)
{
	uint32_t b = 0;
	if (n >= piece && n < piece + APPUI)
		b |= FRONTAL_PIECE;
	if (n >= start && n < start + APPUI)
		b |= FRONTAL_DEPART;
	const uint32_t tir = start + TIR_APRES, gestes = d->vblank - GESTES_AVANT;
	if (n >= tir && n < d->vblank - TIR_AVANT_FIN && (n - tir) % 4 < 2)
		b |= FRONTAL_BOUTON1;
	for (int k = 0; k < d->n_gestes; k++)
		if (n >= gestes + (uint32_t)k && n < gestes + (uint32_t)k + d->gestes[k].duree)
			b |= d->gestes[k].bouton;
	/* la Force détachée : un appui de deux trames sur le bouton 2, qui la rappelle (accrochée, il la lancerait) */
	static uint32_t appui;
	const uint32_t depuis = d->vblank - RAPPEL_AVANT;
	if (rappel.present && n >= depuis && n < gestes && (n - depuis) % RAPPEL_PAS == 0
		&& fiche_lire_memoire(machine, rappel.adresse, rappel.taille) != rappel.valeur)
	{
		appui = n;
		fprintf(stderr, "boss %d : la Force rappelée au VBLANK %u\n", (int)(d - departs) + 1, n);
	}
	if (appui && n >= appui && n < appui + 2)
		b |= FRONTAL_BOUTON2;
	return b;
}

int boss_niveau(int i)
{
	frontal_recettes_choix c;
	return i >= 0 && i < n_departs && recettes_du(&departs[i], &c) == 0 ? c.depart : -1;
}

static void poser(uint32_t boutons)
{
	const uint32_t joueurs[FRONTAL_JOUEURS] = { boutons, 0 };
	machine->entrees(machine->contexte, joueurs, 0);
}

static uint32_t trame(const frontal_recettes_choix *c)
{
	float perdu[4096];
	int code = 0;
	const uint32_t n = frontal_coeur_trame(&code);
	while (machine->son(machine->contexte, perdu, 4096) > 0)
		continue;
	if (n && !frontal_coeur_au_point_de_reprise())
		recettes_trame(c, n);
	return n;
}

/* Au VBLANK du départ : les écritures de « preparation_fin », les interrupteurs au repos, et les choix de « reposer » remis à leur valeur */
static void finir(const frontal_fiche *f, const frontal_recettes_choix *c)
{
	for (int i = 0; i < n_fins; i++)
		if (fiche_condition(machine, &fins[i].si, 1))
			fiche_ecrire(machine, fins[i].adresse, fins[i].taille, fins[i].valeur);
	machine->poser_dsw(machine->contexte, machine->dsw_repos);
	for (int i = 0; i < f->entrainement.n_choix; i++)
	{
		const frontal_choix_fiche *ch = &f->entrainement.choix[i];
		if (c->choix[i] >= 0 && strstr(reposer, ch->cle))
			fiche_ecrire(machine, ch->adresse, ch->taille, ch->valeurs[c->choix[i]]);
	}
}

static int ecrire_etat(int i, uint32_t n)
{
	char chemin[1100], erreur[256];
	frontal_sections s;
	frontal_etat_entete e;
	size_t taille = 0;
	sections_ouvrir(&s);
	machine->disque_ecrire(machine->contexte, &s);
	uint8_t *bloc = sections_prendre(&s, &taille);
	if (!bloc)
		return 1;
	memset(&e, 0, sizeof(e));
	snprintf(e.jeu, sizeof(e.jeu), "%s", machine->cle);
	e.version_machine = machine->version_disque;
	e.trame = n;
	cle_de(i, e.lieu, sizeof(e.lieu));
	chemin_de(i, chemin, sizeof(chemin));
	const int code = etat_fichier_ecrire(chemin, &e, NULL, 0, 0, bloc, taille, erreur, sizeof(erreur));
	if (code != 0)
		fprintf(stderr, "boss rush : %s\n", erreur);
	free(bloc);
	return code != 0;
}

/* Un départ, depuis la trame de la pièce, jusqu'à son état écrit */
static int calculer(const frontal_fiche *f, int i)
{
	const depart *d = &departs[i];
	frontal_recettes_choix c;
	if (recettes_du(d, &c) != 0)
		return 1;
	recettes_mise_sous_tension();
	uint32_t n = piece;
	for (poser(entrees_du(d, n)); n && n < d->vblank && processus_parent_vivant(); poser(entrees_du(d, n)))
		n = trame(&c);
	if (n != d->vblank)
		return 1;
	poser(0);
	finir(f, &c);
	if (!frontal_coeur_demander_reprise())
		return 1;
	for (int k = 0; k < 120; k++)
	{
		int code = 0;
		n = frontal_coeur_trame(&code);
		if (!n)
			return 1;
		if (frontal_coeur_au_point_de_reprise())
			return ecrire_etat(i, n);
	}
	return 1;
}

/* La borne à la trame de la pièce : reprise de la mémoire quand le coeur sait le faire, sinon depuis la mise sous tension */
static uint8_t *garde;
static size_t garde_taille;

static int a_la_piece(void)
{
	frontal_recettes_choix aucune;
	if (garde && frontal_coeur_etat_restaurer(garde, garde_taille) == 0)
		return 0;
	recettes_defaut(&aucune);
	frontal_coeur_fermer();
	if (frontal_coeur_ouvrir(machine, dsw ? dsw : machine->dsw_repos) != 0)
		return 1;
	recettes_mise_sous_tension();
	poser(0);
	uint32_t n = 0;
	while ((n = trame(&aucune)) && n < piece && processus_parent_vivant())
		continue;
	if (n != piece)
		return 1;
	free(garde);
	garde_taille = frontal_coeur_etat_taille();
	garde = garde_taille ? malloc(garde_taille) : NULL;
	if (garde && frontal_coeur_etat_sauver(garde, garde_taille) != 0)
	{
		free(garde);
		garde = NULL;
	}
	return 0;
}

static void fermer(void)
{
	frontal_coeur_fermer();
	free(garde);
	garde = NULL;
}

int boss_calculer(const frontal_fiche *f)
{
	int code = 0;
	if (!n_departs || !machine->disque_ecrire || boss_prets() == n_departs)
		return 0;
	for (int i = 0; i < n_departs && processus_parent_vivant(); i++)
		if (!prets[i])
		{
			if (a_la_piece() != 0)
				break;
			code |= calculer(f, i);
		}
	fermer();
	return code;
}

int boss_jouer_niveau(int i, uint32_t reste, const frontal_greffon *g, int (*chaque)(void *contexte, int niveau), void *contexte)
{
	frontal_recettes_choix c;
	float perdu[4096];
	int code = 0;
	if (i < 0 || i >= n_departs || recettes_du(&departs[i], &c) != 0 || a_la_piece() != 0)
		return 1;
	recettes_mise_sous_tension();
	if (g->brancher)
		g->brancher(g->contexte);
	const uint32_t debut = start + TIR_APRES;
	for (uint32_t n = piece; n && n < departs[i].vblank + reste && processus_parent_vivant();)
	{
		/* (les mêmes entrées que le départ, sans jamais tirer : les ennemis restent) */
		poser(n < debut ? entrees_du(&departs[i], n) & ~(uint32_t)FRONTAL_BOUTON1 : 0);
		n = frontal_coeur_trame(&code);
		if (!n)
			break;
		g->trame(g->contexte, n);
		if (n >= debut && !frontal_coeur_au_point_de_reprise() && !chaque(contexte, i + 1))
			break;
		while (machine->son(machine->contexte, perdu, 4096) > 0)
			continue;
		if (!frontal_coeur_au_point_de_reprise())
			recettes_trame(&c, n);
	}
	return code;
}

void boss_jouer_fin(void)
{
	fermer();
}
