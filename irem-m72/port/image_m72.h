/*
 * irem-m72/port : le pont vers le rendu de l'image de la carte (include/irem/video.h, phases P7a et R2c), commun aux
 * jeux de la famille (venu de rtype/ports/sdl/image.h et rtype2/ports/sdl/image_rtype2.h, dettes de code, 2026-12-14).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef IREM_PORT_IMAGE_M72_H
#define IREM_PORT_IMAGE_M72_H

#include "irem/m72.h"

#include "frontal/etat.h"

#include <stddef.h>
#include <stdint.h>

#define IMAGE_LARGEUR 384
#define IMAGE_HAUTEUR 256

/* Décode les ROM graphiques (une fois) et branche le rendu sur la carte, après m72_initialiser ou
 * m72_initialiser_modele (le modèle de la carte décide du format des tuiles). 'tuiles_b' : NULL et 0 pour la M84, qui
 * n'a qu'une région de tuiles pour les deux plans. */
void image_brancher(m72_carte *carte, const uint8_t *sprites, size_t taille_sprites, const uint8_t *tuiles_a,
	size_t taille_a, const uint8_t *tuiles_b, size_t taille_b);
/* (la collection) Oublie les graphismes décodés : un autre jeu arrive (ses ROM graphiques sont décodées au branchement
 * suivant) */
void image_oublier(void);
/* La trame finie, au début du VBLANK (IMAGE_LARGEUR × IMAGE_HAUTEUR, sans marge) */
const uint32_t *image_pixels(void);
/* L'empreinte de la trame : FNV-1a des 384 × 256 points XRGB8888, comme le banc et l'oracle des images de MAME */
uint64_t image_empreinte(void);
/* (debug) Les calques qui ne se dessinent pas : 1 le plan A, 2 le plan B, 4 les sprites ; 0 : l'image de la carte */
void image_sans_calques(uint32_t bits);
/* (la galerie du frontal) Des sprites de la liste que le V30 vient d'écrire, seuls, sur un fond transparent : 'choisis', un octet par
 * entrée de 8 octets (128) ; dans une image ARGB de l × h dont le coin est le point (x0, y0) de l'écran. 'plans' : aussi les plans de
 * décor (1 le plan A, 2 le plan B), dessous : les grands boss en sont faits */
void image_dessiner_sprites(m72_carte *carte, const uint8_t *choisis, int plans, uint32_t *argb, int l, int h, int x0, int y0);
/* Une tuile décodée d'un plan (0 : A, 1 : B ; la M84 n'a que le plan 0, les tuiles des deux plans) : 8 × 8 stylos,
 * ou NULL */
const uint8_t *image_tuile(int plan, unsigned numero);
/* L'état du rendu, pour la sauvegarde en mémoire */
size_t image_etat_taille(void);
void image_etat_sauver(void *tampon);
void image_etat_restaurer(const void *tampon);
/* L'état du rendu pour le disque (lot F2) : l'image en cours de dessin, ses priorités, la ligne où il en est et la
 * dernière image finie ; les graphismes décodés et les écoutes restent ceux du processus */
void image_disque_ecrire(frontal_sections *s);
int image_disque_lire(const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur);

#endif
