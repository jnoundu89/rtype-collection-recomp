/*
 * frontal : la fiche d'un jeu (FRONTAL.md, section 1), un fichier de données lisible, sans octet de ROM.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Format : des sections [nom], puis des lignes « clé = valeur » ; « # » commence un commentaire (en début de ligne ou
 * après une espace). Une valeur en deux langues s'écrit « texte français | texte anglais ». Sections lues en F1 :
 *
 *   [jeu]      nom, annee, editeur
 *   [boutons]  boutonN = clé | texte français | texte anglais     (N = 1 à 4 : les boutons de la borne)
 *              pause_depart = 0x40000:2 dans 0x0F03-0x11FF   Départ met en pause quand cette condition tient (en
 *              partie, hors des écrans où le jeu attend Départ : CONTINUE, saisie du nom) ; sinon il va au jeu
 *   [scores]   debut (adresse du bus), taille (octets), trame (VBLANK où le tableau gardé est remis en place après
 *              chaque mise sous tension), description
 *              meilleur = 0xA39BA, 3                 (Ninja Spirit) le meilleur score affiché est rangé à part : les premiers
 *                                                    octets du tableau y sont recopiés quand il est remis en place
 *
 *   [entrainement] (lot F2) : ce que l'entraînement pose dans la mémoire du jeu, et quand. Les moments sont des
 *              valeurs que le jeu prend lui-même (« adresse:taille = valeur », mot en petit-boutiste) :
 *                apres = 300                         les moments ne comptent qu'à partir de ce VBLANK (au
 *                                                    démarrage, le test de la RAM y écrit de tout)
 *                debut_partie = 0x42F1D:1 = 1 si 0x40000:2 = 0x0F03    la partie commence (la valeur y arrive),
 *                                                    pendant que cette autre vaut cela (« != » : tout sauf cela)
 *                en_jeu = 0x40020:2 = 0x2027         le joueur entre en jeu (départ et chaque réapparition)
 *              Les points de départ, lus dans une table de la ROM au lancement (jamais recopiés dans la fiche) :
 *                departs = TABLE, ENTRÉES, PAS, +DISTANCE, +NIVEAU, CIBLE
 *              pour chaque entrée, le mot à +DISTANCE est écrit en CIBLE au début de la partie ; l'octet à +NIVEAU
 *              nomme le point (« niveau 3 », « niveau 1, reprise 2 »).
 *                depart_avec = adresse:taille = valeur   écrit aussi, si ce point n'est pas du premier niveau (R-Type :
 *                                                    la musique de ce niveau, au lieu de celle du niveau 1)
 *              Les choix, posés au début de la partie (partie) ou à chaque entrée en jeu (en_jeu) :
 *                choix = clé | partie ou en_jeu | adresse:taille | texte français | texte anglais | valeurs
 *              valeurs : « 0=sans/none, 1, 2 » (la valeur, puis son nom français et anglais s'il en faut un).
 *                vies = adresse:taille = valeur      vies infinies : la valeur tenue tant que l'option est mise,
 *                                                    une fois la partie commencée (« si » possible)
 *              (R-Type Leo) Une valeur de plus, écrite avec un choix (quand il est posé) ou tenue avec une option (« vies »
 *              ou la clé d'un « tenir »), et une valeur toujours remise, quelle que soit l'option :
 *                avec = clé | adresse:taille = valeur si ...
 *                toujours = adresse:taille = valeur si ...     avant les moments de la trame : ce qu'une recette a posé
 *                                                    pour une seule trame revient à sa valeur
 *                en_vie = adresse:taille = valeur    ce qui tient du début à la fin d'une vie (les essais du retour
 *                                                    éclair), quand le moment « en_jeu » ne dure pas
 *              D'autres valeurs tenues de la même façon, chacune une option oui ou non du menu (R2d : l'invulnérabilité
 *              de R-Type II, que le jeu pose et efface lui-même) :
 *                tenir = clé | adresse:taille = valeur si ... | texte français | texte anglais
 *
 *   [lieu] (lot F2) : où en est la partie, pour nommer une sauvegarde :
 *                niveau = 0x42FCD:1                  le numéro du niveau (0 : pas de partie en cours) ;
 *                                                    « 0xE38BE:1 - 0x30 » : moins un décalage (un chiffre ASCII)
 *                tour = 0x42F2D:1                    le tour (0 : le premier)
 *                niveaux_par_tour = 8                le numéro du niveau compte aussi les tours passés
 *                seuils = 0x4A, 0x56, 0x62           (Ninja Spirit) le jeu n'a pas de numéro de niveau, seulement un repère
 *                                                    qui avance : le niveau vaut 1, plus un par seuil atteint (croissants)
 *
 *   [infos] (lot F4) : des valeurs de la partie, lues dans la mémoire du jeu pour les panneaux, les statistiques et
 *              les succès (infos.h) ; « bcd » pour un nombre en BCD (octet de poids faible en tête), « - N » retire un
 *              décalage (ce que la borne affiche). Une ligne « partie » dit quand une partie est en cours (hors de la
 *              démo) :
 *                partie = 0x40000:2 dans 0x0F03-0x136E   la condition : « dans A-B » (bornes comprises), « = »
 *                                                       ou « != »
 *                score = 0x42F34:4 bcd                une valeur (1 à 4 octets)
 *                vies = 0x42F32:1 - 1
 *
 *   [temps]    facteur_sans_ralentissements = 2   le facteur du processeur de « Sans ralentissements » : le plus
 *              petit mesuré sans aucune trame ralentie (absent : pas d'option)
 *
 *   [equiper] (équipement instantané, Select + Y ou F4) : ce qu'il faut écrire en pleine partie pour équiper le
 *              vaisseau ; le jeu fait le reste (crée la Force, les Bits). Une ligne « si » dit quand c'est possible
 *              (sinon la demande attend) ; puis « clé = ADRESSE:TAILLE = V » (écrire V), « >= V » (remonter à V au
 *              moins), « |= V » (ajouter ces bits), ou « | v1, v2, ... » (une liste : chaque appui suivant de la même vie passe à la valeur qui
 *              suit celle en mémoire) :
 *                si = 0x40020:2 = 0x2027
 *                force = 0x40037:1 = 3
 *                vitesse = 0x40036:1 >= 2
 *                laser = 0x4003C:1 | 0, 2, 6
 *              La vitesse du vaisseau (Select + X), à part : chaque appui passe à la valeur suivante, puis à la première :
 *                vitesse_suivante = 0x40036:1 | 0, 1, 2, 3, 4
 *
 * Les conditions (« partie », « pause_depart », « si » de [equiper], et le « si » des moments) : « ADRESSE:TAILLE = V »,
 * « != V » ou « dans A-B », l'adresse suivie peut-être de « & MASQUE » ; puis, peut-être, « si CONDITION et CONDITION »
 * (toutes doivent tenir). [boutons] pause_depart2 : la condition du joueur 2, quand les deux jouent ensemble (sans elle,
 * celle du joueur 1). [lieu] « + N » ajoute au niveau lu ; [infos] « x10 » après bcd multiplie (le zéro que la borne ajoute).
 *
 * Une clé inconnue est ignorée.
 */
#ifndef FRONTAL_FICHE_H
#define FRONTAL_FICHE_H

#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

#define FICHE_BOUTONS 4
#define FICHE_SEUILS 16
#define FICHE_CHOIX 12
#define FICHE_VALEURS 12
#define FICHE_TENIR 4
#define FICHE_INFOS 24
#define FICHE_EQUIPER 8
#define FICHE_ET 3
#define FICHE_AVEC 8
#define FICHE_TOUJOURS 2

/* Une condition sur la mémoire du jeu : « ADRESSE:TAILLE = V », « != V », ou « dans A-B » (bornes comprises), jusqu'à
 * FICHE_ET à la fois */
typedef struct frontal_condition {
	int n;                                              /* 0 : aucune */
	struct {
		int sorte;                                      /* 1 : égal ; 2 : différent ; 3 : de a à b */
		uint32_t adresse, taille, masque, a, b;
	} c[FICHE_ET];
} frontal_condition;

/* Un moment de l'entraînement : la valeur qu'un octet ou un mot du jeu prend, et peut-être une condition sur d'autres
 * (« ... si CONDITION ») */
typedef struct frontal_moment {
	int present;
	uint32_t adresse, taille, valeur;
	frontal_condition si;
} frontal_moment;

/* Une écriture qui accompagne un choix ou une valeur tenue (« avec ») */
typedef struct frontal_avec_fiche {
	char cle[24];
	frontal_moment m;
} frontal_avec_fiche;

/* Une écriture de l'équipement instantané ([equiper]) */
typedef struct frontal_equiper_fiche {
	char cle[24];
	uint32_t adresse, taille;
	int sorte;                                          /* 1 : écrire ; 2 : au moins ; 3 : liste parcourue ; 4 : bits ajoutés */
	int n;                                              /* la valeur (n = 1), ou la liste */
	uint32_t valeurs[FICHE_VALEURS];
} frontal_equiper_fiche;

/* Une valeur tenue à chaque trame (« tenir »), une option oui ou non du menu */
typedef struct frontal_tenir_fiche {
	char cle[24];
	frontal_moment m;
	char texte[FRONTAL_LANGUES][48];
} frontal_tenir_fiche;

/* Une valeur de la partie ([infos]) */
typedef struct frontal_info_fiche {
	char cle[24];
	uint32_t adresse, taille;                           /* 1 à 4 octets, petit-boutiste */
	int bcd;
	int32_t facteur;                                    /* « x10 » : la valeur affichée (0 ou 1 : telle quelle) */
	int32_t decalage;                                   /* retiré de la valeur lue */
} frontal_info_fiche;

/* Un choix de l'entraînement, posé en mémoire */
typedef struct frontal_choix_fiche {
	char cle[24];
	int en_jeu;                                         /* 0 : au début de la partie ; 1 : à chaque entrée en jeu */
	uint32_t adresse, taille;
	char texte[FRONTAL_LANGUES][48];
	int n_valeurs;
	uint32_t valeurs[FICHE_VALEURS];
	char noms[FICHE_VALEURS][FRONTAL_LANGUES][24];      /* vides : la valeur en chiffres */
} frontal_choix_fiche;

typedef struct frontal_fiche {
	char nom[64], annee[16], editeur[64];
	int n_boutons;                                      /* boutons déclarés (les premiers) */
	frontal_condition pause_depart;                     /* Départ met en pause quand elle tient */
	frontal_condition pause_depart2;                    /* celle du joueur 2 (n = 0 : la même) */
	struct {
		char cle[24];
		char texte[FRONTAL_LANGUES][80];
	} boutons[FICHE_BOUTONS];
	struct {
		int present;
		uint32_t debut, taille, trame;
		uint32_t meilleur, taille_meilleur;             /* où recopier le début du tableau remis (0 : nulle part) */
	} scores;
	/* l'entraînement : des moments, des départs, des choix */
	struct {
		int present;
		uint32_t apres;
		frontal_moment debut_partie, en_jeu, vies;
		struct { int present; uint32_t table, entrees, pas, distance, niveau, cible; } departs;
		frontal_moment depart_avec;                     /* écrit avec un départ après le premier niveau */
		int n_choix;
		frontal_choix_fiche choix[FICHE_CHOIX];
		int n_tenir;
		frontal_tenir_fiche tenir[FICHE_TENIR];
		int n_avec;
		frontal_avec_fiche avec[FICHE_AVEC];
		int n_toujours;
		frontal_moment toujours[FICHE_TOUJOURS];
		frontal_moment en_vie;
	} entrainement;
	/* où en est la partie */
	struct {
		int present;
		uint32_t niveau, taille_niveau, tour, taille_tour, par_tour;
		int32_t decalage;                               /* retiré du niveau lu (« - 0x30 ») */
		int n_seuils;                                   /* « seuils » : le niveau lu est un repère, pas un numéro */
		uint32_t seuils[FICHE_SEUILS];
	} lieu;
	/* des valeurs de la partie, et la condition d'une partie en cours */
	struct {
		int n;
		frontal_info_fiche valeurs[FICHE_INFOS];
		frontal_condition partie;                       /* une partie est en cours (sorte 0 : pas de condition) */
	} infos;
	/* le temps : le facteur de « Sans ralentissements » (0 : pas d'option) */
	struct {
		uint32_t facteur;
	} temps;
	/* l'équipement instantané */
	struct {
		frontal_condition si;
		int n;
		frontal_equiper_fiche ecritures[FICHE_EQUIPER];
		frontal_equiper_fiche vitesse;                  /* (n = 0 : aucune) la liste de « vitesse_suivante » */
	} equiper;
} frontal_fiche;

/* Lit la fiche depuis son texte. Rend 0, sinon écrit le message dans 'erreur'. */
int fiche_lire(frontal_fiche *f, const char *texte, char *erreur, size_t taille);
/* La condition tient-elle en ce moment dans la mémoire de la machine ? 'sans' si la fiche n'en donne pas */
int fiche_condition(const frontal_machine *m, const frontal_condition *c, int sans);
/* Un moment ou une écriture seuls : « ADRESSE:TAILLE = V [si ...] » ; rend 0 (present mis), ou 1 */
int fiche_moment_lire(char *valeur, frontal_moment *m);
/* La mémoire du jeu, petit-boutiste, 1 à 4 octets (un octet illisible vaut 0) */
uint32_t fiche_lire_memoire(const frontal_machine *m, uint32_t adresse, uint32_t taille);
void fiche_ecrire(const frontal_machine *m, uint32_t adresse, uint32_t taille, uint32_t valeur);

#endif
