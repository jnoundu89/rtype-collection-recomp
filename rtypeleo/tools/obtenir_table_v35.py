#!/usr/bin/env python3
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
"""
Écrit build/v35_dechiffrement.bin (hors git) : la table de déchiffrement des opcodes du V35 de R-Type Leo, lue dans le source
de MAME 0.289 (src/mame/irem/irem_cpu.cpp, BSD-3-Clause, Bryan McPhail), téléchargé à la demande. Elle ne sert qu'à traduire
le programme du son (tools/recompile.py avec RTYPELEO_CPU=V35) ; elle ne va ni dans git, ni dans le jeu.

Le même fichier que tools/construire_table_v35.sh, qui le demande au cœur de MAME compilé : sans compilateur ni conteneur.

Usage : python3 -I tools/obtenir_table_v35.py [irem_cpu.cpp]     (sans fichier : le téléchargement)
"""
import hashlib
import re
import sys
import urllib.request
from pathlib import Path

ADRESSE = "https://raw.githubusercontent.com/mamedev/mame/mame0289/src/mame/irem/irem_cpu.cpp"
SHA256 = "72f71a2015025bc10fcd4bdf0536e1b659f8234707dcdbdc16c18dd60e935703"
SORTIE = Path(__file__).resolve().parent.parent / "build" / "v35_dechiffrement.bin"


def main(arguments):
    if arguments:
        texte = Path(arguments[0]).read_text(encoding="utf-8", errors="replace")
    else:
        with urllib.request.urlopen(ADRESSE, timeout=60) as reponse:
            texte = reponse.read().decode("utf-8", errors="replace")
    inconnu = re.search(r"#define\s+xxxx\s+(0x[0-9a-fA-F]+)", texte)
    corps = re.search(r"rtypeleo_decryption_table\[256\]\s*=\s*\{(.*?)\};", texte, re.S)
    if not inconnu or not corps:
        raise SystemExit("irem_cpu.cpp : table introuvable (une autre version de MAME ?)")
    sans_notes = re.sub(r"/\*.*?\*/|//[^\n]*", "", corps.group(1), flags=re.S)
    table = bytes(int(inconnu.group(1) if mot == "xxxx" else mot, 16) for mot in re.findall(r"xxxx|0x[0-9a-fA-F]+", sans_notes))
    if len(table) != 256 or hashlib.sha256(table).hexdigest() != SHA256:
        raise SystemExit(f"table inattendue ({len(table)} octets) : celle de MAME 0.289 est attendue")
    SORTIE.parent.mkdir(parents=True, exist_ok=True)
    SORTIE.write_bytes(table)
    print(f"{SORTIE} : 256 octets (ne jamais le mettre dans git)")


if __name__ == "__main__":
    main(sys.argv[1:])
