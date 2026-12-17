# R-Type II (Irem, 1989, carte M84) : ce que le noyau ArcRecomp doit savoir du jeu.
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Phase P8 (généralisation). Ce fichier a deux auteurs, chacun sa partie :
# - la carte et l'oracle MAME (P8a, P8b) : CARTE et ORACLE, plus bas ;
# - l'analyse et la traduction du V30 (P8c) : dans profil_v30.py, repris ici tel quel.
import sys
from pathlib import Path

# (tools/ en fin de chemin, comme dans rtype : ses modules ne doivent pas prendre la place de ceux du noyau)
if str(Path(__file__).resolve().parent) not in sys.path:
    sys.path.append(str(Path(__file__).resolve().parent))

from profil_v30 import *  # noqa: E402,F401,F403

ROOT = Path(__file__).resolve().parent.parent
GAME = "rtype2"
ROM_SET_TITLE = "R-Type II (World)"
CPU = "V30"

# ---- La carte (P8b) : la variante M84 d'irem-m72 ----
# Faits de MAME 0.289 (irem/m72.cpp : rtype2, rtype2_map, m84_cpu1_common_map, m84_portmap, sound_rom_map,
# rtype2_sound_portmap ; m72_a.cpp : rtype2_sample_addr_w, sample_r, sample_w), lus et mesurés :
# - V30 à 8 MHz : ROM 0x00000-0x7FFFF, et 0xFFFF0-0xFFFFF qui lit 0x7FFF0 (ROM_RELOAD de h1/l1 en 0xC0000) ; RAM de
#   travail 0xE0000-0xE3FFF ; sprites 0xC0000-0xC03FF ; palettes 0xC8000 (sprites) et 0xD8000 (tuiles) ; plans
#   0xD0000 (A) et 0xD4000 (B) ; ligne de l'interruption raster écrite en 0xB0000 (mot) et DMA des sprites en
#   0xBC000 (octet bas), en mémoire ; 0xB4000 et 0xB0FFE ignorés.
# - Ports du V30 : 0x00 IN0, 0x02 IN1, 0x04 DSW en lecture ; 0x00 verrou du son, 0x02 compteurs, écran retourné et
#   image coupée (sans RESET du Z80), 0x40-0x43 le uPD71059, 0x80-0x87 les défilements.
# - Z80 à 3,579545 MHz, jamais tenu en RESET : ROM 0x0000-0xEFFF, RAM 0xF000-0xFFFF. Ports : 0x00-0x01 le YM2151 ;
#   0x80 lecture du verrou ; 0x80-0x81 écriture de l'adresse de la voix (en unités de 32 octets) ; 0x82 le DAC (et
#   l'adresse avance) ; 0x83 l'acquittement du verrou ; 0x84 lecture de la ROM des voix.
# - NMI du Z80 toutes les 128 µs (32 MHz / 8 / 512 = 7 812,5 Hz), qui joue les voix.
# - Le uPD71059 est programmé à la trame 410 (ICW1 17h, ICW2 20h, ICW4 0Fh) : INT 20h est la trame, comme sur R-Type.
CARTE = {
    "modele": "m84",
    "dsw_repos": 0xF7FF,      # 3 vies, Normal, 1C_1C, mode 1, sons de démo, verticale, sans arrêt (mesuré dans MAME)
}

# ---- Oracle MAME (P8a) : MAME 0.289, ensemble « rtype2 ». Adresses linéaires du V30. ----
ORACLE = {
    "set": "rtype2",
    # rtype2.zip, plus les 2 PROM et 4 PAL absentes, remplacées par des zéros dans ~/Downloads/rtype2/ (MAME ne les
    # lit jamais : il dit « WRONG CHECKSUMS » et tourne)
    "rompath": "~/Downloads",
    # Empreinte prise à l'entrée de INT 20h (trame) : lecture du vecteur en 0x80 (base du uPD71059 = 0x20). Comme sur
    # R-Type, la somme de contrôle de la ROM (7E00:02EB) lit aussi 0x80 et 0x81 au démarrage (trame 269) : deux
    # « interruptions » qui n'en sont pas, prises de la même façon par m72ref.
    "vecteur": 0x80,
    "zones": [
        ("ram", 0xE0000, 0xE3FFF),        # RAM de travail, pile comprise
        ("sprites", 0xC0000, 0xC03FF),
        ("palette1", 0xC8000, 0xC8BFF),   # sprites
        ("palette2", 0xD8000, 0xD8BFF),   # tuiles
        ("plan_a", 0xD0000, 0xD3FFF),
        ("plan_b", 0xD4000, 0xD7FFF),
        ("z80", 0xF000, 0xFFFF, "son"),   # RAM du Z80, dans son espace : le V30 ne la voit plus
    ],
    "registres": ["AW", "BW", "CW", "DW", "SP", "BP", "IX", "IY", "PS", "SS", "DS0", "DS1", "PC", "PSW"],
    "port_son": 0x00,                     # OUT 0x00 : commande au Z80
    "dma_memoire": 0xBC000,               # le DMA des sprites, écrit en mémoire (octet bas)
    "controles_memoire": (0xB0000,),      # la ligne de l'interruption raster, écrite en mémoire
    "port_dip": ":DSW",
    "ym": (0x00, 0x01),                   # ports du YM2151 côté Z80
    "dac": (0x80, 0x82),                  # adresse de la voix (0x80, 0x81) et DAC (0x82), côté Z80
    # Entrées des scripts de tests/controls -> (port MAME, champ MAME) : le bloc « common » de MAME, comme R-Type
    "entrees": {
        "coin1": [":IN1", "Coin 1"], "coin2": [":IN1", "Coin 2"],
        "start1": [":IN1", "1 Player Start"], "start2": [":IN1", "2 Players Start"],
        "service": [":IN1", "Service"], "service1": [":IN1", "Service 1"],
        "up1": [":IN0", "P1 Up"], "down1": [":IN0", "P1 Down"], "left1": [":IN0", "P1 Left"],
        "right1": [":IN0", "P1 Right"], "fire1": [":IN0", "P1 Button 1"], "force1": [":IN0", "P1 Button 2"],
        "up2": [":IN0", "P2 Up"], "down2": [":IN0", "P2 Down"], "left2": [":IN0", "P2 Left"],
        "right2": [":IN0", "P2 Right"], "fire2": [":IN0", "P2 Button 1"], "force2": [":IN0", "P2 Button 2"],
    },
    # Octets relevés à chaque empreinte (hors hachage) :
    # - 0xE0010 vaut 1 tant que le vaisseau du joueur est en jeu (0 avant le départ, pendant une explosion, après la
    #   fin de partie) : trouvé par vidage de la RAM dans MAME ;
    # - 0xE3803 est l'octet de réentrée de INT 20h (le gestionnaire de trame, 1040:00F8, fait « and byte [3803h],1 /
    #   mov byte [3803h],1 / ei », DS = E000h) : non nul à l'entrée, c'est une trame de ralentissement, comme 0x42F18
    #   sur R-Type (trouvé en P8c). Les références MAME de P8a ont été faites avant lui : leur colonne des témoins n'a
    #   que « vivant », sans effet sur la comparaison.
    # Deux octets de plus, mesurés en R2a, hors des témoins (le banc de P8c compare details.txt à l'octet avec les
    # témoins par défaut de m72ref) : 0xE38BD, le drapeau d'invulnérabilité (l'aide des scénarios : « tenir E38BD 1 ») ;
    # 0xE38BE, le chiffre du niveau en ASCII (« 1 » à « 6 », puis « 1 » au deuxième tour). m72ref --temoins les ajoute.
    "temoins": [("vivant", 0xE0010), ("reentree", 0xE3803)],
}
