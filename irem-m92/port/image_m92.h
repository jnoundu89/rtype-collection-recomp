/*
 * irem-m92/port : le pont vers le rendu de l'image de la carte M92 (include/irem/video.h, phase L4c), commun aux jeux de
 * la famille. Même rôle que irem-m72/port/image_m72.h.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef IREM_PORT_IMAGE_M92_H
#define IREM_PORT_IMAGE_M92_H

#include "frontal/etat.h"
#include "irem/m92.h"
#include "irem/video.h"

#include <stddef.h>
#include <stdint.h>

#define IMAGE_M92_LARGEUR M92_VIDEO_LARGEUR      /* 320 */
#define IMAGE_M92_HAUTEUR M92_VIDEO_HAUTEUR      /* 240 */

/* Décode les deux régions graphiques (une fois par jeu) : rend 0, ou -1 (mémoire) */
int image_m92_brancher(const uint8_t *gfx1, const uint8_t *gfx2);
/* (la collection) Oublie les graphismes décodés : un autre jeu arrive */
void image_m92_oublier(void);
/* La mise sous tension : l'image repart de zéro, les graphismes décodés restent */
void image_m92_reinitialiser(void);

/* Les deux écoutes de la carte : le début de chaque ligne, puis le début du VBLANK (numero : le N-ième, depuis 1) */
void image_m92_ligne(const m92_carte *carte, int ligne);
void image_m92_vblank(const m92_carte *carte, uint32_t numero);

/* La dernière image finie (320 × 240 points XRGB8888, sans marge) : celle que lit screen:pixels() de MAME au VBLANK */
const uint32_t *image_m92_pixels(void);
/* Son empreinte : FNV-1a par paires de points, comme l'oracle des images (images.txt de m92ref) */
uint64_t image_m92_empreinte(void);
/* Une tuile décodée de gfx1 : 8 × 8 stylos, ou NULL */
const uint8_t *image_m92_tuile(unsigned numero);

/* L'état du rendu en mémoire (même processus) */
size_t image_m92_etat_taille(void);
void image_m92_etat_sauver(void *tampon);
void image_m92_etat_restaurer(const void *tampon);
/* L'état du rendu sur disque : les deux images, les priorités, la ligne où il en est, la dernière image finie */
void image_m92_disque_ecrire(frontal_sections *s);
int image_m92_disque_lire(const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur);

#endif
