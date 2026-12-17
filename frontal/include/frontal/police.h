/*
 * frontal : une petite police de 5 × 7 points, dessinée pour ArcRecomp (voir police.c).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef FRONTAL_POLICE_H
#define FRONTAL_POLICE_H

#include <stdint.h>

#define POLICE_LARGEUR 5
#define POLICE_HAUTEUR 8         /* 7 lignes et les jambages */
#define POLICE_AVANCE 6
#define POLICE_INTERLIGNE 10

/* Les 8 lignes du glyphe d'un point de code (5 bits, le bit 4 à gauche) ; celles de « ? » s'il n'est pas dessiné */
const uint8_t *police_glyphe(uint32_t point);
/* Le point de code du caractère UTF-8 en tête de *texte, et *texte avancé */
uint32_t police_suivant(const char **texte);

#endif
