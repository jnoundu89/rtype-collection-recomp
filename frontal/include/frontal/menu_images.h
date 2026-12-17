/*
 * frontal : les images du jeu pour le menu (refonte) : le jeu en pause, les vignettes des sauvegardes, les aperçus des
 * départs et le logo, au thème des couleurs du joueur ; et ce qu'on en tire : un fond flou, une couleur d'accent.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Tout vient de la borne à l'exécution (son image, les fichiers d'état du joueur) ; rien n'est rangé dans git. Les
 * calculs sont gardés : refaits seulement quand l'image change (le jeu est en pause tant que le menu est ouvert).
 */
#ifndef FRONTAL_MENU_IMAGES_H
#define FRONTAL_MENU_IMAGES_H

#include <stdint.h>

/* L'image ARGB8888 (alpha 255) au thème, gardée dans la fente 'quoi' (MI_... de menu_pages.h, et n) ; NULL si elle
 * n'existe pas (encore) */
const uint32_t *menu_images_jeu(const uint32_t *image, int l, int h, int theme);
const uint32_t *menu_images_sauvegarde(int n, int theme, int *l, int *h);
const uint32_t *menu_images_depart(int k, int theme, int *l, int *h);
/* Le fond flou d'une image (réduite de 4 et adoucie) : *fl × *fh points */
const uint32_t *menu_images_flou(const uint32_t *image, int l, int h, int *fl, int *fh);
void menu_images_liberer(void);
#endif
