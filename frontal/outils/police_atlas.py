#!/usr/bin/env python3
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
"""
Rend la police du style « moderne » du menu (Atkinson Hyperlegible, SIL OFL 1.1, tiers/atkinson-hyperlegible/) en
images, pendant la construction : pour chaque graisse et chaque taille, une planche de niveaux d'alpha (8 bits) et la
place de chaque signe. Le jeu n'embarque que ces images (un fichier C écrit ici) et la licence ; aucun code de
tramage tiers n'entre dans le jeu. Pillow sert ici seulement (image localhost/arcrecomp-build:3).

Usage : police_atlas.py DOSSIER_DE_LA_POLICE SORTIE.c
"""
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

TAILLES = (14, 18, 22, 28, 36, 46)                    # pixels par em
GRAISSES = (("Regular", 0), ("Bold", 1))
SIGNES = ([chr(c) for c in range(32, 127)]
          + list("àâäçéèêëîïôöùûüÿœæÀÂÄÇÉÈÊËÎÏÔÖÙÛÜŸŒÆ«»‹›’…°×÷·"))
LARGEUR_PLANCHE = 1024


def planche(chemin, taille):
    police = ImageFont.truetype(str(chemin), taille)
    ascendante, descendante = police.getmetrics()
    rendus = []
    for s in SIGNES:
        x0, y0, x1, y1 = police.getbbox(s)        # par rapport à l'origine en haut à gauche (ancre « la »)
        avance = police.getlength(s)
        l, h = max(0, x1 - x0), max(0, y1 - y0)
        image = Image.new("L", (max(l, 1), max(h, 1)), 0)
        if l and h:
            ImageDraw.Draw(image).text((-x0, -y0), s, font=police, fill=255)
        rendus.append((s, x0, y0, l, h, int(round(avance)), image))
    # rangées simples, une marge d'un point entre les signes
    x = y = hauteur_rangee = 0
    places = []
    for s, x0, y0, l, h, avance, image in rendus:
        if x + l + 1 > LARGEUR_PLANCHE:
            x, y, hauteur_rangee = 0, y + hauteur_rangee + 1, 0
        places.append((s, x, y, l, h, x0, y0, avance, image))
        x += l + 1
        hauteur_rangee = max(hauteur_rangee, h)
    hauteur = y + hauteur_rangee + 1
    atlas = Image.new("L", (LARGEUR_PLANCHE, hauteur), 0)
    for s, px, py, l, h, x0, y0, avance, image in places:
        if l and h:
            atlas.paste(image, (px, py))
    return ascendante, descendante, atlas, places


def main(argv):
    if len(argv) != 2:
        print(__doc__)
        return 2
    dossier, sortie = Path(argv[0]), Path(argv[1])
    lignes = ["/* Écrit par frontal/outils/police_atlas.py : Atkinson Hyperlegible (Copyright 2020 Braille Institute of",
              " * America, Inc., SIL Open Font License 1.1, tiers/atkinson-hyperlegible/OFL.txt), rendue en images. */",
              '#include "frontal/police_lisse.h"', ""]
    polices = []
    for nom, gras in GRAISSES:
        for taille in TAILLES:
            ascendante, descendante, atlas, places = planche(dossier / f"AtkinsonHyperlegible-{nom}.ttf", taille)
            ident = f"{nom.lower()}_{taille}"
            octets = atlas.tobytes()
            lignes.append(f"static const uint8_t ALPHA_{ident}[{len(octets)}] = {{")
            for i in range(0, len(octets), 32):
                lignes.append("\t" + ",".join(str(b) for b in octets[i:i + 32]) + ",")
            lignes.append("};")
            lignes.append(f"static const frontal_glyphe_lisse GLYPHES_{ident}[{len(places)}] = {{")
            for s, px, py, l, h, x0, y0, avance, image in places:
                lignes.append(f"\t{{ {ord(s)}u, {px}, {py}, {l}, {h}, {x0}, {y0}, {avance} }},")
            lignes.append("};")
            polices.append(f"\t{{ {taille}, {gras}, {ascendante}, {descendante}, {len(places)}, GLYPHES_{ident}, "
                           f"ALPHA_{ident}, {atlas.width}, {atlas.height} }},")
    lignes.append("const frontal_police_lisse FRONTAL_POLICES_LISSES[] = {")
    lignes += polices
    lignes.append("};")
    lignes.append(f"const int FRONTAL_N_POLICES_LISSES = {len(polices)};")
    sortie.write_text("\n".join(lignes) + "\n", encoding="utf-8")
    print(f"{len(polices)} planches, {len(SIGNES)} signes chacune -> {sortie}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
