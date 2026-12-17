/*
 * frontal : la sortie du son. Le flot natif de la borne (mono, à sa fréquence) est rééchantillonné vers la carte son,
 * avec un pas réglable à chaque trame : 1 en 55 Hz d'origine, 60 / 55,0176 en 60 Hz (le son suit le jeu), et la
 * petite correction qui garde la file à sa latence quand l'image est calée sur l'écran.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Filtre : sinus cardinal fenêtré (Kaiser, bêta 8), 32 points, 512 phases interpolées, coupure à 0,45 fois la plus
 * basse des deux fréquences. Le passage en 16 bits se fait vers zéro, comme MAME.
 */
#ifndef FRONTAL_SON_H
#define FRONTAL_SON_H

#include <stddef.h>
#include <stdint.h>

/* Prépare le filtre ; vide les files. */
void son_sortie_preparer(uint32_t frequence_entree, uint32_t frequence_sortie);
/* Le flot natif de la trame */
void son_sortie_ajouter(const float *echantillons, size_t n);
/* Produit toutes les sorties possibles, au pas donné (échantillons d'entrée par échantillon de sortie, multiplié par
 * frequence_sortie / frequence_entree : 1,0 = vitesse de la borne) et au volume donné (0 à 1). */
void son_sortie_produire(double vitesse, float volume);
/* Les paires stéréo prêtes ; rend le nombre copié */
size_t son_sortie_prendre(int16_t *stereo, size_t paires_max);
void son_sortie_vider(void);

#endif
