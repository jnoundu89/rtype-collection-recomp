#!/usr/bin/env python3
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
"""
Traduit le programme du V30 de R-Type Leo en C : lance le recompile.py du noyau (tools/core, ou ARCRECOMP_NOYAU), qui
passe la main au traducteur du profil (TRANSLATOR = "v30.translate").

Usage : python3 -I tools/recompile.py [DOSSIER_OU_ZIP_DES_ROM] [--sortie DOSSIER]
Écrit build/generated/ (jamais dans git : c'est le programme du jeu).
"""
import runpy
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import noyau  # noqa: E402  (le noyau et tools/ sur le chemin)

sys.argv[0] = str(noyau.NOYAU / "recompile.py")
runpy.run_path(str(noyau.NOYAU / "recompile.py"), run_name="__main__")
