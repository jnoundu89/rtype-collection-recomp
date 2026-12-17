#!/bin/sh
# Builds R-Type Collection Recompiled from your own ROMs. See BUILDING.md.
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Usage: ./build.sh ROM_FOLDER [linux|windows|all]
set -eu
ROOT=$(cd "$(dirname "$0")" && pwd)
fail() { echo "build.sh: $*" >&2; exit 1; }

[ $# -ge 1 ] || fail "usage: ./build.sh ROM_FOLDER [linux|windows|all]"
ROMS=$(cd "$1" 2> /dev/null && pwd) || fail "$1 isn't a folder"
TARGET="${2:-linux}"
case "$TARGET" in
linux | windows) BUILD="$TARGET" ;;
all) BUILD=tout ;;
*) fail "unknown target: $TARGET (linux, windows or all)" ;;
esac
for set in rtype rtype2 rtypeleo; do
	[ -f "$ROMS/$set.zip" ] || fail "$set.zip isn't in $ROMS (the build needs all three games, see ROMS.md)"
done
python3 -c 'import sys; sys.exit(sys.version_info < (3, 10))' || fail "Python 3.10 or newer is needed"
command -v curl > /dev/null || fail "curl is needed"

# Podman, or Docker (with your user, so that the files it writes are yours)
if [ -z "${CONTENEUR:-}" ]; then
	if command -v podman > /dev/null; then CONTENEUR=podman
	elif command -v docker > /dev/null; then CONTENEUR="docker"; CONTENEUR_OPTIONS="--user $(id -u):$(id -g)"
	else fail "Podman or Docker is needed"; fi
fi
export CONTENEUR CONTENEUR_OPTIONS="${CONTENEUR_OPTIONS:-}" CONTENEUR_IMAGE="${CONTENEUR_IMAGE:-localhost/rtype-collection-build:1}"
$CONTENEUR image inspect "$CONTENEUR_IMAGE" > /dev/null 2>&1 || {
	echo "== Creating the build environment (once)"
	$CONTENEUR build -t "$CONTENEUR_IMAGE" -f "$ROOT/Containerfile" "$ROOT"
}

export ARCRECOMP_NOYAU="$ROOT/arcrecomp"
echo "== Translating R-Type"
(cd "$ROOT/rtype" && python3 -I tools/recompile.py "$ROMS/rtype.zip" --sortie build/generated)
echo "== Translating R-Type II"
(cd "$ROOT/rtype2" && python3 -I tools/recompile.py "$ROMS/rtype2.zip" --sortie build/generated)
echo "== Translating R-Type Leo"
(
	cd "$ROOT/rtypeleo"
	[ -f build/v35_dechiffrement.bin ] || python3 -I tools/obtenir_table_v35.py
	python3 -I tools/recompile.py "$ROMS/rtypeleo.zip" --sortie build/gen
	RTYPELEO_CPU=V35 python3 -I tools/recompile.py "$ROMS/rtypeleo.zip" --sortie build/gen35
	mkdir -p build/formes
)
(
	cd "$ARCRECOMP_NOYAU"
	for cpu in V33 V35; do
		python3 -m v30.interprete --cpu $cpu "$ROOT/rtypeleo/build/formes/nec_formes_$cpu.inc"
	done
)

echo "== Compiling"
SORTIE="$ROOT/rtype-collection/build/collection" sh "$ROOT/rtype-collection/ports/sdl/construire.sh" "$BUILD"
for os in linux windows; do
	case "$BUILD" in tout | "$os") ;; *) continue ;; esac
	mkdir -p "$ROOT/dist/$os"
	cp "$ROOT/rtype-collection/build/collection/$os/"* "$ROOT/dist/$os/"
	cp "$ROOT/rtype-collection/ports/sdl/README.txt" "$ROOT/LICENSE" "$ROOT/dist/$os/"
	echo "Done: dist/$os"
done
