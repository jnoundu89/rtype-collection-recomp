#!/bin/sh
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Construit un jeu de la famille M72, ou une collection de jeux de la famille dans un même exécutable (dettes de code
# et collection R-Type, 2026-12-14 ; appelé par le construire.sh de chaque jeu ou de la collection) : le frontal commun
# d'ArcRecomp (dépôt frontal, C99 et SDL2), le port commun de la famille (irem-m72/port : machine, son, image, rejeu,
# synthèse), la description de chaque jeu (ses ports/sdl/*.c), le modèle de la carte (irem-m72, C99 strict), le C
# traduit de chaque jeu (build/generated/, écrit par tools/recompile.py depuis les ROM de l'utilisateur), sa fiche
# (fiche.txt, compilée dans l'exécutable) et la synthèse du YM2151 (la nôtre, port/synthese_fm.c ; SYNTHESE=
# port/synthese.cpp rend celle de ymfm, BSD-3, la copie de arcrecomp/irem/reference/ymfm/, avec sa licence).
#
# SteamOS n'a pas de compilateur : le script se relance lui-même dans le conteneur localhost/arcrecomp-build:3
# (arcrecomp/irem/reference/conteneur/Containerfile.3 : l'image 2, c'est-à-dire Debian 12, gcc 12, SDL2 de Debian,
# mingw-w64 et SDL2 officiel pour mingw, plus Pillow pour rendre la police du menu moderne en images).
# (CONTENEUR : podman ou docker ; CONTENEUR_IMAGE, CONTENEUR_OPTIONS : le build.sh de la version publique.)
#
# Usage : construire_jeu.sh [linux|windows|tout]   (par défaut : linux)
#   linux   : SORTIE/linux/NOM (se lie à libSDL2-2.0.so.0, que SteamOS fournit ; libstdc++ et libgcc liées en statique)
#   windows : SORTIE/windows/NOM.exe et SDL2.dll (le SDL2 officiel 2.32.10), plus les licences
#
# Un jeu seul : JEU (son dépôt), NOM (« rtype » : l'exécutable), FICHE_SYMBOLE (« FICHE_RTYPE » : le nom du tableau de
# la fiche), GENERE (son C traduit, par défaut JEU/build/generated), SORTIE. Tous ses ports/sdl/*.c sont pris.
# Une collection : COLLECTION (le .c de son main), NOM, SORTIE, et JEUX, une entrée par jeu séparée par des espaces,
# « CLÉ:DÉPÔT:C_TRADUIT:SYMBOLE_DE_LA_FICHE ». Les ports/sdl/*.c de chaque jeu sont pris, sauf ses main_*.c ; chaque
# symbole global défini par son C traduit est renommé CLÉ_symbole (objcopy), dans ce C et dans les fichiers du jeu, pour
# que les programmes ne se mêlent pas (leurs noms se recouvrent : fn_reset, programme_entrees...).
# JEUX_M92 (une collection seulement) : des jeux de la carte M92 en plus, « NOM:DÉPÔT:SYMBOLE_DE_LA_FICHE » ; leurs objets sont
# faits par irem-m92/port/construire_jeu.sh (POUR_COLLECTION), dans le même conteneur, avec leurs C traduits (DÉPÔT/build/gen et
# gen35), leurs formes et leur table. M92 : ce dépôt, par défaut ~/ArcRecomp/irem-m92.
# Chaque jeu peut ajouter des commandes de compilation par ports/sdl/construire_plus.sh (lu ici, dans le conteneur, avec
# $obj_jeu, le dossier de ses objets, $ICI, $JEU, $CC, $STRICT, $OPT et les chemins posés).
# Variables communes : M72 (le modèle de la carte et ce port, par défaut ~/ArcRecomp/irem-m72), FRONTAL (par défaut
# ~/ArcRecomp/frontal), YMFM (par défaut arcrecomp/irem/reference/ymfm), OPT (par défaut -O2), EN_PLUS (options de
# compilation en plus pour le port et les jeux : les défauts injectés des contrôles, par exemple -DSON_DEFAUT=1).
set -eu

PORT=$(cd "$(dirname "$0")" && pwd)
: "${NOM:?le nom de l'exécutable manque}" "${SORTIE:?le dossier de sortie manque}"
if [ -n "${COLLECTION:-}" ]; then
	: "${JEUX:?la liste des jeux de la collection manque}"
	PREMIER=$(echo "$JEUX" | cut -d' ' -f1 | cut -d: -f2)
else
	: "${JEU:?le jeu (son dépôt) manque}" "${FICHE_SYMBOLE:?le symbole de la fiche manque}"
	GENERE="${GENERE:-$JEU/build/generated}"
	# (dans le conteneur, JEUX arrive déjà posé, avec le chemin réel du C traduit)
	[ -n "${DANS_CONTENEUR:-}" ] || JEUX="-:$JEU:$GENERE:$FICHE_SYMBOLE"
	PREMIER="$JEU"
fi
ARC=$(cd "$PREMIER/.." && pwd)
M72="${M72:-$ARC/irem-m72}"
FRONTAL="${FRONTAL:-$ARC/frontal}"
M92="${M92:-$ARC/irem-m92}"
YMFM="${YMFM:-$ARC/arcrecomp/irem/reference/ymfm}"
# la synthèse du YM2151 derrière synthese.h : la nôtre (C, par défaut), ou l'enveloppe de ymfm (synthese.cpp, avec sa licence)
SYNTHESE="${SYNTHESE:-$PORT/synthese_fm.c}"
OPT="${OPT:--O2}"
CIBLE="${1:-linux}"

reel() { (cd "$1" 2> /dev/null && pwd -P) || echo "$1"; }

if [ -z "${DANS_CONTENEUR:-}" ]; then
	# la police du menu moderne (hors de git) : téléchargée une fois et vérifiée
	sh "$FRONTAL/outils/police_obtenir.sh"
	# les chemins réels des C traduits (un lien vers une copie de travail ailleurs)
	JEUX_REELS=""
	for e in $JEUX; do
		g=$(echo "$e" | cut -d: -f3)
		JEUX_REELS="$JEUX_REELS $(echo "$e" | cut -d: -f1,2):$(reel "$g"):$(echo "$e" | cut -d: -f4)"
	done
	# le dossier d'ArcRecomp, et chaque chemin donné qui n'y est pas
	MONTAGES="-v $ARC:$ARC"
	for d in "$M72" "$FRONTAL" "$YMFM" "$SORTIE" ${COLLECTION:+"$(dirname "$COLLECTION")"} \
		$(for e in $JEUX_REELS; do echo "$e" | cut -d: -f2; echo "$e" | cut -d: -f3; done); do
		mkdir -p "$d" 2> /dev/null || true
		r=$(reel "$d")
		case "$r/" in
		"$ARC"/*) ;;
		*) MONTAGES="$MONTAGES -v $r:$r" ;;
		esac
	done
	# shellcheck disable=SC2086
	exec ${CONTENEUR:-podman} run --rm ${CONTENEUR_OPTIONS:-} $MONTAGES -w "$PREMIER" -e DANS_CONTENEUR=1 -e M72="$M72" -e YMFM="$(reel "$YMFM")" \
		-e SORTIE="$SORTIE" -e OPT="$OPT" -e FRONTAL="$FRONTAL" -e SYNTHESE="$SYNTHESE" -e EN_PLUS="${EN_PLUS:-}" -e NOM="$NOM" \
		-e JEUX="$JEUX_REELS" -e COLLECTION="${COLLECTION:-}" -e JEU="${JEU:-}" -e FICHE_SYMBOLE="${FICHE_SYMBOLE:-}" \
		-e JEUX_M92="${JEUX_M92:-}" -e M92="$M92" \
		"${CONTENEUR_IMAGE:-localhost/arcrecomp-build:3}" \
		sh "$PORT/construire_jeu.sh" "$CIBLE"
fi

for e in $JEUX; do
	g=$(echo "$e" | cut -d: -f3)
	if [ ! -f "$g/programme.h" ]; then
		echo "pas de C traduit dans $g : lancer d'abord tools/recompile.py (voir ETAT.md)" >&2
		exit 1
	fi
done

construire() {   # construire linux|windows
	cible=$1
	obj="$SORTIE/obj_$cible"
	bin="$SORTIE/$cible"
	mkdir -p "$obj/m72" "$obj/port" "$obj/frontal" "$bin"
	if [ "$cible" = linux ]; then
		CC=gcc
		CXX=g++
		NM=nm
		OBJCOPY=objcopy
		SDL_CFLAGS=$(sdl2-config --cflags | sed 's/-I/-isystem /g')
		SDL_LIBS=$(sdl2-config --libs)
		EXE="$bin/$NOM"
		LIEN="-static-libstdc++ -static-libgcc"
	else
		CC=x86_64-w64-mingw32-gcc
		CXX=x86_64-w64-mingw32-g++
		NM=x86_64-w64-mingw32-nm
		OBJCOPY=x86_64-w64-mingw32-objcopy
		SDL_CFLAGS="-isystem /opt/sdl2-mingw/include/SDL2 -Dmain=SDL_main"
		# SDL2.dll à côté de l'exécutable (libSDL2.dll.a, la bibliothèque d'import), le reste en statique
		SDL_LIBS="-L/opt/sdl2-mingw/lib -lmingw32 -lSDL2main /opt/sdl2-mingw/lib/libSDL2.dll.a -mwindows"
		EXE="$bin/$NOM.exe"
		LIEN="-static-libstdc++ -static-libgcc"
	fi
	STRICT="-std=c99 -Wall -Wextra -pedantic -Werror"
	# (une collection sous Windows : les objets des jeux sans renvois .refptr de mingw, qui portent le nom du symbole
	# renvoyé et se fondraient d'un jeu à l'autre ; tout est dans le même exécutable, le modèle small suffit)
	MODELE_JEU=""
	[ -n "${COLLECTION:-}" ] && [ "$cible" = windows ] && MODELE_JEU="-mcmodel=small"
	: > "$obj/commandes.txt"
	# le modèle de la carte et le runtime du V30 : C99 strict, sans avertissement (son.c : le haut-parleur de la M84)
	# (mcs51 : le 8751 d'Image Fight ; les autres jeux ne l'appellent pas)
	for f in carte pic ordonnanceur empreinte scenario v30 z80 ym2151 ym2151_fm video etat son mcs51; do
		echo "$CC $STRICT $OPT -I$M72/include -c $M72/src/$f.c -o $obj/m72/$f.o" >> "$obj/commandes.txt"
	done
	# le frontal commun : C99 strict (les en-têtes de SDL en -isystem)
	for c in "$FRONTAL"/src/*.c; do
		b=$(basename "$c" .c)
		echo "$CC $STRICT $OPT $SDL_CFLAGS -I$FRONTAL/include -c $c -o $obj/frontal/$b.o" >> "$obj/commandes.txt"
	done
	# la police du style moderne (Atkinson Hyperlegible, SIL OFL 1.1), rendue en images (aucun code de tramage tiers
	# dans le jeu)
	if [ ! -f "$SORTIE/police_lisse.c" ] || [ "$FRONTAL/outils/police_atlas.py" -nt "$SORTIE/police_lisse.c" ]; then
		python3 -I "$FRONTAL/outils/police_atlas.py" "$FRONTAL/tiers/atkinson-hyperlegible" "$SORTIE/police_lisse.c" > /dev/null
	fi
	echo "$CC $STRICT $OPT -I$FRONTAL/include -c $SORTIE/police_lisse.c -o $obj/frontal/police_lisse_planches.o" >> "$obj/commandes.txt"
	# le port commun de la famille : C99 strict
	for c in "$PORT"/*.c; do
		b=$(basename "$c" .c)
		case "$b" in
		synthese*) continue ;;              # (la synthèse choisie par SYNTHESE, plus bas)
		esac
		echo "$CC $STRICT $OPT ${EN_PLUS:-} $SDL_CFLAGS -I$PORT -I$FRONTAL/include -I$M72/include -c $c -o $obj/port/commun_$b.o" >> "$obj/commandes.txt"
	done
	# chaque jeu : sa fiche, sa description (C99 strict), son C traduit
	INC_JEUX=""
	for e in $JEUX; do
		cle=$(echo "$e" | cut -d: -f1)
		JEU=$(echo "$e" | cut -d: -f2)
		GENERE=$(echo "$e" | cut -d: -f3)
		symbole=$(echo "$e" | cut -d: -f4)
		ICI="$JEU/ports/sdl"
		INC_JEUX="$INC_JEUX -I$ICI"
		if [ -n "${COLLECTION:-}" ]; then
			obj_jeu="$obj/jeu_$cle"
			obj_prog="$obj/programme_$cle"
		else
			obj_jeu="$obj/port"
			obj_prog="$obj/programme"
		fi
		mkdir -p "$obj_jeu" "$obj_prog"
		# la fiche du jeu, en tableau d'octets terminé par un zéro (des données lisibles, aucun octet de ROM ; une chaîne
		# C99 est limitée à 4095 caractères)
		python3 -I -c 'import sys; o = open(sys.argv[1], "rb").read() + b"\0"; l = [", ".join(chr(39) + "\\x%02x" % x + chr(39) for x in o[i:i + 16]) for i in range(0, len(o), 16)]; open(sys.argv[2], "w", encoding="utf-8").write("/* Écrit par construire_jeu.sh depuis la fiche du jeu. */\nconst char " + sys.argv[3] + "[] = {\n\t" + ",\n\t".join(l) + "\n};\n")' "$JEU/fiche.txt" "$obj_jeu/fiche_jeu.c" "$symbole"
		echo "$CC $STRICT $OPT $MODELE_JEU -c $obj_jeu/fiche_jeu.c -o $obj_jeu/fiche_jeu.o" >> "$obj/commandes.txt"
		INCLUDES="-I$ICI -I$PORT -I$FRONTAL/include -I$M72/include -I$GENERE"
		for c in "$ICI"/*.c; do
			b=$(basename "$c" .c)
			case "$b" in
			main_*) [ -n "${COLLECTION:-}" ] && continue ;;
			esac
			echo "$CC $STRICT $OPT $MODELE_JEU ${EN_PLUS:-} $SDL_CFLAGS $INCLUDES -c $c -o $obj_jeu/$b.o" >> "$obj/commandes.txt"
		done
		if [ -f "$ICI/construire_plus.sh" ]; then
			# shellcheck disable=SC1091
			. "$ICI/construire_plus.sh"
		fi
		# le C traduit : C99, sans les avertissements de variables et d'étiquettes inutilisées (code écrit par une machine)
		for c in "$GENERE"/*.c; do
			b=$(basename "$c" .c)
			echo "$CC -std=c99 -Wall -Wextra -pedantic -Wno-unused-variable -Wno-unused-label $OPT $MODELE_JEU -I$M72/include -I$GENERE -c $c -o $obj_prog/$b.o" >> "$obj/commandes.txt"
		done
	done
	# le main de la collection
	if [ -n "${COLLECTION:-}" ]; then
		for e in ${JEUX_M92:-}; do INC_JEUX="$INC_JEUX -I$(echo "$e" | cut -d: -f2)/ports/sdl"; done
		echo "$CC $STRICT $OPT ${EN_PLUS:-} $SDL_CFLAGS $INC_JEUX -I$PORT -I$FRONTAL/include -I$M72/include -c $COLLECTION -o $obj/port/collection.o" >> "$obj/commandes.txt"
	fi
	# ymfm et son enveloppe : C++14
	case "$SYNTHESE" in
	*.cpp)
		echo "$CXX -std=c++14 $OPT -I$YMFM -c $SYNTHESE -o $obj/port/synthese.o" >> "$obj/commandes.txt"
		# (gcc 12 voit un faux débordement dans ymfm_opm.cpp une fois tout en ligne : avertissement retiré, code tiers intact)
		echo "$CXX -std=c++14 $OPT -Wno-stringop-overflow -I$YMFM -c $YMFM/ymfm_opm.cpp -o $obj/port/ymfm_opm.o" >> "$obj/commandes.txt"
		;;
	*)
		echo "$CC $STRICT $OPT -I$PORT -I$M72/include -c $SYNTHESE -o $obj/port/synthese.o" >> "$obj/commandes.txt"
		;;
	esac
	rm -f "$obj"/programme*/*.o "$obj"/jeu_*/*.o "$obj"/port/*.o "$obj"/m72/*.o "$obj"/frontal/*.o
	tr '\n' '\0' < "$obj/commandes.txt" | xargs -0 -P "$(nproc)" -I{} sh -c '{}'
	OBJETS_JEUX=""
	if [ -n "${COLLECTION:-}" ]; then
		# chaque programme sous ses propres noms : tout symbole global qu'il définit devient CLÉ_symbole, dans ses objets
		# et dans ceux de son jeu (qui y renvoient par programme.h) ; les renvois de mingw (.refptr) suivent
		for e in $JEUX; do
			cle=$(echo "$e" | cut -d: -f1)
			$NM -g --defined-only "$obj/programme_$cle"/*.o | awk 'NF == 3 && $3 !~ /^[.]/ { print $3 }' | sort -u \
				| awk -v c="$cle" '{ print $1 " " c "_" $1; print ".refptr." $1 " .refptr." c "_" $1 }' > "$obj/noms_$cle.txt"
			for o in "$obj/programme_$cle"/*.o "$obj/jeu_$cle"/*.o; do
				$OBJCOPY --redefine-syms="$obj/noms_$cle.txt" "$o"
			done
			OBJETS_JEUX="$OBJETS_JEUX $obj/programme_$cle/*.o $obj/jeu_$cle/*.o"
		done
		# les jeux de la carte M92 : leurs objets, déjà sous leurs propres noms
		for e in ${JEUX_M92:-}; do
			nom92=$(echo "$e" | cut -d: -f1)
			(JEU=$(echo "$e" | cut -d: -f2); FICHE_SYMBOLE=$(echo "$e" | cut -d: -f3); NOM=$nom92; POUR_COLLECTION=1
			 unset GENERE GENERE35 FORMES
			 export JEU FICHE_SYMBOLE NOM POUR_COLLECTION SORTIE M92 M72 FRONTAL OPT EN_PLUS DANS_CONTENEUR
			 sh "$M92/port/construire_jeu.sh" "$cible")
			OBJETS_JEUX="$OBJETS_JEUX $(tr '\n' ' ' < "$obj/$nom92/objets.txt")"
		done
	else
		OBJETS_JEUX="$obj/programme/*.o"
	fi
	# Windows : le manifeste (les chemins en UTF-8, pour un dossier d'utilisateur accentué ; l'échelle de l'écran laissée à SDL)
	if [ "$cible" = windows ]; then
		x86_64-w64-mingw32-windres -I "$PORT/windows" "$PORT/windows/jeu.rc" -O coff -o "$obj/port/ressources.o"
	fi
	# shellcheck disable=SC2086
	$CXX -o "$EXE" "$obj"/port/*.o "$obj"/frontal/*.o "$obj"/m72/*.o $OBJETS_JEUX $SDL_LIBS $LIEN -lm
	if [ "$cible" = windows ]; then
		cp /opt/sdl2-mingw/bin/SDL2.dll "$bin/"
		cp /opt/sdl2-mingw/README-SDL.txt "$bin/LISEZMOI-SDL2.txt"
	fi
	# les licences : ymfm, et SDL2 (zlib ; sous Linux, la bibliothèque du système, sa licence jointe quand même)
	cp /opt/sdl2-mingw/LICENSE-SDL2.txt "$bin/LICENCE-SDL2.txt"
	case "$SYNTHESE" in *.cpp) cp "$YMFM/LICENSE" "$bin/LICENCE-ymfm.txt" ;; esac
	cp "$FRONTAL/tiers/atkinson-hyperlegible/OFL.txt" "$bin/LICENCE-Atkinson-Hyperlegible.txt"
	echo "construit : $EXE"
}

case "$CIBLE" in
	linux) construire linux ;;
	windows) construire windows ;;
	tout) construire linux; construire windows ;;
	*) echo "cible inconnue : $CIBLE (linux, windows ou tout)" >&2; exit 2 ;;
esac
