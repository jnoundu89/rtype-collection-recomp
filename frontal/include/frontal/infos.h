/*
 * frontal : des valeurs de la partie, lues dans la mémoire du jeu d'après la fiche ([infos], [lieu] ; lot F4) : le
 * score, les vies, l'équipement, le niveau... pour les panneaux, les statistiques et les succès.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les valeurs se lisent entre deux trames de la borne (au VBLANK, comme le reste du frontal), en nombres : un BCD est
 * converti, le décalage de la fiche retiré. Hors d'une partie (au titre, pendant la démo, pendant le test du
 * démarrage), elles ne veulent rien dire : infos_lire rend alors 0.
 */
#ifndef FRONTAL_INFOS_H
#define FRONTAL_INFOS_H

#include "frontal/fiche.h"
#include "frontal/machine.h"

#include <stdint.h>

void infos_brancher(const frontal_machine *m, const frontal_fiche *f);
/* Le niveau et le tour, d'après [lieu] (décalage retiré, tours ôtés du numéro du niveau) : rend 1 s'il y a un niveau
 * (non nul) et qu'une partie est en cours selon la ligne « partie » de [infos] (s'il y en a une) */
int infos_lieu(uint32_t *niveau, uint32_t *tour);
/* 1 si une partie est en cours : un niveau dans [lieu] (si la fiche en a un) et la condition « partie » de [infos] */
int infos_en_partie(void);
/* Une condition de la fiche, lue dans la mémoire du jeu ; 'sans' si la fiche n'en donne pas */
int infos_condition(const frontal_condition *c, int sans);
/* Départ met-il en pause en ce moment ? (pause_depart et pause_depart2 de [boutons] ; 0 sans elles) : bit 0 pour le
 * joueur 1, bit 1 pour le joueur 2 */
int infos_depart_met_en_pause(void);
/* La valeur de la clé (une ligne de [infos], ou « niveau » et « tour » de [lieu]) : rend 1, ou 0 si la clé est
 * inconnue ou qu'aucune partie n'est en cours */
int infos_lire(const char *cle, int64_t *valeur);
/* Écrit une valeur simple de [infos] (ni BCD ni « x10 ») : l'inverse d'infos_lire. Rend 1, ou 0 sans cette clé. */
int infos_ecrire(const char *cle, int64_t valeur);

#endif
