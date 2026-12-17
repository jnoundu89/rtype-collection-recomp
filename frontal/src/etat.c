/*
 * frontal : l'état de la borne sur disque (voir etat.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/etat.h"

#include "frontal/reglages.h"
#include "frontal/textes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- petit-boutiste ---- */

static void poser16(uint8_t *p, uint16_t v)
{
	p[0] = (uint8_t)v;
	p[1] = (uint8_t)(v >> 8);
}

static void poser32(uint8_t *p, uint32_t v)
{
	for (int i = 0; i < 4; i++)
		p[i] = (uint8_t)(v >> (8 * i));
}

static void poser64(uint8_t *p, uint64_t v)
{
	for (int i = 0; i < 8; i++)
		p[i] = (uint8_t)(v >> (8 * i));
}

static uint16_t lire16(const uint8_t *p)
{
	return (uint16_t)(p[0] | p[1] << 8);
}

static uint32_t lire32(const uint8_t *p)
{
	return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static uint64_t lire64(const uint8_t *p)
{
	return (uint64_t)lire32(p) | (uint64_t)lire32(p + 4) << 32;
}

/* ---- les sections ---- */

#define NOM_SECTION 8

void sections_ouvrir(frontal_sections *s)
{
	memset(s, 0, sizeof(*s));
}

void sections_vider(frontal_sections *s)
{
	s->taille = 0;
	s->erreur = 0;
}

void sections_ajouter(frontal_sections *s, const char *nom, const void *octets, size_t taille)
{
	void *p = sections_reserver(s, nom, taille);
	if (p && taille)
		memcpy(p, octets, taille);
}

void *sections_reserver(frontal_sections *s, const char *nom, size_t taille)
{
	if (s->erreur)
		return NULL;
	const size_t besoin = s->taille + NOM_SECTION + 4 + taille;
	if (besoin > s->capacite)
	{
		size_t c = s->capacite ? s->capacite : 65536;
		while (c < besoin)
			c *= 2;
		uint8_t *n = (uint8_t *)realloc(s->octets, c);
		if (!n)
		{
			s->erreur = 1;
			return NULL;
		}
		s->octets = n;
		s->capacite = c;
	}
	uint8_t *p = s->octets + s->taille;
	memset(p, 0, NOM_SECTION);
	memcpy(p, nom, strlen(nom) < NOM_SECTION ? strlen(nom) : NOM_SECTION);
	poser32(p + NOM_SECTION, (uint32_t)taille);
	s->taille = besoin;
	return p + NOM_SECTION + 4;
}

uint8_t *sections_prendre(frontal_sections *s, size_t *taille)
{
	if (s->erreur)
	{
		sections_liberer(s);
		return NULL;
	}
	uint8_t *b = s->octets;
	*taille = s->taille;
	s->octets = NULL;
	s->taille = s->capacite = 0;
	return b;
}

void sections_liberer(frontal_sections *s)
{
	free(s->octets);
	memset(s, 0, sizeof(*s));
}

const void *sections_trouver(const uint8_t *bloc, size_t taille_bloc, const char *nom, size_t *taille)
{
	char cle[NOM_SECTION];
	memset(cle, 0, sizeof(cle));
	memcpy(cle, nom, strlen(nom) < NOM_SECTION ? strlen(nom) : NOM_SECTION);
	size_t i = 0;
	while (i + NOM_SECTION + 4 <= taille_bloc)
	{
		const uint32_t n = lire32(bloc + i + NOM_SECTION);
		if (n > taille_bloc - i - NOM_SECTION - 4)
			return NULL;                  /* bloc abîmé */
		if (!memcmp(bloc + i, cle, NOM_SECTION))
		{
			*taille = n;
			return bloc + i + NOM_SECTION + 4;
		}
		i += NOM_SECTION + 4 + n;
	}
	return NULL;
}

int sections_lire(const uint8_t *bloc, size_t taille_bloc, const char *nom, void *sortie, size_t taille, char *erreur,
	size_t taille_erreur)
{
	size_t n = 0;
	const void *p = sections_trouver(bloc, taille_bloc, nom, &n);
	if (!p)
	{
		snprintf(erreur, taille_erreur, TX("la section « %s » manque", "section \"%s\" is missing"), nom);
		return -1;
	}
	if (n != taille)
	{
		snprintf(erreur, taille_erreur, TX("la section « %s » fait %zu octets, %zu attendus (autre version ?)", "section \"%s\" is %zu bytes, %zu expected (another version?)"), nom, n,
			taille);
		return -1;
	}
	memcpy(sortie, p, taille);
	return 0;
}

/* ---- le fichier ---- */

static const char MAGIQUE[16] = "ARCRECOMP-ETAT";
#define ENTETE 188

static uint32_t crc32(uint32_t crc, const uint8_t *p, size_t n)
{
	static uint32_t table[256];
	static int pret;
	if (!pret)
	{
		for (uint32_t i = 0; i < 256; i++)
		{
			uint32_t c = i;
			for (int k = 0; k < 8; k++)
				c = c & 1u ? 0xEDB88320u ^ (c >> 1) : c >> 1;
			table[i] = c;
		}
		pret = 1;
	}
	crc = ~crc;
	for (size_t i = 0; i < n; i++)
		crc = table[(crc ^ p[i]) & 0xFFu] ^ (crc >> 8);
	return ~crc;
}

int etat_fichier_ecrire(const char *chemin, const frontal_etat_entete *e, const uint32_t *image, int l, int h,
	const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur)
{
	const int vl = image ? l / 2 : 0, vh = image ? h / 2 : 0;
	const size_t total = ENTETE + (size_t)vl * (size_t)vh * 2 + taille + 4;
	uint8_t *f = (uint8_t *)calloc(1, total);
	if (!f)
	{
		snprintf(erreur, taille_erreur, TX("plus de mémoire", "out of memory"));
		return -1;
	}
	memcpy(f, MAGIQUE, 16);
	poser32(f + 16, ETAT_VERSION);
	memcpy(f + 20, e->jeu, sizeof(e->jeu));
	poser32(f + 36, e->version_machine);
	poser64(f + 40, (uint64_t)e->date);
	poser32(f + 48, e->trame);
	memcpy(f + 52, e->lieu, sizeof(e->lieu));
	memcpy(f + 116, e->marque, sizeof(e->marque));
	poser16(f + 180, (uint16_t)vl);
	poser16(f + 182, (uint16_t)vh);
	poser32(f + 184, (uint32_t)taille);
	/* la vignette : la moyenne de chaque carré de 2 × 2 points, en RGB565 */
	uint8_t *v = f + ENTETE;
	for (int y = 0; y < vh; y++)
		for (int x = 0; x < vl; x++)
		{
			uint32_t r = 0, g = 0, b = 0;
			for (int k = 0; k < 4; k++)
			{
				const uint32_t p = image[(2 * y + k / 2) * l + 2 * x + k % 2];
				r += p >> 16 & 255;
				g += p >> 8 & 255;
				b += p & 255;
			}
			poser16(v, (uint16_t)((r / 4 >> 3) << 11 | (g / 4 >> 2) << 5 | (b / 4 >> 3)));
			v += 2;
		}
	memcpy(v, bloc, taille);
	poser32(f + total - 4, crc32(0, f, total - 4));

	char provisoire[1100];
	snprintf(provisoire, sizeof(provisoire), "%s.tmp", chemin);
	int code = -1;
	if (creer_dossiers(chemin) != 0)
		snprintf(erreur, taille_erreur, TX("impossible de créer le dossier de %s", "can't create the folder of %s"), chemin);
	else
	{
		FILE *s = fopen(provisoire, "wb");
		if (!s)
			snprintf(erreur, taille_erreur, TX("impossible d'écrire %s", "can't write %s"), provisoire);
		else
		{
			const int ecrit = fwrite(f, 1, total, s) == total;
			if (fclose(s) != 0 || !ecrit)
				snprintf(erreur, taille_erreur, TX("écriture de %s incomplète", "%s wasn't fully written"), provisoire);
			else
			{
#ifdef _WIN32
				remove(chemin);               /* rename ne remplace pas un fichier sous Windows */
#endif
				if (rename(provisoire, chemin) != 0)
					snprintf(erreur, taille_erreur, TX("impossible de renommer %s", "can't rename %s"), provisoire);
				else
					code = 0;
			}
			if (code != 0)
				remove(provisoire);
		}
	}
	free(f);
	return code;
}

static int decoder_entete(const uint8_t *f, size_t n, frontal_etat_entete *e, char *erreur, size_t taille_erreur)
{
	if (n < ENTETE || memcmp(f, MAGIQUE, 16))
	{
		snprintf(erreur, taille_erreur, TX("ce n'est pas un état d'ArcRecomp", "not a saved state of this program"));
		return -1;
	}
	if (lire32(f + 16) != ETAT_VERSION)
	{
		snprintf(erreur, taille_erreur, TX("format %u, celui de ce jeu est le %u", "format %u, this game uses %u"), (unsigned)lire32(f + 16),
			(unsigned)ETAT_VERSION);
		return -1;
	}
	memset(e, 0, sizeof(*e));
	memcpy(e->jeu, f + 20, sizeof(e->jeu));
	e->jeu[sizeof(e->jeu) - 1] = 0;
	e->version_machine = lire32(f + 36);
	e->date = (int64_t)lire64(f + 40);
	e->trame = lire32(f + 48);
	memcpy(e->lieu, f + 52, sizeof(e->lieu));
	e->lieu[sizeof(e->lieu) - 1] = 0;
	memcpy(e->marque, f + 116, sizeof(e->marque));
	e->marque[sizeof(e->marque) - 1] = 0;
	e->vignette_l = lire16(f + 180);
	e->vignette_h = lire16(f + 182);
	if ((uint32_t)e->vignette_l * e->vignette_h > ETAT_VIGNETTE_MAX)
	{
		snprintf(erreur, taille_erreur, TX("vignette trop grande", "thumbnail too large"));
		return -1;
	}
	return 0;
}

int etat_fichier_entete(const char *chemin, frontal_etat_entete *e, uint16_t *vignette, char *erreur,
	size_t taille_erreur)
{
	uint8_t tete[ENTETE];
	if (taille_erreur)
		erreur[0] = 0;
	FILE *s = fopen(chemin, "rb");
	if (!s)
	{
		snprintf(erreur, taille_erreur, TX("%s introuvable", "%s not found"), chemin);
		return -1;
	}
	int code = -1;
	if (fread(tete, 1, ENTETE, s) == ENTETE && decoder_entete(tete, ENTETE, e, erreur, taille_erreur) == 0)
	{
		code = 0;
		if (vignette)
		{
			const size_t n = (size_t)e->vignette_l * e->vignette_h;
			uint8_t *v = (uint8_t *)malloc(n * 2 + 1);
			if (v && fread(v, 1, n * 2, s) == n * 2)
				for (size_t i = 0; i < n; i++)
					vignette[i] = lire16(v + 2 * i);
			else
			{
				snprintf(erreur, taille_erreur, TX("vignette incomplète", "incomplete thumbnail"));
				code = -1;
			}
			free(v);
		}
	}
	else if (code != 0 && !erreur[0])
		snprintf(erreur, taille_erreur, TX("en-tête incomplet", "incomplete header"));
	fclose(s);
	return code;
}

uint8_t *etat_fichier_lire(const char *chemin, const char *jeu, frontal_etat_entete *e, size_t *taille, char *erreur,
	size_t taille_erreur)
{
	FILE *s = fopen(chemin, "rb");
	if (!s)
	{
		snprintf(erreur, taille_erreur, TX("%s introuvable", "%s not found"), chemin);
		return NULL;
	}
	uint8_t *f = NULL;
	size_t n = 0;
	if (fseek(s, 0, SEEK_END) == 0)
	{
		const long t = ftell(s);
		if (t > 0 && fseek(s, 0, SEEK_SET) == 0)
		{
			n = (size_t)t;
			f = (uint8_t *)malloc(n);
			if (f && fread(f, 1, n, s) != n)
			{
				free(f);
				f = NULL;
			}
		}
	}
	fclose(s);
	if (!f)
	{
		snprintf(erreur, taille_erreur, TX("lecture de %s impossible", "can't read %s"), chemin);
		return NULL;
	}
	if (n < ENTETE + 4 || crc32(0, f, n - 4) != lire32(f + n - 4))
	{
		snprintf(erreur, taille_erreur, TX("fichier abîmé (somme de contrôle)", "damaged file (checksum)"));
		free(f);
		return NULL;
	}
	if (decoder_entete(f, n, e, erreur, taille_erreur) != 0)
	{
		free(f);
		return NULL;
	}
	if (strcmp(e->jeu, jeu))
	{
		snprintf(erreur, taille_erreur, TX("état d'un autre jeu (%s)", "saved state of another game (%s)"), e->jeu);
		free(f);
		return NULL;
	}
	const size_t debut = ENTETE + (size_t)e->vignette_l * e->vignette_h * 2, bloc = lire32(f + 184);
	if (debut + bloc + 4 != n)
	{
		snprintf(erreur, taille_erreur, TX("tailles incohérentes", "inconsistent sizes"));
		free(f);
		return NULL;
	}
	memmove(f, f + debut, bloc);
	*taille = bloc;
	return f;
}
