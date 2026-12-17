#!/usr/bin/env python3
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
"""
Met les bornes du carrousel (frontal/borne.h) dans un fichier C : pour chaque clé, CLE.png (de face) et CLE_cote.png (de trois
quarts, l'avant tourné vers la gauche). Dans chaque image, les deux plus grandes surfaces noires sont l'écran et le fronton :
elles deviennent transparentes, et les quatre coins où tendre la démonstration et le logo sont mesurés ici.

Usage : bornes_c.py DOSSIER SORTIE.h CLE...     (Python seul, sans Pillow)
"""
import struct
import sys
import zlib
from pathlib import Path

NOIR = 14                                             # une surface vide : aucune composante au-delà
TROU_MIN = 1000                                       # points


def lire_png(chemin):
    """(largeur, hauteur, rangées de (r, v, b, a)) d'un PNG à 8 bits par composante, RVB ou RVBA, sans entrelacement"""
    octets, i, donnees = chemin.read_bytes(), 8, b""
    while i < len(octets):
        n = struct.unpack(">I", octets[i:i + 4])[0]
        genre = octets[i + 4:i + 8]
        if genre == b"IHDR":
            l, h, bits, couleur, _, _, entrelace = struct.unpack(">IIBBBBB", octets[i + 8:i + 21])
            if bits != 8 or couleur not in (2, 6) or entrelace:
                sys.exit(f"{chemin} : PNG RVB ou RVBA à 8 bits attendu")
        elif genre == b"IDAT":
            donnees += octets[i + 8:i + 8 + n]
        i += 12 + n
    c = 4 if couleur == 6 else 3
    brut, pas, avant, rangees = zlib.decompress(donnees), l * c, bytearray(l * c), []
    for y in range(h):
        filtre, o = brut[y * (pas + 1)], bytearray(brut[y * (pas + 1) + 1:(y + 1) * (pas + 1)])
        for x in range(pas):
            a, b, d = (o[x - c] if x >= c else 0), avant[x], (avant[x - c] if x >= c else 0)
            if filtre == 4:
                p = a + b - d
                pa, pb, pd = abs(p - a), abs(p - b), abs(p - d)
                o[x] = (o[x] + (a if pa <= pb and pa <= pd else b if pb <= pd else d)) & 255
            else:
                o[x] = (o[x] + (0, a, b, (a + b) // 2)[filtre]) & 255
        rangees.append([tuple(o[x * c:x * c + 3]) + ((o[x * c + 3],) if c == 4 else (255,)) for x in range(l)])
        avant = o
    return l, h, rangees


def trous(l, h, px):
    """Les surfaces noires d'un seul tenant, de la plus grande à la plus petite"""
    reste = {(x, y) for y in range(h) for x in range(l) if px[y][x][3] and max(px[y][x][:3]) <= NOIR}
    surfaces = []
    while reste:
        pile = [reste.pop()]
        surface = set(pile)
        while pile:
            x, y = pile.pop()
            for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if p in reste:
                    reste.remove(p)
                    surface.add(p)
                    pile.append(p)
        if len(surface) >= TROU_MIN:
            surfaces.append(surface)
    return sorted(surfaces, key=len, reverse=True)


def bord(points, signe, part):
    """La droite v = a u + b qui suit un bord (sa partie du milieu) et laisse toute la surface du même côté ; 'part' : jusqu'où
    le bord peut pencher, en part de la surface (au-delà, c'est un autre bord)"""
    u0, u1 = min(u for u, _ in points), max(u for u, _ in points)
    extreme = {}
    for u, v in points:
        extreme[u] = v if u not in extreme else (min if signe < 0 else max)(v, extreme[u])
    tous = [v for _, v in points]
    v0, pente_max = (min if signe < 0 else max)(tous), part * (max(tous) - min(tous))
    extreme = {u: v for u, v in extreme.items() if abs(v - v0) <= pente_max}
    milieu = sorted((u, v) for u, v in extreme.items() if u0 + (u1 - u0) * 0.1 <= u <= u0 + (u1 - u0) * 0.9)
    # (la pente du milieu : celle que le manche, devant l'écran, ne dérange pas)
    loin = (milieu[-1][0] - milieu[0][0]) / 3
    pentes = sorted((w[1] - v[1]) / (w[0] - v[0]) for v in milieu for w in milieu if w[0] - v[0] >= loin)
    a = pentes[len(pentes) // 2]
    a = 0 if abs(a) < 0.012 else a
    ecarts = [v - a * u for u, v in extreme.items()]
    return a, (min(ecarts) - 0.5 if signe < 0 else max(ecarts) + 0.5)


def coins(surface):
    """Bas gauche, bas droit, haut gauche, haut droit (en points, les bords des points)"""
    xy, yx = [(x + 0.5, y + 0.5) for x, y in surface], [(y + 0.5, x + 0.5) for x, y in surface]
    haut, bas, gauche, droite = bord(xy, -1, 0.4), bord(xy, 1, 0.4), bord(yx, -1, 0.12), bord(yx, 1, 0.12)
    sortie = []
    for a, b in (bas, haut):
        for c, d in (gauche, droite):
            x = (c * b + d) / (1 - a * c)
            sortie.append((x, a * x + b))
    return sortie


def vue(nom, chemin):
    l, h, px = lire_png(chemin)
    surfaces = trous(l, h, px)
    if len(surfaces) < 2:
        sys.exit(f"{chemin} : l'écran et le fronton ne se trouvent pas")
    ecran, fronton = surfaces[:2]
    vides = ecran | fronton
    palette, indices = [(0, 0, 0, 0)], []
    for y in range(h):
        for x in range(l):
            c = (0, 0, 0, 0) if (x, y) in vides or px[y][x][3] < 128 else px[y][x][:3] + (255,)
            if c not in palette:
                palette.append(c)
            indices.append(palette.index(c))
    if len(palette) > 256:
        sys.exit(f"{chemin} : plus de 255 couleurs")
    suites, i = [], 0
    while i < len(indices):
        n = 1
        while n < 255 and i + n < len(indices) and indices[i + n] == indices[i]:
            n += 1
        suites += [n, indices[i]]
        i += n
    lignes = [f"static const uint32_t {nom}_couleurs[] = {{"]
    for k in range(0, len(palette), 8):
        lignes.append("\t" + ", ".join("0x%02X%02X%02X%02Xu" % (a, r, v, b) for r, v, b, a in palette[k:k + 8]) + ",")
    lignes += ["};", f"static const uint8_t {nom}_points[] = {{"]
    for k in range(0, len(suites), 32):
        lignes.append("\t" + ",".join(str(v) for v in suites[k:k + 32]) + ",")
    lignes.append("};")
    quad = lambda s: "{ " + ", ".join("{ %.2ff, %.2ff }" % c for c in coins(s)) + " }"
    xs = [x for y in range(h) for x in range(l) if px[y][x][3] >= 128]
    champ = (f"\t{{ {l}, {h}, {min(xs)}, {max(xs) + 1}, {nom}_couleurs, {nom}_points, sizeof({nom}_points),\n"
             f"\t\t{quad(ecran)},\n\t\t{quad(fronton)} }},")
    print(f"{chemin.name} : {len(palette)} couleurs, {len(suites)} octets, écran {quad(ecran)}, fronton {quad(fronton)}")
    return lignes, champ


def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 2
    dossier, sortie = Path(argv[0]), Path(argv[1])
    lignes = ["/* Écrit par frontal/outils/bornes_c.py depuis les images de bornes/ : ne pas modifier à la main. */",
              '#include "frontal/borne.h"', ""]
    for cle in argv[2:]:
        face, cote = vue(f"{cle}_face", dossier / f"{cle}.png"), vue(f"{cle}_cote", dossier / f"{cle}_cote.png")
        lignes += face[0] + cote[0] + [f"static const borne BORNE_{cle.upper()} = {{", face[1], cote[1], "};", ""]
    sortie.write_text("\n".join(lignes), encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
