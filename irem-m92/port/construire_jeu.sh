#!/bin/sh
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Construit un jeu de la famille M92 (R-Type Leo, L7) : le frontal commun d'ArcRecomp (dépôt frontal, C99 et SDL2), le port
# commun de la famille (irem-m92/port : machine, son, image, rejeu), la description du jeu (son ports/sdl/*.c), le modèle de la
# carte (irem-m92/src, C99 strict), les deux programmes traduits (build/gen pour le V33, build/gen35 pour le V35 : le runtime
# commun, irem-m72/src/v30.c, est compilé deux fois, le second avec -DNEC_V35, et ses symboles v30* deviennent v35*, ceux des programmes fn_* et
# programme_* v35p_*, comme dans irem/reference/construire_m92_nous.sh), la fiche du jeu (fiche.txt, compilée dans l'exécutable) et la synthèse du YM2151, la nôtre (irem-m72/src/ym2151_fm.c).
# Aucun code de MAME ni de ymfm dans le jeu, ni la table de déchiffrement du V35, qui en sort (elle ne sert qu'à traduire :
# build/v35_dechiffrement.bin, par tools/construire_table_v35.sh).
#
# SteamOS n'a pas de compilateur : le script se relance dans le conteneur localhost/arcrecomp-build:3 (comme celui de la
# famille M72).
# (CONTENEUR : podman ou docker ; CONTENEUR_IMAGE, CONTENEUR_OPTIONS : le build.sh de la version publique.)
#
# Usage : construire_jeu.sh [linux|windows|tout]   (par défaut : linux)
# Variables : JEU (le dépôt du jeu), NOM (« rtypeleo »), FICHE_SYMBOLE, SORTIE ; GENERE (le C du V33, défaut JEU/build/gen),
# GENERE35 (défaut JEU/build/gen35), FORMES (défaut JEU/build/formes), M92, M72
# (le code commun aux familles Irem : v30.c, ym2151.c, pic.c, ym2151_fm.c), FRONTAL, OPT (défaut -O2), EN_PLUS (options en plus
# pour le port et le jeu).
# Pour une collection avec des jeux d'une autre famille (irem-m72/port/construire_jeu.sh, JEUX_M92) : POUR_COLLECTION=1 ne fait que
# les objets propres à ce jeu et à la M92, dans SORTIE/obj_CIBLE/NOM (ni le frontal, ni la synthèse, ni le main, ni le lien), chaque
# programme traduit sous ses propres noms (NOM_fn_...) ; leur liste est écrite dans SORTIE/obj_CIBLE/NOM/objets.txt.
set -eu

PORT=$(cd "$(dirname "$0")" && pwd)
: "${NOM:?le nom de l'exécutable manque}" "${SORTIE:?le dossier de sortie manque}" "${JEU:?le jeu (son dépôt) manque}" \
	"${FICHE_SYMBOLE:?le symbole de la fiche manque}"
ARC=$(cd "$JEU/.." && pwd)
M92="${M92:-$ARC/irem-m92}"
M72="${M72:-$ARC/irem-m72}"
FRONTAL="${FRONTAL:-$ARC/frontal}"
GENERE="${GENERE:-$JEU/build/gen}"
GENERE35="${GENERE35:-$JEU/build/gen35}"
FORMES="${FORMES:-$JEU/build/formes}"
OPT="${OPT:--O2}"
CIBLE="${1:-linux}"

reel() { (cd "$1" 2> /dev/null && pwd -P) || echo "$1"; }

if [ -z "${DANS_CONTENEUR:-}" ]; then
	# la police du menu moderne (hors de git) : téléchargée une fois et vérifiée
	sh "$FRONTAL/outils/police_obtenir.sh"
	for f in "$GENERE/programme.h" "$GENERE35/programme.h" "$FORMES/nec_formes_V33.inc" "$FORMES/nec_formes_V35.inc"; do
		[ -f "$f" ] || { echo "manque $f : voir README.md (recompile.py)" >&2; exit 1; }
	done
	MONTAGES="-v $ARC:$ARC"
	for d in "$GENERE" "$GENERE35" "$SORTIE" "$FORMES"; do
		mkdir -p "$d" 2> /dev/null || true
		r=$(reel "$d")
		case "$r/" in
		"$ARC"/*) ;;
		*) MONTAGES="$MONTAGES -v $r:$r" ;;
		esac
	done
	# shellcheck disable=SC2086
	exec ${CONTENEUR:-podman} run --rm ${CONTENEUR_OPTIONS:-} $MONTAGES -w "$JEU" -e DANS_CONTENEUR=1 -e M92="$M92" -e M72="$M72" -e FRONTAL="$FRONTAL" \
		-e GENERE="$(reel "$GENERE")" -e GENERE35="$(reel "$GENERE35")" \
		-e FORMES="$(reel "$FORMES")" -e SORTIE="$SORTIE" -e OPT="$OPT" -e EN_PLUS="${EN_PLUS:-}" -e NOM="$NOM" -e JEU="$JEU" \
		-e FICHE_SYMBOLE="$FICHE_SYMBOLE" -e POUR_COLLECTION="${POUR_COLLECTION:-}" "${CONTENEUR_IMAGE:-localhost/arcrecomp-build:3}" sh "$PORT/construire_jeu.sh" "$CIBLE"
fi

construire() {   # construire linux|windows
	cible=$1
	obj="$SORTIE/obj_$cible"
	[ -z "${POUR_COLLECTION:-}" ] || obj="$obj/$NOM"
	bin="$SORTIE/$cible"
	mkdir -p "$obj/m92" "$obj/port" "$obj/frontal" "$obj/jeu" "$obj/gen" "$obj/gen35" "$bin"
	if [ "$cible" = linux ]; then
		CC=gcc
		NM=nm
		OBJCOPY=objcopy
		SDL_CFLAGS=$(sdl2-config --cflags | sed 's/-I/-isystem /g')
		SDL_LIBS=$(sdl2-config --libs)
		EXE="$bin/$NOM"
		LIEN="-static-libgcc"
	else
		CC=x86_64-w64-mingw32-gcc
		NM=x86_64-w64-mingw32-nm
		OBJCOPY=x86_64-w64-mingw32-objcopy
		SDL_CFLAGS="-isystem /opt/sdl2-mingw/include/SDL2 -Dmain=SDL_main"
		SDL_LIBS="-L/opt/sdl2-mingw/lib -lmingw32 -lSDL2main /opt/sdl2-mingw/lib/libSDL2.dll.a -mwindows"
		EXE="$bin/$NOM.exe"
		LIEN="-static-libgcc"
	fi
	STRICT="-std=c99 -Wall -Wextra -pedantic -Werror"
	# (sous Windows, sans les renvois .refptr de mingw, qui portent le nom du symbole renvoyé : le runtime et les programmes sont
	# compilés pour deux processeurs puis renommés, leurs renvois se fondraient de l'un à l'autre)
	[ "$cible" = windows ] && OPT="$OPT -mcmodel=small"
	INC_M92="-DIREM_M92 -I$M92/include -I$M72/include"      # (irem-m92 d'abord : irem/son.h et irem/video.h y sont ceux de la M92)
	: > "$obj/commandes.txt"
	# le modèle de la carte, C99 strict
	for f in carte ordonnanceur son video etat; do
		echo "$CC $STRICT $OPT $INC_M92 -c $M92/src/$f.c -o $obj/m92/$f.o" >> "$obj/commandes.txt"
	done
	# le code commun aux familles Irem (irem-m72/src, -DIREM_M92) : le contrôleur d'interruptions, le temps du YM2151, le runtime
	for f in pic ym2151; do
		echo "$CC $STRICT $OPT $INC_M92 -c $M72/src/$f.c -o $obj/m92/$f.o" >> "$obj/commandes.txt"
	done
	echo "$CC $STRICT $OPT -DNEC_FORMES=\\\"$FORMES/nec_formes_V33.inc\\\" $INC_M92 -I$M92/src -c $M72/src/v30.c -o $obj/m92/nec.o" >> "$obj/commandes.txt"
	# le runtime du V35 : le même, sur la coroutine du frontal
	echo "$CC $STRICT $OPT -DNEC_V35 -DNEC_FORMES=\\\"$FORMES/nec_formes_V35.inc\\\" $INC_M92 -I$M92/src -I$FRONTAL/include -c $M72/src/v30.c -o $obj/m92/nec35.o" >> "$obj/commandes.txt"
	if [ -z "${POUR_COLLECTION:-}" ]; then
	# notre synthèse du YM2151 (irem-m72/src, la même pour toutes les cartes)
	echo "$CC $STRICT $OPT -ffp-contract=off -I$M72/include -c $M72/src/ym2151_fm.c -o $obj/m92/ym2151_fm.o" >> "$obj/commandes.txt"
	# le frontal commun : C99 strict (les en-têtes de SDL en -isystem)
	for c in "$FRONTAL"/src/*.c; do
		b=$(basename "$c" .c)
		echo "$CC $STRICT $OPT $SDL_CFLAGS -I$FRONTAL/include -c $c -o $obj/frontal/$b.o" >> "$obj/commandes.txt"
	done
	# la police du style moderne (Atkinson Hyperlegible, SIL OFL 1.1), rendue en images
	if [ ! -f "$SORTIE/police_lisse.c" ] || [ "$FRONTAL/outils/police_atlas.py" -nt "$SORTIE/police_lisse.c" ]; then
		python3 -I "$FRONTAL/outils/police_atlas.py" "$FRONTAL/tiers/atkinson-hyperlegible" "$SORTIE/police_lisse.c" > /dev/null
	fi
	echo "$CC $STRICT $OPT -I$FRONTAL/include -c $SORTIE/police_lisse.c -o $obj/frontal/police_lisse_planches.o" >> "$obj/commandes.txt"
	fi
	# la fiche du jeu en tableau d'octets (des données lisibles, rien d'une ROM)
	python3 -I -c 'import sys; o = open(sys.argv[1], "rb").read() + b"\0"; l = [", ".join(chr(39) + "\\x%02x" % x + chr(39) for x in o[i:i + 16]) for i in range(0, len(o), 16)]; open(sys.argv[2], "w", encoding="utf-8").write("/* Écrit par construire_jeu.sh depuis la fiche du jeu. */\nconst char " + sys.argv[3] + "[] = {\n\t" + ",\n\t".join(l) + "\n};\n")' "$JEU/fiche.txt" "$obj/jeu/fiche_jeu.c" "$FICHE_SYMBOLE"
	echo "$CC $STRICT $OPT -c $obj/jeu/fiche_jeu.c -o $obj/jeu/fiche_jeu.o" >> "$obj/commandes.txt"
	# le port commun de la famille et la description du jeu : C99 strict
	for c in "$PORT"/*.c; do
		b=$(basename "$c" .c)
		echo "$CC $STRICT $OPT ${EN_PLUS:-} $SDL_CFLAGS -I$PORT -I$FRONTAL/include $INC_M92 -c $c -o $obj/port/$b.o" >> "$obj/commandes.txt"
	done
	for c in "$JEU"/ports/sdl/*.c; do
		b=$(basename "$c" .c)
		case "$b" in main_*) [ -n "${POUR_COLLECTION:-}" ] && continue ;; esac
		echo "$CC $STRICT $OPT ${EN_PLUS:-} $SDL_CFLAGS -I$JEU/ports/sdl -I$PORT -I$FRONTAL/include $INC_M92 -I$GENERE -c $c -o $obj/jeu/$b.o" >> "$obj/commandes.txt"
	done
	# les deux programmes traduits : C99, sans les avertissements de variables et d'étiquettes inutilisées (code écrit par une machine)
	for c in "$GENERE"/*.c; do
		b=$(basename "$c" .c)
		echo "$CC -std=gnu99 -w $OPT $INC_M92 -I$GENERE -c $c -o $obj/gen/$b.o" >> "$obj/commandes.txt"
	done
	for c in "$GENERE35"/*.c; do
		b=$(basename "$c" .c)
		echo "$CC -std=gnu99 -w $OPT $INC_M92 -I$GENERE35 -c $c -o $obj/gen35/$b.o" >> "$obj/commandes.txt"
	done
	rm -f "$obj"/*/*.o
	tr '\n' '\0' < "$obj/commandes.txt" | xargs -0 -P "$(nproc)" -I{} sh -c '{}'
	# le V35 sous ses propres noms : v30* devient v35*, tout ce que son programme définit devient v35p_* ; puis le V33 sous les
	# siens, v30* devenant v33* partout (la M72 garde v30*), et, dans une collection, ce que son programme définit devenant NOM_*
	renommer() {   # renommer RÈGLES OBJET... : applique un fichier de renommage d'objcopy
		regles=$1; shift
		for o in "$@"; do $OBJCOPY --redefine-syms="$regles" "$o"; done
	}
	definis() { $NM -g --defined-only "$@" | awk 'NF == 3 && $3 !~ /^[.]/ && $3 !~ /^v30/ { print $3 }' | sort -u; }   # (v30* : l'autre règle)
	tous() { $NM -g "$@" | awk '{ print $NF }' | sort -u; }
	{ tous "$obj/m92/nec35.o" "$obj"/gen35/*.o | awk '/^v30/ { print $1, "v35" substr($1, 4) }'
	  definis "$obj"/gen35/*.o | awk '{ print $1, "v35p_" $1 }'; } > "$obj/noms35.txt"
	renommer "$obj/noms35.txt" "$obj/m92/nec35.o" "$obj"/gen35/*.o
	{ tous "$obj"/m92/*.o "$obj"/port/*.o "$obj"/jeu/*.o "$obj"/gen/*.o | awk '/^v30/ { print $1, "v33" substr($1, 4) }'
	  [ -z "${POUR_COLLECTION:-}" ] || definis "$obj"/gen/*.o | awk -v n="$NOM" '{ print $1, n "_" $1 }'; } > "$obj/noms33.txt"
	renommer "$obj/noms33.txt" "$obj"/m92/*.o "$obj"/port/*.o "$obj"/jeu/*.o "$obj"/gen/*.o
	if [ -n "${POUR_COLLECTION:-}" ]; then
		ls "$obj"/m92/*.o "$obj"/port/*.o "$obj"/jeu/*.o "$obj"/gen/*.o "$obj"/gen35/*.o > "$obj/objets.txt"
		echo "objets de $NOM : $(wc -l < "$obj/objets.txt") dans $obj"
		return
	fi
	# shellcheck disable=SC2086
	$CC -o "$EXE" "$obj"/port/*.o "$obj"/frontal/*.o "$obj"/m92/*.o "$obj"/jeu/*.o "$obj"/gen/*.o "$obj"/gen35/*.o $SDL_LIBS $LIEN -lm
	if [ "$cible" = windows ]; then
		cp /opt/sdl2-mingw/bin/SDL2.dll "$bin/"
		cp /opt/sdl2-mingw/README-SDL.txt "$bin/LISEZMOI-SDL2.txt"
	fi
	cp /opt/sdl2-mingw/LICENSE-SDL2.txt "$bin/LICENCE-SDL2.txt"
	cp "$FRONTAL/tiers/atkinson-hyperlegible/OFL.txt" "$bin/LICENCE-Atkinson-Hyperlegible.txt"
	echo "construit : $EXE"
}

case "$CIBLE" in
	linux) construire linux ;;
	windows) construire windows ;;
	tout) construire linux; construire windows ;;
	*) echo "cible inconnue : $CIBLE (linux, windows ou tout)" >&2; exit 2 ;;
esac
