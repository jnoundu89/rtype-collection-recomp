# R-Type Leo (Irem, 1992, carte M92) : les ROM de l'ensemble MAME « rtypeleo », telles que l'utilisateur les apporte.
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
"""
L'ensemble MAME 0.289 « rtypeleo » (World), décrit comme ROM_START( rtypeleo ) de irem/m92.cpp (ENSEMBLE) : seulement
les noms de MAME, les tailles et les empreintes, aucun octet de ROM. Chaque puce est reconnue par son CRC32 et son
SHA-1. Le clone « rtypeleoj » (Japan) ne change que deux puces du programme (JAPON_CRC).

Écrire l'espace du V33 (hors git) : python3 -I tools/rtypeleo_rom.py --programme DOSSIER_OU_ZIP SORTIE
Verifier : python3 -I tools/rtypeleo_rom.py --verifier DOSSIER_OU_ZIP
"""
import importlib.util
import os
import sys
from pathlib import Path


def _noyau_sur_le_chemin():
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

SET_NAME = "rtypeleo"
ENSEMBLE = EnsembleIrem(
    nom=SET_NAME,
    regions={"maincpu": 0x100000, "soundcpu": 0x20000, "gfx1": 0x200000, "gfx2": 0x400000, "irem": 0x80000,
             "plds": 0xC00},
    # le V33 lit la ROM en 0x00000-0xBFFFF ; 0xC0000-0xCFFFF en est le miroir (64 premiers Ko) ; RESET en 0xFFFF0
    visibles=((0x00000, 0xC0000), (0xFFFF0, 0x100000)),
    son="soundcpu",
    voix="irem",
    image=("gfx2", "gfx1"),
    roms=(
        Rom("rtl_-h0-c.ic28", "maincpu", 0x00001, 0x40000, 0x5FEF7FA1, "7d18d4ea979d887d6da42c79734b8c695f3df02b", "entrelace"),
        Rom("rtl_-l0-c.ic25", "maincpu", 0x00000, 0x40000, 0x8156456B, "9755ab80feb92e3e3a36154d57ee2b53185b6816", "entrelace"),
        Rom("rtl_-h1-.ic27", "maincpu", 0x80001, 0x20000, 0x352FF444, "e302bc8dbf80abe5c1aaf02e92473fc72a796e72", "entrelace"),
        Rom("rtl_-l1-.ic26", "maincpu", 0x80000, 0x20000, 0xFD34EA46, "aca12d46ebff94505d03884e45805e84bbece6a7", "entrelace"),
        Rom("rtl_-sh0-a.ic14", "soundcpu", 0x00001, 0x10000, 0xE518B4E3, "44ec1d6b27bc3e49ad967f43960398ba1a19c5e3", "entrelace"),
        Rom("rtl_-sl0-a.ic17", "soundcpu", 0x00000, 0x10000, 0x896F0D36, "9246b1a5a8717dd823340d4cb79012a3df6fa4b7", "entrelace"),
        Rom("rtl_-c0-.ic9", "gfx1", 0x00000, 0x80000, 0xFB588D7C, "78e96db9912b22f8eff03d57e470b1ef946f7351"),
        Rom("rtl_-c1-.ic10", "gfx1", 0x80000, 0x80000, 0xE5541BFF, "cd8293603298b7ead79a16697845603223bb6a45"),
        Rom("rtl_-c2-.ic11", "gfx1", 0x100000, 0x80000, 0xFAA9AE27, "de6c7f1843adcaa9fce0d0d9407999babbf52e27"),
        Rom("rtl_-c3-.ic12", "gfx1", 0x180000, 0x80000, 0x3A2343F6, "dea1af889d6a422af3f49abf2cee91aec4d0cac3"),
        Rom("rtl_-000-.ic38", "gfx2", 0x00000, 0x100000, 0x82A06870, "c7233019c4dcfcab55b665a7b0973e74cca879cd"),
        Rom("rtl_-010-.ic39", "gfx2", 0x100000, 0x100000, 0x417E7A56, "d33a40eb7ec0afde0a59799a428aadee12dd5c63"),
        Rom("rtl_-020-.ic40", "gfx2", 0x200000, 0x100000, 0xF9A3F3A1, "b4eb9326ff992e62b70925277fbbd3ea2eabf359"),
        Rom("rtl_-030-.ic41", "gfx2", 0x300000, 0x100000, 0x03528D95, "f2705646ee8d9e7b7f70cfd2c31b6e32798f459d"),
        Rom("rtl_-da-.ic8", "irem", 0x00000, 0x80000, 0xDBEBD1FF, "b369d6e944331e6773608ff24f04b8f16267b8da"),
        Rom("m92_a-3m-.ic11", "plds", 0x00000, 0x117, 0xFC718EFE, "d554dd74cecd95754a1e6e24c6a207d6d3428253"),
        Rom("m92_a-7j-.ic41", "plds", 0x00200, 0x117, 0x5730B25A, "1877b807f6a94f6d515afc940e1d615a453490fd"),
        Rom("m92_a-9j-.ic51", "plds", 0x00400, 0x117, 0x92D477CF, "6a1e9bfdb367384e8611f46300f378730817514b"),
        Rom("m92_c-2l-.ic7", "plds", 0x00600, 0x117, 0x67A4CC04, "0cd035852cc0b9f803ade56529645e052a13b752"),
        Rom("m92_c-7h-c.ic43", "plds", 0x00800, 0x117, 0xEBEA28FE, "68d59e53bc46403e3d6e12a506ae435b3e3a34b1"),
    ),
)
# Le clone rtypeleoj : les deux puces du programme qui changent (h0 et l0, version « d »)
JAPON_CRC = {"rtl_-h0-d.ic28": 0x3DBAC89F, "rtl_-l0-d.ic25": 0xF85A2537}
REGIONS_DU_PROGRAMME = ("maincpu", "soundcpu", "irem")
REGIONS_GRAPHIQUES = ("gfx1", "gfx2")


PROGRAM_SIZE = 0xC0000      # ce que la carte remplit : 0x00000-0xBFFFF (768 Ko)
RESET_MIRROR = (0xFFFF0, 0x7FFF0, 16)     # (adresse du V33, adresse dans la région, longueur) : le vecteur de RESET
PROGRAM_AREAS = ((0x00000, PROGRAM_SIZE), (RESET_MIRROR[0], RESET_MIRROR[2]))   # pour disassemble.py du noyau
ITH_MIRROR = (0xC0000, 0x00000, 0x10000)  # le miroir de 0xC0000-0xCFFFF = les 64 premiers Ko (m92_map)


def canonical_address(address):
    """L'adresse de la ROM d'une adresse du V33 (le miroir de 0xC0000 et le vecteur de RESET en 0xFFFF0 sont des copies), ou None"""
    if 0 <= address < PROGRAM_SIZE:
        return address
    for cible, origine, longueur in (ITH_MIRROR, RESET_MIRROR):
        if cible <= address < cible + longueur:
            return origine + address - cible
    return None


def load_set(source):
    """{nom de MAME: octets} des ROM du programme du V33, du son et des échantillons, lues par leur contenu."""
    return roms.reconnaitre(ENSEMBLE, source, REGIONS_DU_PROGRAMME + REGIONS_GRAPHIQUES)


def build_program(puces):
    """L'espace d'adresses du V33 tel que le code le voit, 1 Mo : la ROM en 0x00000-0xBFFFF (h0/l0 en 0x00000 et
    h1/l1 en 0x80000, octets impairs et pairs), son miroir en 0xC0000, le vecteur de RESET en 0xFFFF0 ; 0xFF ailleurs
    (RAM, registres de la carte ou rien : jamais du code)."""
    region = roms.region(ENSEMBLE, puces, "maincpu")
    image = bytearray(b"\xff" * 0x100000)
    image[:PROGRAM_SIZE] = region[:PROGRAM_SIZE]
    debut, source, longueur = ITH_MIRROR
    image[debut:debut + longueur] = region[source:source + longueur]
    debut, source, longueur = RESET_MIRROR
    image[debut:debut + longueur] = region[source:source + longueur]
    return bytes(image)


def main(argv):
    if len(argv) == 2 and argv[0] == "--verifier":
        puces = roms.reconnaitre(ENSEMBLE, argv[1])
        for rom in ENSEMBLE.roms:
            print(f"{rom.nom:18s} {rom.region:9s} {rom.taille:8d} CRC {rom.crc:08X}  ok")
        print(f"{len(puces)} puces reconnues sur {len(ENSEMBLE.roms)} (CRC32 et SHA-1)")
        return 0
    if len(argv) == 3 and argv[0] == "--extraire-m92":
        # les trois fichiers du banc de référence m92ref (hors git) : le V33 (768 Ko), le V35 (128 Ko) et les échantillons
        puces = load_set(argv[1])
        dossier = Path(argv[2])
        dossier.mkdir(parents=True, exist_ok=True)
        (dossier / "m92_v33.bin").write_bytes(build_program(puces)[:PROGRAM_SIZE])
        (dossier / "m92_v35.bin").write_bytes(roms.region(ENSEMBLE, puces, "soundcpu"))
        (dossier / "m92_ech.bin").write_bytes(roms.region(ENSEMBLE, puces, "irem"))
        (dossier / "m92_tuiles.bin").write_bytes(roms.region(ENSEMBLE, puces, "gfx1"))       # L4c : gfx1, 2 Mo
        (dossier / "m92_sprites.bin").write_bytes(roms.region(ENSEMBLE, puces, "gfx2"))      # L4c : gfx2, 4 Mo
        print(f"{dossier} : m92_v33.bin, m92_v35.bin, m92_ech.bin (ne jamais les mettre dans git)")
        return 0
    if len(argv) == 3 and argv[0] == "--programme":
        Path(argv[2]).write_bytes(build_program(load_set(argv[1])))
        print(f"{argv[2]} : l'espace du V33, 1 Mo (ne jamais le mettre dans git)")
        return 0
    raise SystemExit("Usage : python3 -I tools/rtypeleo_rom.py --verifier DOSSIER_OU_ZIP\n"
                     "        python3 -I tools/rtypeleo_rom.py --programme DOSSIER_OU_ZIP SORTIE")


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
