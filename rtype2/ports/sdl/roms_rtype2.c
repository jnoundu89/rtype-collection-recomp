/*
 * rtype2/ports/sdl : les ROM de l'ensemble MAME « rtype2 » (voir roms_rtype2.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "roms_rtype2.h"

#include "jeu_m72.h"

/* nom, CRC32, taille, région, décalage, second emplacement (ROM_RELOAD), entrelacé */
const frontal_rom ROMS_RTYPE2[] = {
	{ "rt2_a-h0-d.ic54", 0xd8ece6f4u, 0x20000, JEU_M72_PROGRAMME, 0x00001, 0, 1 },
	{ "rt2_a-l0-d.ic60", 0x32cfb2e4u, 0x20000, JEU_M72_PROGRAMME, 0x00000, 0, 1 },
	{ "rt2_a-h1-d.ic53", 0x4f6e9b15u, 0x20000, JEU_M72_PROGRAMME, 0x40001, 0, 1 },
	{ "rt2_a-l1-d.ic59", 0x0fd123bfu, 0x20000, JEU_M72_PROGRAMME, 0x40000, 0, 1 },
	{ "rt2_a-sp-.ic17", 0x73ffecb4u, 0x10000, JEU_M72_SON, 0x00000, 0, 0 },
	{ "rt2_a-vo-.ic14", 0x637172d5u, 0x20000, JEU_M72_VOIX, 0x00000, 0, 0 },
	{ "rt2_b-n0.ic31", 0x2cd8f913u, 0x20000, JEU_M72_SPRITES, 0x00000, 0, 0 },
	{ "rt2_b-n1.ic21", 0x5033066du, 0x20000, JEU_M72_SPRITES, 0x20000, 0, 0 },
	{ "rt2_b-n2.ic32", 0xec3a0450u, 0x20000, JEU_M72_SPRITES, 0x40000, 0, 0 },
	{ "rt2_b-n3.ic22", 0xdb6176fcu, 0x20000, JEU_M72_SPRITES, 0x60000, 0, 0 },
	{ "rt2_a-g00.ic50", 0xf3f8736eu, 0x20000, JEU_M72_TUILES_A, 0x00000, 0, 0 },
	{ "rt2_a-g01.ic51", 0xb4c543afu, 0x20000, JEU_M72_TUILES_A, 0x20000, 0, 0 },
	{ "rt2_a-g10.ic56", 0x4cb80d66u, 0x20000, JEU_M72_TUILES_A, 0x40000, 0, 0 },
	{ "rt2_a-g11.ic57", 0xbee128e0u, 0x20000, JEU_M72_TUILES_A, 0x60000, 0, 0 },
	{ "rt2_a-g20.ic65", 0x2dc9c71au, 0x20000, JEU_M72_TUILES_A, 0x80000, 0, 0 },
	{ "rt2_a-g21.ic66", 0x7533c428u, 0x20000, JEU_M72_TUILES_A, 0xA0000, 0, 0 },
	{ "rt2_a-g30.ic63", 0xa6ad67f2u, 0x20000, JEU_M72_TUILES_A, 0xC0000, 0, 0 },
	{ "rt2_a-g31.ic64", 0x3686d555u, 0x20000, JEU_M72_TUILES_A, 0xE0000, 0, 0 },
};
const int N_ROMS_RTYPE2 = (int)(sizeof(ROMS_RTYPE2) / sizeof(ROMS_RTYPE2[0]));
