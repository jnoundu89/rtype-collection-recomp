#!/bin/sh
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Obtient la police du style « moderne » du menu, Atkinson Hyperlegible (SIL OFL 1.1, Braille Institute of America),
# dans tiers/atkinson-hyperlegible/ : téléchargée une fois depuis le dépôt d'origine, à un commit fixé, et vérifiée par
# son SHA-256 (tiers/atkinson-hyperlegible/PROVENANCE.txt). Les fichiers .ttf restent hors de git (.gitignore) : le
# garde-fou des ROM y voit, à tort, des octets de la ROM de R-Type II (une suite de mots croissants de la table
# « post »). Rien à faire s'ils sont déjà là et justes.
set -eu
ICI=$(cd "$(dirname "$0")/.." && pwd)
DOSSIER="$ICI/tiers/atkinson-hyperlegible"
COMMIT=1cb311624b2ddf88e9e37873999d165a8cd28b46
ADRESSE="https://raw.githubusercontent.com/googlefonts/atkinson-hyperlegible/$COMMIT/fonts/ttf"
mkdir -p "$DOSSIER"
for paire in "AtkinsonHyperlegible-Regular.ttf 7fb917c89019896d0b52ee84b7cbb3304c18cb90b19a62f5e32712bd23e97669" \
	"AtkinsonHyperlegible-Bold.ttf 5a3b0c8cc8ca545155150b4512a1fa248298df121c50d6557e651e61fbdab92f"; do
	fichier=${paire% *}
	somme=${paire#* }
	if [ -f "$DOSSIER/$fichier" ] && echo "$somme  $DOSSIER/$fichier" | sha256sum -c - > /dev/null 2>&1; then
		continue
	fi
	curl -sSL -o "$DOSSIER/$fichier.tmp" "$ADRESSE/$fichier"
	if ! echo "$somme  $DOSSIER/$fichier.tmp" | sha256sum -c - > /dev/null 2>&1; then
		rm -f "$DOSSIER/$fichier.tmp"
		echo "police : $fichier téléchargé ne correspond pas à son SHA-256" >&2
		exit 1
	fi
	mv "$DOSSIER/$fichier.tmp" "$DOSSIER/$fichier"
	echo "police : $fichier obtenu"
done
