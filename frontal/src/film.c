/*
 * frontal : une suite d'images compressée (voir film.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Une image : le nombre de couleurs changées (2 octets), chacune (numéro, rouge, vert, bleu), puis les commandes :
 *   0 à 63     : autant de points plus un, qui suivent ;
 *   64 à 127   : 01ddllll, une reprise à l'une des quatre dernières distances (dd), de 2 + llll points ;
 *   128 à 255  : 1ddlllll, une reprise à une autre distance (dd et deux octets), de 5 + lllll points ;
 * une longueur au maximum est suivie d'octets à ajouter, jusqu'au premier qui n'est pas 255.
 */
#include "frontal/film.h"

#include <stdlib.h>
#include <string.h>

#define RECENTE_MIN 2
#define NOUVELLE_MIN 5
#define TABLE 16                        /* bits */
#define COULEURS 1024                   /* cases de la recherche d'une couleur */

struct film_codeur {
	size_t points;
	uint8_t *fenetre;
	uint32_t couleurs[256], vue[256];   /* la couleur de chaque numéro, et la dernière image où elle a servi */
	uint32_t numero;
	uint32_t recents[4];
	uint32_t courte[1u << TABLE];       /* 4 points -> la dernière place dans l'image */
	uint32_t longue[2][1u << TABLE];    /* 8 points -> la dernière place, dans l'image d'avant et dans celle-ci */
};

film_codeur *film_codeur_ouvrir(size_t points)
{
	film_codeur *c = calloc(1, sizeof(*c));
	if (c && !(c->fenetre = calloc(2, points)))
	{
		free(c);
		return NULL;
	}
	if (!c)
		return NULL;
	c->points = points;
	memset(c->longue, 0xFF, sizeof(c->longue));
	for (uint32_t i = 0; i < 4; i++)
		c->recents[i] = (uint32_t)points + i;
	return c;
}

void film_codeur_fermer(film_codeur *c)
{
	if (c)
		free(c->fenetre);
	free(c);
}

static uint32_t melange(const uint8_t *p, int n)
{
	uint64_t v = 0;
	memcpy(&v, p, (size_t)n);
	return (uint32_t)((v * 0x9E3779B97F4A7C15u) >> (64 - TABLE));
}

static size_t commune(const uint8_t *w, size_t p, size_t i, size_t fin)
{
	size_t k = 0;
	while (i + k + 8 <= fin && !memcmp(w + p + k, w + i + k, 8))
		k += 8;
	while (i + k < fin && w[p + k] == w[i + k])
		k++;
	return k;
}

/* Les numéros de couleur : un numéro garde sa couleur d'une image à l'autre tant qu'elle sert. Rend ce qu'il a écrit. */
static size_t numeroter(film_codeur *c, const uint32_t *image, uint8_t *indices, uint8_t *sortie)
{
	static uint32_t cles[COULEURS];
	static int16_t valeurs[COULEURS];
	size_t n = 2;
	uint32_t avant = 0xFFFFFFFFu, nouvelles[256];
	uint8_t i_avant = 0;
	int pleines = 0, n_nouvelles = 0;
	c->numero++;
	memset(valeurs, 0xFF, sizeof(valeurs));
#define CASE(k, rgb) uint32_t k = ((rgb) * 2654435761u) >> 22; while (valeurs[k] != -1 && cles[k] != (rgb)) k = (k + 1) % COULEURS
	for (int i = 0; i < 256; i++)
		if (c->vue[i])
		{
			CASE(k, c->couleurs[i]);
			cles[k] = c->couleurs[i];
			valeurs[k] = (int16_t)i;
		}
	/* d'abord celles qui restent, puis les nouvelles, aux numéros qui ne servent plus depuis le plus longtemps */
	for (size_t i = 0; i < c->points; i++)
	{
		const uint32_t rgb = image[i] & 0xFFFFFFu;
		if (rgb == avant)
			continue;
		avant = rgb;
		CASE(k, rgb);
		if (valeurs[k] >= 0)
			c->vue[valeurs[k]] = c->numero;
		else if (valeurs[k] == -1 && n_nouvelles < 256)
		{
			cles[k] = rgb;
			valeurs[k] = -2;
			nouvelles[n_nouvelles++] = rgb;
		}
	}
	for (int i = 0; i < n_nouvelles && !pleines; i++)
	{
		int choix = -1;
		for (int j = 0; j < 256; j++)
			if (c->vue[j] != c->numero && (choix < 0 || c->vue[j] < c->vue[choix]))
				choix = j;
		pleines = choix < 0;
		if (pleines)
			break;
		CASE(k, nouvelles[i]);
		valeurs[k] = (int16_t)choix;
		c->couleurs[choix] = nouvelles[i];
		c->vue[choix] = c->numero;
		sortie[n++] = (uint8_t)choix;
		sortie[n++] = (uint8_t)(nouvelles[i] >> 16);
		sortie[n++] = (uint8_t)(nouvelles[i] >> 8);
		sortie[n++] = (uint8_t)nouvelles[i];
	}
	sortie[0] = (uint8_t)((n - 2) / 4);
	sortie[1] = (uint8_t)((n - 2) / 4 >> 8);
	avant = 0xFFFFFFFFu;
	for (size_t i = 0; i < c->points; i++)
	{
		const uint32_t rgb = image[i] & 0xFFFFFFu;
		if (rgb != avant)
		{
			CASE(k, rgb);
			int j = valeurs[k];
			/* (plus de 256 couleurs : la plus proche ; une couleur dont le numéro vient d'être repris n'est plus la sienne) */
			if (j < 0 || c->couleurs[j] != rgb)
			{
				long mieux = -1;
				for (int m = 0; m < 256; m++)
				{
					const long r = (long)(c->couleurs[m] >> 16) - (long)(rgb >> 16), v = (long)(c->couleurs[m] >> 8 & 255) - (long)(rgb >> 8 & 255),
						b = (long)(c->couleurs[m] & 255) - (long)(rgb & 255), d = r * r + v * v + b * b;
					if (mieux < 0 || d < mieux)
					{
						mieux = d;
						j = m;
					}
				}
			}
			avant = rgb;
			i_avant = (uint8_t)j;
		}
		indices[i] = i_avant;
	}
	return n;
}

static size_t allonger(uint8_t *s, size_t n, size_t reste)
{
	for (; reste >= 255; reste -= 255)
		s[n++] = 255;
	s[n++] = (uint8_t)reste;
	return n;
}

static size_t litteraux(uint8_t *s, size_t n, const uint8_t *e, size_t nombre)
{
	while (nombre)
	{
		const size_t k = nombre > 64 ? 64 : nombre;
		s[n++] = (uint8_t)(k - 1);
		memcpy(s + n, e, k);
		n += k;
		e += k;
		nombre -= k;
	}
	return n;
}

static void retenir(uint32_t recents[4], int place, uint32_t distance)
{
	for (int i = place; i > 0; i--)
		recents[i] = recents[i - 1];
	recents[0] = distance;
}

size_t film_coder(film_codeur *c, const uint32_t *image, uint8_t *sortie)
{
	const size_t p0 = c->points, fin = 2 * p0;
	uint8_t *w = c->fenetre;
	size_t n = numeroter(c, image, w + p0, sortie), i = p0, debut = p0;
	uint32_t *avant = c->longue[c->numero & 1], *suivante = c->longue[(c->numero & 1) ^ 1];
	memset(c->courte, 0xFF, sizeof(c->courte));
	while (i < fin)
	{
		size_t recente = 0, nouvelle = 0, distance = 0;
		int place = 0;
		for (int k = 0; k < 4; k++)
		{
			const size_t m = c->recents[k] <= i ? commune(w, i - c->recents[k], i, fin) : 0;
			if (m > recente)
			{
				recente = m;
				place = k;
			}
		}
		if (i + 8 <= fin && recente < 64)
		{
			const uint32_t essais[3] = { avant[melange(w + i, 8)], c->courte[melange(w + i, 4)], (uint32_t)(i - p0) };
			for (int k = 0; k < 3; k++)
			{
				const size_t m = essais[k] != 0xFFFFFFFFu && essais[k] < i ? commune(w, essais[k], i, fin) : 0;
				if (m > nouvelle)
				{
					nouvelle = m;
					distance = i - essais[k];
				}
			}
		}
		const int neuve = nouvelle >= NOUVELLE_MIN && nouvelle > recente + 3;
		const size_t longueur = neuve ? nouvelle : recente;
		if (!neuve && recente < RECENTE_MIN)
		{
			if (i + 8 <= fin)
			{
				c->courte[melange(w + i, 4)] = (uint32_t)i;
				suivante[melange(w + i, 8)] = (uint32_t)(i - p0);
			}
			i++;
			continue;
		}
		n = litteraux(sortie, n, w + debut, i - debut);
		if (neuve)
		{
			const size_t code = longueur - NOUVELLE_MIN < 31 ? longueur - NOUVELLE_MIN : 31;
			sortie[n++] = (uint8_t)(128u | (distance >> 16) << 5 | code);
			sortie[n++] = (uint8_t)distance;
			sortie[n++] = (uint8_t)(distance >> 8);
			if (code == 31)
				n = allonger(sortie, n, longueur - NOUVELLE_MIN - 31);
			retenir(c->recents, 3, (uint32_t)distance);
		}
		else
		{
			const size_t code = longueur - RECENTE_MIN < 15 ? longueur - RECENTE_MIN : 15;
			sortie[n++] = (uint8_t)(64u | (unsigned)place << 4 | code);
			if (code == 15)
				n = allonger(sortie, n, longueur - RECENTE_MIN - 15);
			retenir(c->recents, place, c->recents[place]);
		}
		for (const size_t apres = i + longueur; i < apres; i++)
			if (i + 8 <= fin)
			{
				c->courte[melange(w + i, 4)] = (uint32_t)i;
				suivante[melange(w + i, 8)] = (uint32_t)(i - p0);
			}
		debut = i;
	}
	n = litteraux(sortie, n, w + debut, fin - debut);
	memcpy(w, w + p0, p0);
	return n;
}

/* ---- la lecture ---- */

int film_rembobiner(film_lecteur *l, size_t points)
{
	if (!l->fenetre || l->points != points)
	{
		free(l->fenetre);
		l->fenetre = malloc(2 * points);
		l->points = points;
	}
	if (!l->fenetre)
		return -1;
	memset(l->fenetre, 0, 2 * points);
	memset(l->couleurs, 0, sizeof(l->couleurs));
	for (uint32_t i = 0; i < 4; i++)
		l->recents[i] = (uint32_t)points + i;
	return 0;
}

void film_fermer(film_lecteur *l)
{
	free(l->fenetre);
	memset(l, 0, sizeof(*l));
}

int film_lire(film_lecteur *l, const uint8_t *e, const uint8_t *fin)
{
	uint8_t *w = l->fenetre;
	size_t i = l->points;
	const size_t bout = 2 * l->points;
	if (fin - e < 2)
		return -1;
	const size_t changees = (size_t)e[0] | (size_t)e[1] << 8;
	e += 2;
	if ((size_t)(fin - e) < 4 * changees)
		return -1;
	for (size_t k = 0; k < changees; k++, e += 4)
		l->couleurs[e[0]] = 0xFF000000u | (uint32_t)e[1] << 16 | (uint32_t)e[2] << 8 | e[3];
	memcpy(w, w + l->points, l->points);
	while (i < bout)
	{
		if (e >= fin)
			return -1;
		const unsigned c = *e++;
		if (c < 64)
		{
			if ((size_t)(fin - e) < c + 1u || bout - i < c + 1u)
				return -1;
			memcpy(w + i, e, c + 1u);
			e += c + 1u;
			i += c + 1u;
			continue;
		}
		const unsigned masque = c < 128 ? 15 : 31;
		size_t longueur = (c & masque) + (c < 128 ? RECENTE_MIN : NOUVELLE_MIN), distance;
		if (c < 128)
		{
			const int place = c >> 4 & 3;
			distance = l->recents[place];
			retenir(l->recents, place, (uint32_t)distance);
		}
		else
		{
			if (fin - e < 2)
				return -1;
			distance = (size_t)(c >> 5 & 3) << 16 | (size_t)e[1] << 8 | e[0];
			e += 2;
			retenir(l->recents, 3, (uint32_t)distance);
		}
		if ((c & masque) == masque)
		{
			unsigned o = 255;
			while (o == 255 && e < fin)
				longueur += o = *e++;
		}
		if (!distance || distance > i || bout - i < longueur)
			return -1;
		if (distance >= longueur)
			memcpy(w + i, w + i - distance, longueur);
		else
			for (size_t k = 0; k < longueur; k++)
				w[i + k] = w[i + k - distance];
		i += longueur;
	}
	return 0;
}

void film_image(const film_lecteur *l, uint32_t *argb)
{
	const uint8_t *w = l->fenetre + l->points;
	for (size_t i = 0; i < l->points; i++)
		argb[i] = l->couleurs[w[i]];
}
