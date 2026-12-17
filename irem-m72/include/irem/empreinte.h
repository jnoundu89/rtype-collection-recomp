/*
 * irem-m72 : l'empreinte de l'état de la carte, calculée exactement comme l'oracle MAME de la phase P1
 * (arcrecomp/irem/reference/mame/oracle_m72.lua et LISEZMOI.md), pour comparer trame par trame.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * - FNV-1a sur 64 bits : par blocs de 64 octets, lus comme 8 mots de 8 octets petit-boutistes (h = (h ^ mot) ×
 *   premier) ; les octets qui restent (moins de 64) un par un.
 * - Zones : les octets lus sur le bus, avec les effets de lecture de la carte (palettes | 0xFFE0).
 * - Registres : « %04x » de chaque registre, séparés par des virgules (le texte vient du processeur).
 * - Ports : « PP=VVVV » pour chaque port écrit depuis le début (adresse paire du mot, valeur & masque du dernier
 *   accès), séparés par des virgules, puis « ;dma=N », N le nombre d'écritures du mot du port DMA depuis
 *   l'empreinte précédente. Le mot du port du son n'entre pas dans cette liste : chaque écriture ajoute « %02x » de
 *   son octet bas aux commandes de la trame.
 * - Son : (FNV(commandes jointes par des virgules) ^ h_ym) × premier, où h_ym part de la base et enchaîne chaque
 *   écriture du Z80 aux ports 0x00-0x01 (le YM2151) depuis l'empreinte précédente : h_ym = (h_ym ^ (port × 256 +
 *   donnée)) × premier.
 * - Total : base ; pour chaque zone (total ^ h) × premier ; puis registres, ports, son de la même façon.
 *
 * La M84 (P8, m72_empreinte_m84) : une zone peut être lue dans l'espace du Z80 (sa RAM) ; il n'y a pas de port DMA :
 * le DMA est l'écriture en 0xBC000 qui touche l'octet bas, et la ligne raster écrite en 0xB0000 est notée après les
 * ports, « b0000=VVVV » ; une colonne « dac » suit « son » : h = (h ^ (port × 256 + donnée)) × premier sur chaque
 * écriture du Z80 aux ports 0x80-0x82 depuis l'empreinte précédente, puis total = (total ^ h_dac) × premier.
 *
 * La M72 avec un i8751 (I3, m72_empreinte_8751), comme l'oracle avec registres_mcu, dac_mcu et port_son2 : une zone
 * peut être lue dans la RAM interne du MCU (espace 2) ; les écritures du V30 au port 0xC0 vont dans les commandes,
 * « s2=VV » ; la colonne « dac » enchaîne les écritures du Z80 au port 0x82, et celles du MCU à l'adresse de la voix
 * (0x0000, 0x0001) et au DAC (0x90), dans l'ordre où elles arrivent ; une colonne « mcu » suit « dac » : la FNV du
 * texte des registres du MCU (registres_mcu, posé par l'appelant avant chaque prise).
 */
#ifndef IREM_EMPREINTE_H
#define IREM_EMPREINTE_H

#include "irem/m72.h"

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define M72_FNV_BASE 0xcbf29ce484222325ull
#define M72_FNV_PREMIER 0x100000001b3ull

uint64_t m72_fnv(const void *donnees, size_t taille, uint64_t h);

typedef struct m72_zone {
	const char *nom;
	uint32_t debut, fin;            /* fin comprise */
	int espace;                     /* 0 : le bus du V30 ; 1 : l'espace du Z80 (M84) ; 2 : la RAM interne du MCU (I3) */
} m72_zone;

typedef struct m72_temoin {
	const char *nom;
	uint32_t adresse;
} m72_temoin;

/* Les zones de R-Type et de R-Type II (profils des jeux, tools/game_profile.py) */
extern const m72_zone M72_ZONES_RTYPE[7];
extern const m72_zone M72_ZONES_RTYPE2[7];
extern const m72_zone M72_ZONES_IMGFIGHT[9];

typedef struct m72_empreinte {
	const m72_zone *zones;
	int n_zones;
	const m72_temoin *temoins;
	int n_temoins;
	uint32_t port_son, port_dma;
	/* M84 : les registres de la carte en mémoire, et le DAC (0 : sans) */
	uint32_t dma_memoire, controle_memoire;
	int dac;
	int controle_ecrit;
	uint16_t controle_valeur;
	uint64_t dac_h;

	/* accumulé entre deux empreintes, comme les écoutes de l'oracle */
	uint8_t port_ecrit[256];
	uint16_t port_valeur[256];
	uint32_t dma;
	char *commandes;
	size_t long_commandes, capacite_commandes;
	uint64_t ym_h;
	uint32_t interruptions;

	/* la dernière empreinte prise */
	uint64_t total;
	uint64_t h_zones[16];
	uint64_t h_registres, h_ports, h_son, h_dac;
	/* I3 : le second verrou (0x100 : aucun), les ports du Z80 qui vont dans « dac », la colonne « mcu » */
	uint32_t port_son2;
	uint32_t dac_debut, dac_fin;
	int mcu;
	const char *registres_mcu;
	uint64_t h_mcu;
} m72_empreinte;

void m72_empreinte_initialiser(m72_empreinte *e, const m72_zone *zones, int n_zones, const m72_temoin *temoins,
	int n_temoins);
void m72_empreinte_liberer(m72_empreinte *e);
/* La M84 de R-Type II : pas de port DMA, DMA et ligne raster en mémoire, colonne « dac » */
void m72_empreinte_m84(m72_empreinte *e);
/* La M72 avec un i8751 (Image Fight) : second verrou, « dac » sur le port 0x82 du Z80 et le MCU, colonne « mcu » */
void m72_empreinte_8751(m72_empreinte *e);
/* L'écoute des écritures du MCU (m72_ecoutes.mcu) : adresse de la voix et DAC, dans la colonne « dac » */
void m72_empreinte_mcu(m72_empreinte *e, uint32_t adresse, uint8_t donnee);
/* L'écoute des écritures de ports (m72_ecoutes.port) */
void m72_empreinte_port(m72_empreinte *e, uint32_t mot, uint16_t donnee, uint16_t masque);
/* L'écoute des écritures du Z80 sur ses ports (m72_ecoutes.port_z80) : celles du YM2151, et du DAC sur la M84 */
void m72_empreinte_ym(m72_empreinte *e, uint32_t port, uint8_t donnee);
/* Le texte des ports tel qu'il est haché (« 02=0010,06=016f;dma=1 ») ; rend sa longueur */
size_t m72_empreinte_texte_ports(const m72_empreinte *e, char *texte, size_t taille);
/* En-tête de details.txt */
void m72_empreinte_entete(const m72_empreinte *e, FILE *details);
/* Prend l'empreinte (à l'entrée de l'interruption de trame) et écrit une ligne dans chaque fichier ; remet à zéro ce
 * qui se compte par trame. */
void m72_empreinte_prendre(m72_empreinte *e, const m72_carte *carte, const char *registres, uint32_t vblank,
	FILE *hashes, FILE *details);

#ifdef __cplusplus
}
#endif

#endif
