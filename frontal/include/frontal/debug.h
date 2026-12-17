/*
 * frontal : la barre de debug, par-dessus le jeu (clic du levier droit, ou F1) : comprendre ce qui se passe, agir dessus, avancer
 * image par image, vérifier le portage (les choix de l'utilisateur du 2026-12-16, PLAN-FRONTAL-2.md).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * L'ouvrir fige le jeu. Gauche et droite choisissent un outil, haut et bas sa valeur, A l'active ; L1 et R1 changent de groupe ;
 * R2 et L2 avancent et reculent d'une image, tenus ils continuent ; Y laisse tourner le jeu, la barre ouverte (le levier gauche
 * pilote alors le vaisseau). Ce qui est allumé le reste, la barre fermée. Les outils viennent d'ici (tous les jeux) et du greffon
 * du jeu (greffon.h). Un outil qui change la partie la met à part.
 */
#ifndef FRONTAL_DEBUG_H
#define FRONTAL_DEBUG_H

#include "frontal/greffon.h"
#include "frontal/machine.h"

#include <SDL.h>
#include <stdint.h>

/* Ce que le frontal doit faire (des bits, debug_traiter) */
enum {
	DEBUG_FERMER = 1 << 0,
	DEBUG_IMAGE = 1 << 1,               /* une image de plus */
	DEBUG_RECULER = 1 << 2,             /* une image en arrière */
	DEBUG_COURIR = 1 << 3,              /* laisser tourner, ou figer : debug_court() */
	DEBUG_VITESSE = 1 << 4,             /* la vitesse a changé : debug_vitesse() */
	DEBUG_ALLER = 1 << 5,               /* partir d'ailleurs : debug_destination() */
	DEBUG_INVULNERABLE = 1 << 6,        /* debug_invulnerable() a changé */
	DEBUG_CHANGE = 1 << 7               /* la mémoire du jeu a été écrite : la partie est à part */
};

/* Les destinations d'« Aller à » : leur nombre et leur nom (NULL : pas encore prête) */
typedef struct debug_destinations {
	int n;
	const char *(*nom)(int i, int langue);
} debug_destinations;

/* Ce que le frontal mesure à chaque trame, pour « Rythme » et « Ralentissements » */
typedef struct debug_mesures {
	float emulation, dessin, file;      /* ms : la borne, le dessin, le son en avance */
	float budget;                       /* ms : une trame du jeu */
	int ralentie;                       /* la borne ralentit (-1 : la fiche ne le dit pas) */
	int sautee;                         /* l'image n'a pas été montrée */
} debug_mesures;

/* À chaque mise sous tension d'un jeu ; 'invulnerable' : 1 si la machine a cet interrupteur */
void debug_brancher(const frontal_machine *m, const frontal_greffon *g, debug_destinations d, int invulnerable);
void debug_ouvrir(void);
void debug_fermer(void);
int debug_ouvert(void);
int debug_court(void);
int debug_vitesse(void);                /* en pour cent ; 0 : celle des réglages */
int debug_destination(void);
int debug_invulnerable(void);
/* 1 si un outil du greffon dessine sur l'image */
int debug_montre(void);
int debug_traiter(void);
/* Avant une trame (les valeurs tenues ; rend 1 si la mémoire a été écrite), et après elle */
int debug_avant(void);
void debug_apres(const debug_mesures *m);
/* Les panneaux des outils allumés, et la barre si elle est ouverte */
void debug_dessiner(const frontal_police *police, uint32_t accent, SDL_Rect image);

#endif
