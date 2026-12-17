/*
 * frontal : le rembobinage (lot F2) : la borne remonte le temps, une trame à la fois, jusqu'à 30 secondes.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * À chaque trame jouée, à l'arrêt du VBLANK et après la pose des entrées, le frontal retient l'état de la borne : la
 * part de la coroutine (sa pile en usage et ses registres, coeur.h) et les sections légères de la machine (etat.h,
 * sans les images du rendu, qui se refont en une trame). Il n'en garde que la différence avec la trame d'avant : un
 * OU exclusif, mot de 8 octets par mot, dont les suites de zéros sont comptées au lieu d'être écrites. L'état
 * courant est tenu en entier ; reculer, c'est lui appliquer la dernière différence, qui le ramène à la trame d'avant.
 *
 * Reculer d'une trame : l'état de la trame d'avant-avant est remis, la borne joue une trame pour en refaire l'image
 * (celle de la trame d'avant), puis l'état exact de la trame d'avant est remis, entrées posées comprises. Pendant
 * cette trame rejouée, l'appelant ne garde pas le son et ne fait pas suivre la trame (scores, greffon).
 *
 * Même processus seulement (la pile de la coroutine revient à son adresse).
 */
#ifndef FRONTAL_REMBOBINAGE_H
#define FRONTAL_REMBOBINAGE_H

#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

/* Prépare l'historique : 'trames' au plus, 'octets' de différences au plus (les plus anciennes partent d'abord).
 * Rend 0, ou -1 (la machine ne sait pas écrire ses sections, ou plus de mémoire). */
int rembobinage_ouvrir(const frontal_machine *m, uint32_t trames, size_t octets);
void rembobinage_fermer(void);
/* Oublie tout l'historique (mise sous tension, état chargé) */
void rembobinage_oublier(void);
/* Retient la trame qui vient d'être jouée (à l'arrêt du VBLANK, entrées posées) */
void rembobinage_retenir(void);
/* Recule d'une trame (voir plus haut) ; rend 0, ou -1 si l'historique est vide. 'rejouer' fait jouer une trame à la
 * borne et rend 0 (le coeur : frontal_coeur_trame) ; nul : l'image n'est pas refaite. */
int rembobinage_reculer(int (*rejouer)(void));
/* 1 pendant la trame rejouée par rembobinage_reculer */
int rembobinage_en_cours(void);

/* Ce qui est retenu : les trames, les octets des différences, la taille d'un état entier */
uint32_t rembobinage_trames(void);
size_t rembobinage_octets(void);
size_t rembobinage_taille_etat(void);

#endif
