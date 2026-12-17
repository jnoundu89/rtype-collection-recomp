/*
 * rtypeleo/ports/sdl : les ROM de l'ensemble MAME « rtypeleo » (voir roms_rtypeleo.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "roms_rtypeleo.h"

#include "jeu_m92.h"

/* nom, CRC32, taille, région, décalage, second emplacement (ROM_RELOAD), entrelacé. « maincpu » : ROM_LOAD16_BYTE, les octets
 * impairs aux h, les pairs aux l ; « soundcpu » (chiffrée) de même. */
const frontal_rom ROMS_RTYPELEO[] = {
	{ "rtl_-h0-c.ic28", 0x5fef7fa1u, 0x40000, JEU_M92_PROGRAMME, 0x000001, 0, 1 },
	{ "rtl_-l0-c.ic25", 0x8156456bu, 0x40000, JEU_M92_PROGRAMME, 0x000000, 0, 1 },
	{ "rtl_-h1-.ic27", 0x352ff444u, 0x20000, JEU_M92_PROGRAMME, 0x080001, 0, 1 },
	{ "rtl_-l1-.ic26", 0xfd34ea46u, 0x20000, JEU_M92_PROGRAMME, 0x080000, 0, 1 },
	{ "rtl_-sh0-a.ic14", 0xe518b4e3u, 0x10000, JEU_M92_SON, 0x00001, 0, 1 },
	{ "rtl_-sl0-a.ic17", 0x896f0d36u, 0x10000, JEU_M92_SON, 0x00000, 0, 1 },
	{ "rtl_-c0-.ic9", 0xfb588d7cu, 0x80000, JEU_M92_TUILES, 0x000000, 0, 0 },
	{ "rtl_-c1-.ic10", 0xe5541bffu, 0x80000, JEU_M92_TUILES, 0x080000, 0, 0 },
	{ "rtl_-c2-.ic11", 0xfaa9ae27u, 0x80000, JEU_M92_TUILES, 0x100000, 0, 0 },
	{ "rtl_-c3-.ic12", 0x3a2343f6u, 0x80000, JEU_M92_TUILES, 0x180000, 0, 0 },
	{ "rtl_-000-.ic38", 0x82a06870u, 0x100000, JEU_M92_SPRITES, 0x000000, 0, 0 },
	{ "rtl_-010-.ic39", 0x417e7a56u, 0x100000, JEU_M92_SPRITES, 0x100000, 0, 0 },
	{ "rtl_-020-.ic40", 0xf9a3f3a1u, 0x100000, JEU_M92_SPRITES, 0x200000, 0, 0 },
	{ "rtl_-030-.ic41", 0x03528d95u, 0x100000, JEU_M92_SPRITES, 0x300000, 0, 0 },
	{ "rtl_-da-.ic8", 0xdbebd1ffu, 0x80000, JEU_M92_ECHANTILLONS, 0x000000, 0, 0 },
};
const int N_ROMS_RTYPELEO = (int)(sizeof(ROMS_RTYPELEO) / sizeof(ROMS_RTYPELEO[0]));
