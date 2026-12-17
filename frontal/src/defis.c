/*
 * frontal : les défis (voir defis.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/defis.h"

#include "frontal/boss.h"
#include "frontal/fiche.h"
#include "frontal/fiche_f4.h"
#include "frontal/galerie.h"
#include "frontal/infos.h"
#include "frontal/recettes.h"
#include "frontal/reglages.h"
#include "frontal/scores.h"
#include "frontal/textes_menu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define JAMAIS 32
/* Une règle est rompue quand son moment tient tant de trames (la Force passe par d'autres états en s'accrochant) */
#define RUPTURE 6
/* Les paliers des défis qui comptent : des niveaux ou des boss, une part des ennemis en pour cent */
static const int PALIERS[3] = { 4, 6, 8 }, PARTS[3] = { 70, 85, 95 };

enum { DEPART_NIVEAU, DEPART_REPRISE, DEPART_BOSS, DEPART_PARTIE, DEPART_RUSH, DEPARTS };
enum { BUT_FRANCHIR, BUT_BOSS, BUT_TABLE, BUT_LOIN, BUT_BATTUS, BUTS };
static const char *const NOMS_DEPARTS[DEPARTS] = { "niveau", "reprise", "boss", "partie", "boss rush" };
static const char *const NOMS_BUTS[BUTS] = { "franchir", "boss", "table", "loin", "battus" };

static const frontal_machine *machine;
static char chemin[1100];
static defi defis[DEFIS];
static int n_defis;
static struct { int defi; frontal_moment m; } jamais[JAMAIS];
static int n_jamais;
static frontal_moment pret, charge;

/* le défi demandé dans le menu, puis celui en cours */
static int demande = -1, niveau_demande, choisi = -1, niveau_choisi;
static struct {
	int vu;                             /* le niveau est là : on compte */
	uint32_t niveau, tour;
	int perdus, battus, reste, rompue, en_vie, appuye, compte, en_jeu;   /* (en_jeu : depuis combien de trames) */
} cours;
static defi_bilan bilan;
static int bilan_present;

/* ---- la fiche ---- */

static int rang(const char *mot, const char *const *noms, int n)
{
	for (int i = 0; i < n; i++)
		if (!strcmp(mot, noms[i]))
			return i;
	return -1;
}

static int chercher(const char *cle)
{
	for (int i = 0; i < n_defis; i++)
		if (!strcmp(defis[i].cle, cle))
			return i;
	return -1;
}

static int ligne(void *contexte, const char *cle, char *valeur)
{
	(void)contexte;
	char *p[7];
	if (!strcmp(cle, "pret"))
		return fiche_moment_lire(valeur, &pret);
	if (!strcmp(cle, "charge"))
		return fiche_moment_lire(valeur, &charge);
	if (!strcmp(cle, "defi"))
	{
		if (n_defis >= DEFIS || fiche_f4_morceaux(valeur, p, 7) != 7)
			return 1;
		defi *d = &defis[n_defis];
		memset(d, 0, sizeof(*d));
		snprintf(d->cle, sizeof(d->cle), "%s", p[0]);
		for (char *s = p[1]; *s; s++)
			if (*s >= '1' && *s < '0' + DEFI_NIVEAUX)
				d->niveaux |= 1u << (*s - '0');
		d->depart = rang(p[2], NOMS_DEPARTS, DEPARTS);
		d->but = rang(p[3], NOMS_BUTS, BUTS);
		snprintf(d->recettes, sizeof(d->recettes), "%s", p[4]);
		snprintf(d->nom[0], sizeof(d->nom[0]), "%s", p[5]);
		snprintf(d->nom[1], sizeof(d->nom[1]), "%s", p[6]);
		d->medaille = d->but == BUT_TABLE ? DEFI_PAR_PART : d->but == BUT_LOIN ? DEFI_PAR_NIVEAU : d->but == BUT_BATTUS ? DEFI_PAR_BOSS : DEFI_PAR_VAISSEAUX;
		if (d->depart < 0 || d->but < 0 || !d->niveaux != (d->depart == DEPART_PARTIE || d->depart == DEPART_RUSH))
			return 1;
		n_defis++;
		return 0;
	}
	if (fiche_f4_morceaux(valeur, p, 2) != 2)
		return 1;
	const int i = chercher(p[0]);
	if (i < 0)
		return 1;
	if (!strcmp(cle, "fr") || !strcmp(cle, "en"))
	{
		char *t = defis[i].texte[cle[0] == 'e'];
		snprintf(t, sizeof(defis[i].texte[0]), "%s", p[1]);
		return 0;
	}
	if (strcmp(cle, "regle"))
		return 1;
	if (!strcmp(p[1], "sans tir"))
		defis[i].sans_tir = 1;
	else if (!strncmp(p[1], "tirs ", 5))
		defis[i].tirs = atoi(p[1] + 5);
	else if (!strncmp(p[1], "delai ", 6))
		defis[i].delai = atoi(p[1] + 6);
	else if (!strcmp(p[1], "pleine charge"))
		defis[i].pleine_charge = 1;
	else if (!strncmp(p[1], "jamais ", 7) && n_jamais < JAMAIS)
	{
		jamais[n_jamais].defi = i;
		return fiche_moment_lire(p[1] + 7, &jamais[n_jamais++].m);
	}
	else
		return 1;
	return 0;
}

int defis_brancher(const frontal_machine *m, const char *fiche, const char *dossier, char *erreur, size_t taille)
{
	int present = 0;
	machine = m;
	n_defis = n_jamais = bilan_present = 0;
	choisi = demande = -1;
	memset(&pret, 0, sizeof(pret));
	memset(&charge, 0, sizeof(charge));
	if (fiche_f4_section(fiche, "defis", ligne, NULL, &present, erreur, taille) != 0)
	{
		n_defis = 0;
		return 1;
	}
	snprintf(chemin, sizeof(chemin), "%s/defis.txt", dossier);
	FILE *f = n_defis ? fopen(chemin, "r") : NULL;
	char l[120], cle[24];
	int niveau, medaille;
	while (f && fgets(l, sizeof(l), f))
		if (sscanf(l, "%23s %d = %d", cle, &niveau, &medaille) == 3 && chercher(cle) >= 0 && niveau >= 0 && niveau < DEFI_NIVEAUX
			&& medaille >= DEFI_BRONZE && medaille <= DEFI_OR)
			defis[chercher(cle)].gagnee[niveau] = medaille;
	if (f)
		fclose(f);
	return 0;
}

static void garder(void)
{
	char provisoire[1200];
	snprintf(provisoire, sizeof(provisoire), "%s.tmp", chemin);
	FILE *f = creer_dossiers(chemin) == 0 ? fopen(provisoire, "w") : NULL;
	if (!f)
		return;
	fprintf(f, "# Les défis : défi niveau = médaille (1 bronze, 2 argent, 3 or ; niveau 0 : un défi sans niveau)\n");
	for (int i = 0; i < n_defis; i++)
		for (int k = 0; k < DEFI_NIVEAUX; k++)
			if (defis[i].gagnee[k])
				fprintf(f, "%s %d = %d\n", defis[i].cle, k, defis[i].gagnee[k]);
	const int rate = ferror(f);
	if (fclose(f) != 0 || rate)
	{
		remove(provisoire);
		return;
	}
#ifdef _WIN32
	remove(chemin);
#endif
	rename(provisoire, chemin);
}

int defis_nombre(void)
{
	return n_defis;
}

const defi *defis_lire(int i)
{
	return i >= 0 && i < n_defis ? &defis[i] : NULL;
}

int defis_palier(const defi *d, int k)
{
	return d->medaille == DEFI_PAR_PART ? PARTS[k] : PALIERS[k];
}

void defis_total(int *gagnees, int *toutes)
{
	*gagnees = *toutes = 0;
	for (int i = 0; i < n_defis; i++)
		for (int k = 0; k < DEFI_NIVEAUX; k++)
			if (k ? defis[i].niveaux >> k & 1u : !defis[i].niveaux)
			{
				++*toutes;
				*gagnees += defis[i].gagnee[k] > 0;
			}
}

/* ---- le défi en cours ---- */

int defis_choisir(int i, int niveau)
{
	const defi *d = defis_lire(i);
	if (!d || (d->niveaux && !(d->niveaux >> niveau & 1u)))
		return 0;
	if ((d->depart == DEPART_BOSS && !boss_pret(niveau - 1)) || (d->depart == DEPART_RUSH && !boss_pret(0)))
		return 0;
	demande = i;
	niveau_demande = d->niveaux ? niveau : 0;
	return 1;
}

int defis_choisi(int *niveau)
{
	*niveau = niveau_demande;
	return demande;
}

int defis_boss(void)
{
	const defi *d = defis_lire(choisi);
	return !d ? -1 : d->depart == DEPART_RUSH ? 0 : d->depart == DEPART_BOSS ? niveau_choisi - 1 : -1;
}

int defis_depart(void)
{
	const defi *d = defis_lire(choisi);
	if (!d || d->depart == DEPART_PARTIE)
		return -1;
	/* (le dernier point de reprise d'un niveau : celui d'avant le niveau suivant) */
	if (d->depart == DEPART_REPRISE)
		return (niveau_choisi < boss_nombre() ? boss_niveau(niveau_choisi) : recettes_n_departs()) - 1;
	return boss_niveau(niveau_choisi - 1);
}

const char *defis_recettes(void)
{
	const defi *d = defis_lire(choisi);
	return d ? d->recettes : "";
}

void defis_segment(void)
{
	cours.vu = cours.en_vie = cours.rompue = cours.en_jeu = 0;
}

void defis_commencer(void)
{
	choisi = demande;
	niveau_choisi = niveau_demande;
	memset(&cours, 0, sizeof(cours));
	cours.reste = defis_lire(choisi) ? defis[choisi].tirs : 0;
	bilan_present = 0;
	galerie_passage_neuf();
}

static int tient(const frontal_moment *m)
{
	return m->present && fiche_lire_memoire(machine, m->adresse, m->taille) == m->valeur && fiche_condition(machine, &m->si, 1);
}

/* Une aide dans la marque de la partie : tout ce qui n'est ni le défi lui-même, ni un confort */
static int aide(void)
{
	static const char *const PERMIS[] = { "sans-ralentissements", "run_ahead", "defi" };
	const char *p = scores_marque();
	while (*p)
	{
		size_t n = *p == '-';
		for (size_t i = 0; i < sizeof(PERMIS) / sizeof(*PERMIS) && !n; i++)
			n = strncmp(p, PERMIS[i], strlen(PERMIS[i])) ? 0 : strlen(PERMIS[i]);
		if (!n)
			return 1;
		p += n;
	}
	return 0;
}

static int palier(const int paliers[3], int valeur)
{
	return (valeur >= paliers[0]) + (valeur >= paliers[1]) + (valeur >= paliers[2]);
}

/* Le défi s'arrête là : sa médaille, si le but est atteint (ou selon ce qui est compté) */
static int finir(int cause)
{
	const defi *d = &defis[choisi];
	int m = DEFI_AUCUNE, valeur = 0;
	if (d->medaille == DEFI_PAR_VAISSEAUX && cause == DEFI_REUSSI)
		m = cours.perdus == 0 ? DEFI_OR : cours.perdus == 1 ? DEFI_ARGENT : DEFI_BRONZE;
	else if (d->medaille == DEFI_PAR_PART)
	{
		valeur = galerie_passage_part();
		m = cause == DEFI_REUSSI ? palier(PARTS, valeur) : m;
	}
	else if (d->medaille == DEFI_PAR_NIVEAU || d->medaille == DEFI_PAR_BOSS)
	{
		valeur = d->medaille == DEFI_PAR_BOSS ? cours.battus : (int)(cours.tour ? 8 : cours.niveau);
		m = palier(PALIERS, valeur);
		cause = m ? DEFI_REUSSI : cause;
	}
	if (cause == DEFI_REUSSI)
		cause = aide() ? DEFI_AIDE : m ? DEFI_REUSSI : DEFI_INSUFFISANT;
	if (cause != DEFI_REUSSI)
		m = DEFI_AUCUNE;
	bilan = (defi_bilan){ choisi, niveau_choisi, cause, m, cours.perdus, valeur };
	bilan_present = 1;
	fprintf(stderr, "défi : %s %d, cause %d, médaille %d, %d perdus, valeur %d, marque %s\n", d->cle, niveau_choisi, cause, m, cours.perdus, valeur, scores_marque());
	if (m > defis[choisi].gagnee[niveau_choisi])
	{
		defis[choisi].gagnee[niveau_choisi] = m;
		garder();
	}
	return DEFI_FINI;
}

void defis_arreter(void)
{
	if (choisi >= 0)
		finir(DEFI_ARRETE);
}

void defis_entrees(uint32_t *joueur)
{
	const defi *d = defis_lire(choisi);
	if (!d)
		return;
	const int appui = (*joueur & FRONTAL_BOUTON1) != 0;
	if (d->sans_tir)
		*joueur &= ~(uint32_t)FRONTAL_BOUTON1;
	if (cours.en_vie && cours.vu)
	{
		if (d->tirs && appui && !cours.appuye && cours.reste >= 0)
			cours.reste--;                  /* (-1 : le chargeur est vide) */
		if (d->pleine_charge && !appui && cours.compte && fiche_lire_memoire(machine, charge.adresse, charge.taille) < charge.valeur)
			cours.rompue = RUPTURE;
		/* (un tir commencé avant d'être en jeu ne compte pas) */
		cours.compte = appui && (cours.compte || !cours.appuye);
	}
	else
		cours.compte = 0;
	if (d->tirs && cours.reste < 0)
		*joueur &= ~(uint32_t)FRONTAL_BOUTON1;
	cours.appuye = appui;
}

int defis_trame(int mort, int continuation, int en_partie)
{
	const defi *d = &defis[choisi];
	uint32_t n = 0, t = 0;
	if (!en_partie)
		return finir(DEFI_VAISSEAUX);
	cours.en_vie = tient(&pret);
	cours.en_jeu = cours.en_vie ? cours.en_jeu + 1 : 0;
	if (!infos_lieu(&n, &t))
		return DEFI_RIEN;
	if (!cours.vu)
	{
		if (niveau_choisi && n != (uint32_t)niveau_choisi)
			return DEFI_RIEN;
		cours.vu = 1;
		cours.niveau = n;
		cours.tour = t;
	}
	if (mort)
	{
		cours.perdus++;
		cours.compte = 0;
		if (d->but == BUT_LOIN || d->but == BUT_BATTUS || cours.perdus > 2)
			return finir(DEFI_VAISSEAUX);
		if (d->depart == DEPART_BOSS)
			return DEFI_REPRENDRE;
	}
	if (continuation)
		return finir(DEFI_VAISSEAUX);
	if (n != cours.niveau || t != cours.tour)
	{
		cours.niveau = n;
		cours.tour = t;
		if (d->but == BUT_BATTUS && ++cours.battus < boss_nombre())
			return DEFI_SUIVANT;
		if (d->but != BUT_LOIN || t)
			return finir(DEFI_REUSSI);
	}
	if (d->but == BUT_LOIN && n >= (uint32_t)PALIERS[2])
		return finir(DEFI_REUSSI);
	if (d->but == BUT_BOSS && galerie_passage_boss(niveau_choisi))
		return finir(DEFI_REUSSI);
	if (cours.en_vie)
	{
		int rompue = cours.rompue >= RUPTURE;
		for (int i = 0; i < n_jamais && !rompue && cours.en_jeu > d->delai; i++)
			if (jamais[i].defi == choisi && tient(&jamais[i].m))
				rompue = 2;
		cours.rompue = rompue == 1 ? RUPTURE : rompue ? cours.rompue + 1 : 0;
		if (cours.rompue >= RUPTURE)
			return finir(DEFI_REGLE);
	}
	return DEFI_RIEN;
}

int defis_ligne(char *texte, size_t taille)
{
	const defi *d = defis_lire(choisi);
	if (!d || !cours.vu)
		return 0;
	if (d->tirs)
		snprintf(texte, taille, TM(TM_DEFI_TIRS), cours.reste > 0 ? cours.reste : 0);
	else if (d->but == BUT_TABLE)
		snprintf(texte, taille, TM(TM_DEFI_PART), galerie_passage_part());
	else if (d->but == BUT_LOIN)
		snprintf(texte, taille, TM(TM_NIVEAU_N), (int)cours.niveau);
	else if (d->but == BUT_BATTUS)
		snprintf(texte, taille, TM(TM_DEFI_BATTUS), cours.battus, boss_nombre());
	else
		snprintf(texte, taille, TM(TM_DEFI_PERDUS), cours.perdus);
	return 1;
}

const defi_bilan *defis_bilan(void)
{
	return bilan_present ? &bilan : NULL;
}
