/*
 * frontal : le jukebox et le test du son (lot F4, FRONTAL.md, « Image et son »).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * La fiche du jeu donne, dans sa section [son], chaque commande du pilote son avec son genre et son nom, la commande
 * qui arrête tout, et un « lieu calme » : les interrupteurs avec lesquels la borne redémarre, le VBLANK où le départ
 * du joueur 2 est appuyé (le mode arrêt de R-Type fige alors l'attente), et celui où le jukebox peut jouer. Le jeu ne
 * filtre plus rien : la commande va droit au verrou du son (machine->son_commande, comme le OUT 0 du V30).
 *
 *   [son]
 *   calme_dip = sons_demo=non, mode_arret=oui       clé = choix, ceux des interrupteurs de la machine
 *   calme_depart2 = 400
 *   calme_pret = 420
 *   calme_piece = 500        (au lieu de calme_depart2) une pièce : l'écran titre attend alors Départ, sans démonstration
 *   arret = 0x00
 *   musique = 0x25 | Écran titre | Title screen     musique : boucle ; commande + 1 l'arrête, + 2 la fait baisser
 *   air = 0x2B | Fin du jeu | Ending                air : morceau court ; bruitage, bip : joués une fois
 *   ... | 16.41 + 36.91                             en plus : l'entrée et la boucle d'une musique, en secondes
 *   ... | 8.13                                      ou la durée d'un morceau qui finit (outils/mesurer_boucles.py)
 */
#ifndef FRONTAL_JUKEBOX_H
#define FRONTAL_JUKEBOX_H

#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

enum { JUKEBOX_MUSIQUE, JUKEBOX_AIR, JUKEBOX_BRUITAGE, JUKEBOX_BIP, JUKEBOX_GENRES };
#define JUKEBOX_ENTREES 128

typedef struct jukebox_entree {
	uint8_t commande;
	uint8_t genre;
	char nom[FRONTAL_LANGUES][64];
	float entree, boucle;               /* secondes : l'entrée, puis la boucle ; un air : sa durée, et 0 ; 0 et 0 : inconnu */
} jukebox_entree;

typedef struct jukebox_liste {
	int present;                        /* la fiche a une section [son] */
	int n;
	jukebox_entree entrees[JUKEBOX_ENTREES];
	uint8_t arret;                      /* la commande qui arrête tout */
	uint32_t dsw_calme;                 /* les interrupteurs du lieu calme (ceux de repos, changés par calme_dip) */
	uint32_t depart2, pret;             /* VBLANK de l'appui sur départ 2 (3 trames), VBLANK où le jukebox joue */
	int piece;                          /* l'appui est une pièce du joueur 1 (calme_piece) */
} jukebox_liste;

/* Lit la section [son] de la fiche (son texte) ; les interrupteurs du lieu calme sont cherchés dans ceux de la
 * machine. Rend 0 (présente ou non), sinon 1 avec le message. */
int jukebox_lire(jukebox_liste *l, const char *fiche, const frontal_machine *m, char *erreur, size_t taille);

/* Le nom d'un genre, dans la langue du menu (0 : français, 1 : anglais) */
const char *jukebox_nom_genre(int genre, int langue);

#endif
