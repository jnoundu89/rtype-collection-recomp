/*
 * frontal : les défis (PLAN-FRONTAL-2.md) : une règle, un but, et une médaille selon les vaisseaux perdus. Aucun chrono.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Un défi se joue dans un mode à lui (MODE_DEFI, modes.h) : sa partie est à part, et une aide (équipement, rembobinage, debug...) lui
 * retire sa médaille. Les médailles sont dans DONNÉES/defis.txt.
 *
 * La section [defis] de la fiche :
 *   pret = MOMENT                        le vaisseau est en jeu : les règles ne valent que là
 *   charge = ADRESSE:TAILLE = PLEINE     la charge du tir
 *   defi = CLÉ | niveaux (1 2 3, ou - pour un défi sans niveau) | départ | but | recettes | nom français | nom anglais
 *     départ : niveau (son début), reprise (son dernier point de reprise), boss (juste avant lui), partie (une partie neuve), boss rush
 *     but : franchir (le niveau), boss (l'atteindre), table (détruire ses ennemis), loin (le niveau atteint), battus (les boss)
 *   regle = CLÉ | sans tir               le bouton de tir ne répond plus
 *   regle = CLÉ | tirs N                 au plus N tirs
 *   regle = CLÉ | pleine charge          un tir relâché avant la pleine charge fait perdre
 *   regle = CLÉ | jamais MOMENT          ce moment fait perdre (plusieurs lignes : l'un ou l'autre)
 *   regle = CLÉ | delai N                les « jamais » attendent N trames à chaque entrée en jeu
 *   fr = CLÉ | la règle, en une phrase   en = CLÉ | the same in English
 */
#ifndef FRONTAL_DEFIS_H
#define FRONTAL_DEFIS_H

#include "frontal/machine.h"
#include "frontal/textes.h"

#include <stddef.h>
#include <stdint.h>

#define DEFIS 16
#define DEFI_NIVEAUX 10                 /* le rang 0 : un défi sans niveau */

enum { DEFI_AUCUNE, DEFI_BRONZE, DEFI_ARGENT, DEFI_OR };
/* Ce que demande defis_trame */
enum { DEFI_RIEN, DEFI_FINI, DEFI_REPRENDRE, DEFI_SUIVANT };
/* Pourquoi il a fini */
enum { DEFI_REUSSI, DEFI_REGLE, DEFI_VAISSEAUX, DEFI_AIDE, DEFI_ARRETE, DEFI_INSUFFISANT };
/* Comment se gagnent ses médailles */
enum { DEFI_PAR_VAISSEAUX, DEFI_PAR_PART, DEFI_PAR_NIVEAU, DEFI_PAR_BOSS };

typedef struct defi {
	char cle[24];
	uint32_t niveaux;                   /* un bit par niveau ; 0 : sans niveau */
	int depart, but, medaille;
	char recettes[64];
	int sans_tir, tirs, pleine_charge, delai;
	char nom[FRONTAL_LANGUES][48], texte[FRONTAL_LANGUES][240];
	int gagnee[DEFI_NIVEAUX];
} defi;

typedef struct defi_bilan {
	int defi, niveau, cause, medaille, perdus, valeur;
} defi_bilan;

int defis_brancher(const frontal_machine *m, const char *fiche, const char *dossier, char *erreur, size_t taille);
int defis_nombre(void);
const defi *defis_lire(int i);
/* Ce que demande sa médaille 'k' (0 : le bronze), quand elle se compte en ennemis, en niveaux ou en boss */
int defis_palier(const defi *d, int k);
/* Les médailles gagnées, et combien il y en a */
void defis_total(int *gagnees, int *toutes);
/* Le défi qui partira (niveau 0 : un défi sans niveau) ; rend 0 s'il n'est pas possible encore (le départ du boss se calcule) */
int defis_choisir(int i, int niveau);
int defis_choisi(int *niveau);

/* Pour modes.c : le boss d'où il part (-1 : d'un lancement), son départ (-1 : le début du jeu) et ses recettes */
int defis_boss(void);
int defis_depart(void);
const char *defis_recettes(void);
void defis_commencer(void);             /* le défi commence */
void defis_segment(void);               /* la borne vient d'être reprise à un départ de boss */
void defis_entrees(uint32_t *joueur);
int defis_trame(int mort, int continuation, int en_partie);
void defis_arreter(void);
/* Ce qui se montre pendant le défi (les tirs, les ennemis, le niveau) : rend 0 s'il n'y a rien */
int defis_ligne(char *texte, size_t taille);
/* Le dernier défi fini (NULL : aucun) */
const defi_bilan *defis_bilan(void);

#endif
