/*
 * frontal : la borne d'arcade d'un jeu dans le carrousel (carrousel.h), en pixel art : vue de face, et de trois quarts pour les
 * voisines. Un jeu d'une collection peut en donner une (frontal_jeu.borne) ; outils/bornes_c.py écrit ces tables.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef FRONTAL_BORNE_H
#define FRONTAL_BORNE_H

#include <stddef.h>
#include <stdint.h>

typedef struct borne_vue {
	int l, h;                           /* en points */
	int gauche, droite;                 /* où la borne commence et finit dans l'image */
	const uint32_t *couleurs;           /* ARGB ; la première est transparente */
	const uint8_t *points;              /* des paires (nombre, couleur), rangée après rangée */
	size_t taille;
	float ecran[4][2], fronton[4][2];   /* bas gauche, bas droit, haut gauche, haut droit : où tendre la démo et le logo */
} borne_vue;

typedef struct borne {
	borne_vue face, cote;               /* (cote : l'avant tourné vers la gauche ; retournée pour l'autre côté) */
} borne;

#endif
