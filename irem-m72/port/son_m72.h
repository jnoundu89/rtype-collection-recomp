/*
 * irem-m72/port : le son de la borne, commun aux jeux de la famille (venu de rtype/ports/sdl/son_borne.c et
 * rtype2/ports/sdl/son_rtype2.c, dettes de code, 2026-12-14). Le Z80 et le YM2151 d'irem-m72 (le temps), ymfm (la
 * synthèse, synthese.cpp), le mélange de MAME ; le flot natif, à 55 930 Hz, est donné au frontal (frontal/son.h), qui
 * le rééchantillonne vers la carte son.
 *
 * Placement des écritures. MAME met à jour le flot du YM2151 avant chaque accès du Z80 à la puce : les échantillons
 * jusqu'à celui du temps présent compris (l'indice floor(t × f), f = 3 579 545 / 64 arrondi en bas = 55 930 Hz), puis
 * l'écriture est faite. Ici de même : à chaque écriture, ymfm produit d'abord les échantillons qui manquent jusqu'à
 * cet indice, puis reçoit l'écriture. Une écriture au temps t agit donc à partir de l'échantillon floor(t × f) + 1,
 * comme dans MAME. Le reste du flot est produit à chaque mise à jour du son (20 ms) et à chaque début de VBLANK.
 *
 * Deux mélanges, choisis par le jeu (jeu_m72.h, haut_parleur), chacun égal à MAME à l'échantillon près :
 *   - direct (R-Type, la M72 sans voix) : les deux sorties du YM2151 vers le haut-parleur mono, gain 0,33 chacune,
 *     m = 0,33 × g / 32768 + 0,33 × d / 32768 en flottant comme MAME, à mesure que le YM2151 produit ;
 *   - haut-parleur (R-Type II et sa M84, Image Fight et son 8751) : le haut-parleur de MAME d'irem-m72 (irem/son.h,
 *     R2c), le YM2151 et le DAC des voix, rééchantillonnés et mêlés à chaque début de VBLANK. Le DAC est écrit par le
 *     port 0x82 du Z80 sur la M84, ou par son_m72_dac (le port 1 du 8751 d'Image Fight).
 * Les sections de leur état sur disque sont celles que chacun des deux jeux écrivait avant la mise en commun : les
 * sauvegardes déjà faites restent lisibles.
 */
#ifndef IREM_PORT_SON_M72_H
#define IREM_PORT_SON_M72_H

#include "irem/m72.h"

#include "frontal/etat.h"
#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* Branche le Z80, le YM2151 (et le DAC) sur la carte, après m72_initialiser ou m72_initialiser_modele, et remet la
 * synthèse à zéro. 'haut_parleur' : 0, le mélange direct ; 1, le haut-parleur de MAME. */
void son_m72_brancher(m72_carte *carte, int haut_parleur);
/* Début de VBLANK : le flot natif jusqu'au temps présent. */
void son_m72_fin_trame(void);
/* Le flot produit et pas encore pris (mono, de -1 à 1 environ), les gains par puce appliqués ; rend le nombre copié */
size_t son_m72_prendre(float *echantillons, size_t max);
/* (haut-parleur seulement) Les gains par puce (linéaires, 1 : la borne) du flot rendu par son_m72_prendre : le YM2151
 * (musique et ses bruitages) et le DAC (voix et bruitages échantillonnés). Le flot natif (son_m72_wav_natif), égal à
 * MAME, et l'état n'en dépendent pas. Avec les deux à 1, son_m72_prendre rend le flot natif à l'octet près. */
void son_m72_gains(float ym2151, float voix);
/* (haut-parleur seulement) Le DAC écrit par un autre que le Z80 (le port 1 du 8751), daté au temps présent de la
 * carte */
void son_m72_dac(uint8_t valeur);
uint64_t son_m72_produits(void);

/* Pour les mesures (mode rejeu) : le flot natif en WAV mono 16 bits à 55 930 Hz, écrit comme -wavwrite de MAME (tronqué
 * vers zéro, mesuré) ; et le journal des écritures au YM2151 :
 *   - mélange direct (son_m72_journal_ym) : « VBLANK INDICE PORT DONNÉE », l'indice de l'échantillon à partir duquel
 *     elle agit, en hexadécimal ;
 *   - haut-parleur (son_m72_journal) : chaque écriture au DAC et au YM2151 avec son instant (« secondes attosecondes
 *     VBLANK valeur » pour le DAC, « ... ymP donnée » pour le YM2151, comme R2C_JOURNAL_DAC du banc). */
void son_m72_wav_natif(FILE *wav);
void son_m72_journal_ym(FILE *journal);
void son_m72_journal(FILE *journal);
void son_m72_fermer(void);
/* (debug) Ce que joue chaque voix : les huit du YM2151, puis le DAC s'il y en a un ; rend combien */
int son_m72_voix(struct frontal_voix *v, int max);
void son_entete_wav(FILE *f, uint32_t frequence, int canaux, uint32_t octets_donnees);

/* L'état du son, pour la sauvegarde en mémoire (Z80, partie temps du YM2151, synthèse, comptes d'échantillons ; le
 * haut-parleur et les échantillons du YM2151 pas encore mêlés) */
size_t son_m72_etat_taille(void);
void son_m72_etat_sauver(void *tampon);
void son_m72_etat_restaurer(const void *tampon);
/* Le même pour le disque : sans pointeur, par les fonctions d'irem-m72 (irem/etat.h) et de la synthèse */
void son_m72_disque_ecrire(frontal_sections *s);
int son_m72_disque_lire(const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur);
/* Ce qui change la disposition des sections du son (le haut-parleur est écrit tel quel ; 0 pour le mélange direct) */
uint32_t son_m72_disposition(void);

#endif
