/*
 * rtype2/ports/sdl : le main de R-Type II seul : le jeu, ou le rejeu d'un scénario (irem-m72/port/rejeu_m72.c). La collection
 * R-Type (rtype-collection) a le sien, qui réunit les deux jeux ; elle ne prend pas ce fichier.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "jeu_rtype2.h"

int main(int argc, char *argv[])
{
	return jeu_m72_lancer(jeu_rtype2(), argc, argv);
}
