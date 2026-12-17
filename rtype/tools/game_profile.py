# R-Type (Irem, 1987, carte M72) : ce que le noyau ArcRecomp doit savoir du jeu.
# Phase P1 : l'oracle MAME (irem/reference/mame/oracle.py). Phase P5 : les ROM, l'analyse statique et la traduction
# du V30 (v30/analysis.py, v30/translate.py). La décompilation (P6) viendra ensuite.
import sys
from pathlib import Path

# (tools/ en fin de chemin : ses enveloppes des outils du noyau, decompile.py, recompile.py..., ne doivent pas prendre
# la place des modules du noyau quand celui-ci les importe, comme check_structure.py importe decompile)
if str(Path(__file__).resolve().parent) not in sys.path:
    sys.path.append(str(Path(__file__).resolve().parent))

import rtype_rom as rom  # noqa: E402,F401

ROOT = Path(__file__).resolve().parent.parent
GAME = "rtype"
ROM_SET_TITLE = "R-Type (World)"
CPU = "V30"
GUARD = "RTYPE"

# ---- Traduction (P5) et décompilation (P6) ----
TRANSLATOR = "v30.translate"
DECOMPILER = "v30.decompile"
# Le programme du V30 : (CS, première adresse, adresse qui suit la dernière instruction), linéaires. Hors de ces
# zones (et du vecteur de RESET), l'analyse refuse de trouver du code (rtype-decompile/reassemblage/REASSEMBLAGE.md).
CODE_ZONES = (
    (0x0040, 0x00400, 0x10056),       # le jeu
    (0x3900, 0x39000, 0x3963D),       # les tests de la carte et le mode test
    (0x3F00, 0x3F800, 0x3FC3A),       # le démarrage
)
RESET = (0xFFFF, 0x0000)              # PS:IP au RESET ; la carte lit 0xFFFF0 en 0x3FFF0
VECTORS = 256                         # la table des vecteurs, en ROM (0x00000-0x003FF)
# Les pointeurs de code rangés dans les données sont des décalages dans CS 0x0040 (adresse linéaire - 0x400)
CODE_POINTER_CS = 0x0040
# Les points d'attente (P6) : {instruction: où elle va quand le programme attend sa prochaine interruption}. En mode
# sans temps (la référence du C lisible : irem-m72, V30_SANS_TEMPS), le programme prend un temps nul et la carte
# n'avance qu'en ces points, jusqu'à la prochaine interruption (INT 20h trame, INT 22h ligne), qui y est prise.
# - 0x004DD « be 4D0h » : la boucle de fond (init_principale, 0x004D0) trouve la file des tâches vide
#   (taches_lecture = taches_ecriture) et revient à son début.
WAITS = {0x004DD: 0x004D0}
# Le banc commun (arcrecomp/irem/banc, R2b) : l'octet que le gestionnaire de trame (INT 20h) teste à son entrée ; non nul,
# la trame d'avant n'est pas finie et le jeu ralentit (réentrée en 4000:2F18)
TEMOIN_TRAME = 0x42F18
# Pour tools/noise_report.py (P6) : les noms des registres du V30, que le C lisible donne encore à des variables
REGISTER_NAMES = ("aw", "bw", "cw", "dw", "sp", "bp", "ix", "iy", "ps", "ss", "ds0", "ds1")

# Oracle MAME : MAME 0.289, ensemble « rtype ». Adresses linéaires du V30 (pilote irem/m72.cpp).
ORACLE = {
    "set": "rtype",
    "rompath": "~/Downloads",
    # Empreinte prise à l'entrée de INT 20h (trame) : lecture du vecteur en 0x80 (base du uPD71059 = 0x20).
    "vecteur": 0x80,
    "zones": [
        ("ram", 0x40000, 0x43FFF),        # RAM de travail, pile comprise
        ("sprites", 0xC0000, 0xC03FF),
        ("palette1", 0xC8000, 0xC8BFF),   # sprites : R, V, B en trois tables de 0x400 octets
        ("palette2", 0xCC000, 0xCCBFF),   # tuiles
        ("plan_a", 0xD0000, 0xD3FFF),
        ("plan_b", 0xD8000, 0xDBFFF),
        ("z80", 0xE0000, 0xEFFFF),        # RAM du Z80 (son), vue par le V30
    ],
    # Noms NEC des registres dans MAME (PS = CS, DS0 = DS, DS1 = ES ; PC = IP)
    "registres": ["AW", "BW", "CW", "DW", "SP", "BP", "IX", "IY", "PS", "SS", "DS0", "DS1", "PC", "PSW"],
    "port_son": 0x00,                     # OUT 0x00 : commande au Z80
    "port_dma": 0x04,                     # OUT 0x04 : copie DMA de la liste de sprites
    "port_dip": ":DSW",
    "ym": (0x00, 0x01),                   # ports du YM2151 côté Z80
    # Entrées des scripts de tests/controls -> (port MAME, champ MAME)
    "entrees": {
        "coin1": [":IN1", "Coin 1"], "coin2": [":IN1", "Coin 2"],
        "start1": [":IN1", "1 Player Start"], "start2": [":IN1", "2 Players Start"],
        "service": [":IN1", "Service"], "service1": [":IN1", "Service 1"],
        "up1": [":IN0", "P1 Up"], "down1": [":IN0", "P1 Down"], "left1": [":IN0", "P1 Left"],
        "right1": [":IN0", "P1 Right"], "fire1": [":IN0", "P1 Button 1"], "force1": [":IN0", "P1 Button 2"],
        "up2": [":IN0", "P2 Up"], "down2": [":IN0", "P2 Down"], "left2": [":IN0", "P2 Left"],
        "right2": [":IN0", "P2 Right"], "fire2": [":IN0", "P2 Button 1"], "force2": [":IN0", "P2 Button 2"],
    },
    # Octets relevés à chaque empreinte, pour savoir où en est la partie (rtype-decompile, FAITS_POUR_LE_CODE.md)
    "temoins": [("niveau", 0x42FCD), ("boucle", 0x42F2D), ("vaisseau_x", 0x40024), ("vaisseau_y", 0x40028),
                ("port0_lu", 0x42040), ("commandes", 0x42F21)],
}
