/*
 * rtype/ports/sdl : l'affichage d'entraînement (arcrecomp/docs/arcrecomp/ENTRAINEMENT.md) et les outils de R-Type pour la barre de
 * debug du frontal (frontal/include/frontal/debug.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * La spécification est le script de MAME de rtype-decompile (commit 4314951, entrainement/modele.lua), repris ici
 * en C : boîtes de collision (vaisseau, Force, Bits, tirs, et les ennemis testés pendant la trame), noms des objets
 * avec leurs dégâts, tableau (niveau, temps, distance, difficulté, objets, ralentissements, aléa, Force, Bits,
 * missiles, vitesse, minuteurs des boss).
 *
 * L'affichage ne change jamais l'état de la carte (les outils « Agir » écrivent, eux, dans la mémoire du jeu) : il lit la RAM et la ROM sans effet (les tableaux de m72_carte), et relève
 * les boîtes des ennemis par une écoute en lecture sur la table de la ROM que lit collision_boites (0xF978) : à
 * chaque lecture faite par l'une de ses quatre instructions (CS = 0x0040), le registre BP (l'objet) et l'adresse lue
 * (le début de sa table). Les rejeux restent égaux avec ou sans lui (porte de P7b). Il se dessine par-dessus
 * l'image, à la résolution de la fenêtre (ecran_surcouche du frontal), avec la petite police du frontal.
 */
#ifndef RTYPE_ENTRAINEMENT_H
#define RTYPE_ENTRAINEMENT_H

#include "frontal/greffon.h"

#include "irem/m72.h"

#include <stdint.h>

/* La table des routines (écrite par tools/entrainement_noms.py depuis symbols.txt), rangée par offset */
typedef struct entrainement_nom {
	uint16_t routine;                /* offset dans CS = 0x0040, la valeur rangée en [objet+0] */
	const char *nom;                 /* sans « evtNN_ » */
	const char *type;                /* la structure de l'objet (BossNiveau1Combat...), ou nul */
	int famille;                     /* 0 un objet, 1 un effet (explosion, éclat), 2 un tir ennemi (d'après le nom) */
} entrainement_nom;

extern const entrainement_nom ENTRAINEMENT_NOMS[];
extern const unsigned ENTRAINEMENT_N_NOMS;

/* Les variables du jeu (écrites par le même outil), rangées par adresse dans 4000: */
typedef struct entrainement_variable {
	uint16_t adresse;
	const char *nom;
} entrainement_variable;
extern const entrainement_variable ENTRAINEMENT_VARIABLES[];
extern const unsigned ENTRAINEMENT_N_VARIABLES;

/* Le greffon pour le frontal (son contexte : la carte) */
extern const frontal_greffon greffon_entrainement;

void entrainement_brancher(m72_carte *carte);
/* L'écoute des lectures du V30 en 0x10000-0x1FFFF (m72_ecoutes.lecture), ou le mot seul depuis une autre écoute */
void entrainement_ecoute_lecture(void *contexte, m72_carte *carte, uint32_t mot);
void entrainement_lecture(uint32_t mot);
/* Au début du VBLANK : suit la partie (temps du niveau, ralentissements) et prépare la surcouche de l'image qui vient
 * d'être balayée, avec les boîtes relevées pendant la trame */
void entrainement_trame(uint32_t numero);
const frontal_surcouche *entrainement_surcouche_courante(void);

#endif
