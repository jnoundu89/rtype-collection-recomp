/*
 * irem-m72 : la partie du YM2151 qui compte pour le temps (minuteurs, état, IRQ), en C99.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Phase P5a d'ArcRecomp. Vu de la carte, elle fait ce que fait le YM2151 de ymfm (Aaron Giles, BSD-3-Clause ;
 * la copie de MAME 0.289 : ymfm_opm.cpp, ymfm_fm.ipp), lu et décrit ici sans qu'aucune ligne n'en soit reprise :
 * - le registre d'adresse, et les registres 0x10 et 0x11 (minuteur A, 10 bits), 0x12 (minuteur B, 8 bits),
 *   0x14 (mode : chargement des minuteurs, bits 0 et 1 ; autorisation de leurs drapeaux, bits 2 et 3 ; remise à
 *   zéro des drapeaux, bits 4 et 5) ;
 * - l'écriture du registre de mode passe par une synchronisation de la carte (m72_ym_synchro_mode), et prend
 *   effet dans le minuteur à délai nul qui la suit (m72_puce_son.mode) ;
 * - un minuteur chargé compte (1024 - A) × 64 périodes de l'horloge (A), ou 16 × (256 - B) × 64 périodes moins
 *   (échantillons produits & 15) × 64 au premier tour (B) ; il se recharge seul à chaque échéance, et lève son
 *   drapeau si son autorisation est mise ;
 * - l'octet d'état (port 1) : les deux drapeaux, et le bit 7 « occupé » pendant 64 périodes après chaque écriture
 *   de donnée ; le port 0 lit 0xFF ;
 * - la sortie IRQ suit (drapeaux & 3) != 0, vérifiée par une synchronisation de la carte quand un processeur
 *   exécute, tout de suite sinon ;
 * - les échantillons produits (le compteur du minuteur B) avancent comme le flot du son de MAME : jusqu'à
 *   l'échantillon de maintenant compris, avant chaque accès et à chaque mise à jour périodique (55 930 par seconde).
 * Pas de synthèse du son : elle viendra en P7.
 */
#ifndef IREM_YM2151_H
#define IREM_YM2151_H

#include "irem/famille.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef IREM_M92
#define M92_YM_ECHANTILLONS_PAR_SECONDE (M92_HORLOGE_YM2151 / 64u)
#define YM_ECHANTILLONS_PAR_SECONDE M92_YM_ECHANTILLONS_PAR_SECONDE
#else
#define M72_YM_ECHANTILLONS_PAR_SECONDE (M72_HORLOGE_YM2151 / 64u)
#define YM_ECHANTILLONS_PAR_SECONDE M72_YM_ECHANTILLONS_PAR_SECONDE
#endif

typedef struct IREM_FAMILLE(ym2151) {
	IREM_FAMILLE(carte) *carte;
	uint8_t adresse;
	uint8_t registres[256];
	uint8_t etat;                 /* bit 0 : minuteur A ; bit 1 : minuteur B */
	uint8_t irq;
	uint8_t en_marche[2];
	uint64_t echantillons;        /* échantillons produits depuis la mise en route */
	/* Observateur facultatif (journal du banc) : « minuteur » (numéro), « mode » (donnée), « irq » (état) */
	void (*journal)(void *contexte, const char *quoi, unsigned valeur);
	void *contexte_journal;
} IREM_FAMILLE(ym2151);

/* Mise en route : tout à zéro, rien n'est encore demandé à la carte. */
void IREM_FAMILLE(ym2151_initialiser)(IREM_FAMILLE(ym2151) *ym, IREM_FAMILLE(carte) *carte);
/* Remise à zéro (reset de ymfm), une fois la puce branchée sur la carte : état à zéro (et vérification des
 * interruptions), registres à zéro (0x20-0x27 à 0xC0), puis l'écriture de 0 au registre de mode, par la
 * synchronisation de la carte. */
void IREM_FAMILLE(ym2151_reinitialiser)(IREM_FAMILLE(ym2151) *ym);
/* L'interface que la carte attend (m72_brancher_son) */
IREM_FAMILLE(puce_son) IREM_FAMILLE(ym2151_puce)(IREM_FAMILLE(ym2151) *ym);

#ifdef __cplusplus
}
#endif

#endif
