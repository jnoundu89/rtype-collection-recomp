/*
 * frontal : les thèmes de couleurs (voir couleurs.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les constantes de la daltonisation sont celles des articles cités dans couleurs.h (des mesures publiées, pas du
 * code) : la matrice RVB linéaire vers LMS et son inverse, les projections du protanope et du deutéranope, et la
 * matrice qui reporte l'erreur.
 */
#include "frontal/couleurs.h"

#include <math.h>
#include <string.h>

static const char *const CLES[THEME_NOMBRE] = { "origine", "deuteranopie", "protanopie", "phosphore", "ambre" };

const char *couleurs_cle(int theme)
{
	return theme >= 0 && theme < THEME_NOMBRE ? CLES[theme] : NULL;
}

int couleurs_theme(const char *cle)
{
	for (int i = 0; i < THEME_NOMBRE; i++)
		if (!strcmp(cle, CLES[i]))
			return i;
	return -1;
}

/* ---- sRGB ---- */

static double lineaire(double c)
{
	return c <= 0.04045 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4);
}

static double encode(double c)
{
	if (c <= 0.0)
		return 0.0;
	if (c >= 1.0)
		return 1.0;
	return c <= 0.0031308 ? c * 12.92 : 1.055 * pow(c, 1.0 / 2.4) - 0.055;
}

static uint32_t composer(double r, double v, double b)
{
	const uint32_t R = (uint32_t)(encode(r) * 255.0 + 0.5), V = (uint32_t)(encode(v) * 255.0 + 0.5),
		B = (uint32_t)(encode(b) * 255.0 + 0.5);
	return 0xFF000000u | (R << 16) | (V << 8) | B;
}

/* ---- daltonisation ---- */

/* RVB linéaire vers LMS, et retour */
static const double VERS_LMS[3][3] = {
	{ 17.8824, 43.5161, 4.11935 },
	{ 3.45565, 27.1554, 3.86714 },
	{ 0.0299566, 0.184309, 1.46709 },
};
static const double VERS_RVB[3][3] = {
	{ 0.0809444479, -0.130504409, 0.116721066 },
	{ -0.0102485335, 0.0540193266, -0.113614708 },
	{ -0.000365296938, -0.00412161469, 0.693511405 },
};

static void produit(const double m[3][3], const double x[3], double y[3])
{
	for (int i = 0; i < 3; i++)
		y[i] = m[i][0] * x[0] + m[i][1] * x[1] + m[i][2] * x[2];
}

static uint32_t daltoniser(int theme, double r, double v, double b)
{
	const double rvb[3] = { r, v, b };
	double lms[3], simule[3];
	produit(VERS_LMS, rvb, lms);
	if (theme == THEME_PROTANOPIE)
		lms[0] = 2.02344 * lms[1] - 2.52581 * lms[2];          /* L n'est pas perçu : refait depuis M et S */
	else
		lms[1] = 0.494207 * lms[0] + 1.24827 * lms[2];         /* M n'est pas perçu : refait depuis L et S */
	produit(VERS_RVB, lms, simule);
	/* l'erreur (ce que le joueur ne voit pas), reportée sur le vert et le bleu */
	const double er = r - simule[0], ev = v - simule[1], eb = b - simule[2];
	return composer(r, v + 0.7 * er + ev, b + 0.7 * er + eb);
}

/* ---- monochromes ---- */

static uint32_t teinter(double r, double v, double b, double tr, double tv, double tb)
{
	const double y = encode(0.2126 * r + 0.7152 * v + 0.0722 * b);   /* la luminance, réencodée */
	return 0xFF000000u | ((uint32_t)(y * tr * 255.0 + 0.5) << 16) | ((uint32_t)(y * tv * 255.0 + 0.5) << 8)
		| (uint32_t)(y * tb * 255.0 + 0.5);
}

static uint32_t couleurs_convertir(int theme, uint32_t xrgb)
{
	const double r = lineaire((double)((xrgb >> 16) & 0xFFu) / 255.0);
	const double v = lineaire((double)((xrgb >> 8) & 0xFFu) / 255.0);
	const double b = lineaire((double)(xrgb & 0xFFu) / 255.0);
	switch (theme)
	{
	case THEME_DEUTERANOPIE:
	case THEME_PROTANOPIE:
		return daltoniser(theme, r, v, b);
	case THEME_PHOSPHORE:
		return teinter(r, v, b, 0.25, 1.0, 0.35);
	case THEME_AMBRE:
		return teinter(r, v, b, 1.0, 0.69, 0.13);
	default:
		return 0xFF000000u | (xrgb & 0xFFFFFFu);
	}
}

/* ---- l'image : un cache par couleur distincte ---- */

#define CACHE 4096                       /* une puissance de deux, bien plus que les couleurs d'une image */
static uint32_t cache_cle[CACHE], cache_valeur[CACHE];
static uint8_t cache_plein[CACHE];
static int cache_theme = -1;
static unsigned cache_n;

static uint32_t chercher(int theme, uint32_t rgb)
{
	uint32_t h = (rgb * 2654435761u) >> 20;      /* 12 bits */
	for (unsigned essai = 0; essai < CACHE; essai++, h = (h + 1u) & (CACHE - 1u))
	{
		if (!cache_plein[h])
		{
			if (cache_n >= CACHE * 3u / 4u)
				break;                           /* trop plein : on calcule sans garder */
			cache_plein[h] = 1;
			cache_cle[h] = rgb;
			cache_valeur[h] = couleurs_convertir(theme, rgb);
			cache_n++;
			return cache_valeur[h];
		}
		if (cache_cle[h] == rgb)
			return cache_valeur[h];
	}
	return couleurs_convertir(theme, rgb);
}

void couleurs_appliquer(int theme, const uint32_t *source, uint32_t *destination, size_t n)
{
	if (theme <= THEME_ORIGINE || theme >= THEME_NOMBRE)
	{
		if (destination != source)
			memcpy(destination, source, n * sizeof(uint32_t));
		return;
	}
	if (theme != cache_theme)
	{
		memset(cache_plein, 0, sizeof(cache_plein));
		cache_n = 0;
		cache_theme = theme;
	}
	uint32_t precedente = ~0u, resultat = 0;
	for (size_t i = 0; i < n; i++)
	{
		const uint32_t rgb = source[i] & 0xFFFFFFu;
		if (rgb != precedente)                    /* les points voisins ont souvent la même couleur */
		{
			precedente = rgb;
			resultat = chercher(theme, rgb);
		}
		destination[i] = resultat;
	}
}
