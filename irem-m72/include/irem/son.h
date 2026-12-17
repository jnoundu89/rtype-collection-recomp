/*
 * irem-m72 : le haut-parleur des cartes M72 et M84 (phase R2c d'ArcRecomp), en C99 sans dépendance : les deux sorties
 * du YM2151 et, sur la M84 et la M72 avec un i8751 (I5), le DAC des voix, mêlés comme MAME 0.289 les mêle, en mono, à
 * la fréquence du YM2151.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Ce que fait MAME (irem/m72.cpp m72_audio_chips, devices/sound/dac.cpp et dac.h, emu/sound.cpp, emu/resampler.cpp,
 * lus et décrits ici, aucune ligne reprise) :
 * - le haut-parleur est un flot à la fréquence de la machine. Avec -samplerate 55930, celle du YM2151
 *   (3 579 545 / 64 arrondie en bas), le YM2151 n'est pas rééchantillonné : P7 l'a mesuré, échantillon par
 *   échantillon ;
 * - chaque échantillon du haut-parleur est une somme en flottant, dans l'ordre des routes : 0, plus la sortie 0 du
 *   YM2151 × 0,33, plus sa sortie 1 × 0,33, plus le DAC rééchantillonné × 0,33 (la sortie du YM2151 est l'entier
 *   de ymfm / 32768) ;
 * - le DAC (DAC_8BIT_R2R, non signé) donne -1 + 2 × valeur / 256, soit -1 avant la première écriture. Son flot tourne
 *   à 48 000 × 32 = 1 536 000 Hz. Une écriture au temps t vaut à partir de l'échantillon floor(t × 1 536 000) + 1 ;
 * - le DAC passe par le rééchantillonneur « lofi » de MAME (le défaut) : moyenne de 28 échantillons du DAC
 *   (1 + 1 536 000 / 55 930), groupes alignés sur les multiples de 28, puis interpolation cubique entre quatre groupes
 *   par deux tables de 4 097 coefficients, avec 4 groupes de retard. La phase est recalculée exactement au début de
 *   chaque mise à jour du haut-parleur, puis avancée d'un pas entier : le résultat dépend donc du découpage, que MAME
 *   fait toutes les 20 ms (le minuteur de mise à jour du son : à la k-ième, le haut-parleur a produit
 *   floor(k × 55 930 / 50) + 1 échantillons). Ce module refait ce découpage lui-même ;
 * - les flots ne sont mis à jour qu'à leurs accès (une écriture au DAC, un accès au YM2151 : jusqu'à l'échantillon du
 *   temps présent compris) et à chaque mise à jour du son, toutes les 20 ms. Mais le Z80 peut avoir jusqu'à un cycle
 *   de retard sur le temps de la machine quand celle-ci passe la mise à jour (l'ordonnanceur ne le fait pas tourner
 *   pour moins d'un cycle) : une écriture qui suit la mise à jour avec un instant antérieur ne vaut alors qu'après
 *   les échantillons déjà produits. Le frontal doit donc, à chaque mise à jour (m72_puce_son.mise_a_jour de la carte),
 *   produire le YM2151 jusqu'au temps présent et appeler m72_son_mise_a_jour (mesuré : sur la démo de R-Type II, une
 *   écriture au YM2151 139 ns avant la mise à jour de 142,3 s vaut un échantillon plus tard dans MAME) ;
 * - -wavwrite écrit (int)(échantillon × 32768), borné à -32768..32767 (m72_son_16bits).
 *
 * La synthèse du YM2151 n'est pas ici : le frontal la fait (ymfm) et donne ses échantillons. Utilisation :
 *   m72_son_initialiser(&son, carte.modele);
 *   à chaque écriture au DAC (M84 : port 0x82 du Z80, l'écoute port_z80 de la carte ; M72 avec un i8751 : port 1 du
 *   MCU, l'écoute mcu de la carte à l'adresse 0x90, au temps local du MCU) :
 *     m72_son_dac(&son, m72_maintenant(&carte), donnee);
 *   à chaque mise à jour du son (m72_puce_son.mise_a_jour, toutes les 20 ms), après avoir produit le YM2151 jusqu'à
 *   m72_son_echantillons(m72_maintenant(&carte)) :
 *     m72_son_mise_a_jour(&son, m72_maintenant(&carte));
 *   quand le frontal a produit les échantillons du YM2151 jusqu'au temps présent (au plus floor(t × 55 930) + 1) :
 *     m72_son_produire(&son, ym, n, sortie);
 */
#ifndef IREM_SON_H
#define IREM_SON_H

#include "irem/m72.h"

#ifdef __cplusplus
extern "C" {
#endif

#define M72_SON_FREQUENCE 55930u          /* le haut-parleur : celle du YM2151 */
#define M72_SON_FREQUENCE_DAC 1536000u    /* le flot du DAC : 48 000 × 32 */
#define M72_SON_GROUPE 28u                /* 1 + 1 536 000 / 55 930 */
#define M72_SON_GROUPES 512u              /* groupes gardés (il en faut quelques-uns en arrière) */
#define M72_SON_ECRITURES 16384u          /* écritures au DAC en attente */

typedef struct m72_son {
	int dac;                              /* 1 : la carte a un DAC des voix (M84, M72 avec un i8751) */
	/* écritures au DAC pas encore consommées : premier échantillon du DAC où la valeur vaut, valeur */
	uint64_t ecriture_debut[M72_SON_ECRITURES];
	uint8_t ecriture_valeur[M72_SON_ECRITURES];
	uint32_t ecriture_tete, ecriture_n;
	float dac_valeur;                     /* la sortie du DAC en cours (-1 avant la première écriture) */
	uint64_t dac_prochain;                /* le prochain échantillon du DAC à compter */
	uint64_t dac_mis_a_jour;              /* échantillons du DAC déjà produits par MAME (accès et mises à jour) */
	/* moyennes des groupes de 28 échantillons du DAC, en anneau */
	float groupes[M72_SON_GROUPES];
	int64_t groupes_calcules;             /* le prochain groupe à calculer */
	/* le rééchantillonneur, dans la mise à jour en cours */
	uint64_t produits;                    /* échantillons du haut-parleur produits */
	uint64_t mise_a_jour;                 /* numéro de la mise à jour de MAME en cours (la première : 1) */
	uint64_t fin_mise_a_jour;             /* le premier échantillon de la suivante */
	uint32_t phase;
	int64_t groupe_suivant;
	float s0, s1, s2, s3;
	/* mesures */
	uint64_t ecritures_dac, ecritures_en_retard, ecritures_perdues;
} m72_son;

void m72_son_initialiser(m72_son *son, int modele);
/* Une écriture au DAC au temps t (m72_maintenant de la carte, pendant l'écriture du Z80). */
void m72_son_dac(m72_son *son, m72_temps t, uint8_t valeur);
/* Une mise à jour du son de MAME au temps t (toutes les 20 ms) : les flots sont produits jusqu'au temps présent. */
void m72_son_mise_a_jour(m72_son *son, m72_temps t);
/* Le nombre d'échantillons du haut-parleur que MAME a produits quand il met son flot à jour au temps t :
 * floor(t × 55 930) + 1, 0 au temps 0 (le même calcul que src/ym2151.c). */
uint64_t m72_son_echantillons(m72_temps t);
/* Produit les n échantillons suivants du haut-parleur. 'ym' : les deux sorties du YM2151 pour ces échantillons
 * (2 × n entiers de ymfm, gauche puis droite) ; 'sortie' : n échantillons mono flottants, comme le flot de MAME
 * (de -1 à 1 environ). Les écritures au DAC jusqu'au temps du dernier échantillon doivent être données avant. */
void m72_son_produire(m72_son *son, const int32_t *ym, size_t n, float *sortie);
/* Un échantillon comme -wavwrite l'écrit : (int)(x × 32768), borné. */
int16_t m72_son_16bits(float x);

#ifdef __cplusplus
}
#endif

#endif
