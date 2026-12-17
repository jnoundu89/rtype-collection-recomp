#!/bin/sh
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Construit le jeu R-Type II (lot R2d ; depuis les dettes de code du 2026-12-14, par la construction commune de la
# famille, irem-m72/port/construire_jeu.sh) : le frontal commun, le port commun de la famille M72, la description de
# R-Type II (ports/sdl/ : jeu_rtype2.c, roms_rtype2.c), le modèle de la carte M84, le C traduit (build/generated/,
# écrit par tools/recompile.py depuis les ROM de l'utilisateur), la fiche du jeu et ymfm pour la synthèse du YM2151.
#
# Usage : construire.sh [linux|windows|tout]   (par défaut : linux)
#   linux   : build/r2d/linux/rtype2 ; windows : build/r2d/windows/rtype2.exe et SDL2.dll, plus les licences
# Variables : celles de construire_jeu.sh (M72, FRONTAL, GENERE, YMFM, OPT, EN_PLUS), et SORTIE (par défaut
# rtype2/build/r2d).
set -eu

ICI=$(cd "$(dirname "$0")" && pwd)
JEU=$(cd "$ICI/../.." && pwd)
M72="${M72:-$(cd "$JEU/.." && pwd)/irem-m72}"
export M72 JEU
export NOM=rtype2 FICHE_SYMBOLE=FICHE_RTYPE2
export SORTIE="${SORTIE:-$JEU/build/r2d}"
exec sh "$M72/port/construire_jeu.sh" "${1:-linux}"
