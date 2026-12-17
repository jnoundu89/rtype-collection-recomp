/*
 * irem-m92 : l'état de la carte M92 dans un tampon, sans aucun pointeur : de quoi le sauver en mémoire (le frontal, les états
 * rapides et le rembobinage) et sur disque (les sections de l'état d'une partie). Même rôle que irem-m72/include/irem/etat.h.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * L'état de la carte, ce sont ses mémoires vives (VRAM, RAM, sprites, palette, RAM du son), les registres de la vidéo, du GA20 et
 * des verrous, les entrées, l'uPD71059, l'ordonnanceur (temps, minuteurs et files) et l'anneau des échantillons du GA20 que le
 * haut-parleur n'a pas encore mêlés. Pas les ROM (la mise sous tension les remet), ni les pointeurs vers les cœurs, la puce du
 * son et les écoutes (le jeu les branche lui-même, et un état relu garde ceux de son processus).
 */
#ifndef IREM_M92_ETAT_H
#define IREM_M92_ETAT_H

#include "irem/m92.h"

#ifdef __cplusplus
extern "C" {
#endif

/* La taille du tampon, pour un anneau du GA20 gardé depuis l'échantillon 'depuis' (les précédents ont déjà été mêlés) */
size_t m92_etat_carte_taille(const m92_carte *carte, uint64_t depuis);
void m92_etat_carte_ecrire(const m92_carte *carte, uint64_t depuis, void *tampon);
/* La taille d'un tampon écrit par m92_etat_carte_ecrire, d'après son entête */
size_t m92_etat_carte_taille_de(const void *tampon);
/* Relit un état écrit par m92_etat_carte_ecrire ('taille' : celle du tampon) ; rend 0, ou -1 (taille fausse) */
int m92_etat_carte_lire(m92_carte *carte, const void *tampon, size_t taille);
/* Un nombre qui change avec la disposition de l'état (tailles et positions) : le jeu le met dans la section « dispos » */
uint32_t m92_etat_disposition(void);

#ifdef __cplusplus
}
#endif

#endif
