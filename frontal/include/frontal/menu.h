/*
 * frontal : le menu, ouvert en jeu sans quitter (la borne est en pause), utilisable entièrement à la manette, au
 * clavier ou à la souris. Deux styles :
 * - « façon borne » : dessiné à la taille de l'image de la borne (mêmes pixels nets), sur un fond uni, avec la police
 *   de la borne lue dans sa ROM au lancement ;
 * - « moderne sobre » : dessiné à la résolution de la fenêtre, police lisse, panneau opaque sur le jeu très assombri.
 * Aucun texte n'est coupé : ce qui ne tient pas sur une ligne passe sur la suivante.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le menu ne fait que changer les réglages et dire ce qu'il faut faire ; le frontal applique (menu_traiter rend des
 * drapeaux).
 */
#ifndef FRONTAL_MENU_H
#define FRONTAL_MENU_H

#include "frontal/fiche.h"
#include "frontal/machine.h"
#include "frontal/reglages.h"

#include <stdint.h>

/* Ce que le frontal doit faire après menu_traiter */
enum {
	MENU_FERME = 1 << 0,                /* le menu vient de se fermer */
	MENU_REMISE = 1 << 1,               /* remettre la borne à zéro */
	MENU_QUITTER = 1 << 2,
	MENU_IMAGE = 1 << 3,                /* échelle, lissage, plein écran ou synchro changés */
	MENU_SON = 1 << 4,                  /* volume ou latence */
	MENU_TEMPS = 1 << 5,                /* 55 ou 60 Hz */
	MENU_DSW = 1 << 6,                  /* interrupteurs DIP */
	MENU_ECRIRE = 1 << 7,               /* réécrire le fichier de réglages */
	MENU_MARQUER = 1 << 8,              /* marquer le passage (retour éclair) à la reprise du jeu */
	MENU_SAUVER = 1 << 9,               /* sauver dans l'emplacement menu_emplacement() */
	MENU_CHARGER = 1 << 10,             /* charger l'emplacement menu_emplacement() (0 : « Continuer ») */
	MENU_CAPTURE = 1 << 11,             /* (bonus) prendre une capture de l'image de la borne */
	MENU_JUKEBOX = 1 << 12,             /* (bonus) ouvrir la séance du jukebox */
	MENU_JUKEBOX_FIN = 1 << 13,         /* la fermer (la partie reprend) */
	MENU_LECTEUR = 1 << 14,             /* un geste du lecteur : menu_lecteur() */
	MENU_PARTIR = 1 << 16,              /* (la galerie) s'entraîner contre l'ennemi choisi : menu_destination() */
	MENU_JEU = 1 << 15                  /* (la collection) ouvrir le jeu menu_jeu_choisi() (le même : jouer) */
};

typedef struct menu_contexte {
	frontal_reglages *reglages;
	const frontal_machine *machine;
	const frontal_fiche *fiche;
	const frontal_police *police;       /* la police du menu (dans une collection, celle du premier jeu), ou NULL */
	int rang;                           /* le jeu ouvert, son rang dans la collection (vitrine.h) */
	int marque;                         /* 1 : la partie en cours change le jeu (60 Hz, DIP marqués) */
	int sauvegardes;                    /* 1 : la borne sait sauver et reprendre sur disque */
	const uint32_t *image;              /* (refonte) le jeu en pause : la dernière image de la borne */
	const struct jukebox_liste *jukebox; /* (bonus) la liste du jukebox (NULL : pas de jukebox) */
	int jukebox_joue;                   /* l'entrée jouée (-1 : rien) */
	const struct lecteur_vue *lecteur;  /* ce que le lecteur montre (NULL : pas de séance, ou rien à dessiner) */
	/* (la collection) les jeux réunis (0 : un jeu seul), leurs noms, celui qui est ouvert, le nom de la collection */
	int n_jeux, jeu_ouvert;
	const char *const *noms_jeux;
	const int *roms_absentes;           /* pour chaque jeu : 1 si ses ROM manquent (le choisir ouvre l'écran des ROM) */
	const char *collection;
} menu_contexte;

void menu_ouvrir(void);
/* Ouvre le menu sur « Continuer la partie ? » (au lancement, quand une partie a été gardée en quittant) */
void menu_ouvrir_continuer(void);
/* (bonus) Ouvre le menu sur le bilan du mode qui vient de finir */
void menu_ouvrir_bilan(void);
/* (boss rush) L'équipement, avant un boss ; le menu fermé, le combat commence */
void menu_ouvrir_boss(void);
/* (la collection) Ouvre le menu sur le choix du jeu, 'choisi' en premier ; 'au_lancement' : rien n'a encore été joué (B
 * n'y revient pas à l'accueil) */
void menu_ouvrir_collection(int au_lancement, int choisi);
/* (la collection) Le jeu choisi (après MENU_JEU) */
int menu_jeu_choisi(void);
/* (la galerie) Le niveau où partir (de 0), et 1 si c'est juste avant son boss (après MENU_PARTIR) */
int menu_destination(int *boss);
/* (la collection) Ferme le menu et oublie où il en était (une autre borne arrive) */
void menu_oublier(void);
/* Le geste demandé au lecteur (LECTEUR_... de lecteur.h), et l'entrée à jouer */
int menu_lecteur(int *entree);
/* L'emplacement choisi (après MENU_SAUVER ou MENU_CHARGER) */
int menu_emplacement(void);
int menu_ouvert(void);
/* Les entrées du menu (entrees_navigation, souris, capture) ; rend les drapeaux MENU_* */
int menu_traiter(const menu_contexte *c);
/* Le bruitage que le dernier geste demande (VITRINE_... de vitrine.h), ou -1, et le jeu qui le joue ; l'appel l'oublie */
int menu_son(int *rang);
/* Dessine le menu dans la fenêtre, par-dessus l'image déjà dessinée */
void menu_dessiner(const menu_contexte *c);

#endif
