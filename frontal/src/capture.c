/*
 * frontal : les captures d'écran en PNG (voir capture.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le PNG est écrit d'après la norme (W3C, PNG Second Edition), le flot zlib d'après les RFC 1950 et 1951 : rien n'est
 * repris d'une bibliothèque. Un seul bloc deflate à Huffman fixe (BTYPE 01) : les longueurs et les distances des
 * répétitions trouvées par une table de hachage sur 3 octets, chaînée sur la fenêtre de 32 Ko (64 essais au plus par
 * position, la plus longue répétition gardée). Pour une image de borne (aplats, motifs répétés), c'est 10 à 30 fois
 * moins que l'image brute.
 */
#include "frontal/capture.h"

#include "frontal/reglages.h"
#include "frontal/textes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---- un tampon d'octets qui grandit ---- */

typedef struct tampon {
	uint8_t *octets;
	size_t taille, place;
	int plein;                          /* une allocation a échoué : tout est perdu */
} tampon;

static void reserver(tampon *t, size_t n)
{
	if (t->plein || t->taille + n <= t->place)
		return;
	size_t place = t->place ? t->place : 4096;
	while (place < t->taille + n)
		place *= 2;
	uint8_t *o = (uint8_t *)realloc(t->octets, place);
	if (!o)
	{
		t->plein = 1;
		return;
	}
	t->octets = o;
	t->place = place;
}

static void octet(tampon *t, uint8_t v)
{
	reserver(t, 1);
	if (!t->plein)
		t->octets[t->taille++] = v;
}

static void mot32(tampon *t, uint32_t v)            /* grand-boutiste, comme tout le PNG */
{
	octet(t, (uint8_t)(v >> 24));
	octet(t, (uint8_t)(v >> 16));
	octet(t, (uint8_t)(v >> 8));
	octet(t, (uint8_t)v);
}

/* ---- CRC-32 du PNG et Adler-32 de zlib ---- */

static uint32_t crc_table[256];

static void crc_preparer(void)
{
	if (crc_table[1])
		return;
	for (uint32_t n = 0; n < 256; n++)
	{
		uint32_t c = n;
		for (int k = 0; k < 8; k++)
			c = (c & 1u) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
		crc_table[n] = c;
	}
}

static uint32_t crc32_suite(uint32_t crc, const uint8_t *p, size_t n)
{
	crc = ~crc;
	for (size_t i = 0; i < n; i++)
		crc = crc_table[(crc ^ p[i]) & 0xFFu] ^ (crc >> 8);
	return ~crc;
}

static uint32_t adler32(const uint8_t *p, size_t n)
{
	uint32_t a = 1, b = 0;
	while (n)
	{
		size_t bloc = n < 5552 ? n : 5552;      /* aucun débordement avant le modulo */
		n -= bloc;
		while (bloc--)
		{
			a += *p++;
			b += a;
		}
		a %= 65521u;
		b %= 65521u;
	}
	return (b << 16) | a;
}

/* ---- deflate à Huffman fixe ---- */

typedef struct bits {
	tampon *t;
	uint32_t accu;
	int n;
} bits;

static void mettre(bits *b, uint32_t valeur, int n)  /* n bits, poids faible d'abord */
{
	b->accu |= valeur << b->n;
	b->n += n;
	while (b->n >= 8)
	{
		octet(b->t, (uint8_t)b->accu);
		b->accu >>= 8;
		b->n -= 8;
	}
}

static void code_huffman(bits *b, uint32_t code, int n)  /* un code de Huffman s'écrit bit de poids fort d'abord */
{
	uint32_t r = 0;
	for (int i = 0; i < n; i++)
		r |= ((code >> i) & 1u) << (n - 1 - i);
	mettre(b, r, n);
}

static void symbole(bits *b, int s)                   /* littéral ou longueur, codes fixes (RFC 1951, 3.2.6) */
{
	if (s < 144)
		code_huffman(b, 0x30u + (uint32_t)s, 8);
	else if (s < 256)
		code_huffman(b, 0x190u + (uint32_t)(s - 144), 9);
	else if (s < 280)
		code_huffman(b, (uint32_t)(s - 256), 7);
	else
		code_huffman(b, 0xC0u + (uint32_t)(s - 280), 8);
}

static const uint16_t LONGUEUR_BASE[29] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59,
	67, 83, 99, 115, 131, 163, 195, 227, 258 };
static const uint8_t LONGUEUR_EXTRA[29] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5,
	5, 5, 5, 0 };
static const uint16_t DISTANCE_BASE[30] = { 1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513,
	769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577 };
static const uint8_t DISTANCE_EXTRA[30] = { 0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10,
	11, 11, 12, 12, 13, 13 };

static void repetition(bits *b, int longueur, int distance)
{
	int i = 28;
	while (LONGUEUR_BASE[i] > longueur)
		i--;
	symbole(b, 257 + i);
	mettre(b, (uint32_t)(longueur - LONGUEUR_BASE[i]), LONGUEUR_EXTRA[i]);
	int d = 29;
	while (DISTANCE_BASE[d] > distance)
		d--;
	code_huffman(b, (uint32_t)d, 5);
	mettre(b, (uint32_t)(distance - DISTANCE_BASE[d]), DISTANCE_EXTRA[d]);
}

#define FENETRE 32768
#define HACHAGE_BITS 15
#define ESSAIS 64
#define LONGUEUR_MAX 258

static uint32_t hacher(const uint8_t *p)
{
	return ((uint32_t)p[0] * 0x9E3779B1u ^ (uint32_t)p[1] * 0x85EBCA6Bu ^ (uint32_t)p[2] * 0xC2B2AE35u)
		>> (32 - HACHAGE_BITS);
}

/* Le flot zlib des 'n' octets (en-tête, un bloc final à Huffman fixe, Adler-32). Rend 0, ou -1 sans mémoire. */
static int zlib_ecrire(tampon *t, const uint8_t *donnees, size_t n)
{
	int32_t *tete = (int32_t *)malloc(sizeof(int32_t) << HACHAGE_BITS);
	int32_t *avant = (int32_t *)malloc(sizeof(int32_t) * FENETRE);
	if (!tete || !avant)
	{
		free(tete);
		free(avant);
		return -1;
	}
	for (size_t i = 0; i < ((size_t)1 << HACHAGE_BITS); i++)
		tete[i] = -1;
	octet(t, 0x78);                     /* deflate, fenêtre de 32 Ko ; (0x78 × 256 + 0x01) est multiple de 31 */
	octet(t, 0x01);
	bits b = { t, 0, 0 };
	mettre(&b, 1, 1);                   /* BFINAL */
	mettre(&b, 1, 2);                   /* BTYPE 01 : Huffman fixe */
	size_t i = 0;
	while (i < n)
	{
		int meilleure = 0, distance = 0;
		if (i + 3 <= n)
		{
			const uint32_t h = hacher(donnees + i);
			int32_t p = tete[h];
			const size_t max = n - i < LONGUEUR_MAX ? n - i : LONGUEUR_MAX;
			for (int essai = 0; essai < ESSAIS && p >= 0 && i - (size_t)p <= FENETRE; essai++)
			{
				const uint8_t *a = donnees + p, *c = donnees + i;
				if (a[meilleure] == c[meilleure])
				{
					size_t l = 0;
					while (l < max && a[l] == c[l])
						l++;
					if ((int)l > meilleure)
					{
						meilleure = (int)l;
						distance = (int)(i - (size_t)p);
						if (l == max)
							break;
					}
				}
				const int32_t suivant = avant[p & (FENETRE - 1)];
				if (suivant >= p)       /* l'entrée de la fenêtre a été réécrite : la chaîne s'arrête */
					break;
				p = suivant;
			}
		}
		const size_t pas = meilleure >= 3 ? (size_t)meilleure : 1;
		if (meilleure >= 3)
			repetition(&b, meilleure, distance);
		else
			symbole(&b, donnees[i]);
		for (size_t k = 0; k < pas; k++, i++)       /* chaque position entre dans la table */
			if (i + 3 <= n)
			{
				const uint32_t h = hacher(donnees + i);
				avant[i & (FENETRE - 1)] = tete[h];
				tete[h] = (int32_t)i;
			}
	}
	symbole(&b, 256);                   /* fin du bloc */
	if (b.n)
		mettre(&b, 0, 8 - b.n);
	mot32(t, adler32(donnees, n));
	free(tete);
	free(avant);
	return t->plein ? -1 : 0;
}

/* ---- le PNG ---- */

static void morceau(tampon *t, const char *type, const uint8_t *donnees, size_t n)
{
	mot32(t, (uint32_t)n);
	const size_t debut = t->taille;
	for (int i = 0; i < 4; i++)
		octet(t, (uint8_t)type[i]);
	reserver(t, n);
	if (t->plein)
		return;
	if (n)
		memcpy(t->octets + t->taille, donnees, n);
	t->taille += n;
	mot32(t, crc32_suite(0, t->octets + debut, 4 + n));
}

static int paeth(int a, int b, int c)
{
	const int p = a + b - c, pa = abs(p - a), pb = abs(p - b), pc = abs(p - c);
	if (pa <= pb && pa <= pc)
		return a;
	return pb <= pc ? b : c;
}

/* Une ligne filtrée (RFC 2083 et PNG 2e édition, 9.2 et 12.8) : le filtre de plus petite somme des écarts signés. */
static void filtrer(const uint8_t *ligne, const uint8_t *dessus, size_t n, uint8_t *sortie, uint8_t *essai)
{
	long meilleure = -1;
	for (int f = 0; f < 5; f++)
	{
		long somme = 0;
		for (size_t i = 0; i < n; i++)
		{
			const int x = ligne[i], a = i >= 3 ? ligne[i - 3] : 0, b = dessus ? dessus[i] : 0;
			const int c = dessus && i >= 3 ? dessus[i - 3] : 0;
			int v = x;
			switch (f)
			{
			case 1: v = x - a; break;
			case 2: v = x - b; break;
			case 3: v = x - ((a + b) >> 1); break;
			case 4: v = x - paeth(a, b, c); break;
			default: break;
			}
			essai[i] = (uint8_t)v;
			somme += abs((int)(int8_t)essai[i]);
		}
		if (meilleure < 0 || somme < meilleure)
		{
			meilleure = somme;
			sortie[0] = (uint8_t)f;
			memcpy(sortie + 1, essai, n);
		}
	}
}

static uint8_t *capture_png(const uint32_t *image, int largeur, int hauteur, int rotation, int echelle, size_t *taille,
	char *erreur, size_t taille_erreur)
{
	if (!image || largeur <= 0 || hauteur <= 0 || largeur > 4096 || hauteur > 4096)
	{
		snprintf(erreur, taille_erreur, TX("capture : pas d'image", "screenshot: no picture yet"));
		return NULL;
	}
	if (rotation != 0 && rotation != 90 && rotation != 180 && rotation != 270)
	{
		snprintf(erreur, taille_erreur, TX("capture : rotation %d inconnue", "screenshot: unknown rotation %d"), rotation);
		return NULL;
	}
	if (echelle < 1 || echelle > CAPTURE_ECHELLE_MAX)
		echelle = 1;
	crc_preparer();
	const int tournee = rotation == 90 || rotation == 270;
	const int l = (tournee ? hauteur : largeur) * echelle, h = (tournee ? largeur : hauteur) * echelle;
	const size_t pas = (size_t)l * 3;
	uint8_t *brute = (uint8_t *)malloc(pas * 2);              /* la ligne en cours et celle du dessus */
	uint8_t *filtree = (uint8_t *)malloc((pas + 1) * (size_t)h);
	uint8_t *essai = (uint8_t *)malloc(pas);
	tampon png = { NULL, 0, 0, 0 };
	if (!brute || !filtree || !essai)
		goto sans_memoire;
	for (int y = 0; y < h; y++)
	{
		uint8_t *ligne = brute + (size_t)(y & 1) * pas;
		const uint8_t *dessus = y ? brute + (size_t)((y - 1) & 1) * pas : NULL;
		for (int x = 0; x < l; x++)
		{
			const int xo = x / echelle, yo = y / echelle;     /* le point de l'image tournée, puis de la borne */
			int sx = xo, sy = yo;
			if (rotation == 90)
			{
				sx = yo;
				sy = hauteur - 1 - xo;
			}
			else if (rotation == 180)
			{
				sx = largeur - 1 - xo;
				sy = hauteur - 1 - yo;
			}
			else if (rotation == 270)
			{
				sx = largeur - 1 - yo;
				sy = xo;
			}
			const uint32_t p = image[(size_t)sy * (size_t)largeur + (size_t)sx];
			ligne[x * 3] = (uint8_t)(p >> 16);
			ligne[x * 3 + 1] = (uint8_t)(p >> 8);
			ligne[x * 3 + 2] = (uint8_t)p;
		}
		filtrer(ligne, dessus, pas, filtree + (size_t)y * (pas + 1), essai);
	}
	static const uint8_t SIGNATURE[8] = { 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
	for (int i = 0; i < 8; i++)
		octet(&png, SIGNATURE[i]);
	const uint8_t ihdr[13] = { (uint8_t)(l >> 24), (uint8_t)(l >> 16), (uint8_t)(l >> 8), (uint8_t)l,
		(uint8_t)(h >> 24), (uint8_t)(h >> 16), (uint8_t)(h >> 8), (uint8_t)h,
		8, 2, 0, 0, 0 };                    /* 8 bits, RGB, deflate, filtres de base, sans entrelacement */
	morceau(&png, "IHDR", ihdr, sizeof(ihdr));
	tampon z = { NULL, 0, 0, 0 };
	if (zlib_ecrire(&z, filtree, (pas + 1) * (size_t)h) != 0)
	{
		free(z.octets);
		goto sans_memoire;
	}
	morceau(&png, "IDAT", z.octets, z.taille);
	free(z.octets);
	morceau(&png, "IEND", NULL, 0);
	if (png.plein)
		goto sans_memoire;
	free(brute);
	free(filtree);
	free(essai);
	*taille = png.taille;
	return png.octets;
sans_memoire:
	free(brute);
	free(filtree);
	free(essai);
	free(png.octets);
	snprintf(erreur, taille_erreur, TX("capture : mémoire insuffisante", "screenshot: out of memory"));
	return NULL;
}

static int capture_png_ecrire(const char *chemin, const uint32_t *image, int largeur, int hauteur, int rotation, int echelle,
	char *erreur, size_t taille_erreur)
{
	size_t n = 0;
	uint8_t *png = capture_png(image, largeur, hauteur, rotation, echelle, &n, erreur, taille_erreur);
	if (!png)
		return -1;
	char provisoire[1200];
	snprintf(provisoire, sizeof(provisoire), "%s.tmp", chemin);
	FILE *f = fopen(provisoire, "wb");
	int ok = f && fwrite(png, 1, n, f) == n;
	if (f && fclose(f) != 0)
		ok = 0;
	free(png);
	if (!ok)
	{
		remove(provisoire);
		snprintf(erreur, taille_erreur, TX("capture : écriture impossible dans %s", "screenshot: can't write to %s"), provisoire);
		return -1;
	}
	remove(chemin);                     /* Windows : rename ne remplace pas */
	if (rename(provisoire, chemin) != 0)
	{
		remove(provisoire);
		snprintf(erreur, taille_erreur, TX("capture : %s ne peut pas être renommé", "screenshot: can't rename %s"), provisoire);
		return -1;
	}
	return 0;
}

int capture_prendre(const frontal_machine *m, const char *dossier_donnees, int echelle, char *chemin,
	size_t taille_chemin, char *erreur, size_t taille_erreur)
{
#ifdef _WIN32
	const char separateur = '\\';
#else
	const char separateur = '/';
#endif
	const time_t t = time(NULL);
	const struct tm *local = localtime(&t);
	char date[32] = "capture";
	if (local)
		strftime(date, sizeof(date), "%Y%m%d-%H%M%S", local);
	for (int n = 1; n < 100; n++)
	{
		if (n == 1)
			snprintf(chemin, taille_chemin, "%s%ccaptures%c%s-%s.png", dossier_donnees, separateur, separateur, m->cle,
				date);
		else
			snprintf(chemin, taille_chemin, "%s%ccaptures%c%s-%s-%d.png", dossier_donnees, separateur, separateur,
				m->cle, date, n);
		FILE *f = fopen(chemin, "rb");
		if (!f)
			break;
		fclose(f);
		if (n == 99)
		{
			snprintf(erreur, taille_erreur, TX("capture : trop de captures dans la même seconde", "screenshot: too many in the same second"));
			return -1;
		}
	}
	if (creer_dossiers(chemin) != 0)
	{
		snprintf(erreur, taille_erreur, TX("capture : le dossier de %s ne peut pas être créé", "screenshot: can't create the folder of %s"), chemin);
		return -1;
	}
	return capture_png_ecrire(chemin, m->image(m->contexte), m->largeur, m->hauteur, m->rotation, echelle, erreur,
		taille_erreur);
}
