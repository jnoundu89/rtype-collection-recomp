/*
 * frontal : l'interface machine, ce que la borne d'un jeu donne au frontal (FRONTAL.md, section 2).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le frontal ne connaît aucune carte : chaque jeu remplit une frontal_machine avec ses dimensions, ses interrupteurs
 * DIP et ses fonctions. La borne tourne sur sa propre pile (coroutine.h, coeur.h) : sa fonction executer ne rend la
 * main qu'à la fin, et appelle frontal_machine_fin_trame au début de chaque VBLANK. Le frontal fait tout son travail
 * pendant cet arrêt (image, son, entrées, menu, rythme), puis la laisse repartir : rien ne change pour la borne.
 *
 * Les textes destinés au joueur sont donnés dans les deux langues du menu : [0] français, [1] anglais.
 */
#ifndef FRONTAL_MACHINE_H
#define FRONTAL_MACHINE_H

#include "frontal/etat.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FRONTAL_LANGUES 2
#define FRONTAL_PUCES_SON 4             /* les puces du son réglables à part, au plus */
#define FRONTAL_JOUEURS 2

/* Les entrées logiques d'un joueur (un bit chacune, 1 = appuyée) */
enum {
	FRONTAL_HAUT = 1u << 0, FRONTAL_BAS = 1u << 1, FRONTAL_GAUCHE = 1u << 2, FRONTAL_DROITE = 1u << 3,
	FRONTAL_BOUTON1 = 1u << 4, FRONTAL_BOUTON2 = 1u << 5, FRONTAL_BOUTON3 = 1u << 6, FRONTAL_BOUTON4 = 1u << 7,
	FRONTAL_PIECE = 1u << 8, FRONTAL_DEPART = 1u << 9
};
/* Les entrées de la carte elle-même */
enum { FRONTAL_SERVICE = 1u << 0, FRONTAL_TEST = 1u << 1 };

typedef struct frontal_choix {
	const char *nom;                    /* dans le fichier de réglages : « 3 », « oui », « 1C_1C » */
	const char *texte[FRONTAL_LANGUES]; /* dans le menu */
	uint32_t valeur;                    /* les bits du champ */
} frontal_choix;

/* Un champ d'interrupteurs DIP */
typedef struct frontal_dip {
	const char *cle;                    /* dans le fichier de réglages : « vies » */
	const char *texte[FRONTAL_LANGUES];
	const char *emplacement;            /* « SW1:1,2 » */
	uint32_t masque;
	/* le champ ne compte que si (dsw & condition_masque) == condition_valeur (0 et 0 : toujours) */
	uint32_t condition_masque, condition_valeur;
	const frontal_choix *choix;         /* le premier est la valeur par défaut */
	int n_choix;
	int change_le_jeu;                  /* 1 : une partie avec un autre choix que le premier est marquée (records à part) */
	int lu_au_demarrage;                /* 1 : le jeu ne le lit qu'à la mise sous tension (remise à zéro conseillée) */
} frontal_dip;

/* La police de la borne, lue dans sa ROM au lancement (jamais dans git) : 'nombre' glyphes de largeur × hauteur
 * stylos (0 : transparent ; 1 à 15 : couleurs[stylo]), et le glyphe de chaque code ASCII (-1 : la borne ne l'a pas ;
 * le frontal dessine alors le sien) */
typedef struct frontal_police {
	int largeur, hauteur;
	int nombre;
	const uint8_t *points;
	int16_t glyphe[128];
	uint32_t couleurs[16];              /* 0xRRGGBB */
	int majuscules_seulement;           /* 1 : la borne n'a pas de minuscules ni d'accents */
} frontal_police;

/* Une puce du son réglable à part (R2d) */
typedef struct frontal_puce_son {
	const char *cle;                    /* « musique », « voix » : la clé « volume.CLÉ » des réglages */
	const char *texte[FRONTAL_LANGUES]; /* « Musique (YM2151) », « Voix (DAC) » */
	int defaut_db;                      /* le réglage par défaut, en dB (0 : la borne) */
} frontal_puce_son;

struct frontal_voix;

typedef struct frontal_machine {
	const char *nom;                    /* « R-Type » */
	const char *cle;                    /* « rtype » : dossiers des réglages et des données */
	int largeur, hauteur;               /* l'image, en points */
	int aspect_l, aspect_h;             /* le rapport de l'écran de la borne (4, 3) */
	int rotation;                       /* 0, 90, 180 ou 270 (écran vertical) */
	double frequence_trames;            /* images par seconde de la borne (55,0176 pour la M72) */
	uint32_t frequence_son;             /* échantillons par seconde du flot natif (mono) */
	const frontal_dip *dips;
	int n_dips;
	uint32_t dsw_repos;                 /* les interrupteurs de la borne au repos (valeurs par défaut) */
	void *contexte;

	/* Lit les ROM (un zip ou un dossier). Rend 0, sinon écrit le message dans 'erreur'. */
	int (*charger)(void *c, const char *chemin, char *erreur, size_t taille);
	/* Mise sous tension : la borne repart du RESET avec ces interrupteurs. */
	void (*reinitialiser)(void *c, uint32_t dsw);
	/* Fait tourner la borne, sur la pile de la coroutine du coeur ; appelle frontal_machine_fin_trame au début de
	 * chaque VBLANK et s'arrête quand celle-ci rend 0. Rend 0, ou un code d'erreur (message sur la sortie d'erreur). */
	int (*executer)(void *c);
	/* Les entrées, posées au début d'un VBLANK : le jeu les lit à partir du suivant (comme MAME). */
	void (*entrees)(void *c, const uint32_t joueurs[FRONTAL_JOUEURS], uint32_t carte);
	/* Les interrupteurs, posés comme les entrées. */
	void (*poser_dsw)(void *c, uint32_t dsw);
	/* La dernière image finie (XRGB8888, largeur × hauteur, sans marge), et le flot du son produit depuis l'appel
	 * précédent (échantillons de -1 à 1, au rythme de la borne). */
	const uint32_t *(*image)(void *c);
	size_t (*son)(void *c, float *echantillons, size_t max);
	/* La mémoire du jeu par adresse du bus, sans effet (-1 : rien à cette adresse), et son écriture. Seulement à une
	 * frontière de trame (pendant l'arrêt du VBLANK). */
	int (*lire)(void *c, uint32_t adresse);
	int (*ecrire)(void *c, uint32_t adresse, uint8_t valeur);
	/* La police de la borne (NULL : pas de police) */
	const frontal_police *(*police)(void *c);
	/* L'état de la borne en mémoire, pendant l'arrêt du VBLANK, dans le même processus (FRONTAL.md, section 5) ;
	 * nuls si la machine ne sait pas. */
	size_t (*etat_taille)(void *c);
	void (*etat_sauver)(void *c, void *tampon);
	void (*etat_restaurer)(void *c, const void *tampon);
	/* L'état de la borne sur disque (lot F2, etat.h) : ses sections, sans pointeur, valables d'un lancement à l'autre
	 * et d'une construction à l'autre tant que 'version_disque' ne change pas. disque_ecrire ajoute les sections ;
	 * disque_lire les remet toutes ou rend -1 sans rien toucher, avec le message. Nuls si la machine ne sait pas. */
	uint32_t version_disque;
	void (*disque_ecrire)(void *c, frontal_sections *s);
	int (*disque_lire)(void *c, const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur);
	/* Le point de reprise (lot F2a) : un état sur disque ne se prend qu'à un point du programme où rien n'est sur la
	 * pile C (la boucle de fond qui attend). reprise_demander(1) : au prochain passage, la machine appelle
	 * frontal_machine_point_de_reprise ; reprendre : comme executer, mais depuis l'état que disque_lire vient de poser,
	 * à ce point. Nuls si la machine ne sait pas (pas de sauvegarde sur disque). */
	void (*reprise_demander)(void *c, int oui);
	int (*reprendre)(void *c);
	/* « Sans ralentissements » : le processeur principal 'facteur' fois plus rapide (1 : la borne d'origine), le reste
	 * de la borne au même temps. Nul si la machine ne sait pas. */
	void (*accelerer)(void *c, int facteur);
	/* Les puces du son réglables à part (R2d : la musique et les voix de R-Type II) ; NULL et 0 : un seul mélange.
	 * gains_son reçoit les gains linéaires, un par puce (1 : la borne), appliqués au seul flot rendu par son() : ni au
	 * flot natif des mesures, ni à l'état. Le frontal l'appelle au démarrage, après chaque mise sous tension et à
	 * chaque changement du réglage. */
	const frontal_puce_son *puces_son;
	int n_puces_son;
	void (*gains_son)(void *c, const float *gains, int n);
	/* (bonus, le jukebox) Une commande au pilote du son, écrite droit dans son verrou comme le ferait le processeur
	 * principal (le jeu, qui filtre ses commandes hors partie, n'y est pour rien). Seulement à une frontière de trame.
	 * Nul si la machine ne sait pas. */
	void (*son_commande)(void *c, uint8_t commande);
	/* (debug) Les calques de l'image qui ne se dessinent pas : un bit par calque, 0 pour l'image de la borne ; et leurs noms.
	 * Ce que joue chaque voix du son : rend combien. Nuls si la machine ne sait pas. */
	const char *const *calques;
	int n_calques;
	void (*sans_calques)(void *c, uint32_t bits);
	int (*voix)(void *c, struct frontal_voix *v, int max);
} frontal_machine;

typedef struct frontal_voix {
	char nom[8];                        /* « FM 1 », « DAC » */
	int jouee;                          /* la touche est enfoncée, ou l'échantillon court */
	int note;                           /* demi-tons, 69 : le la à 440 Hz ; -1 : pas une note */
	int niveau;                         /* 0 à 100 */
} frontal_voix;

/* Appelée par la machine au début de chaque VBLANK, sur sa pile : le frontal fait son travail. Rend 1 pour continuer,
 * 0 pour arrêter la borne (remise à zéro, fin). */
int frontal_machine_fin_trame(uint32_t numero);
/* Appelée par la machine à son point de reprise, quand on le lui a demandé : le frontal y prend l'état sur disque. Rend
 * 1 pour continuer, 0 pour arrêter. */
int frontal_machine_point_de_reprise(void);

#ifdef __cplusplus
}
#endif

#endif
