# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
"""
Met le noyau ArcRecomp et les outils du jeu sur le chemin de Python, pour les scripts de tools/.

Le noyau est le sous-module tools/core. Tant qu'il n'est pas à jour (le noyau en cours de travail n'est pas encore
validé dans git), ARCRECOMP_NOYAU désigne un autre dossier du noyau, par exemple ~/ArcRecomp/arcrecomp.
"""
import os
import sys
from pathlib import Path

OUTILS = Path(__file__).resolve().parent
RACINE = OUTILS.parent
NOYAU = Path(os.environ.get("ARCRECOMP_NOYAU", OUTILS / "core")).expanduser().resolve()
for chemin in (str(OUTILS), str(NOYAU)):
    if chemin in sys.path:
        sys.path.remove(chemin)
sys.path[:0] = [str(NOYAU), str(OUTILS)]
