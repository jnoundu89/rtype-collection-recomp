/*
 * frontal : le dessin du menu : une colonne sur le côté gauche, le jeu en pause derrière, dans la police de la borne et la
 * couleur du jeu. Le dessin ne change aucun réglage ; il dit où tombe chaque chose, pour la souris.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Deux règles : une valeur se voit toujours (trop longue, elle passe sous son libellé), et une flèche dit qu'une page
 * continue plus haut ou plus bas.
 */
#ifndef FRONTAL_MENU_DESSIN_H
#define FRONTAL_MENU_DESSIN_H

#include "frontal/machine.h"
#include "frontal/menu_pages.h"

#include <SDL.h>
#include <stdint.h>

/* Où tombe chaque chose, dans la fenêtre (un rectangle vide : rien) */
typedef struct menu_zones {
	SDL_Rect elements[MENU_ELEMENTS];
	SDL_Rect liens[MENU_ELEMENTS][2];   /* ME_LIEN : ses deux cases */
	SDL_Rect onglets[MENU_ONGLETS];
	SDL_Rect niveaux[MENU_NIVEAUX];     /* la carte de la galerie */
} menu_zones;

typedef struct menu_dessin {
	const frontal_police *police;       /* NULL : la petite police du frontal */
	int rang;                           /* le jeu ouvert (vitrine.h) */
	uint32_t accent;                    /* sa couleur */
	int colonne;                        /* ME_LIEN choisi : la case choisie (0 ou 1) */
	int theme;                          /* le thème des couleurs (couleurs.h), pour les images du jeu */
	const uint32_t *image;              /* le jeu en pause, dans le sens de l'écran */
	int image_l, image_h;
} menu_dessin;

/* Dessine la page par-dessus le jeu ; règle v->haut (le premier élément visible) pour que l'élément choisi le soit */
void menu_dessiner_page(menu_vue *v, const menu_dessin *d, menu_zones *z);

/* Le lecteur du jukebox (menu_lecteur.c), de x0 au bord droit d'une fenêtre large de 'largeur' */
void menu_dessiner_lecteur(const menu_vue *v, const menu_dessin *d, int x0, int largeur, double echelle);

/* La fiche de la galerie et la carte des niveaux (menu_galerie.c), au même endroit ; 'zones' : les niveaux de la carte */
void menu_dessiner_galerie(const menu_vue *v, const menu_dessin *d, int x0, int largeur, double echelle, SDL_Rect *zones);
void menu_dessiner_defis(const menu_vue *v, const menu_dessin *d, int x0, int largeur, double echelle, SDL_Rect *zones);
/* Un texte sur plusieurs lignes, large de l, 'pas' points d'une ligne à l'autre ; rend leur nombre ('dessiner' 0 : les compte) */
int menu_paragraphe(const menu_dessin *d, int x, int y, int l, int k, int pas, uint32_t rgb, const char *texte, int dessiner);

/* ---- partagé avec le carrousel ---- */

/* Le texte dans la police du menu, k fois (une lettre : 8 k pixels) ; rend sa largeur */
int menu_texte(const menu_dessin *d, int x, int y, int k, uint32_t rgb, const char *texte);
int menu_texte_largeur(const menu_dessin *d, int k, const char *texte);
/* Les boutons du bas, de droite à gauche depuis x, à l'échelle 'echelle' (1 : une fenêtre de 800 points de haut) */
void menu_boutons(const menu_vue *v, const menu_dessin *d, int x, int y, double echelle);
/* Deux couleurs mêlées (part : 0 à 255 de b) */
uint32_t menu_meler(uint32_t a, uint32_t b, int part);

#endif
