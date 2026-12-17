/*
 * frontal : l'écran large (lot F4) : des panneaux dans les bandes libres de part et d'autre de l'image, qui reste au
 * rapport de la borne.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Chaque côté reçoit un contenu au choix :
 * - reflet : l'image de la borne, réduite, floue et assombrie, son bord prolongé en miroir dans le panneau ;
 * - cadre : un cadre sombre dessiné, plus clair près de l'image ;
 * - infos : ce que la fiche du jeu sait lire de la partie (le lieu par [lieu], et score, vies, ralentissement quand la
 *   fiche les donne) ; aucun temps (décision du 2026-12-10) ;
 * - oscilloscope : le flot natif du son, sur ses dernières millisecondes.
 * Rien n'est dessiné sur l'image. Sans bande libre (écran au rapport de la borne, ou échelle étirée), rien ne se voit.
 */
#ifndef FRONTAL_PANNEAUX_H
#define FRONTAL_PANNEAUX_H

#include <SDL.h>
#include <stddef.h>
#include <stdint.h>

enum { PANNEAU_AUCUN, PANNEAU_REFLET, PANNEAU_CADRE, PANNEAU_INFOS, PANNEAU_OSCILLOSCOPE, PANNEAU_NOMBRE };

typedef struct panneaux_reglages {
	int gauche, droite;                 /* PANNEAU_... de chaque côté */
} panneaux_reglages;

/* Ce que le panneau d'infos montre ; un champ inconnu ne s'affiche pas */
typedef struct panneaux_infos {
	const char *lieu;                   /* « niveau 3, 2e tour » (sauvegardes_lieu), "" ou NULL hors partie */
	long score;                         /* -1 : inconnu */
	int vies;                           /* -1 : inconnu */
	int ralentissement;                 /* -1 : inconnu ; 0 ou 1 : la borne ralentit en ce moment */
	int langue;                         /* 0 : français, 1 : anglais */
} panneaux_infos;

/* Le nom d'un contenu dans le fichier de réglages (« aucun », « reflet »...) ; NULL hors des bornes */
const char *panneaux_cle(int contenu);
/* Le contenu de ce nom, ou -1 */
int panneaux_contenu(const char *cle);
/* 1 si un côté a un contenu */
int panneaux_actifs(const panneaux_reglages *r);
/* Le flot natif du son, au fil de l'eau (mono, de -1 à 1) : l'oscilloscope en garde les derniers échantillons */
void panneaux_son(const float *echantillons, size_t n);
/* Dessine les panneaux autour du rectangle de l'image ; 'pixels' est l'image de la borne (pour le reflet) */
void panneaux_dessiner(SDL_Renderer *rendu, const panneaux_reglages *r, SDL_Rect image, const uint32_t *pixels,
	int largeur, int hauteur, const panneaux_infos *infos);
void panneaux_liberer(void);

#endif
