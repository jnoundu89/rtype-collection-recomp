#!/bin/sh
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Construit le jeu R-Type (phase P7b, puis chantier F ; depuis les dettes de code du 2026-12-14, par la construction
# commune de la famille, irem-m72/port/construire_jeu.sh) : le frontal commun, le port commun de la famille M72, la
# description de R-Type (ports/sdl/ : jeu_rtype.c, roms_rtype.c, l'affichage d'entraînement, construire_plus.sh), le
# modèle de la carte, le C traduit (build/generated/, écrit par tools/recompile.py depuis les ROM de l'utilisateur), la
# fiche du jeu et ymfm pour la synthèse du YM2151.
#
# Usage : construire.sh [linux|windows|tout]   (par défaut : linux)
#   linux   : build/p7/linux/rtype ; windows : build/p7/windows/rtype.exe et SDL2.dll, plus les licences
# Variables : celles de construire_jeu.sh (M72, FRONTAL, GENERE, YMFM, OPT, EN_PLUS), et SORTIE (par défaut
# rtype/build/p7).
set -eu

ICI=$(cd "$(dirname "$0")" && pwd)
JEU=$(cd "$ICI/../.." && pwd)
M72="${M72:-$(cd "$JEU/.." && pwd)/irem-m72}"
export M72 JEU
export NOM=rtype FICHE_SYMBOLE=FICHE_RTYPE
export SORTIE="${SORTIE:-$JEU/build/p7}"
exec sh "$M72/port/construire_jeu.sh" "${1:-linux}"
