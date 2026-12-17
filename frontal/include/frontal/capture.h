/*
 * frontal : les captures d'écran en PNG (lot F4, FRONTAL.md, « Sauvegardes et suivi »).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * La capture est l'image exacte de la borne (machine->image : XRGB8888, sans marge), sans les filtres de l'écran,
 * tournée comme l'écran de la borne (machine->rotation) et agrandie à l'entier au besoin. Le PNG (RGB, 8 bits par
 * composante) est écrit par nous, sans code tiers : filtre choisi ligne par ligne (la plus petite somme des écarts,
 * comme le conseille la norme), puis deflate à Huffman fixe avec recherche de répétitions (LZ77, fenêtre de 32 Ko),
 * dans un seul bloc zlib. Le fichier est écrit à côté (.tmp) puis renommé. Les captures vont dans le dossier des
 * données (DONNEES/captures), jamais dans git.
 */
#ifndef FRONTAL_CAPTURE_H
#define FRONTAL_CAPTURE_H

#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

#define CAPTURE_ECHELLE_MAX 8



/* Prend une capture de la dernière image de la machine dans DOSSIER_DONNEES/captures, nommée
 * « CLE-AAAAMMJJ-HHMMSS.png » (« -2 », « -3 »... si le nom est pris). Rend 0 et le chemin écrit, sinon -1 avec le
 * message. */
int capture_prendre(const frontal_machine *m, const char *dossier_donnees, int echelle, char *chemin,
	size_t taille_chemin, char *erreur, size_t taille_erreur);

#endif
