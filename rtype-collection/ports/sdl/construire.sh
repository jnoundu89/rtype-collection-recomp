#!/bin/sh
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Construit la collection R-Type (R-Type, R-Type II et R-Type Leo dans un même exécutable) par la construction commune de la
# famille M72 (irem-m72/port/construire_jeu.sh, COLLECTION) : les descriptions des deux premiers (rtype/ports/sdl,
# rtype2/ports/sdl), leurs fiches et leurs C traduits, chacun sous ses propres noms ; R-Type Leo, de la carte M92, par
# irem-m92/port/construire_jeu.sh (JEUX_M92 ; son C traduit : rtypeleo/build/gen et build/gen35).
#
# Usage : construire.sh [linux|windows|tout]   (par défaut : linux)
#   linux   : build/collection/linux/rtype-collection ; windows : build/collection/windows/rtype-collection.exe et
#             SDL2.dll, plus les licences
# Variables : RTYPE, RTYPE2 et RTYPELEO (les dépôts des jeux, par défaut à côté de celui-ci), GENERE_RTYPE et GENERE_RTYPE2 (leurs
# C traduits, par défaut leurs build/generated), celles de construire_jeu.sh (M72, FRONTAL, YMFM, OPT, EN_PLUS), et
# SORTIE (par défaut rtype-collection/build/collection).
set -eu

ICI=$(cd "$(dirname "$0")" && pwd)
DEPOT=$(cd "$ICI/../.." && pwd)
ARC=$(cd "$DEPOT/.." && pwd)
RTYPE="${RTYPE:-$ARC/rtype}"
RTYPE2="${RTYPE2:-$ARC/rtype2}"
RTYPELEO="${RTYPELEO:-$ARC/rtypeleo}"
export JEUX_M92="rtypeleo:$RTYPELEO:FICHE_RTYPELEO"
M72="${M72:-$ARC/irem-m72}"
export M72
export NOM=rtype-collection COLLECTION="$ICI/main_collection.c"
export JEUX="rtype:$RTYPE:${GENERE_RTYPE:-$RTYPE/build/generated}:FICHE_RTYPE rtype2:$RTYPE2:${GENERE_RTYPE2:-$RTYPE2/build/generated}:FICHE_RTYPE2"
export SORTIE="${SORTIE:-$DEPOT/build/collection}"
exec sh "$M72/port/construire_jeu.sh" "${1:-linux}"
