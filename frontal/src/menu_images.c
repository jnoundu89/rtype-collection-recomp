/*
 * frontal : les images du jeu pour le menu (voir menu_images.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/menu_images.h"

#include "frontal/apercus.h"
#include "frontal/couleurs.h"
#include "frontal/sauvegardes.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Une empreinte rapide d'une image (un point sur 7) : de quoi savoir qu'elle a changé */
static uint64_t empreinte(const uint32_t *p, size_t n)
{
	uint64_t h = 1469598103934665603ull;
	for (size_t i = 0; i < n; i += 7)
		h = (h ^ p[i]) * 1099511628211ull;
	return h ^ n;
}

typedef struct garde {
	uint32_t *p;
	size_t n;
	uint64_t cle;
	int l, h;
} garde;

static uint32_t *place(garde *g, size_t n)
{
	if (g->n != n)
	{
		free(g->p);
		g->p = malloc(n * sizeof(uint32_t));
		g->n = g->p ? n : 0;
	}
	return g->p;
}

static garde jeu, flou, sauv[10], depart;


const uint32_t *menu_images_jeu(const uint32_t *image, int l, int h, int theme)
{
	if (!image || l <= 0 || h <= 0)
		return NULL;
	const size_t n = (size_t)l * (size_t)h;
	const uint64_t cle = empreinte(image, n) ^ (uint64_t)theme * 0x9E3779B97F4A7C15ull;
	if (jeu.p && jeu.cle == cle && jeu.n == n)
		return jeu.p;
	uint32_t *d = place(&jeu, n);
	if (!d)
		return NULL;
	couleurs_appliquer(theme, image, d, n);
	for (size_t i = 0; i < n; i++)
		d[i] |= 0xFF000000u;
	jeu.cle = cle;
	jeu.l = l;
	jeu.h = h;
	return d;
}

const uint32_t *menu_images_sauvegarde(int n, int theme, int *l, int *h)
{
	if (n < 0 || n > 9)
		return NULL;
	const frontal_etat_entete *e = sauvegardes_entete(n);
	const uint16_t *v = sauvegardes_vignette(n);
	if (!e || !v || !e->vignette_l || !e->vignette_h)
		return NULL;
	garde *g = &sauv[n];
	const size_t taille = (size_t)e->vignette_l * e->vignette_h;
	const uint64_t cle = (uint64_t)e->date * 31u + e->trame + (uint64_t)theme * 0x9E3779B97F4A7C15ull;
	if (!(g->p && g->cle == cle && g->n == taille))
	{
		uint32_t *d = place(g, taille);
		if (!d)
			return NULL;
		for (size_t i = 0; i < taille; i++)
		{
			const uint16_t p = v[i];
			d[i] = ((uint32_t)(p >> 11) * 255 / 31) << 16 | ((uint32_t)(p >> 5 & 63) * 255 / 63) << 8
				| (uint32_t)(p & 31) * 255 / 31;
		}
		couleurs_appliquer(theme, d, d, taille);
		for (size_t i = 0; i < taille; i++)
			d[i] |= 0xFF000000u;
		g->cle = cle;
		g->l = e->vignette_l;
		g->h = e->vignette_h;
	}
	*l = g->l;
	*h = g->h;
	return g->p;
}

const uint32_t *menu_images_depart(int k, int theme, int *l, int *h)
{
	int al = 0, ah = 0;
	const uint16_t *v = apercus_depart(k, &al, &ah);
	if (!v)
		return NULL;
	const size_t taille = (size_t)al * (size_t)ah;
	const uint64_t cle = (uint64_t)k * 1000003u + (uint64_t)theme * 0x9E3779B97F4A7C15ull + (uint64_t)(uintptr_t)v;
	if (!(depart.p && depart.cle == cle && depart.n == taille))
	{
		uint32_t *d = place(&depart, taille);
		if (!d)
			return NULL;
		for (size_t i = 0; i < taille; i++)
			d[i] = ((uint32_t)(v[i] >> 11) * 255 / 31) << 16 | ((uint32_t)(v[i] >> 5 & 63) * 255 / 63) << 8
				| (uint32_t)(v[i] & 31) * 255 / 31;
		couleurs_appliquer(theme, d, d, taille);
		for (size_t i = 0; i < taille; i++)
			d[i] |= 0xFF000000u;
		depart.cle = cle;
		depart.l = al;
		depart.h = ah;
	}
	*l = depart.l;
	*h = depart.h;
	return depart.p;
}

const uint32_t *menu_images_flou(const uint32_t *image, int l, int h, int *fl, int *fh)
{
	if (!image || l < 8 || h < 8)
		return NULL;
	const int L = l / 4, H = h / 4;
	const uint64_t cle = empreinte(image, (size_t)l * (size_t)h);
	*fl = L;
	*fh = H;
	if (flou.p && flou.cle == cle && flou.l == L && flou.h == H)
		return flou.p;
	uint32_t *a = place(&flou, (size_t)L * (size_t)H);
	uint32_t *b = malloc((size_t)L * (size_t)H * sizeof(uint32_t));
	if (!a || !b)
	{
		free(b);
		return NULL;
	}
	/* réduite de 4 (moyenne), puis trois passes de moyenne glissante de 7 points, en ligne puis en colonne */
	for (int y = 0; y < H; y++)
		for (int x = 0; x < L; x++)
		{
			unsigned s[3] = { 0, 0, 0 };
			for (int j = 0; j < 4; j++)
				for (int i = 0; i < 4; i++)
				{
					const uint32_t c = image[(4 * y + j) * l + 4 * x + i];
					s[0] += c >> 16 & 255;
					s[1] += c >> 8 & 255;
					s[2] += c & 255;
				}
			a[y * L + x] = 0xFF000000u | (s[0] / 16) << 16 | (s[1] / 16) << 8 | s[2] / 16;
		}
	for (int passe = 0; passe < 3; passe++)
		for (int sens = 0; sens < 2; sens++)
		{
			uint32_t *de = sens ? b : a, *vers = sens ? a : b;
			for (int y = 0; y < H; y++)
				for (int x = 0; x < L; x++)
				{
					unsigned s[3] = { 0, 0, 0 };
					for (int d = -3; d <= 3; d++)
					{
						int xx = sens ? x : x + d, yy = sens ? y + d : y;
						xx = xx < 0 ? 0 : xx >= L ? L - 1 : xx;
						yy = yy < 0 ? 0 : yy >= H ? H - 1 : yy;
						const uint32_t c = de[yy * L + xx];
						s[0] += c >> 16 & 255;
						s[1] += c >> 8 & 255;
						s[2] += c & 255;
					}
					vers[y * L + x] = 0xFF000000u | (s[0] / 7) << 16 | (s[1] / 7) << 8 | s[2] / 7;
				}
		}
	free(b);
	flou.cle = cle;
	flou.l = L;
	flou.h = H;
	return a;
}

void menu_images_liberer(void)
{
	garde *toutes[] = { &jeu, &flou, &depart };
	for (size_t i = 0; i < sizeof(toutes) / sizeof(toutes[0]); i++)
	{
		free(toutes[i]->p);
		memset(toutes[i], 0, sizeof(garde));
	}
	for (int i = 0; i < 10; i++)
	{
		free(sauv[i].p);
		memset(&sauv[i], 0, sizeof(garde));
	}
}
