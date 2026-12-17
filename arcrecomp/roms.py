# license:BSD-3-Clause
# copyright-holders:ArcRecomp
"""
Nom :         roms.py
Description : le chargeur commun des ROM d'un jeu, conduit par la description de son ensemble MAME (ROM_START) :
              reconnaissance des fichiers par leur contenu, régions, extraction (R2b)
Version :     0.1.0
Créé :        10-12-2026
Modifié :     10-12-2026
Auteur :      ArcRecomp

Commun à toutes les cartes. Ce qui est propre à une famille (l'espace du V30 des cartes Irem, la table C de leur banc :
irem/roms.py ; l'espace du 68000 de la Neo Geo...) s'appuie sur ce module.

Le jeu décrit son ensemble comme MAME le fait dans ROM_START (Ensemble, Rom) ; aucun octet de ROM n'est jamais dans
cette description : des noms, des tailles, des empreintes, des adresses.
- Rom(nom, region, decalage, taille, crc, sha1, ...) :
  - charge : « octet » (ROM_LOAD), « entrelace » (ROM_LOAD16_BYTE : un octet sur deux), « mot_inverse »
    (ROM_LOAD16_WORD_SWAP : les octets échangés deux à deux) ;
  - morceaux : ROM_CONTINUE, la puce chargée par morceaux successifs, ((décalage dans la région, longueur lue dans
    la puce), ...) ; par défaut un seul morceau, (decalage, taille) ;
  - recharges : ROM_RELOAD, la puce chargée encore, en entier, à ces décalages.
- Ensemble(nom, regions, roms, fond) : les régions {nom: taille} et leur octet de remplissage (0 par défaut, comme
  MAME ; ROMREGION_ERASEFF : 0xFF).

Fonctions :
- reconnaitre(ensemble, sources, regions=None) : {nom de MAME: octets}, chaque puce reconnue par sa taille, son CRC32
  et son SHA-1, et non par son nom (les archives qui circulent ne nomment pas toutes les puces comme MAME), dans un
  ou plusieurs dossiers ou archives zip (le zip du jeu, et celui d'un BIOS) ; une puce absente arrête tout ;
- region(ensemble, roms, nom) : une région remplie comme MAME la remplit ;
- extraire(ensemble, sources, dossier, regions=None) : chaque puce utile sous son nom de MAME (hors git).
"""
import hashlib
import zipfile
import zlib
from dataclasses import dataclass, field
from pathlib import Path

CHARGES = ("octet", "entrelace", "mot_inverse")


@dataclass(frozen=True)
class Rom:
    nom: str                    # le nom de MAME 0.289
    region: str                 # la région de MAME (« maincpu », « soundcpu », « sprites », « tiles0 »...)
    decalage: int               # dans la région (le premier morceau)
    taille: int                 # la taille de la puce
    crc: int
    sha1: str
    charge: str = "octet"       # octet, entrelace (ROM_LOAD16_BYTE) ou mot_inverse (ROM_LOAD16_WORD_SWAP)
    recharges: tuple = ()       # ROM_RELOAD : d'autres décalages, pour la puce entière
    morceaux: tuple = ()        # ROM_CONTINUE : ((décalage, longueur), ...) ; vide : ((decalage, taille),)

    def __post_init__(self):
        if self.charge not in CHARGES:
            raise ValueError(f"{self.nom} : charge inconnue {self.charge!r}")
        if self.morceaux and sum(longueur for _, longueur in self.morceaux) != self.taille:
            raise ValueError(f"{self.nom} : les morceaux ne font pas la taille de la puce")

    def pieces(self):
        return self.morceaux or ((self.decalage, self.taille),)


@dataclass(frozen=True)
class Ensemble:
    nom: str                    # l'ensemble de MAME (« rtype », « rtype2 », « mslug »)
    regions: dict               # {nom de région: taille}
    roms: tuple                 # les Rom
    fond: dict = field(default_factory=dict)   # {région: octet de remplissage} (0 sinon, comme MAME)

    def roms_de(self, regions=None):
        return tuple(r for r in self.roms if regions is None or r.region in regions)


def _sources(sources):
    if isinstance(sources, (str, Path)):
        return [Path(sources).expanduser()]
    return [Path(s).expanduser() for s in sources]


def _candidats(sources, taille_max):
    """Chaque fichier des dossiers et des archives, par son contenu (pas plus gros que la plus grosse puce)."""
    for source in _sources(sources):
        if source.is_dir():
            for chemin in sorted(source.iterdir()):
                if chemin.is_file() and chemin.stat().st_size <= taille_max:
                    yield chemin.read_bytes()
        elif zipfile.is_zipfile(source):
            with zipfile.ZipFile(source) as archive:
                for info in archive.infolist():
                    if not info.is_dir() and info.file_size <= taille_max:
                        yield archive.read(info)
        else:
            raise SystemExit(f"{source} : ni un dossier ni une archive zip")


def reconnaitre(ensemble, sources, regions=None):
    """{nom de MAME: octets} des puces des régions demandées (toutes par défaut), reconnues par leur contenu."""
    table = ensemble.roms_de(regions)
    attendues = {}
    for rom in table:
        attendues.setdefault((rom.taille, rom.crc), []).append(rom)
    trouvees = {}
    taille_max = max((r.taille for r in table), default=0)
    for octets in _candidats(sources, taille_max):
        candidates = attendues.get((len(octets), zlib.crc32(octets)))
        if candidates:
            sha1 = hashlib.sha1(octets).hexdigest()
            for rom in candidates:
                if rom.sha1 == sha1:
                    trouvees[rom.nom] = octets
    manquantes = [r.nom for r in table if r.nom not in trouvees]
    if manquantes:
        noms = ", ".join(str(s) for s in _sources(sources))
        raise SystemExit(f"{noms} : il manque {', '.join(manquantes)} (ensemble MAME « {ensemble.nom} »)")
    return trouvees


def _poser(tampon, charge, octets, decalage):
    if charge == "entrelace":
        tampon[decalage:decalage + 2 * len(octets):2] = octets
    elif charge == "mot_inverse":
        morceau = bytearray(octets)
        morceau[0::2], morceau[1::2] = octets[1::2], octets[0::2]
        tampon[decalage:decalage + len(octets)] = morceau
    else:
        tampon[decalage:decalage + len(octets)] = octets


def poser_rom(tampon, rom, octets):
    """La puce dans sa région, comme MAME l'y pose : ses morceaux à la suite, puis ses recharges."""
    lu = 0
    for decalage, longueur in rom.pieces():
        _poser(tampon, rom.charge, octets[lu:lu + longueur], decalage)
        lu += longueur
    for decalage in rom.recharges:
        _poser(tampon, rom.charge, octets, decalage)


def region(ensemble, roms, nom):
    """La région 'nom' remplie comme MAME la remplit."""
    tampon = bytearray(bytes((ensemble.fond.get(nom, 0),)) * ensemble.regions[nom])
    for rom in ensemble.roms_de((nom,)):
        poser_rom(tampon, rom, roms[rom.nom])
    return bytes(tampon)


def extraire(ensemble, sources, dossier, regions=None):
    """Chaque puce utile sous son nom de MAME, dans 'dossier' (hors git)."""
    dossier = Path(dossier)
    dossier.mkdir(parents=True, exist_ok=True)
    roms = reconnaitre(ensemble, sources, regions)
    for nom, octets in roms.items():
        (dossier / nom).write_bytes(octets)
    return roms
