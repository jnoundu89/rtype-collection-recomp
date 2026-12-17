/*
 * frontal : les sons du menu, sur une sortie à eux (le jeu est en pause) : les bruitages des gestes, et le son de la
 * démonstration de la borne choisie dans le carrousel, d'une borne à l'autre en fondu.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * La sortie mélange dans son propre fil ; une scène que le carrousel ne demande plus s'éteint d'elle-même.
 */
#ifndef FRONTAL_MENU_AUDIO_H
#define FRONTAL_MENU_AUDIO_H

#include <stddef.h>
#include <stdint.h>

/* Le volume du joueur (0 à 1), et ce qu'il veut entendre ; à chaque tour du menu */
void menu_audio_regler(double volume, int bruits, int scenes);
/* Un bruitage (VITRINE_... de vitrine.h) du jeu 'rang' */
void menu_audio_bruit(int rang, int son);
/* Le son de la démonstration du jeu 'rang', à chaque image où elle doit s'entendre, au temps 's' (secondes) de la scène ;
 * 'plein' : de 0, en fond, à 1, le niveau du jeu ; 'part' : ce qu'il en reste pendant un fondu au noir (1 : tout) */
void menu_audio_scene(int rang, double s, double plein, double part);
/* Le son d'une scène de la galerie, à chaque image où elle se joue, au temps 's' ; il s'éteint de lui-même après */
void menu_audio_film(const int16_t *son, size_t n, int frequence, double s);
/* Ces échantillons vont être libérés */
void menu_audio_oublier(const void *debut, const void *fin);
void menu_audio_fermer(void);

#endif
