/*
 * frontal : décompression « deflate » (voir frontal/inflate.h), venue de rtype/ports/sdl (dettes de code, 2026-12-14).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Écrite d'après la RFC 1951 : blocs stockés, codes de Huffman fixes et dynamiques. Les codes sont décodés sous leur
 * forme canonique : pour chaque longueur, le nombre de codes et la liste des symboles rangés par longueur puis par
 * valeur. Lent mais court : les ROM des jeux font au plus quelques Mo, lues une fois au lancement.
 */
#include "frontal/inflate.h"

#include <string.h>

typedef struct flot {
	const uint8_t *source;
	size_t taille, position;
	uint32_t bits;            /* bits déjà lus, le prochain en bit 0 */
	int nombre;               /* combien */
	uint8_t *destination;
	size_t attendu, ecrits;
	int erreur;
} flot;

/* n bits (0 à 16), le premier lu en bit 0 */
static uint32_t lire_bits(flot *f, int n)
{
	while (f->nombre < n)
	{
		if (f->position >= f->taille)
		{
			f->erreur = -1;
			return 0;
		}
		f->bits |= (uint32_t)f->source[f->position++] << f->nombre;
		f->nombre += 8;
	}
	const uint32_t valeur = f->bits & ((1u << n) - 1u);
	f->bits >>= n;
	f->nombre -= n;
	return valeur;
}

#define LONGUEUR_MAX 15

typedef struct huffman {
	uint16_t compte[LONGUEUR_MAX + 1];     /* nombre de codes de chaque longueur */
	uint16_t symboles[320];                /* rangés par longueur, puis par valeur */
} huffman;

/* Construit le code à partir des longueurs ; rend 0, ou -1 si le code est sur-souscrit */
static int construire(huffman *h, const uint8_t *longueurs, int n)
{
	uint16_t depart[LONGUEUR_MAX + 1];
	int reste = 1;
	memset(h->compte, 0, sizeof(h->compte));
	for (int s = 0; s < n; s++)
		h->compte[longueurs[s]]++;
	h->compte[0] = 0;
	for (int l = 1; l <= LONGUEUR_MAX; l++)
	{
		reste = reste * 2 - h->compte[l];
		if (reste < 0)
			return -1;
	}
	depart[1] = 0;
	for (int l = 1; l < LONGUEUR_MAX; l++)
		depart[l + 1] = (uint16_t)(depart[l] + h->compte[l]);
	for (int s = 0; s < n; s++)
		if (longueurs[s])
			h->symboles[depart[longueurs[s]]++] = (uint16_t)s;
	return 0;
}

/* Un symbole : les codes de Huffman sont écrits bit de poids fort d'abord */
static int decoder(flot *f, const huffman *h)
{
	int code = 0, premier = 0, indice = 0;
	for (int l = 1; l <= LONGUEUR_MAX; l++)
	{
		code |= (int)lire_bits(f, 1);
		if (f->erreur)
			return -1;
		const int compte = h->compte[l];
		if (code - premier < compte)
			return h->symboles[indice + code - premier];
		indice += compte;
		premier = (premier + compte) << 1;
		code <<= 1;
	}
	f->erreur = -2;
	return -1;
}

static const uint16_t BASE_LONGUEUR[29] = {
	3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258,
};
static const uint8_t EXTRA_LONGUEUR[29] = {
	0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0,
};
static const uint16_t BASE_DISTANCE[30] = {
	1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097,
	6145, 8193, 12289, 16385, 24577,
};
static const uint8_t EXTRA_DISTANCE[30] = {
	0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13,
};

/* Les symboles d'un bloc compressé, jusqu'au symbole 256 */
static int bloc_code(flot *f, const huffman *litteraux, const huffman *distances)
{
	for (;;)
	{
		const int s = decoder(f, litteraux);
		if (s < 0)
			return -2;
		if (s < 256)
		{
			if (f->ecrits >= f->attendu)
				return -3;
			f->destination[f->ecrits++] = (uint8_t)s;
		}
		else if (s == 256)
			return 0;
		else
		{
			if (s > 285)
				return -4;
			const size_t longueur = BASE_LONGUEUR[s - 257] + lire_bits(f, EXTRA_LONGUEUR[s - 257]);
			const int d = decoder(f, distances);
			if (d < 0 || d > 29)
				return -4;
			const size_t distance = BASE_DISTANCE[d] + lire_bits(f, EXTRA_DISTANCE[d]);
			if (f->erreur)
				return -1;
			if (distance > f->ecrits)
				return -5;
			if (longueur > f->attendu - f->ecrits)
				return -3;
			/* octet par octet : la copie peut se recouvrir elle-même */
			for (size_t i = 0; i < longueur; i++, f->ecrits++)
				f->destination[f->ecrits] = f->destination[f->ecrits - distance];
		}
	}
}

static int bloc_stocke(flot *f)
{
	f->bits = 0;                 /* le reste de l'octet en cours est ignoré */
	f->nombre = 0;
	if (f->position + 4 > f->taille)
		return -1;
	const unsigned longueur = f->source[f->position] | (f->source[f->position + 1] << 8);
	const unsigned complement = f->source[f->position + 2] | (f->source[f->position + 3] << 8);
	f->position += 4;
	if (longueur != (~complement & 0xFFFFu))
		return -6;
	if (f->position + longueur > f->taille)
		return -1;
	if (longueur > f->attendu - f->ecrits)
		return -3;
	memcpy(f->destination + f->ecrits, f->source + f->position, longueur);
	f->position += longueur;
	f->ecrits += longueur;
	return 0;
}

static int bloc_fixe(flot *f)
{
	static huffman litteraux, distances;
	static int prets;
	if (!prets)
	{
		uint8_t longueurs[288];
		int s = 0;
		for (; s < 144; s++) longueurs[s] = 8;
		for (; s < 256; s++) longueurs[s] = 9;
		for (; s < 280; s++) longueurs[s] = 7;
		for (; s < 288; s++) longueurs[s] = 8;
		construire(&litteraux, longueurs, 288);
		for (s = 0; s < 30; s++) longueurs[s] = 5;
		construire(&distances, longueurs, 30);
		prets = 1;
	}
	return bloc_code(f, &litteraux, &distances);
}

static int bloc_dynamique(flot *f)
{
	static const uint8_t ORDRE[19] = { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 };
	uint8_t longueurs[320];
	huffman longueurs_code, litteraux, distances;
	const int n_litteraux = (int)lire_bits(f, 5) + 257;
	const int n_distances = (int)lire_bits(f, 5) + 1;
	const int n_codes = (int)lire_bits(f, 4) + 4;
	if (f->erreur || n_litteraux > 286 || n_distances > 30)
		return -7;
	memset(longueurs, 0, sizeof(longueurs));
	for (int i = 0; i < n_codes; i++)
		longueurs[ORDRE[i]] = (uint8_t)lire_bits(f, 3);
	if (f->erreur || construire(&longueurs_code, longueurs, 19) != 0)
		return -7;
	/* les longueurs des deux codes, à la suite, avec les répétitions 16, 17 et 18 */
	int i = 0;
	while (i < n_litteraux + n_distances)
	{
		const int s = decoder(f, &longueurs_code);
		if (s < 0)
			return -7;
		if (s < 16)
		{
			longueurs[i++] = (uint8_t)s;
			continue;
		}
		uint8_t valeur = 0;
		int repetitions;
		if (s == 16)
		{
			if (i == 0)
				return -7;
			valeur = longueurs[i - 1];
			repetitions = 3 + (int)lire_bits(f, 2);
		}
		else if (s == 17)
			repetitions = 3 + (int)lire_bits(f, 3);
		else
			repetitions = 11 + (int)lire_bits(f, 7);
		if (f->erreur || i + repetitions > n_litteraux + n_distances)
			return -7;
		while (repetitions--)
			longueurs[i++] = valeur;
	}
	if (longueurs[256] == 0)
		return -7;
	if (construire(&litteraux, longueurs, n_litteraux) != 0 || construire(&distances, longueurs + n_litteraux,
		n_distances) != 0)
		return -7;
	return bloc_code(f, &litteraux, &distances);
}

int inflate_brut(const uint8_t *source, size_t taille, uint8_t *destination, size_t attendu)
{
	flot f;
	int dernier;
	memset(&f, 0, sizeof(f));
	f.source = source;
	f.taille = taille;
	f.destination = destination;
	f.attendu = attendu;
	do
	{
		int r;
		dernier = (int)lire_bits(&f, 1);
		const uint32_t sorte = lire_bits(&f, 2);
		if (f.erreur)
			return f.erreur;
		if (sorte == 0)
			r = bloc_stocke(&f);
		else if (sorte == 1)
			r = bloc_fixe(&f);
		else if (sorte == 2)
			r = bloc_dynamique(&f);
		else
			r = -8;
		if (r == 0 && f.erreur)
			r = f.erreur;
		if (r != 0)
			return r;
	} while (!dernier);
	return f.ecrits == attendu ? 0 : -9;
}

uint32_t crc32_calculer(const uint8_t *octets, size_t taille)
{
	static uint32_t table[256];
	static int prete;
	if (!prete)
	{
		for (uint32_t i = 0; i < 256; i++)
		{
			uint32_t c = i;
			for (int b = 0; b < 8; b++)
				c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
			table[i] = c;
		}
		prete = 1;
	}
	uint32_t crc = 0xFFFFFFFFu;
	for (size_t i = 0; i < taille; i++)
		crc = table[(crc ^ octets[i]) & 0xFFu] ^ (crc >> 8);
	return ~crc;
}
