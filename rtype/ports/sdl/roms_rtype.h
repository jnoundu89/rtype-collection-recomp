/*
 * rtype/ports/sdl : les ROM de l'ensemble MAME « rtype » (ROM_START( rtype ) de m72.cpp, MAME 0.289), lues par le
 * chargeur commun du frontal (frontal/roms.h) dans les régions de la famille (irem-m72/port/jeu_m72.h). Les PROM et
 * les PAL ne servent pas au jeu. Rien n'est embarqué dans l'exécutable : seulement les noms, les tailles et les CRC32.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef RTYPE_ROMS_RTYPE_H
#define RTYPE_ROMS_RTYPE_H

#include "frontal/roms.h"

/* Les tailles des régions : le programme (rt_r-h0-b.1b, rt_r-l0-b.3b, rt_r-h1-b.1c, rt_r-l1-b.3c, 64 Ko chacun, à la
 * suite), les sprites (les 32 Ko recopiés, ROM_RELOAD), les tuiles des plans A (rt_b-a*) et B (rt_b-b*) */
#define RTYPE_TAILLE_PROGRAMME 0x40000u
#define RTYPE_TAILLE_SPRITES 0x80000u
#define RTYPE_TAILLE_TUILES 0x20000u

extern const frontal_rom ROMS_RTYPE[];
extern const int N_ROMS_RTYPE;

#endif
