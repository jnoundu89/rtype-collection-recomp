/*
 * frontal : les sections de la fiche du lot F4 (voir fiche_f4.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/fiche_f4.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *fiche_f4_rogner(char *s)
{
	while (isspace((unsigned char)*s))
		s++;
	size_t n = strlen(s);
	while (n > 0 && isspace((unsigned char)s[n - 1]))
		s[--n] = 0;
	return s;
}

int fiche_f4_morceaux(char *valeur, char **parts, int n)
{
	int k = 0;
	for (char *p = valeur; p && k < n;)
	{
		char *barre = strchr(p, '|');
		if (barre)
			*barre = 0;
		parts[k++] = fiche_f4_rogner(p);
		p = barre ? barre + 1 : NULL;
	}
	return k;
}

int fiche_f4_nombre(const char *v, uint32_t *sortie)
{
	char *fin = NULL;
	const unsigned long n = strtoul(v, &fin, 0);
	if (!fin || fin == v || *fin)
		return 1;
	*sortie = (uint32_t)n;
	return 0;
}

int fiche_f4_section(const char *texte, const char *section, fiche_f4_ligne ligne_lue, void *contexte, int *presente,
	char *erreur, size_t taille)
{
	char ligne[512], courante[32] = "";
	int numero = 0;
	*presente = 0;
	while (*texte)
	{
		size_t n = strcspn(texte, "\n");
		const size_t pris = n < sizeof(ligne) ? n : sizeof(ligne) - 1;
		memcpy(ligne, texte, pris);
		ligne[pris] = 0;
		texte += n;
		if (*texte)
			texte++;
		numero++;
		for (char *p = ligne; *p; p++)              /* commentaire : « # » en début de ligne ou après une espace */
			if (*p == '#' && (p == ligne || isspace((unsigned char)p[-1])))
			{
				*p = 0;
				break;
			}
		char *l = fiche_f4_rogner(ligne);
		if (!*l)
			continue;
		if (*l == '[')
		{
			char *fin = strchr(l, ']');
			if (!fin)
			{
				snprintf(erreur, taille, "fiche, ligne %d : section mal fermée", numero);
				return 1;
			}
			*fin = 0;
			snprintf(courante, sizeof(courante), "%s", l + 1);
			if (strcmp(courante, section) == 0)
				*presente = 1;
			continue;
		}
		if (strcmp(courante, section) != 0)
			continue;
		char *egal = strchr(l, '=');
		if (!egal)
		{
			snprintf(erreur, taille, "fiche, ligne %d : « = » attendu", numero);
			return 1;
		}
		*egal = 0;
		if (ligne_lue(contexte, fiche_f4_rogner(l), fiche_f4_rogner(egal + 1)) != 0)
		{
			snprintf(erreur, taille, "fiche, ligne %d : valeur incomprise dans [%s]", numero, section);
			return 1;
		}
	}
	return 0;
}

/* « cle=choix, cle=choix » : chaque choix posé sur les interrupteurs de repos */
int fiche_f4_interrupteurs(const frontal_machine *m, char *valeur, uint32_t *dsw_pose)
{
	*dsw_pose = m->dsw_repos;
	return fiche_f4_interrupteurs_sur(m, valeur, dsw_pose);
}

int fiche_f4_interrupteurs_sur(const frontal_machine *m, char *valeur, uint32_t *dsw_pose)
{
	uint32_t dsw = *dsw_pose;
	for (char *p = valeur; p;)
	{
		char *virgule = strchr(p, ',');
		if (virgule)
			*virgule = 0;
		char *egal = strchr(p, '=');
		if (!egal)
			return 1;
		*egal = 0;
		const char *cle = fiche_f4_rogner(p), *choix = fiche_f4_rogner(egal + 1);
		int trouve = 0;
		for (int d = 0; d < m->n_dips && !trouve; d++)
		{
			const frontal_dip *dip = &m->dips[d];
			if (strcmp(dip->cle, cle) != 0)
				continue;
			for (int k = 0; k < dip->n_choix && !trouve; k++)
				if (strcmp(dip->choix[k].nom, choix) == 0)
				{
					dsw = (dsw & ~dip->masque) | (dip->choix[k].valeur & dip->masque);
					trouve = 1;
				}
		}
		if (!trouve)
			return 1;
		p = virgule ? virgule + 1 : NULL;
	}
	*dsw_pose = dsw;
	return 0;
}
