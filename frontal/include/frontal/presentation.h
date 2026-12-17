/*
 * frontal : la présentation de l'image de la borne (lot F4) : rotation, lignes de balayage, masque RGB, légère
 * courbure, thèmes de couleurs, pixels nets ou lissage.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Tout passe par SDL_Renderer, sur la carte graphique, sans shader ni code tiers :
 * - l'image (une copie, mise au thème de couleurs.h) est posée dans une texture à la taille de sortie, dans le sens de
 *   la borne ;
 * - lignes de balayage et masque RGB : deux textures de motif, fabriquées une fois pour cette taille, posées par-dessus
 *   en multiplication (SDL_BLENDMODE_MOD) ; une passe additive de l'image rend la lumière qu'elles retirent ;
 * - courbure : la texture est posée sur un maillage bombé de 32 × 24 cases (SDL_RenderGeometry, SDL 2.0.18), les coins
 *   rentrés, le reste noir ;
 * - rotation : 90, 180 ou 270 degrés dans le sens des aiguilles d'une montre ; les lignes de balayage restent celles de
 *   la borne et tournent avec l'image.
 * Tout coupé (presentation_active rend 0), l'écran dessine comme avant, sans passer par ici.
 *
 * Utilisation par ecran.c : presentation_dimensions donne les dimensions et le rapport une fois tournés, pour calculer
 * le rectangle de l'image dans la fenêtre ; presentation_dessiner y dessine ; presentation_point place un point de
 * l'image de la borne dans la fenêtre (pour les surcouches), rotation et courbure comprises.
 */
#ifndef FRONTAL_PRESENTATION_H
#define FRONTAL_PRESENTATION_H

#include <SDL.h>
#include <stdint.h>

typedef struct presentation_reglages {
	int rotation;                       /* 0, 90, 180 ou 270 : celle de la borne et celle du joueur, additionnées */
	int balayage;                       /* 0 à 100 : force des lignes de balayage (0 : coupées) */
	int masque;                         /* 0 à 100 : force du masque RGB (0 : coupé) */
	int courbure;                       /* 0 à 100 : courbure de l'écran (0 : plat) */
	int theme;                          /* couleurs.h (THEME_ORIGINE : les vraies couleurs) */
	int lissage;                        /* 1 : agrandi net d'un facteur entier, puis lissé jusqu'à la taille voulue */
} presentation_reglages;

void presentation_regler(const presentation_reglages *r);
const presentation_reglages *presentation_reglages_courants(void);
/* 1 si un réglage n'est pas neutre (rotation, balayage, masque, courbure ou thème) */
int presentation_active(void);
/* Les dimensions et le rapport de l'image tels qu'ils sont montrés (échangés par une rotation de 90 ou 270) */
void presentation_dimensions(int largeur, int hauteur, int aspect_l, int aspect_h, int *l, int *h, int *al, int *ah);
/* Dessine l'image (XRGB8888, largeur × hauteur, dans le sens de la borne) dans le rectangle d de la fenêtre, calculé
 * sur les dimensions montrées. Le fond autour de d n'est pas touché. */
void presentation_dessiner(SDL_Renderer *rendu, const uint32_t *pixels, int largeur, int hauteur, SDL_Rect d);
/* Le point (x, y) de l'image de la borne (en points, de 0 à largeur et hauteur) dans la fenêtre, d'après le dernier
 * dessin */
void presentation_point(double x, double y, int *fx, int *fy);
void presentation_liberer(void);

#endif
