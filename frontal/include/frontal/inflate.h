/*
 * frontal : décompression « deflate » (RFC 1951), pour lire les ROM dans un zip sans bibliothèque tierce.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef FRONTAL_INFLATE_H
#define FRONTAL_INFLATE_H

#include <stddef.h>
#include <stdint.h>

/* Décompresse 'source' (un flot deflate brut, sans en-tête zlib) dans 'destination', qui doit contenir exactement
 * 'attendu' octets. Rend 0 si tout va bien et que le flot donne exactement 'attendu' octets, un code négatif sinon. */
int inflate_brut(const uint8_t *source, size_t taille, uint8_t *destination, size_t attendu);

/* CRC-32 (polynôme 0xEDB88320, celui du zip) */
uint32_t crc32_calculer(const uint8_t *octets, size_t taille);

#endif
