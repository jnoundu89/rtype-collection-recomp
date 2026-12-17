/*
 * frontal : une image tournée dans le sens de l'écran (une borne à écran vertical : rotation 90 ou 270).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef FRONTAL_IMAGE_H
#define FRONTAL_IMAGE_H

#include <stdint.h>

/* Copie 'source' (l × h points) dans 'cible' (l × h points aussi), tournée ; *tl et *th : les dimensions obtenues */
void image_tourner(const uint32_t *source, int l, int h, int rotation, uint32_t *cible, int *tl, int *th);

#endif
