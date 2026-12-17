/*
 * irem-m92 : le haut-parleur de la carte M92 (phase L4b d'ArcRecomp), en C99 sans dépendance : les deux sorties du YM2151 et le GA20,
 * mêlés comme MAME 0.289 les mêle, en mono, à la fréquence du YM2151.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Ce que fait MAME (irem/m92.cpp, devices/sound/iremga20.cpp, emu/sound.cpp, emu/resampler.cpp, lus et décrits ici, aucune ligne
 * reprise ; même mécanique que irem-m72/include/irem/son.h, dont ce module est la suite) :
 * - un seul haut-parleur « mono » (front_center) : le YM2151 y envoie ses deux sorties à 0,40, le GA20 ses deux sorties à 1,0, dans
 *   cet ordre ; avec -samplerate 55930 (celle du YM2151) le YM2151 n'est pas rééchantillonné ;
 * - le GA20 est un flot de 894 886 Hz (3 579 545 / 4) ; chaque échantillon vaut sampleout / (32 768 × 4) sur ses deux sorties, sampleout
 *   étant la somme, voix par voix, de (octet - 0x80) × volume (src/carte.c, m92_ga20_mettre_a_jour : ga20_anneau) ;
 * - il passe par le rééchantillonneur « lofi » de MAME (le défaut) : moyenne de 17 échantillons du GA20 (1 + 894 886 / 55 930), groupes
 *   alignés sur les multiples de 17, puis interpolation cubique entre quatre groupes par deux tables de 4 097 coefficients, avec 4
 *   groupes de retard. La phase est recalculée exactement au début de chaque mise à jour du haut-parleur (toutes les 20 ms : à la
 *   k-ième, le haut-parleur a produit floor(k × 55 930 / 50) + 1 échantillons), puis avancée d'un pas entier ;
 * - -wavwrite écrit (int)(échantillon × 32768), borné à -32768..32767 (m92_son_16bits).
 *
 * La synthèse du YM2151 n'est pas ici : l'hôte la fait et donne ses échantillons. Utilisation :
 *   m92_son_initialiser(&son);
 *   à chaque mise à jour du son (m92_puce_son.mise_a_jour), après avoir produit le YM2151 et le GA20 (m92_ga20_mettre_a_jour) jusqu'au
 *   temps présent : m92_son_produire(&son, &carte, ym, n, sortie), les n échantillons que l'hôte a produits depuis la précédente.
 */
#ifndef IREM_M92_SON_H
#define IREM_M92_SON_H

#include "irem/m92.h"

#ifdef __cplusplus
extern "C" {
#endif

#define M92_SON_FREQUENCE 55930u          /* le haut-parleur : celle du YM2151 */
#define M92_SON_FREQUENCE_GA20 894886u    /* le flot du GA20 : 3 579 545 / 4 */
#define M92_SON_GROUPE 17u                /* 1 + 894 886 / 55 930 */
#define M92_SON_GROUPES 512u              /* groupes gardés (il en faut quelques-uns en arrière) */

typedef struct m92_son {
	float groupes[M92_SON_GROUPES];
	int64_t groupes_calcules;             /* le prochain groupe à calculer */
	uint64_t produits;                    /* échantillons du haut-parleur produits */
	uint64_t mise_a_jour;                 /* numéro de la mise à jour de MAME en cours (la première : 1) */
	uint64_t fin_mise_a_jour;             /* le premier échantillon de la suivante */
	uint32_t phase;
	int64_t groupe_suivant;
	float s0, s1, s2, s3;
} m92_son;

void m92_son_initialiser(m92_son *son);
/* Produit les n échantillons suivants du haut-parleur. 'ym' : les deux sorties du YM2151 pour ces échantillons (2 × n entiers de ymfm,
 * gauche puis droite) ; 'sortie' : n échantillons mono flottants, comme le flot de MAME (de -1 à 1 environ). Le GA20 de la carte doit
 * avoir été mis à jour jusqu'au temps présent. */
void m92_son_produire(m92_son *son, const m92_carte *carte, const int32_t *ym, size_t n, float *sortie);
/* Comme m92_son_produire, et le même flot avec un gain par puce (gain_ym, gain_ga20 : linéaires, 1 pour la borne) dans
 * 'regle' ; avec les deux gains à 1, 'regle' est égal à 'sortie' à l'octet près. */
void m92_son_produire_regle(m92_son *son, const m92_carte *carte, const int32_t *ym, size_t n, float *sortie, float *regle,
	float gain_ym, float gain_ga20);
/* Un échantillon comme -wavwrite l'écrit : (int)(x × 32768), borné. */
int16_t m92_son_16bits(float x);

#ifdef __cplusplus
}
#endif

#endif
