/*
 * frontal : le modèle des pages du menu. Ce que montre chaque page, sans rien dire de la façon de le dessiner
 * (menu_dessin.h, et carrousel.h pour le choix du jeu). menu.c garde la navigation (la page, l'élément choisi), reconstruit
 * la vue à chaque image à partir des réglages, et y applique les entrées.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les textes sont courts : un libellé d'un ou deux mots, une valeur courte ; le détail est dans la ligne d'aide, montrée
 * pour l'élément choisi seulement. Les images du jeu qu'une page demande sont nommées ici, jamais copiées.
 */
#ifndef FRONTAL_MENU_PAGES_H
#define FRONTAL_MENU_PAGES_H

#include <stdint.h>

/* Les pages */
enum {
	MP_ACCUEIL, MP_SAUVEGARDES, MP_ENTRAINEMENT, MP_OPTIONS, MP_AVANCE, MP_COMMANDES, MP_QUITTER,
	MP_BONUS, MP_SUCCES, MP_STATISTIQUES, MP_BILAN, MP_JUKEBOX, MP_GALERIE, MP_DEFIS, MP_DEFI_FIN, MP_BOSS,
	/* (la collection) le choix du jeu : le carrousel */
	MP_COLLECTION,
	/* les questions, en fenêtre par-dessus la page d'où l'on vient : seulement quand on perdrait quelque chose */
	MP_RECOMMENCER, MP_REMPLACER, MP_EFFACER, MP_LANCER_MODE, MP_PARTIR,
	/* « Continuer la partie ? », au lancement */
	MP_CONTINUER
};
#define MP_QUESTION(page) ((page) >= MP_RECOMMENCER)

/* Les genres d'éléments */
enum {
	ME_ACTION,                          /* A le déclenche (une page, une confirmation, reprendre...) */
	ME_CHOIX,                           /* la croix change sa valeur, A aussi */
	ME_LIEN,                            /* une action et ses deux liens sur l'appareil montré (Commandes) */
	ME_EMPLACEMENT,                     /* une sauvegarde : A charge (ou sauve si vide), X sauve, Y efface */
	ME_SECTION,                         /* un titre de groupe, jamais choisi */
	ME_INFO                             /* un texte court, jamais choisi */
};

/* Les images du jeu qu'un élément ou une page demande */
enum {
	MI_AUCUNE,
	MI_JEU,                             /* le jeu en pause */
	MI_DEPART,                          /* l'aperçu du départ image_n */
	MI_SAUVEGARDE                       /* la vignette de l'emplacement image_n (0 : « Continuer ») */
};

#define MENU_LIBELLE 48
#define MENU_VALEUR 64
#define MENU_AIDE 200
#define MENU_ELEMENTS 96                 /* (bonus) le jukebox de R-Type a 75 lignes */
#define MENU_BOUTONS 5

typedef struct menu_element {
	int genre, id;
	int cible;                          /* ME_ACTION : la page où l'on va (-1 : aucune) ; ME_LIEN : l'action ;
	                                     * ME_EMPLACEMENT : le numéro de l'emplacement */
	char libelle[MENU_LIBELLE];
	char valeur[MENU_VALEUR];           /* toujours rempli pour un choix (et pour un lien : le premier) */
	int force;                          /* la valeur en jauge : 1 à 101 pour 0 à 100 (0 : pas de jauge) */
	char liens[2][40];                  /* ME_LIEN : les deux liens de l'appareil montré ("" : aucun) */
	int change;                         /* 1 : la valeur n'est pas celle de la borne d'origine (une marque) */
	int vide;                           /* ME_EMPLACEMENT : 1 si l'emplacement est vide */
	int groupe;                         /* le groupe de l'élément (l'indice de la dernière section, -1 sans) */
	int image, image_n;                 /* MI_... : l'image que l'élément montre quand il est choisi */
	char aide[MENU_AIDE];               /* la ligne d'aide */
} menu_element;

#define MENU_ONGLETS 4
#define MENU_NIVEAUX 9                  /* la carte de la galerie */

typedef struct menu_bouton {
	const char *bouton;                 /* « A », « X », « Y », « B », « L1 R1 », « ‹› » */
	const char *mot;                    /* « Choisir », « Retour »... */
} menu_bouton;

typedef struct menu_vue {
	int page;
	char titre[MENU_LIBELLE];
	menu_element e[MENU_ELEMENTS];
	int n;
	int choisi;                         /* l'élément choisi (-1 : aucun) */
	int haut;                           /* le premier élément visible (les pages longues défilent) */
	char aide[MENU_AIDE];               /* l'aide montrée : celle de l'élément choisi, ou de la page */
	menu_bouton boutons[MENU_BOUTONS];
	int n_boutons;
	int image, image_n;                 /* l'image que la page montre (celle de l'élément choisi s'il en a une) */
	/* l'accueil : la partie en cours, d'après la fiche ([lieu], [infos]) ; rien d'inventé : vide ou -1 */
	char lieu[64];
	long score;
	/* une capture de lien en cours : l'élément et les secondes qui restent (-1 : aucune) */
	int capture, capture_secondes;
	/* le jukebox : ses onglets ; le lecteur, ce qui joue, et ses boutons (NULL : pas de lecteur) */
	const char *onglets[MENU_ONGLETS];
	int n_onglets, onglet;
	const struct lecteur_vue *lecteur;
	char joue[MENU_LIBELLE];
	const char *joue_genre;
	menu_bouton boutons_lecteur[MENU_BOUTONS];
	int n_boutons_lecteur;
	/* la galerie : le niveau montré (de 1 à n_niveaux ; 0 : pas la galerie), l'ennemi choisi, et sa scène plutôt que lui */
	int niveau, n_niveaux, ennemi, scene;   /* (les défis : le défi choisi à la place de l'ennemi ; niveau 0, un défi sans niveau) */
} menu_vue;

/* Les éléments, par leur rôle (menu.c les applique) */
enum {
	MID_RIEN, MID_REPRENDRE, MID_PAGE, MID_NON, MID_OUI, MID_CONTINUER, MID_NOUVELLE, MID_MARQUER, MID_RETABLIR,
	MID_DIP_ORIGINE, MID_FERMER, MID_RECOMMENCER, MID_CAPTURE,
	/* les choix */
	MID_QUI, MID_APPAREIL, MID_DEPART, MID_VIES, MID_CADENCE,
	MID_ECHELLE, MID_PLEIN, MID_LISSAGE, MID_SYNCHRO, MID_BALAYAGE, MID_MASQUE, MID_COURBURE, MID_THEME, MID_ROTATION,
	MID_COTE_GAUCHE, MID_COTE_DROIT, MID_VOLUME, MID_LATENCE, MID_PROCESSEUR, MID_VITESSE,
	MID_VITESSE_ACCELEREE, MID_RUN_AHEAD, MID_LANGUE, MID_SONS_MENU, MID_SON_CARROUSEL, MID_ANNONCES,
	/* des familles : l'indice s'ajoute */
	MID_EMPLACEMENT = 100,              /* + n (1 à 9) */
	MID_LIEN = 200,                     /* + action */
	MID_DIP = 300,                      /* + champ */
	MID_CHOIX = 500,                    /* + choix de l'entraînement */
	MID_TENIR = 600,                    /* + valeur tenue */
	MID_PUCE_SON = 700,                 /* + puce du son réglable à part */
	MID_SUCCES = 800,                   /* + succès (page Succès) */
	MID_STAT = 900,                     /* + statistique */
	MID_MODE = 1100,                    /* + mode (modes.h) */
	MID_MODE_CREDITS = 1110, MID_MODE_ARRETER,
	MID_BOSS_CHOIX = 1150,              /* + rang de l'équipement (boss_choix) */
	MID_BILAN = 1200,                   /* + ligne du bilan */
	MID_JUKEBOX = 1300,                 /* + entrée du jukebox */
	MID_JUKEBOX_OUVRIR = 1500,
	MID_GALERIE = 1510,                 /* + ennemi */
	MID_DEFI = 1560,                    /* + défi */
	MID_DEFI_REFAIRE = 1590, MID_DEFI_AUTRE,
	MID_JEU = 1600                      /* + rang du jeu dans la collection */
};

/* L'état de la navigation, que garde menu.c */
typedef struct menu_navigation {
	int page, choisi, haut;
	int dessous;                        /* sous une confirmation : la page d'où l'on vient */
	int qui, appareil, colonne;         /* Commandes */
	int onglet;                         /* Jukebox ; Galerie : le niveau, à partir de 0 */
	int scene;                          /* Galerie : la scène plutôt que le sprite */
	int emplacement;                    /* Sauvegardes : l'emplacement visé par une confirmation (0 : Continuer) */
	int capture, capture_secondes;      /* une capture de lien : l'action (-1 : aucune) */
} menu_navigation;

struct menu_contexte;
/* Construit la vue de la page courante (sans toucher à la navigation ; v->choisi et v->haut en viennent) */
void menu_pages_construire(menu_vue *v, const menu_navigation *n, const struct menu_contexte *c);
/* 1 si l'élément peut être choisi */
int menu_pages_choisissable(const menu_element *e);

#endif
