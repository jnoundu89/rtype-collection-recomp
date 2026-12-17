/*
 * rtype2/ports/sdl : les ROM de l'ensemble MAME « rtype2 » (ROM_START( rtype2 ) de m72.cpp, MAME 0.289), lues par le
 * chargeur commun du frontal (frontal/roms.h) dans les régions de la famille (irem-m72/port/jeu_m72.h). Les PROM et
 * les PAL ne servent pas au jeu. Rien n'est embarqué dans l'exécutable : seulement les noms, les tailles et les CRC32.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef RTYPE2_ROMS_RTYPE2_H
#define RTYPE2_ROMS_RTYPE2_H

#include "frontal/roms.h"

/* Les tailles des régions : « maincpu », 512 Ko entrelacés (h = octets impairs, l = octets pairs) ; « soundcpu », la
 * ROM du Z80 ; « samples », les voix du DAC ; « sprites » ; « tiles0 », les tuiles des deux plans */
#define RTYPE2_TAILLE_PROGRAMME 0x80000u
#define RTYPE2_TAILLE_SON 0x10000u
#define RTYPE2_TAILLE_VOIX 0x20000u
#define RTYPE2_TAILLE_SPRITES 0x80000u
#define RTYPE2_TAILLE_TUILES 0x100000u

extern const frontal_rom ROMS_RTYPE2[];
extern const int N_ROMS_RTYPE2;

#endif
