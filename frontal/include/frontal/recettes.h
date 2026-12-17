/*
 * frontal : l'entraînement posé dans la mémoire du jeu (lot F2), d'après la fiche ([entrainement], fiche.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le frontal ne sait rien du jeu : la fiche lui dit à quels moments le jeu en est (la partie commence, le joueur entre
 * en jeu) et ce qu'il faut écrire alors. À chaque VBLANK, après la trame, le frontal relit ces moments et, quand l'un
 * arrive (la valeur y passe), écrit ce que les réglages demandent : le point de départ et les choix « partie » au début
 * de la partie, les choix « en_jeu » à chaque entrée en jeu ; les vies infinies et les valeurs « tenir » sont tenues à
 * chaque trame. Ce sont les
 * écritures des scénarios (poke, tenir) que MAME a vérifiées, au même VBLANK.
 *
 * Une partie où l'entraînement a écrit quelque chose est marquée (« entrainement ») : ses scores vont à part.
 */
#ifndef FRONTAL_RECETTES_H
#define FRONTAL_RECETTES_H

#include "frontal/fiche.h"
#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

/* Les réglages de l'entraînement (rangés dans frontal_reglages) : -1 pour « d'origine » */
typedef struct frontal_recettes_choix {
	int depart;                         /* l'entrée de la table des départs */
	int choix[FICHE_CHOIX];             /* l'indice de la valeur de chaque choix */
	int vies_infinies;
	int tenir[FICHE_TENIR];             /* 1 : la valeur « tenir » de la fiche est tenue */
} frontal_recettes_choix;

void recettes_brancher(const frontal_machine *m, const frontal_fiche *f);
/* 1 si la fiche a de l'entraînement */
int recettes_present(void);
void recettes_defaut(frontal_recettes_choix *c);
/* À la mise sous tension : les moments repartent de zéro */
void recettes_mise_sous_tension(void);
/* Un état repris en pleine partie : les vies et les valeurs « tenir » se tiennent sans attendre le début d'une
 * partie */
void recettes_partie_commencee(void);
/* Au début du VBLANK 'numero', la borne arrêtée : rend 1 si quelque chose a été écrit */
int recettes_trame(const frontal_recettes_choix *c, uint32_t numero);
/* 1 si la partie a commencé à la trame que recettes_trame vient de voir (le moment « debut_partie » de la fiche ;
 * pour les statistiques et les succès) */
int recettes_partie_commence(void);
/* 1 si une partie a commencé depuis la mise sous tension (ou une partie reprise d'un état) */
int recettes_partie_vue(void);
/* 1 si le joueur est entré en jeu (départ ou réapparition, le moment « en_jeu ») à cette même trame */
int recettes_entre_en_jeu(void);

/* Les points de départ (lus dans la ROM au premier appel) : leur nombre, et leur nom dans la langue du menu */
int recettes_n_departs(void);
/* (refonte) Sans table des départs, le choix de la fiche qui en tient lieu (sa clé est « niveau », posé au début de la
 * partie, comme R-Type II) : son indice, ou -1. Ses valeurs ont des aperçus comme les départs. */
/* Le nombre d'aperçus des départs : les départs de la table, ou, sans table, les valeurs du choix « niveau » */
int recettes_n_apercus(void);
int recettes_choix_departs(void);
void recettes_nom_depart(int i, char *texte, size_t taille);
/* Le nom d'une vitesse du vaisseau : celui du choix « vitesse » de l'entraînement, sinon la valeur en chiffres */
void recettes_nom_vitesse(uint32_t valeur, char *texte, size_t taille);
/* Le choix 'i' de la fiche, ou NULL */
const frontal_choix_fiche *recettes_choix(int i);
/* Le nom d'une valeur d'un choix */
void recettes_nom_valeur(int choix, int i, char *texte, size_t taille);

#endif
