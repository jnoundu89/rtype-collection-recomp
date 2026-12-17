#!/bin/sh
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Construit R-Type Leo (le jeu du frontal) : le C traduit de build/gen (V33) et build/gen35 (V35) doit exister (tools/recompile.py),
# la table de déchiffrement build/v35_dechiffrement.bin aussi (tools/construire_table_v35.sh), et les formes de l'interpréteur de
# secours build/formes (nec_formes_V33.inc, nec_formes_V35.inc). Usage : construire.sh [linux|windows|tout]
set -eu

ICI=$(cd "$(dirname "$0")" && pwd)
JEU=$(cd "$ICI/../.." && pwd)
ARC=$(cd "$JEU/.." && pwd)
M92="${M92:-$ARC/irem-m92}"
export M92 JEU
export NOM=rtypeleo FICHE_SYMBOLE=FICHE_RTYPELEO
export SORTIE="${SORTIE:-$JEU/build/jeu}"
exec sh "$M92/port/construire_jeu.sh" "${1:-linux}"
