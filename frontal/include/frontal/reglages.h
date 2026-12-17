/*
 * frontal : les réglages du joueur, et les actions qu'il peut lier à ses touches et à ses manettes.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Un fichier texte par jeu : ~/.config/arcrecomp-CLÉ/reglages.txt sous Linux (XDG_CONFIG_HOME s'il est mis),
 * %APPDATA%\ArcRecomp-CLÉ\reglages.txt sous Windows, ou celui de --reglages. Écrit avec ses explications s'il n'existe
 * pas, réécrit quand on change un réglage dans le menu. Une ligne « clé = valeur » ; une ligne qui commence par « # »
 * est un commentaire ; une clé inconnue ou une valeur refusée est signalée et ignorée.
 *
 * Le clavier se lie par position physique (scancodes de SDL) : une même touche tombe au même endroit en AZERTY et en
 * QWERTY. Dans le fichier, une position porte le nom qu'elle a sur un clavier QWERTY américain (« W », « Left Ctrl ») ;
 * le menu, lui, montre le nom de la touche dans la disposition du clavier branché. Deux liens par action au clavier,
 * deux à la manette.
 */
#ifndef FRONTAL_REGLAGES_H
#define FRONTAL_REGLAGES_H

#include "frontal/fiche.h"
#include "frontal/machine.h"
#include "frontal/recettes.h"

#include <stddef.h>
#include <stdint.h>

#define LIENS 2
#define MAX_DIPS 32

/* Les actions d'un joueur */
enum {
	AJ_HAUT, AJ_BAS, AJ_GAUCHE, AJ_DROITE, AJ_BOUTON1, AJ_BOUTON2, AJ_BOUTON3, AJ_BOUTON4, AJ_TIR_AUTO, AJ_PIECE,
	AJ_DEPART, AJ_NOMBRE
};
/* Toutes les actions : celles du joueur 1, du joueur 2, puis du frontal */
enum {
	ACT_MENU = 2 * AJ_NOMBRE, ACT_PAUSE, ACT_REMBOBINER, ACT_MARQUER, ACT_REVENIR, ACT_PLEIN_ECRAN, ACT_DEBUG,
	ACT_REINITIALISER, ACT_ECHELLE, ACT_SERVICE,
	/* lot F3, le temps (ajoutées à la fin : le fichier nomme les liens par leur clé, rien ne se décale) */
	ACT_ACCELERER, ACT_IMAGE_SUIVANTE, ACT_PLUS_VITE, ACT_MOINS_VITE,
	/* la sauvegarde et le chargement rapides, l'équipement instantané (Select + RB, LB, Y ; F2, F3, F4) */
	ACT_SAUVER_RAPIDE, ACT_CHARGER_RAPIDE, ACT_EQUIPER, ACT_CAPTURE,
	/* la vitesse du vaisseau, au cran suivant (Select + X, Page suivante) */
	ACT_VITESSE_VAISSEAU,
	ACT_NOMBRE
};

enum { ECHELLE_FIDELE, ECHELLE_ENTIERE, ECHELLE_ETIREE };
#define VOLUME_MUET (-100)
#define VOLUME_MIN_DB (-24)

/* Liens de manette : bouton SDL (0 à 99), demi-axe (100 + 2 × axe + 1 si positif), ou deux boutons ensemble
 * (1000 + 32 × premier + second) ; -1 : rien. Clavier : scancode SDL, 0 : rien. */
#define LIEN_AXE(axe, positif) (100 + 2 * (axe) + ((positif) ? 1 : 0))
#define LIEN_ACCORD(a, b) (1000 + 32 * (a) + (b))

typedef struct frontal_reglages {
	char roms[1024];
	int echelle, plein_ecran, fenetre_largeur, fenetre_hauteur, lissage, synchro_ecran;
	int volume, latence_son;
	int sans_ralentissements;            /* 1 : le processeur principal plus rapide, du facteur de la fiche
	                                      * ([temps]) */
	int volume_puce[FRONTAL_PUCES_SON];  /* le réglage de chaque puce du son de la machine, en dB (-24 à 0), ou
	                                      * VOLUME_MUET */
	int vitesse;                         /* lot F3 : la vitesse du jeu en %, de 25 à 400 par pas de 25 */
	int vitesse_acceleree;               /* la vitesse de l'accéléré tenu, de 150 à 400 par pas de 50 */
	int run_ahead;                       /* 0 : non ; 1 ou 2 : images calculées d'avance */
	/* lot F4, la présentation de l'image (presentation.h, couleurs.h, panneaux.h) : tout coupé par défaut */
	int balayage, masque, courbure;      /* 0 (coupé) à 100 */
	int theme;                           /* THEME_... (couleurs.h) */
	int rotation;                        /* 0, 90, 180 ou 270 degrés, ajoutés à ceux de la borne */
	int panneau_gauche, panneau_droit;   /* PANNEAU_... (panneaux.h), dans les bandes libres de l'écran large */
	int langue, sons_menu;
	int son_carrousel;                  /* (une collection) la démonstration de la borne choisie s'entend */
	int succes_annonces;                /* (bonus) un succès débloqué s'annonce en bas de l'écran, 3 s */
	int tir_auto_trames;                 /* la période du tir automatique, en trames du jeu (2 à 12) */
	frontal_recettes_choix entrainement; /* l'entraînement posé dans la mémoire du jeu (recettes.h) */
	int dip_choix[MAX_DIPS];             /* le choix de chaque champ de la machine */
	int32_t clavier[ACT_NOMBRE][LIENS];
	int32_t manette[ACT_NOMBRE][LIENS];
	char chemin[1024];
	/* (la collection) le fichier des réglages de la borne du jeu (vide : un seul fichier, « chemin », pour tout) ; le
	 * dernier jeu ouvert, écrit dans le fichier commun */
	char chemin_borne[1024];
	char jeu[32];
} frontal_reglages;

/* La portée d'un réglage, dans une collection (sa décision du 2026-12-14) : commun aux jeux (touches, manettes, image,
 * filtres, menu, son général, temps, bonus) ou propre à la borne de chacun (ses ROM, ses interrupteurs, son
 * entraînement, le volume de chacune de ses puces) */
enum { REGLAGES_COMMUNS = 1, REGLAGES_BORNE = 2, REGLAGES_TOUT = 3 };

/* Ce que les réglages doivent connaître du jeu */
typedef struct frontal_contexte_reglages {
	const frontal_machine *machine;
	const frontal_fiche *fiche;
	const char *collection;              /* (la collection) son nom, pour l'en-tête du fichier commun ; NULL : un jeu seul */
} frontal_contexte_reglages;

void reglages_brancher(const frontal_contexte_reglages *c);
void reglages_defaut(frontal_reglages *r);
/* Les liens par défaut seulement (Rétablir dans le menu) */
void reglages_liens_defaut(frontal_reglages *r);
void reglages_chemin_defaut(const char *cle, char *chemin, size_t taille);
/* Le dossier des données (tableau des scores...) : ~/.local/share/arcrecomp-CLÉ, ou celui de %APPDATA% */
void reglages_dossier_donnees(const char *cle, char *chemin, size_t taille);
int reglages_lire(frontal_reglages *r, const char *chemin);
/* (la collection) Lit seulement les réglages de cette portée dans ce fichier, sans rien écrire ni changer r->chemin ;
 * rend -1 si le fichier n'existe pas (à reprendre d'ailleurs), 0 sinon. Les mises à jour de version sont faites sur r
 * (l'appelant réécrit). */
int reglages_lire_portee(frontal_reglages *r, const char *chemin, int portee);
/* Un réglage de l'entraînement, comme la ligne « entrainement.QUOI = VALEUR » du fichier ; rend 0, 1 (valeur refusée)
 * ou 2 (inconnu) */
int reglages_lire_entrainement(frontal_reglages *r, const char *quoi, const char *valeur);
/* Écrit « chemin » ; dans une collection (chemin_borne posé), les réglages communs dans « chemin » et ceux de la borne
 * dans « chemin_borne » */
int reglages_ecrire(const frontal_reglages *r);
/* Le DSW que composent les choix des champs */
uint32_t reglages_dsw(const frontal_reglages *r);
/* 1 si le champ compte avec ces réglages (sa condition est remplie) */
int reglages_dip_actif(const frontal_reglages *r, int champ);

/* Les actions */
int action_existe(int action);           /* les boutons non déclarés par la fiche n'existent pas */
const char *action_texte(int action);    /* dans la langue du menu */
const char *action_texte_court(int action);   /* le même, court (page des commandes) */
/* La langue du système : 0 français, 1 toutes les autres (le menu au premier lancement) */
int langue_systeme(void);
/* Le nom d'un lien, pour le menu (la touche selon la disposition du clavier) */
void lien_clavier_nom(int32_t scancode, char *texte, size_t taille);
/* Les noms de la manette suivent sa famille : LB, RB, LT, RT sur une manette Xbox ; L1, R1, L2, R2 sur une manette
 * PlayStation et sur le Steam Deck (voir entrees_famille) */
enum { FAMILLE_XBOX, FAMILLE_PLAYSTATION, FAMILLE_DECK };
void lien_manette_nom(int32_t lien, int famille, char *texte, size_t taille);
/* Crée les dossiers d'un chemin de fichier */
int creer_dossiers(const char *chemin);

#endif
