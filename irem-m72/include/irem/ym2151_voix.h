/*
 * irem-m72 : ce que joue chaque voix du YM2151, d'après ses registres (pour la barre de debug du frontal). Rien ne change dans la
 * synthèse : c'est une copie des écritures.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Registre 0x08 : la touche (voix dans les bits 0 à 2, opérateurs dans les bits 3 à 6) ; 0x28 à 0x2F : la hauteur (octave, note) ;
 * 0x20 à 0x27 : l'algorithme (bits 0 à 2), qui dit quels opérateurs s'entendent ; 0x60 à 0x7F : leur atténuation (0,75 dB par pas).
 */
#ifndef IREM_YM2151_VOIX_H
#define IREM_YM2151_VOIX_H

#include <stdint.h>

typedef struct ym2151_voix {
	uint8_t registres[256], touches[8], adresse;
} ym2151_voix;

static inline void ym2151_voix_ecrire(ym2151_voix *v, uint32_t port, uint8_t donnee)
{
	if (!(port & 1u))
	{
		v->adresse = donnee;
		return;
	}
	v->registres[v->adresse] = donnee;
	if (v->adresse == 0x08)
		v->touches[donnee & 7u] = donnee >> 3 & 15u;
}

/* La voix i : sa note (demi-tons, 69 : le la à 440 Hz pour une horloge de 3,58 MHz) et son niveau (0 à 100) ; rend 1 si sa touche
 * est enfoncée */
static inline int ym2151_voix_lire(const ym2151_voix *v, int i, int *note, int *niveau)
{
	static const uint8_t DEMI_TONS[16] = { 1, 2, 3, 3, 4, 5, 6, 6, 7, 8, 9, 9, 10, 11, 12, 12 };
	/* les opérateurs entendus, dans l'ordre des registres (M1, M2, C1, C2) */
	static const uint8_t ENTENDUS[8] = { 8, 8, 8, 8, 12, 14, 14, 15 };
	const unsigned hauteur = v->registres[0x28 + i], entendus = ENTENDUS[v->registres[0x20 + i] & 7u];
	int attenuation = 127;
	for (int o = 0; o < 4; o++)
		if (entendus >> o & 1u)
		{
			const int tl = v->registres[0x60 + 8 * o + i] & 127;
			attenuation = tl < attenuation ? tl : attenuation;
		}
	*note = 12 * ((int)(hauteur >> 4 & 7u) + 1) + DEMI_TONS[hauteur & 15u];
	*niveau = attenuation >= 64 ? 0 : 100 - attenuation * 100 / 64;
	return v->touches[i] != 0;
}

#endif
