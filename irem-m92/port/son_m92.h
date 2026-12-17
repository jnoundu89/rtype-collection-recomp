/*
 * irem-m92/port : le son de la borne M92 pour le frontal. Le YM2151 a son temps dans irem-m92/src/ym2151.c (minuteurs,
 * état, IRQ) et sa synthèse dans la nôtre (irem-m72/src/ym2151_fm.c) ; le GA20 est celui de la carte (src/carte.c) ;
 * irem-m92/src/son.c les mêle comme le haut-parleur mono de MAME. Aucun code de ymfm. Le flot natif (55 930 Hz, mono) est
 * celui que le banc de référence (m92ref) écrit en WAV, à l'échantillon près.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef IREM_PORT_SON_M92_H
#define IREM_PORT_SON_M92_H

#include "frontal/etat.h"
#include "frontal/machine.h"
#include "irem/m92.h"

#include <stdio.h>

/* La mise sous tension : branche la puce sur la carte (m92_carte.ym) et remet tout à zéro */
void son_m92_brancher(m92_carte *carte);
/* Les échantillons produits depuis le dernier appel (de -1 à 1, 55 930 par seconde) */
size_t son_m92_prendre(float *echantillons, size_t max);
/* Les gains linéaires du frontal (réglages « Musique » et « Voix et bruitages » ; 1 : la borne), pour le seul flot de
 * son_m92_prendre : ni le WAV natif, ni l'état ne les voient */
void son_m92_gains(float ym2151, float ga20);
/* Les échantillons mêlés par le haut-parleur depuis la mise sous tension */
uint64_t son_m92_produits(void);
/* Produit tout ce qui reste jusqu'au temps présent, comme une mise à jour du son de MAME (fin d'un rejeu) */
void son_m92_vider(void);
/* (rejeu) Un WAV natif (mono, 16 bits, 55 930 Hz), fermé et complété par son_m92_fermer_wav */
void son_m92_wav(FILE *wav);
void son_m92_fermer_wav(void);
/* (commande) Ecrit une commande droit dans le verrou du son, comme le OUT du V33 (jukebox) */
void son_m92_commande(uint8_t commande);

/* Le premier échantillon du GA20 que le haut-parleur n'a pas encore mêlé (l'état de la carte ne garde que l'anneau d'ici) */
uint64_t son_m92_debut_anneau(void);

size_t son_m92_etat_taille(void);
void son_m92_etat_sauver(void *tampon);
void son_m92_etat_restaurer(const void *tampon);
uint32_t son_m92_disposition(void);
void son_m92_disque_ecrire(frontal_sections *s);
int son_m92_disque_lire(const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur);
/* (debug) Ce que joue chaque voix du YM2151 ; rend combien */
int son_m92_voix(struct frontal_voix *v, int max);

#endif
