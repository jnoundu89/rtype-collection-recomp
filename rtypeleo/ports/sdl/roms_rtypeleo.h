/*
 * rtypeleo/ports/sdl : les ROM de l'ensemble MAME « rtypeleo » (ROM_START( rtypeleo ) de m92.cpp, MAME 0.289), lues par le
 * chargeur commun du frontal (frontal/roms.h) dans les régions de la famille M92 (irem-m92/port/jeu_m92.h). Les PAL ne
 * servent pas au jeu. Rien n'est embarqué dans l'exécutable : seulement les noms, les tailles et les CRC32.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef RTYPELEO_ROMS_RTYPELEO_H
#define RTYPELEO_ROMS_RTYPELEO_H

#include "frontal/roms.h"

extern const frontal_rom ROMS_RTYPELEO[];
extern const int N_ROMS_RTYPELEO;

#endif
