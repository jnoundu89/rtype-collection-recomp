/*
 * rtypeleo/ports/sdl : le main de R-Type Leo seul : le jeu, ou le rejeu d'un scénario (irem-m92/port/rejeu_m92.c).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "jeu_rtypeleo.h"

int main(int argc, char *argv[])
{
	return jeu_m92_lancer(jeu_rtypeleo(), argc, argv);
}
