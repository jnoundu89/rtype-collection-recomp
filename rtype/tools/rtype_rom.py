# R-Type (Irem, 1987, carte M72) : l'ensemble de ROM de MAME, tel que l'utilisateur l'apporte.
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
"""
L'ensemble MAME « rtype » (M72-ROM-C), décrit comme ROM_START( rtype ) de MAME 0.289 (ENSEMBLE), et ce que le noyau en
attend. Aucun octet de ROM n'est ici : seulement les noms, les tailles et les empreintes. Le chargement est celui du
noyau (roms.py et irem/roms.py, R2b) : chaque puce est reconnue par son contenu (taille, CRC32, SHA-1), et une puce
absente arrête tout.

- load_set(source) : les octets des quatre ROM du programme, lus dans un dossier ou dans une archive zip (rtype.zip).
- build_program(roms) : l'espace d'adresses du V30 vu par le code, 1 Mo : la ROM entrelacée en 0x00000-0x3FFFF
  (« l » les octets pairs, « h » les impairs ; h0/l0 en 0x00000, h1/l1 en 0x20000), et les 16 octets du vecteur de
  RESET en 0xFFFF0-0xFFFFF, que la carte lit en 0x3FFF0 (irem-m72/src/carte.c). Le reste vaut 0xFF : de la RAM ou
  rien, jamais du code.
- canonical_address, PROGRAM_AREAS, PROGRAM_SIZE : pour le noyau d'arcade-decomp (disassemble.py,
  decompiler/memory.py).

Extraire les puces sous leurs noms de MAME, pour le banc (hors git) :
  python3 -I tools/rtype_rom.py --extraire DOSSIER_OU_ZIP DOSSIER          (toutes les puces)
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

SET_NAME = "rtype"
ENSEMBLE = EnsembleIrem(
    nom=SET_NAME,
    regions={"maincpu": 0x100000, "sprites": 0x80000, "tiles0": 0x20000, "tiles1": 0x20000},
    # le code lit la ROM en 0x00000-0x3FFFF, et le vecteur de RESET en 0xFFFF0 (la recharge de h1/l1 en 0xE0000)
    visibles=((0x00000, 0x40000), (0xFFFF0, 0x100000)),
    image=("sprites", "tiles0", "tiles1"),
    roms=(
        Rom("rt_r-h0-b.1b", "maincpu", 0x00001, 0x10000, 0x591C7754, "0b9d5474bc5963224923126cf84d74a39b8270cc",
            "entrelace"),
        Rom("rt_r-l0-b.3b", "maincpu", 0x00000, 0x10000, 0xA1928DF0, "3001c1b87cd1d441ba1226fb5b9dd6268458c0e8",
            "entrelace"),
        Rom("rt_r-h1-b.1c", "maincpu", 0x20001, 0x10000, 0xA9D71ECA, "008d1dc289df2ae2ba8f93d319c2b2c108cb9b89",
            "entrelace", (0xE0001,)),
        Rom("rt_r-l1-b.3c", "maincpu", 0x20000, 0x10000, 0x0DF3573D, "0144c846fd0bdb3e4d790f6cb7bb64829e931b76",
            "entrelace", (0xE0000,)),
        Rom("rt_r-00.1h", "sprites", 0x00000, 0x10000, 0xDAD53BC0, "1e3bc498861946278a0b1fe24259f5d224e265d7"),
        Rom("rt_r-01.1j", "sprites", 0x10000, 0x08000, 0x5E441E7F, "6741eb7f2d9d985b5a89eefc73ea44c3e38de6f7",
            "octet", (0x18000,)),
        Rom("rt_r-10.1k", "sprites", 0x20000, 0x10000, 0xD6A66298, "d2873d05aa3b257e7699c188880ac3daad672fa5"),
        Rom("rt_r-11.1l", "sprites", 0x30000, 0x08000, 0x791DF4F8, "5239a97222212ac9c019177771cb2b5096b7bc17",
            "octet", (0x38000,)),
        Rom("rt_r-20.3h", "sprites", 0x40000, 0x10000, 0xFC247C8A, "01cf0a60f47fa5e2ed430a3f075e69e6cb762a48"),
        Rom("rt_r-21.3j", "sprites", 0x50000, 0x08000, 0xED793841, "7e55a9a11fcd989db39bce6be48821b747c7d97f",
            "octet", (0x58000,)),
        Rom("rt_r-30.3k", "sprites", 0x60000, 0x10000, 0xEB02A1CB, "60a394ab53afdcbbf9e88083b8dbe8c897170d77"),
        Rom("rt_r-31.3l", "sprites", 0x70000, 0x08000, 0x8558355D, "b5467d1f22f6e5f90c5d8a8ac2d55974f287d589",
            "octet", (0x78000,)),
        Rom("rt_b-a0.ic20", "tiles0", 0x00000, 0x08000, 0x4E212FB0, "687061ecade2ebd0bd1343c9c4a831791853f79c"),
        Rom("rt_b-a1.ic22", "tiles0", 0x08000, 0x08000, 0x8A65BDFF, "130bf6af521f13247a739a95eab4bdaa24b2ac10"),
        Rom("rt_b-a2.ic20", "tiles0", 0x10000, 0x08000, 0x5A4AE5B9, "95c3b64f50e6f673b2bf9b40642c152da5009d25"),
        Rom("rt_b-a3.ic23", "tiles0", 0x18000, 0x08000, 0x73327606, "9529ecdedd30e2a0400fb1083117992cc18b5158"),
        Rom("rt_b-b0.ic26", "tiles1", 0x00000, 0x08000, 0xA7B17491, "5b390770e56ba2d35e108534d7eda8dca996fdf7"),
        Rom("rt_b-b1.ic27", "tiles1", 0x08000, 0x08000, 0xB9709686, "700905a3e9661e0874939f54da2909e1396ce596"),
        Rom("rt_b-b2.ic25", "tiles1", 0x10000, 0x08000, 0x433B229A, "14222eaa3e67e5a7f80eafcf22bac4eb2d485a9a"),
        Rom("rt_b-b3.ic24", "tiles1", 0x18000, 0x08000, 0xAD89B072, "e2683d0e7415f3abd147e518bf6c87e44744cd4f"),
    ),
)

PROGRAM_SIZE = 0x40000
RESET_MIRROR = (0xFFFF0, 0x3FFF0, 16)     # (adresse du V30, adresse dans la ROM, longueur)
# Pour le noyau d'arcade-decomp (disassemble.py, decompiler/memory.py, phase P6) : où le programme est dans l'espace du
# V30, la première zone le tenant en entier ; et l'adresse de la ROM d'une adresse du V30 (le vecteur de RESET, en
# 0xFFFF0, est une copie de 0x3FFF0), ou None hors de la ROM
PROGRAM_AREAS = ((0x00000, PROGRAM_SIZE),)

load_set, build_program = roms.interface(ENSEMBLE)


def canonical_address(address):
    if 0 <= address < PROGRAM_SIZE:
        return address
    target, origin, length = RESET_MIRROR
    if target <= address < target + length:
        return origin + address - target
    return None


def main(argv):
    if len(argv) == 3 and argv[0] == "--extraire":
        trouvees = roms.extraire(ENSEMBLE, argv[1], argv[2])
        print(f"{len(trouvees)} puces de l'ensemble MAME « {SET_NAME} » dans {argv[2]}")
        return 0
    raise SystemExit("Usage : python3 -I tools/rtype_rom.py --extraire DOSSIER_OU_ZIP DOSSIER")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
