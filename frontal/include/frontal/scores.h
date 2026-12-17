/*
 * frontal : le tableau des scores de la borne, gardé entre deux lancements (FRONTAL.md, section 3).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * La borne n'a pas de mémoire qui survit à la coupure : son tableau est en RAM, remis aux valeurs de la ROM à chaque
 * mise sous tension. La fiche du jeu dit où il est ([scores] debut, taille) et à quel VBLANK il a fini d'être remis
 * (trame). À ce VBLANK, le frontal y récrit le tableau gardé, octet par octet, comme le « poke » d'un scénario ; MAME
 * fait la même chose avec le même scénario (vérifié, voir rtype/tests/controls/scores.txt). Ensuite, le tableau est
 * relu toutes les 64 trames et gardé quand il change, puis en quittant.
 *
 * Une partie qui change le jeu (60 Hz, un interrupteur marqué comme l'invulnérabilité) garde son tableau à part :
 * scores-60hz.txt, scores-invulnerable.txt... La marque d'une partie tient jusqu'à la prochaine mise sous tension.
 */
#ifndef FRONTAL_SCORES_H
#define FRONTAL_SCORES_H

#include "frontal/fiche.h"
#include "frontal/machine.h"

#include <stdint.h>

/* 'dossier' : le dossier des données du jeu */
void scores_brancher(const frontal_machine *m, const frontal_fiche *f, const char *dossier);
/* À chaque mise sous tension : la marque de la partie (« » pour le jeu d'origine, « 60hz », « 60hz-invulnerable »...) */
void scores_mise_sous_tension(const char *marque);
/* La partie prend une marque en cours de route (elle s'ajoute à celle qu'elle a) */
void scores_marquer(const char *marque);
/* Au début de chaque VBLANK */
void scores_trame(uint32_t numero);
/* En quittant ou avant une remise à zéro : garde le tableau s'il a changé */
void scores_garder(void);
/* La marque de la partie en cours */
const char *scores_marque(void);
/* Un état sur disque vient d'être repris (après sa mise en route) : sa marque, et son tableau gardé dès maintenant */
void scores_reprise(const char *marque);
/* Pour le rejeu : remet le tableau d'un fichier donné au VBLANK de la fiche (sans rien garder) */
int scores_rejeu(const frontal_machine *m, const frontal_fiche *f, const char *fichier);

#endif
