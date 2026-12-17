/*
 * frontal : les départs du boss rush, juste avant chaque boss (modes.h), d'après la section [modes] de la fiche.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Chaque départ est un état de la borne, pris après avoir joué le niveau depuis son début : la musique du niveau en est
 * au même point que dans une partie sans mort, et le jeu a lui-même créé l'équipement. Le processus enfant des aperçus
 * (apercus.h) les calcule au premier lancement, sans image ni son : la pièce et Départ aux trames de « lancement », les
 * recettes du boss (son niveau, son équipement), le vaisseau invulnérable qui tire tout droit, peut-être un placement,
 * puis au VBLANK de la fiche l'état écrit dans DONNÉES/apercus/boss_NN.etat. La fiche, les ROM ou la version de la
 * machine qui changent les font recalculer.
 *
 * Lignes de [modes] :
 *   boss = recette | équipement | VBLANK[, geste N...] | nom français | nom anglais
 *                                          geste : haut, bas, gauche ou droite, tenu N trames peu avant le VBLANK
 *   preparation_dip = clé=choix, ...       les interrupteurs pendant le calcul (l'invulnérabilité de R-Type)
 *   preparation = clé=valeur, ...          des recettes en plus pendant le calcul (celle de R-Type II)
 *   preparation_fin = ADRESSE:TAILLE = V [si ...]   écrit au VBLANK du départ (l'invulnérabilité retirée, la Force mise
 *                                          devant) ; quatre lignes au plus
 *   rappel = ADRESSE:TAILLE = V            la Force doit être accrochée (la valeur) : sinon, le bouton 2 la rappelle
 *   reposer = clé, ...                     les choix remis à leur valeur au départ (une capsule a pu les changer) ; le joueur les
 *                                          règle librement avant le boss, et les autres seulement vers le haut
 */
#ifndef FRONTAL_BOSS_H
#define FRONTAL_BOSS_H

#include "frontal/fiche.h"
#include "frontal/greffon.h"
#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

#define BOSS_MAX 16

void boss_oublier(void);
/* Une ligne de [modes] (clé et valeur, qui peut être modifiée) : 1 lue, 0 pas pour ce module, -1 fausse */
int boss_lire_ligne(const frontal_machine *m, const char *cle, char *valeur);
/* Le lancement ([modes]), et le contrôle des recettes : rend 0, ou le numéro du boss dont la recette est refusée */
int boss_verifier(uint32_t piece, uint32_t depart);
int boss_nombre(void);
const char *boss_nom(int i, int langue);
/* Le départ de l'entraînement au début de son niveau (recettes.h), ou -1 */
int boss_niveau(int i);

/* Le dossier des données et les ROM (leur taille et leur date entrent dans la clé des états) */
void boss_brancher(const char *dossier_donnees, const char *roms);
/* Combien de départs sont prêts (relu sur le disque au plus une fois par seconde tant qu'il en manque) */
int boss_prets(void);
/* 1 si le départ i est prêt : le boss rush part dès le premier, les suivants se calculent pendant qu'on joue */
int boss_pret(int i);
/* L'état du départ i (malloc), ou NULL avec le message */
uint8_t *boss_etat(int i, size_t *taille, char *erreur, size_t taille_erreur);
/* L'équipement que le joueur choisit avant le boss i : le choix de la fiche au rang 'k' de ceux qui se règlent (recettes_choix), sa
 * valeur et celle conseillée (-1 : sans) ; rend -1 au-delà du dernier */
int boss_choix(int i, int k, int *valeur, int *conseil);
void boss_choix_changer(int i, int k, int sens);
/* Tout revient à l'équipement conseillé (un boss rush qui commence) */
void boss_choix_oublier(void);
/* Le départ i vient d'être repris : pose ce qui diffère de l'équipement conseillé */
void boss_equiper(int i);
/* Côté enfant : calcule les départs qui manquent. Rend 0, ou 1. */
int boss_calculer(const frontal_fiche *f);
/* Côté enfant (la galerie) : joue le niveau du départ i depuis son début, invulnérable et sans tirer, jusqu'à 'reste' trames après
 * l'arrivée du boss ; 'chaque' est appelée à chaque trame en jeu, avant que le son ne soit jeté, et rend 0 pour arrêter. Puis
 * boss_jouer_fin, une fois tous les niveaux joués. */
int boss_jouer_niveau(int i, uint32_t reste, const frontal_greffon *g, int (*chaque)(void *contexte, int niveau), void *contexte);
void boss_jouer_fin(void);

#endif
