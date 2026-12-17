/*
 * frontal : les succès et les statistiques (voir succes.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * À chaque trame de la partie : les valeurs des clés sont relues (infos_lire), les déclencheurs comparés à la trame
 * d'avant, les évènements notés, puis les succès évalués avec les compteurs d'avant cette trame (« sans mort depuis
 * niveau » parle du niveau qui vient de finir), enfin les compteurs avancent et ceux du niveau repartent si le niveau
 * a changé. Aucune écriture en mémoire : seulement infos_lire et machine->lire.
 *
 * Une valeur ne compte qu'à la deuxième trame de partie de suite : à la première (le départ, routine 0x0F03 de
 * R-Type), le niveau est encore celui de la démo (mesuré : 4 au VBLANK 2763, 1 au 2764).
 */
#include "frontal/succes.h"

#include "frontal/fiche_f4.h"
#include "frontal/hors_partie.h"
#include "frontal/infos.h"
#include "frontal/recettes.h"
#include "frontal/reglages.h"
#include "frontal/scores.h"

#include <stdlib.h>
#include <string.h>

#define CLES 24
#define EVENEMENTS 16
#define DECLENCHEURS 4
#define SUCCES 48
#define CONDITIONS 4
#define STATISTIQUES 16
#define ANNONCES 8

enum { D_PASSE, D_MONTE, D_BAISSE, D_ATTEINT, D_MOMENT, D_EVENEMENT, D_PARTIE };
enum { C_EGAL, C_SANS_PARTIE, C_SANS_NIVEAU, C_DIP };

typedef struct declencheur {
	int sorte;
	int cle;                            /* D_PASSE, D_MONTE, D_BAISSE, D_ATTEINT */
	int64_t valeur;
	uint32_t adresse, taille;           /* D_MOMENT */
	uint32_t avant;                     /* D_MOMENT : la valeur lue à la trame d'avant */
	int avant_ok;
	int evenement;                      /* D_EVENEMENT */
} declencheur;

typedef struct condition {
	int sorte;
	int cle, evenement;
	int64_t valeur;
	uint32_t masque, bits;              /* C_DIP */
} condition;

static const frontal_machine *machine;
static char dossier[1024], marque_chargee[128];
static int present, chargee, annonces_oui = 1;
static FILE *journal;

static struct {
	char nom[24];
	int64_t avant, maintenant;
	int avant_ok, ok;
} cles[CLES];
static int n_cles;

static struct {
	char nom[24];
	int n;
	declencheur d[DECLENCHEURS];
	int arrive;
	long depuis_partie, depuis_niveau;
} evenements[EVENEMENTS];
static int n_evenements;

static struct {
	char cle[24];
	declencheur d;
	int n;
	condition c[CONDITIONS];
	char nom[FRONTAL_LANGUES][64];
	int debloque;                       /* dans succes.txt */
	int vu;                             /* journal : débloqué pendant ce rejeu */
} succes[SUCCES];
static int n_succes;

static struct {
	char cle[24];
	int plus_grand;                     /* 0 : compte d'un évènement ; 1 : plus grande valeur d'une clé */
	int evenement, cle_valeur;
	char nom[FRONTAL_LANGUES][64];
	int64_t valeur;
} stats[STATISTIQUES];
static int n_stats;

static struct {
	int succes;
	uint32_t debut;                     /* 0 : pas encore montrée */
} annonces[ANNONCES];
static int n_annonces;

/* ---- la lecture de la section ---- */

static int cle(const char *nom)
{
	for (int i = 0; i < n_cles; i++)
		if (strcmp(cles[i].nom, nom) == 0)
			return i;
	if (n_cles >= CLES || !*nom || strlen(nom) >= sizeof(cles[0].nom))
		return -1;
	snprintf(cles[n_cles].nom, sizeof(cles[0].nom), "%s", nom);
	return n_cles++;
}

static int evenement(const char *nom, int creer)
{
	for (int i = 0; i < n_evenements; i++)
		if (strcmp(evenements[i].nom, nom) == 0)
			return i;
	if (!creer || n_evenements >= EVENEMENTS || !*nom || strlen(nom) >= sizeof(evenements[0].nom))
		return -1;
	memset(&evenements[n_evenements], 0, sizeof(evenements[0]));
	snprintf(evenements[n_evenements].nom, sizeof(evenements[0].nom), "%s", nom);
	return n_evenements++;
}

static int nombre64(const char *v, int64_t *sortie)
{
	char *fin = NULL;
	const long long n = strtoll(v, &fin, 0);
	if (!fin || fin == v || *fin)
		return 1;
	*sortie = (int64_t)n;
	return 0;
}

/* Coupe « gauche MOT droite » au premier « MOT » entouré d'espaces : rend la droite (rognée), la gauche rognée sur place */
static char *couper(char *texte, const char *mot)
{
	char motif[32];
	snprintf(motif, sizeof(motif), " %s ", mot);
	char *p = strstr(texte, motif);
	if (!p)
		return NULL;
	*p = 0;
	fiche_f4_rogner(texte);
	return fiche_f4_rogner(p + strlen(motif));
}

static int finit_par(char *texte, const char *mot)
{
	const size_t n = strlen(texte), m = strlen(mot);
	if (n <= m + 1 || strcmp(texte + n - m, mot) != 0 || texte[n - m - 1] != ' ')
		return 0;
	texte[n - m - 1] = 0;
	fiche_f4_rogner(texte);
	return 1;
}

/* Un déclencheur ; 'evenements_permis' : un nom d'évènement est accepté (succès), pas dans une ligne d'évènement */
static int declencheur_lire(char *texte, declencheur *d, int evenements_permis)
{
	memset(d, 0, sizeof(*d));
	char *v;
	if ((v = couper(texte, "passe à")) != NULL || (v = couper(texte, "passe a")) != NULL)
	{
		d->sorte = D_PASSE;
		d->cle = cle(texte);
		return d->cle < 0 || nombre64(v, &d->valeur) != 0;
	}
	if ((v = couper(texte, "atteint")) != NULL)
	{
		d->sorte = D_ATTEINT;
		d->cle = cle(texte);
		return d->cle < 0 || nombre64(v, &d->valeur) != 0;
	}
	const int monte = finit_par(texte, "monte");
	if (monte || finit_par(texte, "baisse"))
	{
		d->sorte = monte ? D_MONTE : D_BAISSE;
		d->cle = cle(texte);
		return d->cle < 0;
	}
	char *egal = strchr(texte, '=');
	if (egal && strchr(texte, ':'))
	{
		*egal = 0;
		char *deux = strchr(texte, ':');
		*deux = 0;
		int64_t valeur = 0;
		if (fiche_f4_nombre(fiche_f4_rogner(texte), &d->adresse) != 0
			|| fiche_f4_nombre(fiche_f4_rogner(deux + 1), &d->taille) != 0 || (d->taille != 1 && d->taille != 2)
			|| nombre64(fiche_f4_rogner(egal + 1), &valeur) != 0)
			return 1;
		d->sorte = D_MOMENT;
		d->valeur = valeur;
		return 0;
	}
	if (!evenements_permis)
		return 1;
	if (strcmp(texte, "partie") == 0)
	{
		d->sorte = D_PARTIE;
		return 0;
	}
	d->sorte = D_EVENEMENT;
	d->evenement = evenement(texte, 0);
	return d->evenement < 0;
}

static int condition_lire(char *texte, condition *c)
{
	memset(c, 0, sizeof(*c));
	if (strncmp(texte, "sans ", 5) == 0)
	{
		char *depuis = couper(texte, "depuis");
		if (!depuis)
			return 1;
		c->evenement = evenement(fiche_f4_rogner(texte + 5), 0);
		if (strcmp(depuis, "partie") == 0)
			c->sorte = C_SANS_PARTIE;
		else if (strcmp(depuis, "niveau") == 0)
			c->sorte = C_SANS_NIVEAU;
		else
			return 1;
		return c->evenement < 0;
	}
	char *egal = strchr(texte, '=');
	if (!egal)
		return 1;
	*egal = 0;
	char *gauche = fiche_f4_rogner(texte), *droite = fiche_f4_rogner(egal + 1);
	if (strncmp(gauche, "dip ", 4) == 0)
	{
		const char *nom = fiche_f4_rogner(gauche + 4);
		for (int d = 0; d < machine->n_dips; d++)
			if (strcmp(machine->dips[d].cle, nom) == 0)
				for (int k = 0; k < machine->dips[d].n_choix; k++)
					if (strcmp(machine->dips[d].choix[k].nom, droite) == 0)
					{
						c->sorte = C_DIP;
						c->masque = machine->dips[d].masque;
						c->bits = machine->dips[d].choix[k].valeur & c->masque;
						return 0;
					}
		return 1;
	}
	c->sorte = C_EGAL;
	c->cle = cle(gauche);
	return c->cle < 0 || nombre64(droite, &c->valeur) != 0;
}

static int ligne(void *contexte, const char *nom_cle, char *valeur)
{
	(void)contexte;
	char *parts[5];
	if (strcmp(nom_cle, "evenement") == 0)
	{
		if (fiche_f4_morceaux(valeur, parts, 2) != 2)
			return 1;
		const int e = evenement(parts[0], 1);
		if (e < 0 || evenements[e].n >= DECLENCHEURS)
			return 1;
		return declencheur_lire(parts[1], &evenements[e].d[evenements[e].n++], 0);
	}
	if (strcmp(nom_cle, "succes") == 0)
	{
		if (n_succes >= SUCCES || fiche_f4_morceaux(valeur, parts, 4) != 4 || !*parts[0]
			|| strlen(parts[0]) >= sizeof(succes[0].cle))
			return 1;
		memset(&succes[n_succes], 0, sizeof(succes[0]));
		snprintf(succes[n_succes].cle, sizeof(succes[0].cle), "%s", parts[0]);
		snprintf(succes[n_succes].nom[0], sizeof(succes[0].nom[0]), "%s", parts[2]);
		snprintf(succes[n_succes].nom[1], sizeof(succes[0].nom[1]), "%s", parts[3]);
		char *reste = parts[1], *suite;
		suite = couper(reste, "et");
		if (declencheur_lire(reste, &succes[n_succes].d, 1) != 0)
			return 1;
		while (suite)
		{
			reste = suite;
			suite = couper(reste, "et");
			if (succes[n_succes].n >= CONDITIONS || condition_lire(reste, &succes[n_succes].c[succes[n_succes].n++]))
				return 1;
		}
		n_succes++;
		return 0;
	}
	if (strcmp(nom_cle, "statistique") == 0)
	{
		if (n_stats >= STATISTIQUES || fiche_f4_morceaux(valeur, parts, 4) != 4 || !*parts[0]
			|| strlen(parts[0]) >= sizeof(stats[0].cle))
			return 1;
		memset(&stats[n_stats], 0, sizeof(stats[0]));
		snprintf(stats[n_stats].cle, sizeof(stats[0].cle), "%s", parts[0]);
		snprintf(stats[n_stats].nom[0], sizeof(stats[0].nom[0]), "%s", parts[2]);
		snprintf(stats[n_stats].nom[1], sizeof(stats[0].nom[1]), "%s", parts[3]);
		if (strncmp(parts[1], "compte ", 7) == 0)
		{
			const char *nom = fiche_f4_rogner(parts[1] + 7);
			stats[n_stats].evenement = strcmp(nom, "partie") == 0 ? -2 : evenement(nom, 0);
			if (stats[n_stats].evenement == -1)
				return 1;
		}
		else if (strncmp(parts[1], "plus grand ", 11) == 0)
		{
			stats[n_stats].plus_grand = 1;
			stats[n_stats].cle_valeur = cle(fiche_f4_rogner(parts[1] + 11));
			if (stats[n_stats].cle_valeur < 0)
				return 1;
		}
		else
			return 1;
		n_stats++;
		return 0;
	}
	return 0;
}

/* ---- les fichiers ---- */

static void chemin_fichier(char *chemin, size_t taille, const char *nom, const char *marque)
{
#ifdef _WIN32
	const char separateur = '\\';
#else
	const char separateur = '/';
#endif
	snprintf(chemin, taille, "%s%c%s%s%s.txt", dossier, separateur, nom, marque[0] ? "-" : "", marque);
}

static int ecrire_fichier(const char *chemin, const char *texte)
{
	char provisoire[1300];
	snprintf(provisoire, sizeof(provisoire), "%s.tmp", chemin);
	if (creer_dossiers(chemin) != 0)
		return 1;
	FILE *f = fopen(provisoire, "w");
	if (!f)
		return 1;
	const int ok = fputs(texte, f) >= 0;
	if (fclose(f) != 0 || !ok)
	{
		remove(provisoire);
		return 1;
	}
	remove(chemin);                     /* Windows : rename ne remplace pas */
	return rename(provisoire, chemin) != 0;
}

static void succes_ecrire(void)
{
	char texte[SUCCES * 32 + 128] = "# Succès débloqués (frontal d'ArcRecomp, lot F4) : une clé de la fiche par ligne.\n";
	for (int i = 0; i < n_succes; i++)
		if (succes[i].debloque)
		{
			strncat(texte, succes[i].cle, sizeof(texte) - strlen(texte) - 2);
			strncat(texte, "\n", sizeof(texte) - strlen(texte) - 1);
		}
	char chemin[1200];
	chemin_fichier(chemin, sizeof(chemin), "succes", "");
	ecrire_fichier(chemin, texte);
}

static void stats_ecrire(void)
{
	char texte[STATISTIQUES * 64 + 128] = "# Statistiques (frontal d'ArcRecomp, lot F4), sans aucun temps : clé = valeur.\n";
	for (int i = 0; i < n_stats; i++)
	{
		char l[96];
		snprintf(l, sizeof(l), "%.23s = %lld\n", stats[i].cle, (long long)stats[i].valeur);
		strncat(texte, l, sizeof(texte) - strlen(texte) - 1);
	}
	char chemin[1200];
	chemin_fichier(chemin, sizeof(chemin), "statistiques", marque_chargee);
	ecrire_fichier(chemin, texte);
}

/* Les statistiques de la marque en cours, relues quand elle change */
static void stats_charger(void)
{
	const char *marque = scores_marque();
	if (chargee && strcmp(marque, marque_chargee) == 0)
		return;
	snprintf(marque_chargee, sizeof(marque_chargee), "%s", marque);
	chargee = 1;
	for (int i = 0; i < n_stats; i++)
		stats[i].valeur = 0;
	char chemin[1200], l[160];
	chemin_fichier(chemin, sizeof(chemin), "statistiques", marque_chargee);
	FILE *f = fopen(chemin, "r");
	if (!f)
		return;
	while (fgets(l, sizeof(l), f))
	{
		char *egal = strchr(l, '=');
		if (l[0] == '#' || !egal)
			continue;
		*egal = 0;
		const char *nom = fiche_f4_rogner(l);
		int64_t v = 0;
		if (nombre64(fiche_f4_rogner(egal + 1), &v) != 0)
			continue;
		for (int i = 0; i < n_stats; i++)
			if (strcmp(stats[i].cle, nom) == 0)
				stats[i].valeur = v;
	}
	fclose(f);
}

static void succes_charger(void)
{
	char chemin[1200], l[160];
	chemin_fichier(chemin, sizeof(chemin), "succes", "");
	FILE *f = fopen(chemin, "r");
	if (!f)
		return;
	while (fgets(l, sizeof(l), f))
	{
		const char *nom = fiche_f4_rogner(l);
		if (*nom == '#')
			continue;
		for (int i = 0; i < n_succes; i++)
			if (strcmp(succes[i].cle, nom) == 0)
				succes[i].debloque = 1;
	}
	fclose(f);
}

/* ---- l'interface ---- */

int succes_brancher(const frontal_machine *m, const char *fiche, const char *dossier_donnees, char *erreur,
	size_t taille)
{
	machine = m;
	snprintf(dossier, sizeof(dossier), "%s", dossier_donnees ? dossier_donnees : ".");
	n_cles = n_evenements = n_succes = n_stats = n_annonces = 0;
	chargee = 0;
	if (fiche_f4_section(fiche, "succes", ligne, NULL, &present, erreur, taille) != 0)
	{
		present = 0;
		return 1;
	}
	succes_charger();
	succes_mise_sous_tension();
	return 0;
}

int succes_present(void)
{
	return present;
}

void succes_mise_sous_tension(void)
{
	for (int i = 0; i < n_cles; i++)
		cles[i].avant_ok = cles[i].ok = 0;
	for (int e = 0; e < n_evenements; e++)
	{
		evenements[e].depuis_partie = evenements[e].depuis_niveau = 0;
		for (int k = 0; k < evenements[e].n; k++)
			evenements[e].d[k].avant_ok = 0;
	}
	for (int i = 0; i < n_succes; i++)
		succes[i].d.avant_ok = 0;
}

static uint32_t lire_memoire(uint32_t adresse, uint32_t taille)
{
	return fiche_lire_memoire(machine, adresse, taille);
}

static int arrive(declencheur *d, int partie_commence)
{
	switch (d->sorte)
	{
	case D_PASSE:
		return cles[d->cle].ok && cles[d->cle].avant_ok && cles[d->cle].avant != d->valeur
			&& cles[d->cle].maintenant == d->valeur;
	case D_MONTE:
		return cles[d->cle].ok && cles[d->cle].avant_ok && cles[d->cle].maintenant > cles[d->cle].avant;
	case D_BAISSE:
		return cles[d->cle].ok && cles[d->cle].avant_ok && cles[d->cle].maintenant < cles[d->cle].avant;
	case D_ATTEINT:                     /* deux trames de partie de suite : la première peut garder la démo */
		return cles[d->cle].ok && cles[d->cle].avant_ok && cles[d->cle].maintenant >= d->valeur
			&& cles[d->cle].avant < d->valeur;
	case D_MOMENT:
	{
		const int en_partie = infos_en_partie() && recettes_partie_vue();
		const uint32_t v = lire_memoire(d->adresse, d->taille);
		const int oui = en_partie && d->avant_ok && d->avant != (uint32_t)d->valeur && v == (uint32_t)d->valeur;
		d->avant = v;
		d->avant_ok = en_partie;
		return oui;
	}
	case D_EVENEMENT:
		return evenements[d->evenement].arrive;
	case D_PARTIE:
		return partie_commence;
	default:
		return 0;
	}
}

static int conditions(int i, uint32_t dsw)
{
	for (int k = 0; k < succes[i].n; k++)
	{
		const condition *c = &succes[i].c[k];
		switch (c->sorte)
		{
		case C_EGAL:
			if (!cles[c->cle].ok || cles[c->cle].maintenant != c->valeur)
				return 0;
			break;
		case C_SANS_PARTIE:
			if (evenements[c->evenement].depuis_partie)
				return 0;
			break;
		case C_SANS_NIVEAU:
			if (evenements[c->evenement].depuis_niveau)
				return 0;
			break;
		case C_DIP:
			if ((dsw & c->masque) != c->bits)
				return 0;
			break;
		default:
			return 0;
		}
	}
	return 1;
}

int succes_trame(uint32_t numero, int partie_commence, uint32_t dsw)
{
	if (!present || frontal_est_hors_partie())
		return 0;
	if (!journal)
		stats_charger();
	for (int i = 0; i < n_cles; i++)
	{
		cles[i].avant = cles[i].maintenant;
		cles[i].avant_ok = cles[i].ok;
		/* seulement après le début d'une partie : au démarrage, le test de la mémoire écrit des motifs qui passent un
		 * instant pour une partie en cours (la routine du mode à 0x1010 dans R-Type) */
		cles[i].ok = recettes_partie_vue() && infos_lire(cles[i].nom, &cles[i].maintenant);
	}
	/* les évènements de la trame */
	for (int e = 0; e < n_evenements; e++)
	{
		evenements[e].arrive = 0;
		for (int k = 0; k < evenements[e].n; k++)
			if (arrive(&evenements[e].d[k], partie_commence))
				evenements[e].arrive = 1;
		if (evenements[e].arrive && journal)
			fprintf(journal, "%u evenement %s\n", numero, evenements[e].nom);
	}
	if (partie_commence)
	{
		if (journal)
			fprintf(journal, "%u evenement partie\n", numero);
		for (int e = 0; e < n_evenements; e++)
			evenements[e].depuis_partie = evenements[e].depuis_niveau = 0;
	}
	/* les succès, avec les compteurs d'avant cette trame */
	const int normale = scores_marque()[0] == 0;
	int debloques = 0, a_ecrire = 0;
	for (int i = 0; i < n_succes; i++)
	{
		if (!arrive(&succes[i].d, partie_commence) || !conditions(i, dsw))
			continue;
		if (journal)
		{
			if (!succes[i].vu)
				fprintf(journal, "%u succes %s\n", numero, succes[i].cle);
			succes[i].vu = 1;
			continue;
		}
		if (!normale || succes[i].debloque)
			continue;
		succes[i].debloque = 1;
		a_ecrire = 1;
		debloques++;
		if (annonces_oui && n_annonces < ANNONCES)
		{
			annonces[n_annonces].succes = i;
			annonces[n_annonces].debut = 0;
			n_annonces++;
		}
	}
	if (a_ecrire)
		succes_ecrire();
	/* les statistiques (toute partie, dans le fichier de sa marque) */
	int stats_changees = 0;
	for (int i = 0; i < n_stats; i++)
	{
		if (stats[i].plus_grand)
		{
			const int c = stats[i].cle_valeur;
			if (cles[c].ok && cles[c].avant_ok && cles[c].maintenant > stats[i].valeur)
			{
				stats[i].valeur = cles[c].maintenant;
				stats_changees = 1;
			}
		}
		else if (stats[i].evenement == -2 ? partie_commence : evenements[stats[i].evenement].arrive)
		{
			stats[i].valeur++;
			stats_changees = 1;
		}
	}
	if (stats_changees && !journal)
		stats_ecrire();
	/* les compteurs avancent ; ceux du niveau repartent quand le niveau (ou le tour) change */
	int niveau_change = 0;
	for (int i = 0; i < n_cles; i++)
		if ((strcmp(cles[i].nom, "niveau") == 0 || strcmp(cles[i].nom, "tour") == 0) && cles[i].ok
			&& cles[i].avant_ok && cles[i].maintenant != cles[i].avant)
			niveau_change = 1;
	for (int e = 0; e < n_evenements; e++)
	{
		if (niveau_change)
			evenements[e].depuis_niveau = 0;
		if (evenements[e].arrive)
		{
			evenements[e].depuis_partie++;
			if (!niveau_change)
				evenements[e].depuis_niveau++;
		}
	}
	return debloques;
}

int succes_annonce(uint32_t numero, int langue, char *texte, size_t taille)
{
	const uint32_t duree = (uint32_t)(machine ? machine->frequence_trames * 3.0 : 165.0);
	while (n_annonces > 0)
	{
		if (!annonces[0].debut)
			annonces[0].debut = numero ? numero : 1;
		if (numero - annonces[0].debut < duree)
		{
			snprintf(texte, taille, "%s : %s", langue ? "Achievement" : "Succès",
				succes[annonces[0].succes].nom[langue ? 1 : 0]);
			return 1;
		}
		memmove(&annonces[0], &annonces[1], sizeof(annonces[0]) * (size_t)(n_annonces - 1));
		n_annonces--;
	}
	return 0;
}

int succes_nombre(void)
{
	return n_succes;
}

int succes_debloque(int i)
{
	return i >= 0 && i < n_succes && succes[i].debloque;
}

const char *succes_nom(int i, int langue)
{
	if (i < 0 || i >= n_succes)
		return "";
	return succes[i].debloque ? succes[i].nom[langue ? 1 : 0] : "???";
}

int statistique_nombre(void)
{
	stats_charger();
	return n_stats;
}

const char *statistique_nom(int i, int langue)
{
	return i >= 0 && i < n_stats ? stats[i].nom[langue ? 1 : 0] : "";
}

int64_t statistique_valeur(int i)
{
	stats_charger();
	return i >= 0 && i < n_stats ? stats[i].valeur : 0;
}

void succes_journal(FILE *f)
{
	journal = f;
	for (int i = 0; i < n_succes; i++)
		succes[i].vu = 0;
}

int succes_evenement(const char *nom)
{
	for (int e = 0; e < n_evenements; e++)
		if (strcmp(evenements[e].nom, nom) == 0)
			return evenements[e].arrive;
	return 0;
}
