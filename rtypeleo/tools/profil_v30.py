# R-Type Leo (Irem, 1992, carte M92) : ce que l'analyse statique et la traduction du V33 (tools/core/v30/) doivent savoir du
# jeu (phase L5). Le profil du jeu (game_profile.py) le reprend par « from profil_v30 import * ».
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Faits relevés dans m92ref --couverture sur demo, partie, aleatoire et sensibilite (build/couv/) et dans MAME 0.289 :
# - RESET : FFFF:0000 lit 0x7FFF0 : JMP FAR 3000:0000. Les 16 octets du vecteur de RESET sont la zone 0xFFFF0-0xFFFFF.
# - Le uPD71059 est programmé à la trame 13 : ICW2 = 08h, masque F2h. INT 08h (VBLANK) va en 3000:0964, INT 0Ah (raster)
#   en 3000:0910, INT 0Bh (réponse du son) en 3000:08DC. La table des vecteurs est en ROM (0x00000-0x003FF).
# - Le code exécuté est dans trois segments : 0000 (0x00040-0x0FEB7), 2000 (0x2DCDE-0x2EA0C) et 3000 (0x30000-0x3E3B0).
#   Les limites exactes ne sont pas connues (pas de décompilation) : ce sont les racines qui décident.
import rtypeleo_rom as rom  # noqa: F401

TRANSLATOR = "v30.translate"
DECOMPILER = "v30.decompile"
BOARD_VECTORS = range(0x08, 0x10)    # le uPD71059 de la M92 : base 08
GUARD = "RTYPELEO"
CPU = "V33"
CODE_ZONES = (
    (0x0000, 0x00040, 0x10000),       # le code du premier segment, après le début de la table des vecteurs
    (0x2000, 0x20000, 0x30000),
    (0x3000, 0x30000, 0x40000),
    (0x7FFF, 0x7FFF8, 0x80000),       # le gestionnaire par défaut des vecteurs (7FFF:0008)
    (0xFFFF, 0xFFFF0, 0x100000),      # le RESET : JMP FAR, lu en 0x7FFF0
)
RESET = (0xFFFF, 0x0000)
VECTORS = 16                          # la table n'a que 16 vecteurs : au-delà, ce sont des données
VECTEURS_IGNORES = (2, 3)             # 0000:0000 : NMI et le suivant, jamais pris
WAITS = {0x30792: 0x3078C}   # la boucle qui attend le compteur de trame (cmp ss:[32h],2 ; bnc) : mesurée, 36 % des instructions de partie
RACINES_PROFIL = ()
POINTEURS_ECARTES = {}
TEMOIN_TRAME = None
NOM_JEU = "R-Type Leo"
NOMS_RACINES = {0x30964: "irq_vblank", 0x30910: "irq_raster", 0x308DC: "irq_reponse_son", 0xFFFF0: "reset"}

# Les adresses exécutées dans les scénarios (m92ref --couverture) : le programme de Leo a des données au milieu du code
# (l'analyse qui suit toute suite d'instruction décode ces données et se chevauche) ; seul ce qui a été exécuté est traduit,
# le reste passe par l'interpréteur de secours. Elles viennent de build/couverture, ou à défaut du fichier versionné qui les
# résume (executees_v33.txt, écrit par ecrire_executees.py) : une copie neuve du dépôt donne le même C.
def _executees():
    from pathlib import Path
    dossier = Path(__file__).resolve().parent.parent / "build" / "couverture"
    adresses = set()
    if not dossier.is_dir():
        for ligne in (Path(__file__).resolve().parent / "executees_v33.txt").read_text(encoding="utf-8").splitlines():
            if ligne.startswith("#"):
                continue
            debut, _, ecarts = ligne.partition(" ")
            adresse = int(debut, 16)
            adresses.add(adresse)
            for ecart in ecarts:
                adresse += int(ecart)
                adresses.add(adresse)
        return adresses
    for fichier in sorted(dossier.glob("*.txt")):
        for ligne in fichier.read_text(encoding="utf-8").splitlines():
            if ligne.startswith("X "):
                adresses.add(int(ligne.split()[2], 16))
    return adresses or None


EXECUTEES = _executees()


# ---- Le V35 (programme du son) : même profil, choisi par RTYPELEO_CPU=V35 (L5c) ----
# Le V35 voit sa ROM en 0x00000-0x1FFFF (soundcpu, 128 Ko, chiffrée) ; son RESET FFFF:0000 est le miroir de ses 16 derniers octets.
# L'analyse lit les opcodes par la table de déchiffrement (build/v35_dechiffrement.bin, mesurée dans MAME, hors git) : tout
# le code exécuté l'est en mode sécurisé (MF = 0), mesuré dans m92ref --couverture-son sur les 4 scénarios.
import os as _os
if _os.environ.get("RTYPELEO_CPU") == "V35":
    import types as _types
    from pathlib import Path as _Path
    CPU = "V35"
    TABLE = (_Path(__file__).resolve().parent.parent / "build" / "v35_dechiffrement.bin").read_bytes()
    GUARD = "RTYPELEO_V35"
    CODE_ZONES = ((0x0040, 0x00000, 0x20000), (0xFFFF, 0xFFFF0, 0x100000))
    VECTORS = 0
    VECTEURS_IGNORES = ()
    NOM_JEU = "R-Type Leo (son, V35)"
    NOMS_RACINES = {0xFFFF0: "reset"}
    SYMBOLES = _Path(__file__).resolve().parent.parent / "symbols_v35.txt"
    WAITS = {0x841: 0x841}      # la boucle sur elle-même où le V35 attend ses interruptions (96 % de ses instructions)

    def _build_v35(puces):
        region = _rom_mod.roms.region(_rom_mod.ENSEMBLE, puces, "soundcpu")
        image = bytearray(b"\xff" * 0x100000)
        image[:len(region)] = region
        image[0xFFFF0:0x100000] = region[len(region) - 16:]
        return bytes(image)

    _rom_mod = rom
    rom = _types.SimpleNamespace(load_set=_rom_mod.load_set, build_program=_build_v35)

    # Tout le code que l'analyse atteint (549 fonctions, 1 442 instructions), pas seulement les 1 373 instructions vues dans les
    # scénarios : l'analyse du V35 est propre, et le jeu n'a pas d'interpréteur de secours pour lui (sans la table de
    # déchiffrement, qui sort de MAME : irem-m92/src/nec_v35.inc, perdre_v35)
    EXECUTEES = None
