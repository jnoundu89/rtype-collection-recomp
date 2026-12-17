/*
 * frontal : le coeur, qui fait avancer la borne trame par trame (sa coroutine) ; le jeu en fenêtre et le rejeu sans
 * fenêtre passent tous deux par lui.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef FRONTAL_COEUR_H
#define FRONTAL_COEUR_H

#include "frontal/machine.h"

/* Met la borne sous tension (reinitialiser) et prépare sa coroutine ; rien ne tourne encore. Rend 0, ou -1. */
int frontal_coeur_ouvrir(const frontal_machine *m, uint32_t dsw);
/* Comme frontal_coeur_ouvrir, mais la borne repart de l'état sur disque 'bloc' (sections de la machine), à son point
 * de reprise : mise sous tension (pour ses branchements), état posé, puis reprendre au lieu d'executer. Rend 0, ou -1
 * avec le message. */
int frontal_coeur_ouvrir_reprise(const frontal_machine *m, uint32_t dsw, const uint8_t *bloc, size_t taille,
	char *erreur, size_t taille_erreur);
/* Fait tourner la borne jusqu'au prochain début de VBLANK. Rend son numéro (1, 2...), ou 0 si la borne s'est arrêtée
 * (*code : 0, ou le code d'erreur de executer). Si un point de reprise a été demandé (frontal_coeur_demander_reprise),
 * rend la main aussi là, en milieu de trame : frontal_coeur_au_point_de_reprise() le dit. */
uint32_t frontal_coeur_trame(int *code);
/* Demande à la borne de s'arrêter à son prochain point de reprise (rend 0 si elle ne sait pas) */
int frontal_coeur_demander_reprise(void);
/* 1 si la borne vient de rendre la main à son point de reprise (la demande est alors retirée) */
int frontal_coeur_au_point_de_reprise(void);
/* Arrête la borne (si elle attend au VBLANK, elle sort de executer) et libère sa coroutine. */
void frontal_coeur_fermer(void);
/* Le numéro du dernier VBLANK atteint */
uint32_t frontal_coeur_numero(void);

/* L'état en mémoire (étude de la sauvegarde, FRONTAL.md section 5) : celui de la machine, plus la pile en usage de la
 * coroutine et ses registres. Seulement à l'arrêt du VBLANK, et dans le même processus. 0 si ce n'est pas possible. */
size_t frontal_coeur_etat_taille(void);
int frontal_coeur_etat_sauver(void *tampon, size_t taille);
int frontal_coeur_etat_restaurer(const void *tampon, size_t taille);

/* La seule part de la coroutine (sa pile en usage et ses registres), dans un bloc de taille fixe (FRONTAL_PILE_ETAT
 * octets), pour l'accoler à un état de la machine écrit autrement (ses sections : rembobinage, essais de l'état sur
 * disque). Même processus seulement. Rend 0, ou -1 (pile en usage trop grande, ou pas de contexte accessible). */
#define FRONTAL_PILE_ETAT (64u << 10)
int frontal_coeur_pile_sauver(void *tampon);
int frontal_coeur_pile_restaurer(const void *tampon);

#endif
