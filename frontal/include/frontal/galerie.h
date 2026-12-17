/*
 * frontal : la galerie (PLAN-FRONTAL-2.md) : chaque ennemi du jeu, d'abord une silhouette, puis son image une fois rencontré, puis sa
 * fiche une fois vaincu sans aide.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les images viennent du jeu lui-même : un processus enfant (processus.h) joue chaque niveau une fois, invulnérable et sans tirer, et
 * filme chaque ennemi : ses sprites seuls, et une courte scène avec le son. Un fichier par ennemi, DONNÉES/galerie/CLÉ.dat, jamais
 * dans git. Ce que le joueur a vu et vaincu est dans DONNÉES/galerie.txt.
 *
 * La section [galerie] de la fiche (il faut un greffon qui donne les objets du jeu, greffon.h) :
 *   ennemi = CLÉ | niveaux (1 3 4) | débuts de noms d'objets (a, b, -c : sauf ceux-là) | nom français | nom anglais | image
 *   boss = les mêmes champs
 *   fr = CLÉ | le texte de la fiche                 en = CLÉ | the same in English
 *   mort = CLÉ | début de nom                       l'objet qui n'apparaît qu'à sa mort (sinon : il disparaît et le score monte)
 * 'image' : 0, l'ennemi est un seul objet ; un nombre, tous les objets de l'entrée à moins de tant de points de celui qu'on suit ;
 * « ecran », tous, sans les suivre ; « plan a », « plan b » ou « plans », avec ces plans du décor, dont les grands boss sont faits ;
 * « scene », l'écran entier. « @ N » à la suite : filmé à partir du VBLANK N de ce passage, toujours le même.
 */
#ifndef FRONTAL_GALERIE_H
#define FRONTAL_GALERIE_H

#include "frontal/fiche.h"
#include "frontal/greffon.h"
#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

#define GALERIE_ENTREES 48
#define GALERIE_SCENE -2                /* rayon : rien à détourer, la scène entière */

typedef struct galerie_entree {
	char cle[32];
	uint32_t niveaux;                   /* un bit par niveau (bit 1 : le premier) */
	int boss, rayon, plans;
	uint32_t depuis;
	char objets[200], mort[48];
	char nom[FRONTAL_LANGUES][48];
	char texte[FRONTAL_LANGUES][480];
	uint32_t vus, vaincus, morts;       /* rencontres, victoires sans aide, vaisseaux perdus contre lui */
	int pret;                           /* ses images sont là */
} galerie_entree;

/* Lit [galerie] et ce que le joueur a déjà fait ; rend 0, ou 1 avec le message (une fiche sans [galerie] : 0 entrée) */
int galerie_brancher(const frontal_machine *m, const char *fiche, const frontal_greffon *g, const char *dossier, char *erreur, size_t taille);
int galerie_nombre(void);
const galerie_entree *galerie_lire(int i);
/* Combien sont vaincus, combien sont rencontrés */
void galerie_total(int *vus, int *vaincus);
/* Combien de niveaux, et l'avancement de l'un (de 1), en pour cent : la moitié pour une rencontre, l'autre pour une victoire */
int galerie_niveaux(void);
int galerie_avancement(int niveau);

/* À chaque mise sous tension ; puis à chaque trame d'une vraie partie : 'score', 'mort' (un vaisseau perdu), 'aidee' (la partie
 * est à part : une victoire n'y compte pas). Rend 1 si un ennemi est vaincu pour la première fois : galerie_nouveau le dit. */
void galerie_oublier(void);
int galerie_trame(int64_t score, int mort, int aidee);
int galerie_nouveau(void);
/* (les défis) Depuis galerie_passage_neuf : la part des rencontres finies par une victoire (en pour cent, aidée ou non), et si un boss
 * de ce niveau a été rencontré */
void galerie_passage_neuf(void);
int galerie_passage_part(void);
int galerie_passage_boss(int niveau);
/* Écrit ce qui a changé (en fermant le jeu, en ouvrant le menu) */
void galerie_garder(void);

/* L'image de l'entrée au temps 'ms' : son sprite (ARGB, le fond à zéro), ou sa scène ; NULL si elle n'est pas prête */
const uint32_t *galerie_sprite(int i, uint32_t ms, int *l, int *h);
const uint32_t *galerie_scene(int i, uint32_t ms, int *l, int *h);
/* Le son de la scène (mono), et sa durée en secondes */
const int16_t *galerie_son(int i, size_t *n, int *frequence, double *duree);
/* (le menu fermé) ses images n'occupent plus la mémoire */
void galerie_liberer(void);

/* 1 s'il manque des images ; côté enfant : filme celles qui manquent. Rend 0, ou 1. */
int galerie_manque(void);
int galerie_calculer(void);

#endif
