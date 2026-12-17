/*
 * frontal : les thèmes de couleurs de l'image (lot F4), dont deux pour les daltoniens.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Un thème change chaque couleur de l'image d'une COPIE, jamais l'image de la machine : les empreintes du rejeu, la
 * vignette des sauvegardes et tout ce qui lit machine->image gardent les vraies couleurs. L'image d'une borne a peu de
 * couleurs distinctes (513 au plus pour la M72) : chaque couleur est calculée une fois, puis gardée.
 *
 * - d'origine : rien ne change ;
 * - deutéranopie et protanopie : correction pour les daltoniens (« daltonisation »), écrite d'après la méthode publiée
 *   (Viénot, Brettel et Mollon 1999 pour simuler la vision du dichromate dans l'espace LMS ; Fidaner, Lin et Ozguven
 *   2005 pour reporter l'erreur sur les composantes qu'il distingue) : la couleur est simulée telle que le joueur la
 *   voit, la différence avec l'originale est reportée sur le vert et le bleu, que le joueur distingue. Les calculs se
 *   font en RVB linéaire (sRGB décodé) ;
 * - vert phosphore et ambre : la luminance de l'image, montrée dans la teinte d'un moniteur monochrome.
 */
#ifndef FRONTAL_COULEURS_H
#define FRONTAL_COULEURS_H

#include <stddef.h>
#include <stdint.h>

enum { THEME_ORIGINE, THEME_DEUTERANOPIE, THEME_PROTANOPIE, THEME_PHOSPHORE, THEME_AMBRE, THEME_NOMBRE };

/* Le nom du thème dans le fichier de réglages (« origine », « deuteranopie »...) ; NULL hors des bornes */
const char *couleurs_cle(int theme);
/* Le thème de ce nom, ou -1 */
int couleurs_theme(const char *cle);
/* L'image entière : 'n' points XRGB8888 de 'source' vers 'destination' (qui peut être la même). Le thème d'origine
 * recopie seulement. */
void couleurs_appliquer(int theme, const uint32_t *source, uint32_t *destination, size_t n);

#endif
