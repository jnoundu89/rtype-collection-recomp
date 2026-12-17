# R-Type II (Irem, 1989, carte M84) : ce que l'analyse statique et la traduction du V30 (tools/core/v30/) doivent savoir
# du jeu (phase P8c). Le profil du jeu (game_profile.py) le reprend par « from profil_v30 import * ».
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# Faits relevés dans la ROM de l'utilisateur (tools/analyser.py) et dans MAME 0.289 (irem/m72.cpp, rtype2) :
# - RESET : FFFF:0000 lit 0x7FFF0 (rtype2_rom.py) : DI, puis BR 1040h:0000h. Deux instructions, d'où la zone
#   0xFFFF0-0xFFFFF.
# - Le uPD71059 est programmé en 1040:003D (ICW1 17h, ICW2 20h, ICW4 0Fh) : la base est 20h, comme sur R-Type.
#   INT 20h (trame) va en 1040:00F8, INT 21h en 1040:00F6, INT 22h (ligne raster) en 1040:032A, les 253 autres en
#   1040:00F7. La table des vecteurs est en ROM (0x00000-0x003FF).
# - Le code est dans trois segments : 1040 (le jeu, à partir de 0x10400), 2040 (à partir de 0x20400) et 7E00 (le
#   démarrage et les tests, 0x7E000-0x7FFFF). Les limites exactes ne sont pas connues (pas de décompilation) : la zone
#   de code est toute la ROM au-dessus de la table des vecteurs ; ce sont les racines qui décident.
import rtype2_rom as rom  # noqa: F401

TRANSLATOR = "v30.translate"
GUARD = "RTYPE2"
CODE_ZONES = (
    (0x1040, 0x00400, 0x80000),       # la ROM du programme, hors de la table des vecteurs
    (0xFFFF, 0xFFFF0, 0x100000),      # le RESET : DI et BR, lus en 0x7FFF0
)
RESET = (0xFFFF, 0x0000)
VECTORS = 256
# Le point d'attente (R2d, pour la sauvegarde sur disque du frontal, comme WAITS de R-Type) : {instruction: où elle va
# quand le programme attend sa prochaine interruption}. La fin de l'initialisation (1040:00E1-00F2, atteinte par sauts
# depuis le RESET) fait « EI » en 0x104F3 puis « BR 104F4h » en 0x104F4, un saut sur lui-même : tout le jeu tourne
# dans les interruptions, et le V30 boucle là le reste de chaque trame (trace de m72ref sur demo, VBLANK 416 :
# première arrivée ; VBLANK 3000 : 14 110 passages sur 26 493 instructions). C'est là que rien n'est sur la pile C.
WAITS = {0x104F4: 0x104F4}
# Les candidats que tools/chercher_pointeurs.py ne doit jamais proposer (arcrecomp/irem/racines/jeu.py) : l'épreuve du
# poison (2026-12-14, irem-m72/port/epreuves) a vu ces deux adresses lues comme données, tous les 16 octets, par
# cible_14600 (lectures notées en 0x14720, 0x1474A et 0x14751) : deux tables de fiches que la méthode « ancre » (ancre
# 20599) prenait pour du code, jamais exécutées dans aucun scénario.
# Des racines que ni la couverture ni la ROM ne donnent (arcrecomp/irem/racines/jeu.py). Le menu du mode test
# (scénario mode_test, 2026-12-14) appelle 2040:45FE en 0x24A7C, qui saute par une table (jmpN) dans le code d'une
# épreuve ; le RET de l'épreuve revient en 0x24A7F, juste après l'appel. Le RET suit donc bien un appel (l'import ne le
# voit pas comme un saut déguisé), mais dans le C traduit le cadre de cet appel n'attend plus : le runtime cherche une
# entrée en 0x24A7F, et sans elle l'interpréteur de secours prend la main (banc --interpretees : 5 fois, VBLANK 1701 à
# 5001, à 0x24A7F seulement, 43 725 855 instructions).
RACINES_PROFIL = ((0x2040, 0x467F, "menu_test_retour"),)
POINTEURS_ECARTES = {
    0x2A6F0: "table de fiches de 16 octets lue par cible_14600 (épreuve du poison, 2026-12-14)",
    0x2ACF8: "table de fiches de 16 octets lue par cible_14600 (épreuve du poison, 2026-12-14)",
}
# Le banc commun (arcrecomp/irem/banc, R2b) : l'octet que le gestionnaire de trame (1040:00F8) teste à son entrée ;
# non nul, la trame d'avant n'est pas finie et le jeu ralentit (comme 0x42F18 sur R-Type)
TEMOIN_TRAME = 0xE3803
# Les outils de racines (tools/core/irem/racines, R2a) : le nom du jeu dans l'en-tête de symbols.txt, et les noms des
# gestionnaires des vecteurs et du RESET
NOM_JEU = "R-Type II"
NOMS_RACINES = {0x104F8: "irq_trame", 0x104F6: "irq_21", 0x104F7: "int_par_defaut", 0x1072A: "irq_raster",
                0xFFFF0: "reset"}
