/*
 * frontal : les aperçus des départs de l'entraînement, pour le menu.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Ils sont pris dans le jeu lui-même, au premier lancement, par un processus enfant (processus.h) : la même borne, le
 * même coeur et les mêmes recettes que le jeu, sans fenêtre ni son, sans lire ni écrire aucun réglage, score ou
 * sauvegarde. L'enfant met la borne sous tension (interrupteurs au repos), met une pièce et appuie sur Départ aux trames de
 * la fiche ([apercus]), garde l'état juste avant la partie, puis pour chaque départ remet cet état, laisse la recette poser le départ et prend l'image N trames après l'entrée
 * en jeu. Les images vont dans DONNÉES/apercus/ (écrites à côté puis renommées), jamais dans git.
 *
 * Le jeu n'attend jamais : il lance l'enfant après sa première image, et seulement s'il manque quelque chose ; le menu
 * montre ce qui est déjà là. Quitter le jeu arrête l'enfant ; le lancement suivant refait ce qui manque.
 */
#ifndef FRONTAL_APERCUS_H
#define FRONTAL_APERCUS_H

#include "frontal/fiche.h"
#include "frontal/machine.h"

#include <stdint.h>

/* Le réglage de la fiche ([apercus]) ; trames comptées depuis la mise sous tension */
typedef struct apercus_fiche {
	int present;
	uint32_t piece, depart;             /* les trames où la pièce, puis Départ, sont appuyés (6 trames) */
	uint32_t apres;                     /* l'image : N trames après l'entrée en jeu */
} apercus_fiche;

/* La section [apercus] du texte de la fiche ; rend 1 si elle y est complète */
int apercus_lire_fiche(const char *texte, apercus_fiche *a);
/* Côté enfant (« jeu --apercus DOSSIER --roms ... --parent PID ») : calcule tout ce qui manque. Rend 0, ou 1. */
int apercus_calculer(const frontal_machine *m, const frontal_fiche *f, const apercus_fiche *a, const char *dossier);

/* Côté jeu : branche le dossier des données et la clé (les ROM et la fiche : un changement refait tout) */
void apercus_brancher(const char *dossier_donnees, const char *roms, const apercus_fiche *a);
/* Lance l'enfant s'il manque quelque chose (après la première image montrée) ; 'roms' : le chemin des ROM */
void apercus_lancer(const char *roms);
void apercus_arreter(void);
/* L'aperçu du départ k (RGB565, *l × *h), ou NULL s'il n'est pas (encore) là ; relu sur le disque au plus une fois par
 * seconde tant qu'il manque */
const uint16_t *apercus_depart(int k, int *l, int *h);
/* (la collection) Oublie la borne en cours : son calcul arrêté, ses images libérées (avant d'en brancher une autre) */
void apercus_oublier(void);
/* (la collection) La clé du jeu, que le processus enfant des aperçus reçoit par « --jeu » (NULL : un jeu seul) */
void apercus_jeu(const char *cle_jeu);

#endif
