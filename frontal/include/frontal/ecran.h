/*
 * frontal : la fenêtre, la mise à l'échelle de l'image de la borne, et le dessin à la résolution de la fenêtre (menu
 * moderne, surcouche du greffon).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Trois échelles :
 * - fidèle : l'image montrée au rapport de l'écran de la borne (4:3 pour R-Type) ; 1067 × 800 sur le Steam Deck ;
 * - entière : pixels carrés, agrandis du plus grand facteur entier qui tient (× 3 sur le Deck) ;
 * - étirée : toute la fenêtre.
 * Avec le lissage, une mise à l'échelle non entière agrandit d'abord l'image d'un facteur entier, pixels nets, puis
 * la ramène à la taille voulue avec un filtre bilinéaire : les pixels restent nets et de même largeur.
 */
#ifndef FRONTAL_ECRAN_H
#define FRONTAL_ECRAN_H

#include "frontal/greffon.h"
#include "frontal/panneaux.h"
#include "frontal/reglages.h"

#include <SDL.h>
#include <stdint.h>

/* 'affichage' : l'écran où ouvrir la fenêtre (-1 : celui par défaut) */
int ecran_ouvrir(const frontal_reglages *r, const char *titre, int affichage);
/* L'image de la borne (XRGB8888, sans marge), montrée au rapport aspect_l:aspect_h en échelle fidèle. Quand la
 * présentation n'est pas neutre (lot F4, presentation.h : rotation, lignes de balayage, masque, courbure, thème), elle
 * dessine l'image, tournée (dimensions et rapport échangés à 90 et 270 degrés) ; sinon, rien ne change. */
void ecran_dessiner(const uint32_t *pixels, int largeur, int hauteur, int aspect_l, int aspect_h);
/* Le rectangle qu'une image de largeur × hauteur prendrait, à l'échelle choisie (sans la rotation de la présentation) */
SDL_Rect ecran_rectangle_pour(int largeur, int hauteur, int aspect_l, int aspect_h);
/* Le rectangle où l'image a été dessinée, dans la fenêtre (rotation comprise) */
SDL_Rect ecran_rectangle_image(void);
/* Les panneaux de l'écran large (lot F4, panneaux.h), de part et d'autre de la dernière image dessinée */
void ecran_cotes(const panneaux_reglages *r, const panneaux_infos *infos);
/* La surcouche d'un greffon, par-dessus l'image */
void ecran_surcouche(const frontal_surcouche *s);
/* Dessin à la résolution de la fenêtre : panneau translucide (0xAARRGGBB), cadre, texte de la petite police agrandie
 * k fois (rend sa largeur en pixels) */
void ecran_panneau(SDL_Rect r, uint32_t argb);
void ecran_cadre(SDL_Rect r, uint32_t rgb, int epaisseur);
int ecran_texte(int x, int y, int k, uint32_t rgb, const char *texte);
int ecran_texte_largeur(const char *texte, int k);
/* La police lisse du style moderne (Atkinson Hyperlegible), à la taille en pixels la plus proche ; gras 0 ou 1 */
int ecran_texte_lisse(int x, int y, int taille, int gras, uint32_t rgb, const char *texte);
int ecran_texte_lisse_largeur(const char *texte, int taille, int gras);
int ecran_lisse_interligne(int taille);
/* (refonte du menu) Une image ARGB8888 (l × h ; alpha 0 transparent) dans le rectangle d, ou sa partie 'source' (NULL :
 * toute) ; lissée ou nette ; à la luminosité lum/255. 'fente' (0 à 31) : la texture gardée pour cet usage. */
void ecran_image(int fente, SDL_Rect d, const SDL_Rect *source, const uint32_t *pixels, int l, int h, int lisse,
	int lum);
/* La même, mise dans sa texture sans être dessinée (pour ecran_triangles) */
void ecran_charger(int fente, const uint32_t *pixels, int l, int h, int lisse);
/* Des triangles (trois sommets chacun), avec la texture d'une fente (-1 : sans) multipliée par la couleur 0xAARRGGBB */
#define ECRAN_SOMMETS 6144
typedef struct ecran_sommet {
	float x, y, u, v;
	uint32_t argb;
} ecran_sommet;
void ecran_triangles(int fente, const ecran_sommet *s, int n);
/* La police de la borne à la résolution de la fenêtre, agrandie k fois : le trait et l'ombre teintés ; rend la largeur
 * (les signes qu'elle n'a pas : la petite police) */
int ecran_texte_borne(int x, int y, int k, uint32_t trait, uint32_t ombre, const frontal_police *p, const char *texte);
/* Un dégradé (0xAARRGGBB d'un bord à l'autre), horizontal ou vertical */
void ecran_degrade(SDL_Rect r, uint32_t debut, uint32_t fin, int vertical);
void ecran_presenter(void);
void ecran_plein_ecran(int oui);
/* Le plein écran dans un mode de l'écran qui convient à un jeu à 'jeu' images par seconde (cadence.h), de la même taille que le
 * bureau, si celui du bureau ne convient pas et si le bureau le permet ; à l'ouverture de chaque jeu. Le mode du bureau revient
 * en quittant le plein écran ou le jeu (SDL). */
void ecran_choisir_mode(double jeu);
int ecran_est_plein(void);
void ecran_echelle(int echelle);
void ecran_lissage(int oui);
void ecran_synchro(int oui);
/* La fréquence de l'écran qui porte la fenêtre (Hz, 0 si inconnue) */
int ecran_frequence(void);
void ecran_taille(int *largeur, int *hauteur);
int ecran_capture(const char *chemin);
void ecran_fermer(void);

/* (la collection) Oublie la police de la borne dessinée (une autre borne arrive, sa police à la même adresse) */
void ecran_oublier_police(void);

#endif
