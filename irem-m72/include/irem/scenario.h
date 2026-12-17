/*
 * irem-m72 : les scénarios d'entrées de tests/controls/ (format des scripts de contrôle d'arcade-decomp, décrit
 * dans arcrecomp/irem/reference/mame/LISEZMOI.md), joués comme l'oracle MAME les joue.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Une ligne par évènement, « # » commence un commentaire :
 *   TRAME press ENTRÉE [DURÉE]          appuyée pendant DURÉE trames (4 par défaut)
 *   TRAME hold ENTRÉE / release ENTRÉE  appuyée, ou relâchée, jusqu'à nouvel ordre
 *   TRAME dip BLOC COMMUTATEUR on|off   SW1 = bits 0-7 du DSW, SW2 = bits 8-15 ; « on » met le bit à 0
 *   TRAME poke ADRESSE VALEUR           un octet écrit sur le bus (hexadécimal)
 *   TRAME poke16 ADRESSE VALEUR         un mot écrit sur le bus en un seul accès (adresse paire)
 *   TRAME tenir ADRESSE VALEUR          l'octet est réécrit au début de chaque VBLANK, de celui-ci à « lacher »
 *   TRAME tenir16 ADRESSE VALEUR        pareil pour un mot (adresse paire)
 *   TRAME lacher ADRESSE                la valeur n'est plus tenue
 *   TRAME end                           fin de la partie
 * TRAME est un numéro de VBLANK (1, 2...) ou +N (N trames après l'évènement précédent).
 *
 * Au VBLANK N : les relâchements prévus pour N, puis les évènements de N dans l'ordre du fichier, puis les valeurs
 * tenues (dans l'ordre de leur premier « tenir » ; un nouveau « tenir » à la même adresse garde la place). Les entrées
 * et les interrupteurs posés ne sont lus par le jeu qu'à partir du VBLANK N + 1 (m72_carte.entrees_posees) ; une
 * écriture mémoire est faite tout de suite, par le bus du V30 (m72_ecrire8, m72_ecrire16), comme l'oracle MAME la fait
 * (write_u8, write_u16 : R2a, oracle_m72.lua). C'est ce que le frontal utilise pour ses aides d'entraînement.
 */
#ifndef IREM_SCENARIO_H
#define IREM_SCENARIO_H

#include "irem/m72.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { M72_SCN_PRESS = 1, M72_SCN_HOLD, M72_SCN_RELEASE, M72_SCN_DIP, M72_SCN_POKE, M72_SCN_POKE16, M72_SCN_TENIR,
	M72_SCN_TENIR16, M72_SCN_LACHER };

typedef struct m72_evenement {
	uint32_t trame;
	int action;
	int entree;           /* indice dans la table des entrées */
	uint32_t duree;
	int bloc, commutateur, etat;
	uint32_t adresse;
	uint16_t valeur;
} m72_evenement;

/* Une valeur tenue (« tenir », « tenir16 ») */
typedef struct m72_tenu {
	uint32_t adresse;
	uint16_t valeur;
	int mot;
} m72_tenu;

#define M72_SCN_TENUS 16

typedef struct m72_relachement {
	uint32_t trame;
	int entree;
} m72_relachement;

#define M72_SCN_ENTREES 22

typedef struct m72_scenario {
	m72_evenement *evenements;
	size_t n_evenements, prochain;
	m72_relachement *relachements;
	size_t n_relachements, capacite_relachements;
	uint32_t fin;                      /* trame de « end » (1 000 000 sans « end », comme l'oracle) */
	int actives[M72_SCN_ENTREES];
	uint16_t dsw_champs[16];           /* valeur de chaque champ des interrupteurs */
	int modele;                        /* la table des interrupteurs : M72_MODELE_M72 (R-Type), M72_MODELE_M84 ou
	                                    * M72_MODELE_M72_8751 (Image Fight) */
	m72_tenu tenus[M72_SCN_TENUS];     /* les valeurs tenues, dans l'ordre de leur premier « tenir » */
	int n_tenus;
} m72_scenario;

/* Lit le fichier ; rend 0 si tout va bien, sinon écrit le message dans erreur. */
int m72_scenario_lire(m72_scenario *scenario, const char *chemin, char *erreur, size_t taille);
void m72_scenario_liberer(m72_scenario *scenario);
/* Les interrupteurs d'un autre jeu que R-Type (M72_MODELE_M84 : R-Type II), remis à leur valeur au repos. À appeler
 * après m72_scenario_lire, avant la partie (un « dip » lu reste à jouer au VBLANK de sa trame). */
void m72_scenario_modele(m72_scenario *scenario, int modele);
/* Les interrupteurs au repos d'un jeu dont la valeur n'est pas celle de son modèle de carte (Battle Chopper, 0xFDFF, quand Image
 * Fight et Ninja Spirit ont 0xF5FF sur la même carte). À appeler juste après m72_scenario_modele. */
void m72_scenario_repos(m72_scenario *scenario, uint16_t repos);
/* Au début du VBLANK « numero » : applique le scénario et pose les entrées pour le VBLANK suivant. */
void m72_scenario_vblank(m72_scenario *scenario, m72_carte *carte, uint32_t numero);
/* Le nom d'une entrée, ou NULL */
const char *m72_scenario_nom_entree(int indice);

#ifdef __cplusplus
}
#endif

#endif
