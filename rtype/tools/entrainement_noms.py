#!/usr/bin/env python3
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
"""
Écrit la table des routines de R-Type pour l'affichage d'entraînement du jeu (ports/sdl/entrainement.c) : pour chaque
fonction de symbols.txt dans le segment 0x0040, son offset (la valeur que le jeu range en [objet+0]), son nom (sans
le préfixe « evtNN_ », comme generer.py de rtype-decompile) et la structure de son objet (les « param ... bp ... »,
sauf Objet, ObjetFixe, ObjetListe et Vaisseau). Ce sont les tables NOMS et TYPES de entrainement/generer.py
(rtype-decompile, commit 4314951), tirées ici de symbols.txt, qui en vient.

Usage : entrainement_noms.py symbols.txt SORTIE.c
"""
import re
import sys

CS = 0x0040
EXCLUS = {"Objet", "ObjetFixe", "ObjetListe", "Vaisseau"}

# Les familles, d'après le nom (lot F2, affichage d'entraînement réglable) : 1 un effet (explosions, éclats : on peut
# cacher leurs noms), 2 un tir ennemi (balles, projectiles : on peut ne montrer qu'eux et le vaisseau), 0 le reste. Les
# débris du boss 7 tombent sur le joueur : ce ne sont pas des effets.
EFFETS = re.compile(r"particule|etoile|explosion|eclat|gerbe_|fumee|etincelle|impact|lueur|flash")
TIRS = re.compile(r"balle|projectile")


def famille(nom):
    if TIRS.search(nom):
        return 2
    if EFFETS.search(nom):
        return 1
    return 0


def main(argv):
    if len(argv) != 2:
        print(__doc__)
        return 2
    noms, adresses, types = {}, {}, {}
    for ligne in open(argv[0], encoding="utf-8"):
        mots = ligne.split("#")[0].split()
        if len(mots) >= 3 and mots[1] == "func" and ":" in mots[0]:
            segment, decalage = (int(x, 16) for x in mots[0].split(":"))
            if segment != CS:
                continue
            nom = mots[2]
            court = nom[6:] if re.match(r"evt\d\d_", nom) else nom
            noms[decalage] = court
            adresses.setdefault(nom, []).append(decalage)
        elif len(mots) >= 5 and mots[0] == "param" and mots[2] == "bp" and mots[4] not in EXCLUS:
            for decalage in adresses.get(mots[1], []):
                types[decalage] = mots[4]
    # les « param » peuvent précéder leur fonction : deuxième passage
    for ligne in open(argv[0], encoding="utf-8"):
        mots = ligne.split("#")[0].split()
        if len(mots) >= 5 and mots[0] == "param" and mots[2] == "bp" and mots[4] not in EXCLUS:
            for decalage in adresses.get(mots[1], []):
                types[decalage] = mots[4]
    with open(argv[1], "w", encoding="utf-8") as f:
        f.write("/* Écrit par rtype/tools/entrainement_noms.py depuis symbols.txt : ne pas modifier à la main. */\n")
        f.write('#include "entrainement.h"\n\nconst entrainement_nom ENTRAINEMENT_NOMS[] = {\n')
        for d in sorted(noms):
            t = f'"{types[d]}"' if d in types else "0"
            f.write(f'\t{{ 0x{d:04X}u, "{noms[d]}", {t}, {famille(noms[d])} }},\n')
        f.write("};\n")
        f.write(f"const unsigned ENTRAINEMENT_N_NOMS = {len(noms)}u;\n")
        # les variables de la mémoire de travail (4000:), pour « Ce qui change » de la barre de debug
        variables = {}
        for ligne in open(argv[0], encoding="utf-8"):
            mots = ligne.split("#")[0].split()
            if len(mots) >= 4 and mots[1] == "var" and re.fullmatch(r"4[0-3][0-9A-F]{3}", mots[0]):
                variables[int(mots[0], 16) - 0x40000] = mots[2]
        f.write("\nconst entrainement_variable ENTRAINEMENT_VARIABLES[] = {\n")
        for d in sorted(variables):
            f.write(f'\t{{ 0x{d:04X}u, "{variables[d]}" }},\n')
        f.write("};\n")
        f.write(f"const unsigned ENTRAINEMENT_N_VARIABLES = {len(variables)}u;\n")
    print(f"{len(noms)} routines nommées, {len(types)} typées -> {argv[1]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
