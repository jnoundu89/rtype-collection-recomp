/*
 * frontal : le lecteur du jukebox : ce qui joue, où il en est, la suite. La borne du jukebox (frontal.c) produit le son.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Une musique n'a pas de fichier : c'est le pilote de la borne qui la joue. Pour s'y déplacer, un éclaireur (un deuxième état de
 * la borne, en mémoire) la joue d'avance et en silence dans le temps libre de chaque trame, jusqu'au bout de sa boucle : il pose un
 * repère toutes les cinq secondes et relève le niveau du son. Aller à un repère est alors immédiat. Les durées viennent de la
 * fiche ([son], mesurées par outils/mesurer_boucles.py).
 */
#ifndef FRONTAL_LECTEUR_H
#define FRONTAL_LECTEUR_H

#include "frontal/jukebox.h"

#include <stddef.h>
#include <stdint.h>

#define LECTEUR_PROFIL 160              /* les traits du profil d'un morceau */
#define LECTEUR_BANDES 28               /* les bandes du spectre */

/* Les gestes du menu */
enum { LECTEUR_JOUER, LECTEUR_PAUSE, LECTEUR_RECULER, LECTEUR_AVANCER, LECTEUR_PRECEDENTE, LECTEUR_SUIVANTE, LECTEUR_REPETER,
	LECTEUR_HASARD };

typedef struct lecteur_vue {
	int piste;                          /* l'entrée de la liste (-1 : rien) */
	int bruit;                          /* le dernier bruitage joué (-1) */
	int pause, repeter, hasard;
	double temps, entree, duree;        /* secondes : où en est le morceau, la fin de son entrée, la fin de sa boucle */
	int boucle;                         /* 1 : il boucle ; sinon il finit à 'duree' */
	int tour;                           /* 1 : le premier passage */
	float profil[LECTEUR_PROFIL];       /* de 0 à 1 ; négatif : pas encore relevé */
	float bandes[LECTEUR_BANDES];       /* de 0 à 1 */
} lecteur_vue;

/* La séance s'ouvre (la borne du jukebox vient de démarrer) et se ferme */
void lecteur_ouvrir(const jukebox_liste *l, const frontal_machine *m);
void lecteur_fermer(void);
void lecteur_geste(int geste, int entree);
/* Après chaque trame de la borne : les commandes à envoyer, la suite du morceau. Rend 1 si le son vient de sauter. */
int lecteur_trame(void);
/* Le temps libre d'une trame : l'éclaireur avance, au plus 'secondes' */
void lecteur_eclairer(double secondes);
int lecteur_en_pause(void);
/* Le son de la trame, au passage : le fondu d'une fin de morceau, et de quoi dessiner le spectre */
void lecteur_son(float *echantillons, size_t n);
/* Ce qui se montre ; l'entrée qui joue (un bruitage seul compris), -1 sinon */
const lecteur_vue *lecteur_voir(void);
int lecteur_joue(void);

#endif
