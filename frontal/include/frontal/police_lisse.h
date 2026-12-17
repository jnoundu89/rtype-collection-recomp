/*
 * frontal : la police lisse du style « moderne » du menu, Atkinson Hyperlegible (Copyright 2020 Braille Institute of
 * America, Inc., SIL Open Font License 1.1), rendue en images pendant la construction par outils/police_atlas.py
 * (décision de l'utilisateur du 2026-12-09). Le jeu n'en contient que les images ; sa licence est jointe au jeu.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef FRONTAL_POLICE_LISSE_H
#define FRONTAL_POLICE_LISSE_H

#include <stdint.h>

typedef struct frontal_glyphe_lisse {
	uint16_t code;                      /* point de code */
	int16_t x, y;                       /* place dans la planche */
	int16_t largeur, hauteur;
	int16_t decalage_x, decalage_y;     /* depuis l'origine du signe (en haut à gauche de la ligne) */
	int16_t avance;
} frontal_glyphe_lisse;

typedef struct frontal_police_lisse {
	int taille, gras;                   /* pixels par em ; 0 normal, 1 gras */
	int ascendante, descendante;
	int n;
	const frontal_glyphe_lisse *glyphes;
	const uint8_t *alpha;               /* la planche, largeur × hauteur niveaux d'alpha */
	int largeur, hauteur;
} frontal_police_lisse;

extern const frontal_police_lisse FRONTAL_POLICES_LISSES[];
extern const int FRONTAL_N_POLICES_LISSES;

#endif
