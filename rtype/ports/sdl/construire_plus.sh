# Lu par irem-m72/port/construire_jeu.sh, dans le conteneur : ce que R-Type ajoute à la construction commune ($obj_jeu :
# le dossier des objets du jeu).
# Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
#
# La table des routines de l'affichage d'entraînement, tirée de symbols.txt (noms et structures, pas de ROM).
python3 -I "$JEU/tools/entrainement_noms.py" "$JEU/symbols.txt" "$obj_jeu/entrainement_noms.c" > /dev/null
echo "$CC $STRICT $OPT ${MODELE_JEU:-} -I$ICI -I$FRONTAL/include -I$M72/include -c $obj_jeu/entrainement_noms.c -o $obj_jeu/entrainement_noms.o" >> "$obj/commandes.txt"
