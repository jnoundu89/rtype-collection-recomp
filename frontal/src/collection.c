/*
 * frontal : le main d'une collection de jeux, de la même famille de cartes ou non (voir frontal.h, frontal_collection_jeu).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * (Repris de irem-m72/port/rejeu_m72.c, jeu_m72_lancer_collection, quand R-Type Leo, de la famille M92, est entré dans la
 * collection R-Type.) Les programmes traduits des jeux y sont chacun sous ses propres noms (construire_jeu.sh, COLLECTION).
 */
#include "frontal/frontal.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define JEUX_MAX 8

static const frontal_collection_jeu *jeux_collection;

/* Le frontal ouvre le jeu i : la machine de sa famille, préparée pour lui */
static void choisir(int i)
{
	jeux_collection[i].preparer(jeux_collection[i].description);
}

int frontal_lancer_jeux(const char *nom, const char *cle, const frontal_collection_jeu *jeux, int n, int argc, char **argv)
{
	static frontal_jeu fj[JEUX_MAX];
	int choisi = 0, par_option = 0, m = 0, rejeu = 0;
	char **args = (char **)malloc(((size_t)argc + 1) * sizeof(char *));
	if (!args || n < 1)
		return 1;
	if (n > JEUX_MAX)
		n = JEUX_MAX;
	for (int i = 0; i < argc; i++)
	{
		if (i > 0 && !strcmp(argv[i], "--jeu") && i + 1 < argc)
		{
			const char *voulu = argv[++i];
			int k = 0;
			while (k < n && strcmp(jeux[k].cle, voulu))
				k++;
			if (k == n)
			{
				fprintf(stderr, "--jeu %s : jeu inconnu (", voulu);
				for (k = 0; k < n; k++)
					fprintf(stderr, k ? ", %s" : "%s", jeux[k].cle);
				fprintf(stderr, ")\n");
				free(args);
				return 2;
			}
			choisi = k;
			par_option = 1;
			continue;
		}
		rejeu |= i > 0 && !strcmp(argv[i], "--scenario");
		args[m++] = argv[i];
	}
	args[m] = NULL;
	int code;
	if (rejeu)
		code = jeux[choisi].lancer(jeux[choisi].description, m, args);   /* le rejeu d'un scénario : le jeu choisi, seul */
	else
	{
		jeux_collection = jeux;
		for (int k = 0; k < n; k++)
			fj[k] = jeux[k].jeu;
		choisir(choisi);
		const frontal_collection c = { nom, cle, fj, n, choisir };
		code = frontal_lancer_collection(&c, par_option ? choisi : -1, m, args);
	}
	free(args);
	return code;
}
