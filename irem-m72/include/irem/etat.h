/*
 * irem-m72 : l'état de la carte en octets, sans aucun pointeur (lot F2 du frontal d'ArcRecomp : sauvegarde sur disque,
 * rembobinage).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Chaque pièce s'écrit en un bloc d'octets de taille fixe, et se relit dans une pièce déjà branchée par l'hôte : ce
 * que l'hôte a branché (processeurs, MCU, puce du son, écoutes, écran, bus du Z80 et du MCU, journal du YM2151) et ce
 * qui vient des ROM (le programme, les voix de la M84 et d'Image Fight, la ROM interne du MCU) restent ceux de la
 * pièce qui relit ; tout le reste vient du bloc. Les pointeurs vers les tables du code (la table du préfixe du Z80)
 * sont refaits.
 *
 * Les blocs sont les octets des structures, dans la disposition de la machine qui les écrit (petit-boutiste, les
 * tailles et alignements de x86-64, Linux comme Windows). m72_etat_disposition() résume cette disposition : un état
 * écrit sous une autre disposition (une structure qui a changé) est refusé par l'hôte, jamais relu de travers.
 */
#ifndef IREM_ETAT_H
#define IREM_ETAT_H

#include "irem/m72.h"
#include "irem/mcs51.h"
#include "irem/ym2151.h"
#include "irem/z80.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Une empreinte des tailles des structures et de la place des champs que ces fonctions sautent */
uint32_t m72_etat_disposition(void);

/* La carte : mémoires (hors ROM, voix et ROM du MCU), registres, PIC, ordonnanceur et temps, entrées, son de la
 * carte. Relire dans une carte d'un autre modèle est refusé (rend -1). */
size_t m72_etat_carte_taille(void);
void m72_etat_carte_ecrire(const m72_carte *carte, uint8_t *sortie);
int m72_etat_carte_lire(m72_carte *carte, const uint8_t *octets);

/* Le Z80 (sans son bus) */
size_t m72_etat_z80_taille(void);
void m72_etat_z80_ecrire(const z80 *z, uint8_t *sortie);
void m72_etat_z80_lire(z80 *z, const uint8_t *octets);

/* Le temps du YM2151 (sans sa carte ni son journal) */
size_t m72_etat_ym2151_taille(void);
void m72_etat_ym2151_ecrire(const m72_ym2151 *ym, uint8_t *sortie);
void m72_etat_ym2151_lire(m72_ym2151 *ym, const uint8_t *octets);

/* Le MCU d'Image Fight (I3), sans son bus */
size_t m72_etat_mcs51_taille(void);
void m72_etat_mcs51_ecrire(const mcs51 *m, uint8_t *sortie);
void m72_etat_mcs51_lire(mcs51 *m, const uint8_t *octets);

#ifdef __cplusplus
}
#endif

#endif
