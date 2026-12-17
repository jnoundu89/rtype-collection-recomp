/*
 * rtype/ports/sdl : les ROM de l'ensemble MAME « rtype » (voir roms_rtype.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "roms_rtype.h"

#include "jeu_m72.h"

/* nom, CRC32, taille, région, décalage, second emplacement (ROM_RELOAD), entrelacé */
const frontal_rom ROMS_RTYPE[] = {
	{ "rt_r-h0-b.1b", 0x591c7754u, 0x10000, JEU_M72_PROGRAMME, 0x00000, 0, 0 },
	{ "rt_r-l0-b.3b", 0xa1928df0u, 0x10000, JEU_M72_PROGRAMME, 0x10000, 0, 0 },
	{ "rt_r-h1-b.1c", 0xa9d71ecau, 0x10000, JEU_M72_PROGRAMME, 0x20000, 0, 0 },
	{ "rt_r-l1-b.3c", 0x0df3573du, 0x10000, JEU_M72_PROGRAMME, 0x30000, 0, 0 },
	{ "rt_r-00.1h", 0xdad53bc0u, 0x10000, JEU_M72_SPRITES, 0x00000, 0, 0 },
	{ "rt_r-01.1j", 0x5e441e7fu, 0x08000, JEU_M72_SPRITES, 0x10000, 0x18000, 0 },
	{ "rt_r-10.1k", 0xd6a66298u, 0x10000, JEU_M72_SPRITES, 0x20000, 0, 0 },
	{ "rt_r-11.1l", 0x791df4f8u, 0x08000, JEU_M72_SPRITES, 0x30000, 0x38000, 0 },
	{ "rt_r-20.3h", 0xfc247c8au, 0x10000, JEU_M72_SPRITES, 0x40000, 0, 0 },
	{ "rt_r-21.3j", 0xed793841u, 0x08000, JEU_M72_SPRITES, 0x50000, 0x58000, 0 },
	{ "rt_r-30.3k", 0xeb02a1cbu, 0x10000, JEU_M72_SPRITES, 0x60000, 0, 0 },
	{ "rt_r-31.3l", 0x8558355du, 0x08000, JEU_M72_SPRITES, 0x70000, 0x78000, 0 },
	{ "rt_b-a0.ic20", 0x4e212fb0u, 0x08000, JEU_M72_TUILES_A, 0x00000, 0, 0 },
	{ "rt_b-a1.ic22", 0x8a65bdffu, 0x08000, JEU_M72_TUILES_A, 0x08000, 0, 0 },
	{ "rt_b-a2.ic20", 0x5a4ae5b9u, 0x08000, JEU_M72_TUILES_A, 0x10000, 0, 0 },
	{ "rt_b-a3.ic23", 0x73327606u, 0x08000, JEU_M72_TUILES_A, 0x18000, 0, 0 },
	{ "rt_b-b0.ic26", 0xa7b17491u, 0x08000, JEU_M72_TUILES_B, 0x00000, 0, 0 },
	{ "rt_b-b1.ic27", 0xb9709686u, 0x08000, JEU_M72_TUILES_B, 0x08000, 0, 0 },
	{ "rt_b-b2.ic25", 0x433b229au, 0x08000, JEU_M72_TUILES_B, 0x10000, 0, 0 },
	{ "rt_b-b3.ic24", 0xad89b072u, 0x08000, JEU_M72_TUILES_B, 0x18000, 0, 0 },
};
const int N_ROMS_RTYPE = (int)(sizeof(ROMS_RTYPE) / sizeof(ROMS_RTYPE[0]));
