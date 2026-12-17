/*
 * frontal : une suite d'images de la borne, compressée sans perte (256 couleurs au plus par image ; au-delà, la plus proche).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Chaque image est une suite de morceaux repris de l'image d'avant ou plus haut dans la même, à n'importe quel décalage : un
 * décor qui défile coûte presque rien. Les images se lisent donc dans l'ordre, la première d'abord.
 */
#ifndef FRONTAL_FILM_H
#define FRONTAL_FILM_H

#include <stddef.h>
#include <stdint.h>

/* La place d'une image compressée, au pire */
#define FILM_PLACE(points) (2 + 4 * 256 + (size_t)(points) + (size_t)(points) / 32 + 64)

typedef struct film_codeur film_codeur;
film_codeur *film_codeur_ouvrir(size_t points);
/* Compresse l'image suivante (XRGB8888) ; rend sa taille */
size_t film_coder(film_codeur *c, const uint32_t *image, uint8_t *sortie);
void film_codeur_fermer(film_codeur *c);

typedef struct film_lecteur {
	size_t points;
	uint8_t *fenetre;                   /* les numéros de couleur de l'image d'avant, puis de celle-ci */
	uint32_t couleurs[256];
	uint32_t recents[4];
} film_lecteur;
/* Revient au début (la première image) ; rend 0, ou -1 (mémoire) */
int film_rembobiner(film_lecteur *l, size_t points);
/* Décompresse l'image suivante ; rend 0, ou -1 si les données sont abîmées */
int film_lire(film_lecteur *l, const uint8_t *e, const uint8_t *fin);
/* L'image lue, en ARGB */
void film_image(const film_lecteur *l, uint32_t *argb);
void film_fermer(film_lecteur *l);

#endif
