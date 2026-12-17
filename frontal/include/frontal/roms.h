/*
 * frontal : les ROM d'un jeu, lues à l'exécution dans un dossier ou un zip, conduites par une table (ROM_START de
 * MAME). Venu de rtype/ports/sdl/roms.c et rtype2/ports/sdl/roms_rtype2.c (dettes de code, 2026-12-14).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Chaque fichier est vérifié par sa taille et son CRC32 (ceux de MAME). Dans un zip, il est cherché par son nom, puis
 * par son CRC32 et sa taille (le répertoire du zip les donne) : un zip renommé ou réorganisé convient aussi. Rien
 * n'est embarqué dans l'exécutable.
 */
#ifndef FRONTAL_ROMS_H
#define FRONTAL_ROMS_H

#include <stddef.h>
#include <stdint.h>

typedef struct frontal_rom {
	const char *nom;                 /* le nom du fichier dans MAME */
	uint32_t crc, taille;
	int region;                      /* l'indice de sa région dans le tableau donné à frontal_roms_charger */
	uint32_t decalage;               /* où il commence dans la région */
	uint32_t recopie;                /* un second emplacement (ROM_RELOAD), 0 si aucun */
	int entrelace;                   /* 1 : un octet sur deux à partir de 'decalage' (ROM_LOAD16_BYTE) */
} frontal_rom;

/* Lit les 'n' fichiers de 'table' dans les régions (remises à zéro avant, chacune de tailles[i] octets).
 * 'chemin' : un fichier zip, ou un dossier (les fichiers sous leurs noms de MAME, ou à défaut le zip 'zip_defaut'
 * dedans, « rtype.zip » par exemple). Rend 0, sinon écrit le message dans 'erreur'. */
int frontal_roms_charger(const frontal_rom *table, int n, uint8_t *const regions[], const size_t tailles[],
	int n_regions, const char *zip_defaut, const char *chemin, char *erreur, size_t taille_erreur);

#endif
