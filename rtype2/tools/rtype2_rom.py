# R-Type II (Irem, 1989, carte M84) : les ROM de l'ensemble MAME « rtype2 », telles que l'utilisateur les apporte.
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
"""
L'ensemble MAME 0.289 « rtype2 », décrit comme ROM_START( rtype2 ) de irem/m72.cpp (ENSEMBLE), et ce que le noyau en
attend. Aucun octet de ROM n'est ici : seulement les noms de MAME, les tailles et les empreintes. Le chargement est
celui du noyau (roms.py et irem/roms.py, R2b) : chaque puce est reconnue par son CRC32 et son SHA-1 et non par son nom
(les archives qui circulent ne nomment pas toutes les puces comme MAME 0.289 : le zip de l'utilisateur dit
« rt2-a-h0-d.54 » pour « rt2_a-h0-d.ic54 », « ic17.4f » pour « rt2_a-sp-.ic17 ») ; une puce absente arrête tout.

- load_set(source) : {nom de MAME: octets} des ROM du programme (V30), du son (Z80) et des voix, lues dans un dossier
  ou dans une archive zip.
- build_program(roms) : l'espace d'adresses du V30 vu par le code, 1 Mo : la ROM de 512 Ko entrelacée en
  0x00000-0x7FFFF (« l » les octets pairs, « h » les impairs ; h0/l0 en 0x00000, h1/l1 en 0x40000), et les 16 octets
  du vecteur de RESET en 0xFFFF0-0xFFFFF : MAME recharge h1/l1 en 0xC0000 (ROM_RELOAD), et la carte M84 ne laisse
  lire la ROM que là, dans cette zone (m84_cpu1_common_map) : 0xFFFF0 lit donc 0x7FFF0. Le reste vaut 0xFF : de la
  RAM, des registres de la carte, ou rien ; jamais du code.
- build_sound(roms) : la ROM du Z80 (64 Ko, lue en 0x0000-0xEFFF) ; build_voices(roms) : la ROM des voix (128 Ko).
- PROGRAM_AREAS : les zones de ROM du programme dans l'espace du V30.
- Les graphismes (R2c) : GRAPHICS_ROMS (leurs noms de MAME), load_graphics(source), et build_graphics(roms) qui rend
  les deux régions de MAME, « sprites » (512 Ko) et « tiles0 » (1 Mo, les tuiles des deux plans).

Écrire le programme fusionné (pour le garde-fou, hors git) : python3 -I tools/rtype2_rom.py DOSSIER_OU_ZIP SORTIE
Écrire toutes les ROM sous leurs noms de MAME 0.289, pour les bancs (hors git) :
  python3 -I tools/rtype2_rom.py --extraire DOSSIER_OU_ZIP DOSSIER
Écrire les régions graphiques (sprites.bin, tiles0.bin), pour rtype/ports/banc/rendu_isole --regions (hors git) :
  python3 -I tools/rtype2_rom.py --regions DOSSIER_OU_ZIP DOSSIER
"""
import importlib.util
import os
import sys
from pathlib import Path


def _noyau_sur_le_chemin():
    """Le noyau n'est pas sur le chemin (un outil du jeu lancé seul) : celui de noyau.py (ARCRECOMP_NOYAU, ou le
    sous-module tools/core), puis celui de l'espace de travail (~/ArcRecomp/arcrecomp), en fin de chemin."""
    def trouve():
        try:
            return importlib.util.find_spec("irem.roms") is not None
        except ModuleNotFoundError:
            return False

    outils = Path(__file__).resolve().parent
    for noyau in (Path(os.environ.get("ARCRECOMP_NOYAU", outils / "core")).expanduser(), outils.parents[1] / "arcrecomp"):
        if trouve():
            return
        sys.path.append(str(noyau.resolve()))


_noyau_sur_le_chemin()
from irem import roms  # noqa: E402
from irem.roms import EnsembleIrem, Rom  # noqa: E402

SET_NAME = "rtype2"
ENSEMBLE = EnsembleIrem(
    nom=SET_NAME,
    regions={"maincpu": 0x100000, "soundcpu": 0x10000, "sprites": 0x80000, "tiles0": 0x100000, "samples": 0x20000},
    # le code lit la ROM en 0x00000-0x7FFFF, et le vecteur de RESET en 0xFFFF0 (la recharge de h1/l1 en 0xC0000)
    visibles=((0x00000, 0x80000), (0xFFFF0, 0x100000)),
    son="soundcpu",
    voix="samples",
    image=("sprites", "tiles0"),
    roms=(
        Rom("rt2_a-h0-d.ic54", "maincpu", 0x00001, 0x20000, 0xD8ECE6F4, "f7bb246fe8b75af24716d419bb3c6e7d9cd0971e",
            "entrelace"),
        Rom("rt2_a-l0-d.ic60", "maincpu", 0x00000, 0x20000, 0x32CFB2E4, "d4b44a40e2933040eddb2b09de7bfe28d76c5f25",
            "entrelace"),
        Rom("rt2_a-h1-d.ic53", "maincpu", 0x40001, 0x20000, 0x4F6E9B15, "ef733c2615951f54691877ad3e84d08107723324",
            "entrelace", (0xC0001,)),
        Rom("rt2_a-l1-d.ic59", "maincpu", 0x40000, 0x20000, 0x0FD123BF, "1133163f6716e9a4bbb437b3a471477d0bd97051",
            "entrelace", (0xC0000,)),
        Rom("rt2_a-sp-.ic17", "soundcpu", 0x00000, 0x10000, 0x73FFECB4, "4795bf0d6263060c3d3759b659bdb189a4087600"),
        Rom("rt2_b-n0.ic31", "sprites", 0x00000, 0x20000, 0x2CD8F913, "a53752b35da95b420dd29a09176d265d292b3938"),
        Rom("rt2_b-n1.ic21", "sprites", 0x20000, 0x20000, 0x5033066D, "e125127f0610c63f9e59a585db547be5d49ed863"),
        Rom("rt2_b-n2.ic32", "sprites", 0x40000, 0x20000, 0xEC3A0450, "632bdd397f1bc67f6970faf7d09ab8d911e105fe"),
        Rom("rt2_b-n3.ic22", "sprites", 0x60000, 0x20000, 0xDB6176FC, "1eaf72af0322490c98461aded202288e387caac1"),
        Rom("rt2_a-g00.ic50", "tiles0", 0x00000, 0x20000, 0xF3F8736E, "37872b30459ad05b2981d4ac84983f3b52d0d2d6"),
        Rom("rt2_a-g01.ic51", "tiles0", 0x20000, 0x20000, 0xB4C543AF, "56042eba711160fc701021c8787414dcaddcdecb"),
        Rom("rt2_a-g10.ic56", "tiles0", 0x40000, 0x20000, 0x4CB80D66, "31c5496c14b277e428a2f22195fe1742d6a577d4"),
        Rom("rt2_a-g11.ic57", "tiles0", 0x60000, 0x20000, 0xBEE128E0, "b149dae5f8f67a329d6df033fadf50ad75c0a57a"),
        Rom("rt2_a-g20.ic65", "tiles0", 0x80000, 0x20000, 0x2DC9C71A, "124e89c17f3af034d5a387ff3eab906d289c27f7"),
        Rom("rt2_a-g21.ic66", "tiles0", 0xA0000, 0x20000, 0x7533C428, "ba435cfb6c3c49fcc4d716dcecf8f17545b8eec6"),
        Rom("rt2_a-g30.ic63", "tiles0", 0xC0000, 0x20000, 0xA6AD67F2, "b005b037ce8b3c932089982ecfbccdc922278fe3"),
        Rom("rt2_a-g31.ic64", "tiles0", 0xE0000, 0x20000, 0x3686D555, "d03754d9b8a6a3bfd4a85eeddacc35a36af197bd"),
        Rom("rt2_a-vo-.ic14", "samples", 0x00000, 0x20000, 0x637172D5, "9dd0dc409306287238826bf301e2a7a12d6cd9ce"),
    ),
)
REGIONS_DU_PROGRAMME = ("maincpu", "soundcpu", "samples")    # ce que load_set lit : le V30, le Z80 et les voix
GRAPHICS_REGIONS = ("sprites", "tiles0")
GRAPHICS_ROMS = tuple(r.nom for r in ENSEMBLE.roms_de(GRAPHICS_REGIONS))
PROGRAM_SIZE = 0x80000
SPACE_SIZE = 0x100000
RESET_MIRROR = (0xFFFF0, 0x7FFF0, 16)     # (adresse du V30, adresse dans la ROM, longueur)
PROGRAM_AREAS = ((0x00000, PROGRAM_SIZE), (RESET_MIRROR[0], RESET_MIRROR[2]))

load_set, build_program = roms.interface(ENSEMBLE, REGIONS_DU_PROGRAMME)


def load_graphics(source):
    """{nom de MAME: octets} des ROM graphiques, reconnues par leur contenu."""
    return roms.reconnaitre(ENSEMBLE, source, GRAPHICS_REGIONS)


def build_graphics(puces):
    """Les régions de MAME : {"sprites": 512 Ko, "tiles0": 1 Mo}."""
    return {nom: roms.region(ENSEMBLE, puces, nom) for nom in GRAPHICS_REGIONS}


def build_sound(puces):
    return roms.region(ENSEMBLE, puces, "soundcpu")


def build_voices(puces):
    return roms.region(ENSEMBLE, puces, "samples")


def main(argv):
    if len(argv) == 3 and argv[0] == "--extraire":
        trouvees = roms.extraire(ENSEMBLE, argv[1], argv[2])
        print(f"{argv[2]} : {len(trouvees)} ROM sous leurs noms de MAME (ne jamais les mettre dans git)")
        return 0
    if len(argv) == 3 and argv[0] == "--regions":
        dossier = Path(argv[2])
        dossier.mkdir(parents=True, exist_ok=True)
        for nom, octets in build_graphics(load_graphics(argv[1])).items():
            (dossier / f"{nom}.bin").write_bytes(octets)
        print(f"{dossier} : sprites.bin et tiles0.bin (ne jamais les mettre dans git)")
        return 0
    if len(argv) != 2:
        raise SystemExit("Usage : python3 -I tools/rtype2_rom.py DOSSIER_OU_ZIP SORTIE\n"
                         "        python3 -I tools/rtype2_rom.py --extraire DOSSIER_OU_ZIP DOSSIER\n"
                         "        python3 -I tools/rtype2_rom.py --regions DOSSIER_OU_ZIP DOSSIER")
    image = build_program(load_set(argv[0]))
    Path(argv[1]).write_bytes(image[:PROGRAM_SIZE])
    print(f"{argv[1]} : le programme du V30 fusionné, {PROGRAM_SIZE} octets (ne jamais le mettre dans git)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
