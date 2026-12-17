/*
 * frontal : l'équipement instantané (Select + Y, F4), d'après la fiche ([equiper]) : en pleine partie, les compteurs
 * du vaisseau écrits dans la mémoire du jeu, qui fait le reste (la Force, les Bits). Le premier appui d'une vie pose
 * l'équipement ; chaque appui suivant de la même vie fait aussi passer les listes (le laser) à la valeur suivante.
 * Quand la fiche dit que ce n'est pas possible (mort, arrivée du vaisseau), la demande attend la première trame où
 * ça l'est. La partie est alors marquée (« equipement ») par le frontal.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef FRONTAL_EQUIPER_H
#define FRONTAL_EQUIPER_H

#include "frontal/fiche.h"
#include "frontal/machine.h"

enum { EQUIPER_ABSENT, EQUIPER_HORS_PARTIE, EQUIPER_EN_ATTENTE, EQUIPER_PRIS };

/* Ce que equiper_trame vient d'écrire (des bits) */
enum { EQUIPE_POSE = 1, EQUIPE_LASER = 2, EQUIPE_VITESSE = 4 };

void equiper_brancher(const frontal_machine *m, const frontal_fiche *f);
/* À la mise sous tension et à chaque état relu : plus de demande en attente, une vie neuve */
void equiper_oublier(void);
/* L'appui de l'action : EQUIPER_ABSENT (pas de [equiper]), EQUIPER_HORS_PARTIE (rien n'est fait), ou
 * EQUIPER_EN_ATTENTE (la demande sera posée à la prochaine trame possible, equiper_trame) */
int equiper_demander(void);
/* L'appui de « vitesse du vaisseau » (Select + X) : la valeur suivante de « vitesse_suivante » ; mêmes réponses */
int equiper_demander_vitesse(void);
/* À chaque VBLANK, la borne arrêtée, après recettes_trame : pose les demandes en attente si c'est possible. Rend ce qui a
 * été écrit (EQUIPE_...), 0 si rien ; *vitesse : la vitesse posée (avec EQUIPE_VITESSE). */
int equiper_trame(uint32_t *vitesse);

#endif
