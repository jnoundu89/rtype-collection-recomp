/*
 * irem-m72/port : la synthèse du YM2151 par ymfm (Aaron Giles, BSD-3-Clause), et rien d'autre (venue de
 * rtype/ports/sdl, dettes de code, 2026-12-14 ; notre propre synthèse la remplacera, chantier S).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le temps de la puce (minuteurs, état, IRQ) reste à irem-m72 (src/ym2151.c), qui est vérifié contre MAME : ymfm ne
 * reçoit que les écritures du Z80, et produit les échantillons à 3 579 545 / 64 Hz quand on les lui demande. Ses
 * minuteurs, son état « occupé » et son IRQ ne sont branchés sur rien (l'interface par défaut de ymfm). Les jeux ne
 * mettent jamais le mode CSM (bit 7 du registre 0x14), le seul endroit où un minuteur toucherait le son.
 */
#ifndef IREM_PORT_SYNTHESE_H
#define IREM_PORT_SYNTHESE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Remet la puce à zéro (reset de ymfm) et le compte d'échantillons à 0 */
void synthese_reinitialiser(void);
/* Une écriture du Z80 (decalage 0 : adresse, 1 : donnée) */
void synthese_ecrire(uint32_t decalage, uint8_t donnee);
/* Produit 'n' échantillons : les deux sorties de la puce (gauche, droite), entières, à la suite dans 'sortie' */
void synthese_generer(int32_t *sortie, size_t n);
/* La fréquence de la puce, en échantillons par seconde (sample_rate de ymfm : l'horloge / 64, arrondie en bas) */
uint32_t synthese_frequence(uint32_t horloge);
/* L'état de la puce, pour la sauvegarde en mémoire (dans le même processus) */
size_t synthese_etat_taille(void);
void synthese_etat_sauver(void *tampon);
void synthese_etat_restaurer(const void *tampon, size_t taille);
/* L'état de la puce pour le disque (lot F2 du frontal) : celui de save_restore de ymfm, petit-boutiste et sans
 * pointeur, plus les trois champs qu'il oublie. 'tampon' nul : rend seulement la taille. Le chargement recalcule les
 * caches des opérateurs depuis les registres, sans rien d'autre. Rend 0, ou -1 si la taille ne va pas. */
size_t synthese_disque_ecrire(uint8_t *tampon, size_t taille);
int synthese_disque_lire(const uint8_t *octets, size_t taille);
/* Le nom de la section de l'état sur disque, et l'ancienne section « ymfm » (état de save_restore de ymfm) que les
 * sauvegardes d'avant notre synthèse portent : sa taille, et sa lecture (0, ou -1 si la taille ne va pas). Avec ymfm,
 * la section est « ymfm » et l'ancienne est la même. */
const char *synthese_disque_section(void);
size_t synthese_disque_taille_ancienne(void);
int synthese_disque_lire_ancienne(const uint8_t *octets, size_t taille);

#ifdef __cplusplus
}
#endif

#endif
