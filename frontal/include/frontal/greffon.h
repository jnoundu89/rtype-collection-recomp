/*
 * frontal : le greffon d'un jeu (FRONTAL.md, section 1), un petit module en C qui connaît son programme : il suit la partie,
 * dessine par-dessus l'image, et donne ses outils à la barre de debug (debug.h). Suivre et dessiner ne change jamais l'état de
 * la borne ; seuls 'agir' et 'tenir' écrivent dans la mémoire du jeu, et la partie est alors mise à part.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef FRONTAL_GREFFON_H
#define FRONTAL_GREFFON_H

#include "frontal/machine.h"

#define FRONTAL_MAX_BOITES 512
#define FRONTAL_MAX_POINTS 4096
#define FRONTAL_MAX_TEXTES 128

/* Ce qu'il faut dessiner, dans le repère de l'image de la borne */
typedef struct frontal_boite {
	int x1, y1, x2, y2;                 /* bords compris */
	uint32_t couleur;                   /* 0xRRGGBB */
	int pleine;                         /* 1 : remplie, sinon son contour */
} frontal_boite;

typedef struct frontal_texte {
	int x, y;                           /* coin haut gauche, dans l'image */
	uint32_t couleur;
	int tableau;                        /* 1 : une ligne du tableau (fond sombre, en haut à gauche) ; 2 : à sa place, sur un fond sombre */
	char texte[112];
} frontal_texte;

typedef struct frontal_point {
	int16_t x, y;
	uint32_t couleur;
} frontal_point;

typedef struct frontal_surcouche {
	frontal_point points[FRONTAL_MAX_POINTS];
	int n_points;
	frontal_boite boites[FRONTAL_MAX_BOITES];
	int n_boites;
	frontal_texte textes[FRONTAL_MAX_TEXTES];
	int n_textes;
} frontal_surcouche;

/* Un outil de la barre de debug (debug.h) */
enum { DEBUG_PAS, DEBUG_COMPRENDRE, DEBUG_AGIR, DEBUG_VERIFIER, DEBUG_GROUPES };
enum {
	OUTIL_BASCULE,                      /* A l'allume ou l'éteint */
	OUTIL_ACTION,                       /* A le fait */
	OUTIL_CHOIX,                        /* haut et bas choisissent une valeur, A l'applique */
	OUTIL_REGLAGE                       /* haut et bas changent la valeur, tout de suite ; A revient à la première */
};
typedef struct frontal_outil {
	int groupe, genre;
	const char *nom[FRONTAL_LANGUES], *aide[FRONTAL_LANGUES];
	int *valeur;                        /* 0 ou 1, ou le rang de la valeur */
	int n;                              /* CHOIX, REGLAGE : combien de valeurs, */
	const char *(*texte)(int i, int langue);   /* et leur nom */
	int (*agir)(int valeur);            /* ACTION, CHOIX : écrit dans la mémoire du jeu ; 1 si c'est fait (NULL : au frontal) */
} frontal_outil;

/* Un objet du jeu : sa place dans la mémoire (elle resservira à un autre), le nom de ce qu'il fait, sa position dans l'image */
typedef struct frontal_objet {
	int emplacement;
	const char *nom;
	int x, y;
} frontal_objet;

typedef struct frontal_greffon {
	const char *cle;                    /* « entrainement » */
	const char *texte[FRONTAL_LANGUES]; /* son nom */
	void *contexte;
	/* Après chaque mise sous tension */
	void (*brancher)(void *c);
	/* Au début de chaque VBLANK (toujours, qu'il soit montré ou non : il suit la partie) */
	void (*trame)(void *c, uint32_t numero);
	/* Ce qu'il dessine sur l'image qui vient d'être finie */
	const frontal_surcouche *(*surcouche)(void *c);
	const frontal_outil *outils;
	int n_outils;
	/* Avant chaque trame : les outils qui tiennent une valeur ; 1 si quelque chose a été écrit. NULL : aucun */
	int (*tenir)(void *c);
	/* La mémoire de travail du jeu, pour « ce qui change » : son début, sa taille, et le nom d'une adresse (NULL : sans nom) */
	uint32_t memoire, memoire_taille;
	const char *(*nom)(uint32_t adresse);
	/* (la galerie) Les objets du jeu à cette trame : rend combien ; les sprites de quelques-uns d'entre eux, seuls (ARGB, le fond à
	 * zéro), avec des plans de décor (1 le plan A, 2 le plan B), dans une image dont le coin est le point (x0, y0) de l'écran ; et
	 * le nom de celui qui a détruit le dernier vaisseau (NULL : le décor, une balle perdue) */
	int (*objets)(void *c, frontal_objet *o, int max);
	void (*dessiner)(void *c, const int *emplacements, int n, int plans, uint32_t *argb, int l, int h, int x0, int y0);
	const char *(*coupable)(void *c);
} frontal_greffon;

#endif
