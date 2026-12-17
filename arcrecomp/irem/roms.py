# license:BSD-3-Clause
# copyright-holders:ArcRecomp
"""
Nom :         roms.py
Description : les ROM d'un jeu des cartes Irem (M72, M84...) : l'espace du V30, la table C du banc commun, et
              l'interface que le noyau attend du module de ROM d'un profil (R2b)
Version :     0.2.0
Créé :        10-12-2026
Modifié :     10-12-2026
Auteur :      ArcRecomp

Le chargement lui-même est commun à toutes les cartes : roms.py, à la racine du noyau (Rom, Ensemble, reconnaitre,
region, extraire). Ce module y ajoute ce qui est propre aux cartes Irem à V30 :
- EnsembleIrem : un Ensemble avec la région du programme (« maincpu ») et les zones de cette région que le code du V30
  lit (visibles) ;
- espace_v30(ensemble, roms) : l'espace du V30 tel que son code le voit, 1 Mo : la région du programme dans les zones
  visibles, 0xFF ailleurs (de la RAM, des registres, ou rien ; jamais du code) ;
- table_c(ensemble, garde) : l'en-tête C de la table des puces, que le banc commun (irem/banc/) lit pour charger un
  dossier extrait ;
- interface(ensemble) : load_set(source) et build_program(roms), l'interface que le noyau attend de game_profile.rom.
"""
from dataclasses import dataclass

import roms as commun
from roms import Rom, extraire, reconnaitre, region  # noqa: F401  (repris pour les modules de ROM des jeux)


@dataclass(frozen=True)
class EnsembleIrem(commun.Ensemble):
    programme: str = "maincpu"  # la région du programme du V30
    visibles: tuple = ()        # les zones (début, fin) de cette région que le code du V30 lit ; la première est la
                                # ROM que la carte reçoit (m72_charger_image, m72_charger_m84)
    son: str = None             # la région du programme du Z80, s'il a une ROM (M84 : « soundcpu »)
    voix: str = None            # la région des voix du DAC (M84 : « samples »)
    image: tuple = ()           # les régions des graphismes pour le rendu : (sprites, tuiles A, tuiles B ou None)


def espace_v30(ensemble, roms):
    """L'espace du V30 (1 Mo) tel que le code le voit : la région du programme dans les zones visibles, 0xFF ailleurs."""
    programme = region(ensemble, roms, ensemble.programme)
    espace = bytearray(b"\xff" * 0x100000)
    for debut, fin in ensemble.visibles:
        espace[debut:fin] = programme[debut:fin]
    return bytes(espace)


def table_c(ensemble, garde):
    """L'en-tête C de la table des puces, pour le banc commun (irem/banc/roms.c). Le banc sait poser ROM_LOAD et
    ROM_LOAD16_BYTE, un seul morceau, jusqu'à trois ROM_RELOAD : c'est tout ce que demandent les cartes Irem."""
    regions = list(ensemble.regions)
    lignes = [
        "/* Écrit par arcrecomp/irem/roms.py depuis le profil du jeu : la table des puces de l'ensemble MAME, sans aucun",
        f" * octet de ROM. Ensemble « {ensemble.nom} ». */",
        f"#ifndef {garde}",
        f"#define {garde}",
        "",
        '#include "banc_roms.h"',
        "",
        f'#define BANC_ENSEMBLE "{ensemble.nom}"',
        f"#define BANC_NOMBRE_REGIONS {len(regions)}",
        f"#define BANC_NOMBRE_ROMS {len(ensemble.roms)}",
        "",
        "static const banc_region BANC_REGIONS[BANC_NOMBRE_REGIONS] = {",
    ]
    for nom in regions:
        lignes.append(f'\t{{ "{nom}", 0x{ensemble.regions[nom]:X}u, 0x{ensemble.fond.get(nom, 0):02X}u }},')
    lignes += ["};", "", "static const banc_rom BANC_ROMS[BANC_NOMBRE_ROMS] = {"]
    for rom in ensemble.roms:
        if rom.charge not in ("octet", "entrelace") or rom.morceaux or len(rom.recharges) > 3:
            raise SystemExit(f"{rom.nom} : le banc commun ne sait pas poser cette puce ({rom.charge}, morceaux, "
                             f"{len(rom.recharges)} ROM_RELOAD)")
        recharges = list(rom.recharges) + [0xFFFFFFFF] * (3 - len(rom.recharges))
        lignes.append(f'\t{{ "{rom.nom}", {regions.index(rom.region)}, 0x{rom.decalage:X}u, 0x{rom.taille:X}u, '
                      f'0x{rom.crc:08X}u, {int(rom.charge == "entrelace")}, '
                      f'{{ {", ".join(f"0x{r:X}u" for r in recharges)} }} }},')
    lignes += ["};", "", "#endif", ""]
    return "\n".join(lignes)


def interface(ensemble, regions_du_programme=None):
    """load_set et build_program, l'interface que le noyau attend du module de ROM d'un profil (game_profile.rom)."""
    regions = regions_du_programme or (ensemble.programme,)

    def load_set(source):
        return reconnaitre(ensemble, source, regions)

    def build_program(roms):
        return espace_v30(ensemble, roms)

    return load_set, build_program
