/*
 * frontal : le choix du jeu d'une collection, en carrousel : une borne d'arcade en pixel art par jeu (borne.h), son logo en fronton, une
 * scène de sa démonstration à l'écran, la même floue derrière.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les bornes sont une rangée sans fin ; la caméra glisse de l'une à l'autre. Choisir un jeu ouvre son écran jusqu'à ce qu'il
 * remplisse la fenêtre, sa démonstration y reste deux secondes, puis le jeu part ; venir d'un jeu fait le mouvement inverse. Les images viennent des vitrines (vitrine.h).
 */
#ifndef FRONTAL_CARROUSEL_H
#define FRONTAL_CARROUSEL_H

#include "frontal/menu_dessin.h"

/* Entre dans le carrousel ; 'depuis_jeu' : l'écran du jeu ouvert se referme d'abord dans sa borne */
void carrousel_entrer(int choisi, int depuis_jeu);
/* Le jeu est choisi : son écran s'ouvre ; 'demonstration' : elle reste deux secondes (pas pour revenir au jeu en pause) */
void carrousel_ouvrir(int demonstration);
/* Le choix est annulé pendant l'ouverture : l'écran se referme dans sa borne */
void carrousel_refermer(void);
/* 0 : pas d'ouverture en cours ; 1 : en cours ; 2 : finie (le jeu peut partir) */
int carrousel_ouverture(void);
void carrousel_dessiner(const menu_vue *v, const menu_dessin *d, int jeu_ouvert, menu_zones *z);

#endif
