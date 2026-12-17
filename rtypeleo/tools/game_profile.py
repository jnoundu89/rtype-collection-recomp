# R-Type Leo (Irem, 1992, carte M92) : ce que le noyau ArcRecomp doit savoir du jeu.
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Phase L1 (oracle MAME). Pour l'instant : seulement ORACLE. Les faits viennent de la lecture de MAME 0.289
# (irem/m92.cpp, m92_v.cpp) et du plan PLAN-LEO.md du noyau, puis de mesures (marquées « mesuré »).
import sys
from pathlib import Path

# (tools/ en fin de chemin, comme dans rtype2 : ses modules ne doivent pas prendre la place de ceux du noyau)
if str(Path(__file__).resolve().parent) not in sys.path:
    sys.path.append(str(Path(__file__).resolve().parent))

from profil_v30 import *  # noqa: E402,F401,F403

ROOT = Path(__file__).resolve().parent.parent
GAME = "rtypeleo"
ROM_SET_TITLE = "R-Type Leo (World)"

# ---- Oracle MAME : MAME 0.289, ensemble « rtypeleo ». Adresses linéaires du V33 (20 bits). ----
ORACLE = {
    "set": "rtypeleo",
    "lua": "oracle_m92.lua",             # l'oracle de la M92 (le V35 du son a son bus en « program »)
    "rompath": "~/Downloads/arcade",     # rtypeleo.zip (le dossier contient d'autres ensembles : sans effet)
    # Le uPD71059 est programmé par le jeu à la trame 13 (ICW1 13h, ICW2 08h, ICW4 0Fh, masque F2h : IR0, IR2 et IR3
    # ouvertes) : IR0 (VBLANK) = vecteur 8, lu en 0x20 (mesuré) ; l'empreinte est prise à cette lecture.
    "vecteur": 0x20,
    "zones": [
        ("ram", 0xE0000, 0xEFFFF),                 # RAM système, pile comprise
        ("vram", 0xD0000, 0xDFFFF),                # les trois plans et leurs tables de défilement par ligne
        ("sprites", 0xF8000, 0xF87FF),             # sprites, tels que le V33 les voit
        ("palette", 0xF8800, 0xF8FFF),             # palette, telle que le V33 la voit
        ("sprites_tampon", 0x000, 0x7FE, "part", ":spriteram_buffer"),   # la liste copiée par le DMA (m_spriteram_buffer)
        ("sprites_brut", 0x000, 0xFFE, "part", ":spriteram"),            # les deux listes brutes (banque par m_videocontrol)
        ("palette_brute", 0x000, 0x1FFE, "part", ":paletteram"),         # les 4 banques de palette (m_paletteram)
        ("ram_son", 0xA0000, 0xA3FFF, "son"),                            # la RAM du V35
    ],
    "registres": ["AW", "BW", "CW", "DW", "SP", "BP", "IX", "IY", "PS", "SS", "DS0", "DS1", "PC", "PSW"],
    "registres_son": ["AW", "BW", "CW", "DW", "SP", "BP", "IX", "IY", "PS", "SS", "DS0", "DS1", "PC", "PSW"],
    "port_son": 0x00,                    # OUT 0x00 : commande au V35 (verrou)
    # les registres de la carte écrits en mémoire : le DMA (F9000-F900F, 8 mots) et le registre vidéo (F9800) ;
    # le déclencheur du DMA est le mot 4 (F9008)
    "controles_memoire": tuple(0xF9000 + 2 * i for i in range(8)) + (0xF9800,),
    "port_dip": ":DSW",
    "ym": (0xA8040, 0xA8043),            # YM2151, côté V35 (octets pairs)
    "ga": (0xA8000, 0xA803F),            # GA20
    "reponse": 0xA8046,                  # verrou de la réponse du V35 au V33
    "entrees": {
        "coin1": [":COINS_DSW3", "Coin 1"], "coin2": [":COINS_DSW3", "Coin 2"],
        "start1": [":COINS_DSW3", "1 Player Start"], "start2": [":COINS_DSW3", "2 Players Start"],
        "service": [":COINS_DSW3", "Service"], "service1": [":COINS_DSW3", "Service 1"],
        "up1": [":P1_P2", "P1 Up"], "down1": [":P1_P2", "P1 Down"], "left1": [":P1_P2", "P1 Left"],
        "right1": [":P1_P2", "P1 Right"], "fire1": [":P1_P2", "P1 Button 1"], "force1": [":P1_P2", "P1 Button 2"],
        "up2": [":P1_P2", "P2 Up"], "down2": [":P1_P2", "P2 Down"], "left2": [":P1_P2", "P2 Left"],
        "right2": [":P1_P2", "P2 Right"], "fire2": [":P1_P2", "P2 Button 1"], "force2": [":P1_P2", "P2 Button 2"],
    },
    "temoins": [],
}
