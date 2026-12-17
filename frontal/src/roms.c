/*
 * frontal : les ROM d'un jeu, conduites par une table (voir frontal/roms.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le zip : on lit le répertoire central (signature 0x02014b50, trouvé par la fin de répertoire 0x06054b50), puis
 * l'en-tête local de chaque fichier voulu ; méthode 0 (stocké) ou 8 (deflate, inflate.c). Pas de zip64 : les ROM
 * sont petites.
 */
#define _POSIX_C_SOURCE 200809L       /* stat() */

#include "frontal/roms.h"

#include "frontal/inflate.h"
#include "frontal/textes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct chargement {
	const frontal_rom *table;
	int n;
	uint8_t *const *regions;
} chargement;

static void ranger(const chargement *c, const frontal_rom *f, const uint8_t *octets)
{
	uint8_t *r = c->regions[f->region];
	if (f->entrelace)
	{
		for (uint32_t i = 0; i < f->taille; i++)
			r[f->decalage + 2u * i] = octets[i];
		return;
	}
	memcpy(r + f->decalage, octets, f->taille);
	if (f->recopie)
		memcpy(r + f->recopie, octets, f->taille);
}

/* Le nom du fichier, sans son dossier : ce que le joueur reconnaît */
static const char *nom_court(const char *chemin)
{
	const char *nom = chemin;
	for (const char *p = chemin; *p; p++)
		if ((*p == '/' || *p == '\\') && p[1])
			nom = p + 1;
	return nom;
}

static int est_dossier(const char *chemin)
{
	struct stat s;
	return stat(chemin, &s) == 0 && S_ISDIR(s.st_mode);
}

static uint8_t *lire_fichier(const char *chemin, size_t *taille)
{
	FILE *f = fopen(chemin, "rb");
	uint8_t *octets = NULL;
	size_t capacite = 0, n = 0;
	if (!f)
		return NULL;
	for (;;)
	{
		if (n == capacite)
		{
			capacite = capacite ? capacite * 2 : 1u << 20;
			uint8_t *plus = (uint8_t *)realloc(octets, capacite);
			if (!plus)
			{
				free(octets);
				fclose(f);
				return NULL;
			}
			octets = plus;
		}
		const size_t lus = fread(octets + n, 1, capacite - n, f);
		n += lus;
		if (lus == 0)
			break;
	}
	const int erreur = ferror(f);
	fclose(f);
	if (erreur)
	{
		free(octets);
		return NULL;
	}
	*taille = n;
	return octets;
}

/* ---- le zip ---- */

static uint32_t mot16(const uint8_t *p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8); }
static uint32_t mot32(const uint8_t *p) { return mot16(p) | (mot16(p + 2) << 16); }

static int depuis_zip(const chargement *c, const char *chemin, char *erreur, size_t taille_erreur)
{
	size_t taille = 0;
	uint8_t *zip = lire_fichier(chemin, &taille);
	int *trouves = (int *)calloc((size_t)c->n + 1, sizeof(int));
	if (!zip || !trouves)
	{
		snprintf(erreur, taille_erreur, TX("%s : illisible", "%s: can't be read"), nom_court(chemin));
		free(zip);
		free(trouves);
		return 1;
	}
	/* la fin du répertoire central : au plus 65 535 octets de commentaire après elle */
	size_t fin = 0;
	int vue = 0;
	for (size_t i = taille >= 22 ? taille - 22 : 0; taille >= 22; i--)
	{
		if (mot32(zip + i) == 0x06054b50u)
		{
			fin = i;
			vue = 1;
			break;
		}
		if (i == 0 || taille - i > 22 + 65535)
			break;
	}
	if (!vue)
	{
		snprintf(erreur, taille_erreur, TX("%s : ce n'est pas un zip", "%s: not a ZIP file"), nom_court(chemin));
		free(zip);
		free(trouves);
		return 1;
	}
	const uint32_t entrees = mot16(zip + fin + 10);
	size_t p = mot32(zip + fin + 16);
	for (uint32_t e = 0; e < entrees; e++)
	{
		if (p + 46 > taille || mot32(zip + p) != 0x02014b50u)
			break;
		const uint32_t methode = mot16(zip + p + 10), crc = mot32(zip + p + 16);
		const uint32_t compresse = mot32(zip + p + 20), taille_fichier = mot32(zip + p + 24);
		const uint32_t long_nom = mot16(zip + p + 28), long_extra = mot16(zip + p + 30);
		const uint32_t long_commentaire = mot16(zip + p + 32), local = mot32(zip + p + 42);
		const char *nom = (const char *)zip + p + 46;
		p += 46 + long_nom + long_extra + long_commentaire;
		for (int k = 0; k < c->n; k++)
		{
			const frontal_rom *f = &c->table[k];
			/* par le nom d'abord (à la racine), sinon par le CRC32 et la taille */
			const int meme_nom = long_nom == strlen(f->nom) && !memcmp(nom, f->nom, long_nom);
			if (trouves[k] == 2 || (!meme_nom && (crc != f->crc || taille_fichier != f->taille)))
				continue;
			if (trouves[k] == 1 && !meme_nom)
				continue;
			if (local + 30 > taille || mot32(zip + local) != 0x04034b50u)
				continue;
			const size_t donnees = local + 30 + mot16(zip + local + 26) + mot16(zip + local + 28);
			if (donnees + compresse > taille || taille_fichier != f->taille)
				continue;
			uint8_t *octets = (uint8_t *)malloc(f->taille);
			int r = -1;
			if (!octets)
				break;
			if (methode == 0 && compresse == f->taille)
			{
				memcpy(octets, zip + donnees, f->taille);
				r = 0;
			}
			else if (methode == 8)
				r = inflate_brut(zip + donnees, compresse, octets, f->taille);
			if (r == 0 && crc32_calculer(octets, f->taille) == f->crc)
			{
				ranger(c, f, octets);
				trouves[k] = meme_nom ? 2 : 1;
			}
			free(octets);
		}
	}
	free(zip);
	for (int k = 0; k < c->n; k++)
		if (!trouves[k])
		{
			snprintf(erreur, taille_erreur, TX("%s : il manque %s (CRC32 %08x), ou il est abîmé", "%s: %s (CRC32 %08x) is missing or damaged"), nom_court(chemin), c->table[k].nom,
				(unsigned)c->table[k].crc);
			free(trouves);
			return 1;
		}
	free(trouves);
	return 0;
}

/* ---- un dossier ---- */

static int depuis_dossier(const chargement *c, const char *dossier, char *erreur, size_t taille_erreur)
{
	for (int k = 0; k < c->n; k++)
	{
		const frontal_rom *f = &c->table[k];
		char chemin[4096];
		size_t taille = 0;
		snprintf(chemin, sizeof(chemin), "%s/%s", dossier, f->nom);
		uint8_t *octets = lire_fichier(chemin, &taille);
		if (!octets)
		{
			snprintf(erreur, taille_erreur, TX("%s : introuvable", "%s: not found"), nom_court(chemin));
			return 1;
		}
		const int bon = taille == f->taille && crc32_calculer(octets, taille) == f->crc;
		if (bon)
			ranger(c, f, octets);
		free(octets);
		if (!bon)
		{
			snprintf(erreur, taille_erreur, TX("%s : ce n'est pas la ROM attendue (il faut %u octets, CRC32 %08x)", "%s: not the expected ROM (%u bytes, CRC32 %08x)"),
				nom_court(chemin), (unsigned)f->taille, (unsigned)f->crc);
			return 1;
		}
	}
	return 0;
}

int frontal_roms_charger(const frontal_rom *table, int n, uint8_t *const regions[], const size_t tailles[],
	int n_regions, const char *zip_defaut, const char *chemin, char *erreur, size_t taille_erreur)
{
	const chargement c = { table, n, regions };
	/* la table elle-même : chaque fichier dans sa région (une faute de la table, pas des ROM du joueur) */
	for (int k = 0; k < n; k++)
	{
		const frontal_rom *f = &table[k];
		const size_t bout = f->entrelace ? f->decalage + 2u * (size_t)f->taille - 1u : (size_t)f->decalage + f->taille;
		if (f->region < 0 || f->region >= n_regions || !regions[f->region] || bout > tailles[f->region]
			|| (f->recopie && (size_t)f->recopie + f->taille > tailles[f->region]))
		{
			snprintf(erreur, taille_erreur, TX("table des ROM fausse pour %s", "wrong ROM table for %s"), f->nom);
			return 1;
		}
	}
	for (int i = 0; i < n_regions; i++)
		if (regions[i])
			memset(regions[i], 0, tailles[i]);
	if (!est_dossier(chemin))
		return depuis_zip(&c, chemin, erreur, taille_erreur);
	if (depuis_dossier(&c, chemin, erreur, taille_erreur) == 0)
		return 0;
	/* un dossier sans les fichiers : le zip du jeu dedans, s'il y est */
	char zip[4096], premiere[512];
	snprintf(zip, sizeof(zip), "%s/%s", chemin, zip_defaut);
	snprintf(premiere, sizeof(premiere), "%s", erreur);
	FILE *f = fopen(zip, "rb");
	if (!f)
		return 1;
	fclose(f);
	if (depuis_zip(&c, zip, erreur, taille_erreur) == 0)
		return 0;
	snprintf(erreur + strlen(erreur), taille_erreur - strlen(erreur), TX(" ; et sans zip : %s", "; and without a ZIP: %s"), premiere);
	return 1;
}
