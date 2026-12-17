/*
 * rtype-collection/ports/sdl : la collection R-Type, R-Type, R-Type II et R-Type Leo dans un même exécutable (ses décisions du
 * 2026-12-14). Chaque jeu y garde sa description (rtype/ports/sdl/jeu_rtype.c, rtype2/ports/sdl/jeu_rtype2.c,
 * rtypeleo/ports/sdl/jeu_rtypeleo.c), ses sauvegardes, ses scores et ses succès ; le port de sa famille de cartes le fait
 * tourner (irem-m72/port pour les deux premiers, irem-m92/port pour Leo), le frontal les réunit.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 *   rtype-collection [--jeu rtype|rtype2|rtypeleo] [options du frontal]
 *   rtype-collection --jeu rtype2 --scenario FICHIER --sortie DOSSIER [options du rejeu]
 */
#include "bornes.h"
#include "collection_rtypeleo.h"
#include "jeu_rtype.h"
#include "jeu_rtype2.h"

int main(int argc, char *argv[])
{
	frontal_collection_jeu jeux[3];
	jeux[0] = jeu_m72_collection(jeu_rtype());
	jeux[1] = jeu_m72_collection(jeu_rtype2());
	jeux[2] = collection_rtypeleo();
	jeux[0].jeu.borne = &BORNE_RTYPE;
	jeux[1].jeu.borne = &BORNE_RTYPE2;
	jeux[2].jeu.borne = &BORNE_RTYPELEO;
	return frontal_lancer_jeux("R-Type Collection", "rtype-collection", jeux, 3, argc, argv);
}
