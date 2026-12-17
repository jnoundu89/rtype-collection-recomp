/*
 * frontal : le jukebox et le test du son (voir jukebox.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/jukebox.h"

#include "frontal/fiche_f4.h"

#include <stdio.h>
#include <string.h>

static const char *const GENRES[JUKEBOX_GENRES] = { "musique", "air", "bruitage", "bip" };
static const char *const NOMS_GENRES[JUKEBOX_GENRES][FRONTAL_LANGUES] = {
	{ "Musiques", "Music" }, { "Airs", "Jingles" }, { "Bruitages", "Effects" }, { "Bips", "Beeps" } };

typedef struct lecture {
	jukebox_liste *l;
	const frontal_machine *m;
	int vus;                            /* bits : 1 arret, 2 calme_dip, 4 calme_depart2, 8 calme_pret */
	char *erreur;
	size_t taille;
} lecture;

/* « 16.41 » */
static int secondes(char *v, float *s)
{
	uint32_t n = 0, c = 0;
	v = fiche_f4_rogner(v);
	char *point = strchr(v, '.');
	if (point)
		*point = 0;
	if (fiche_f4_nombre(v, &n) != 0)
		return 1;
	if (point)
	{
		if (strlen(point + 1) != 2 || point[1] < '0' || point[1] > '9' || point[2] < '0' || point[2] > '9')
			return 1;
		c = (uint32_t)(point[1] - '0') * 10 + (uint32_t)(point[2] - '0');
	}
	*s = (float)n + (float)c / 100.0f;
	return 0;
}

static int ligne(void *contexte, const char *cle, char *valeur)
{
	lecture *x = (lecture *)contexte;
	jukebox_liste *l = x->l;
	uint32_t n = 0;
	if (strcmp(cle, "arret") == 0)
	{
		if (fiche_f4_nombre(valeur, &n) != 0 || n > 0xFF)
			return 1;
		l->arret = (uint8_t)n;
		x->vus |= 1;
		return 0;
	}
	if (strcmp(cle, "calme_dip") == 0)
	{
		x->vus |= 2;
		return fiche_f4_interrupteurs(x->m, valeur, &x->l->dsw_calme);
	}
	if (strcmp(cle, "calme_depart2") == 0 || strcmp(cle, "calme_piece") == 0 || strcmp(cle, "calme_pret") == 0)
	{
		if (fiche_f4_nombre(valeur, &n) != 0)
			return 1;
		if (strcmp(cle, "calme_pret") != 0)
		{
			l->depart2 = n;
			l->piece = strcmp(cle, "calme_piece") == 0;
			x->vus |= 4;
		}
		else
		{
			l->pret = n;
			x->vus |= 8;
		}
		return 0;
	}
	for (int g = 0; g < JUKEBOX_GENRES; g++)
		if (strcmp(cle, GENRES[g]) == 0)
		{
			char *parts[4];
			const int morceaux = fiche_f4_morceaux(valeur, parts, 4);
			if (l->n >= JUKEBOX_ENTREES || morceaux < 3)
				return 1;
			/* (un octet : R-Type n'utilise que 0x00-0x7F, R-Type II va jusqu'à 0x9D) */
			if (fiche_f4_nombre(parts[0], &n) != 0 || n > 0xFF)
				return 1;
			jukebox_entree *e = &l->entrees[l->n++];
			e->commande = (uint8_t)n;
			e->genre = (uint8_t)g;
			snprintf(e->nom[0], sizeof(e->nom[0]), "%s", parts[1]);
			snprintf(e->nom[1], sizeof(e->nom[1]), "%s", parts[2]);
			if (morceaux == 4)
			{
				/* (en centièmes : un nombre à virgule ne dépend pas de la langue du système) */
				char *plus = strchr(parts[3], '+');
				if (plus)
					*plus = 0;
				if (secondes(parts[3], &e->entree) != 0 || (plus && secondes(plus + 1, &e->boucle) != 0))
					return 1;
			}
			return 0;
		}
	return 0;                               /* une clé inconnue est ignorée, comme dans fiche.c */
}

int jukebox_lire(jukebox_liste *l, const char *fiche, const frontal_machine *m, char *erreur, size_t taille)
{
	memset(l, 0, sizeof(*l));
	l->dsw_calme = m->dsw_repos;
	lecture x = { l, m, 0, erreur, taille };
	if (fiche_f4_section(fiche, "son", ligne, &x, &l->present, erreur, taille) != 0)
		return 1;
	if (!l->present)
		return 0;
	if (x.vus != 15 || l->n == 0 || l->pret <= l->depart2 + 3)
	{
		snprintf(erreur, taille, "fiche, [son] : il faut arret, calme_dip, calme_depart2 (ou calme_piece), calme_pret (après l'appui) "
			"et au moins une commande");
		return 1;
	}
	return 0;
}

const char *jukebox_nom_genre(int genre, int langue)
{
	if (genre < 0 || genre >= JUKEBOX_GENRES)
		return "";
	return NOMS_GENRES[genre][langue ? 1 : 0];
}
