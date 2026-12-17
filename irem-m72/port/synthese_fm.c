/*
 * irem-m72/port : la synthèse du YM2151 à nous (src/ym2151_fm.c), derrière synthese.h. Elle remplace l'enveloppe de
 * ymfm (synthese.cpp) sans rien changer à ce qu'on entend (chantier S d'ArcRecomp).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le temps de la puce (minuteurs, état, IRQ) reste à src/ym2151.c ; ici, seulement le son. Aucun code tiers : la puce
 * est une structure simple, la copier garde son état.
 */
#include "synthese.h"

#include "irem/ym2151_fm.h"

#include <string.h>

static m72_fm g_puce;
static int g_initialisee;

static void assurer(void)
{
	if (!g_initialisee)
	{
		m72_fm_initialiser(&g_puce);
		g_initialisee = 1;
	}
}

void synthese_reinitialiser(void)
{
	assurer();
	m72_fm_reinitialiser(&g_puce);
}

void synthese_ecrire(uint32_t decalage, uint8_t donnee)
{
	assurer();
	m72_fm_ecrire(&g_puce, decalage & 1u, donnee);
}

void synthese_generer(int32_t *sortie, size_t n)
{
	assurer();
	m72_fm_generer(&g_puce, sortie, n);
}

uint32_t synthese_frequence(uint32_t horloge)
{
	return m72_fm_frequence(horloge);
}

size_t synthese_etat_taille(void)
{
	return sizeof(g_puce);
}

void synthese_etat_sauver(void *tampon)
{
	assurer();
	memcpy(tampon, &g_puce, sizeof(g_puce));
}

void synthese_etat_restaurer(const void *tampon, size_t taille)
{
	if (taille != sizeof(g_puce))
		return;
	memcpy(&g_puce, tampon, sizeof(g_puce));
	g_initialisee = 1;
}

/* Sur disque : une section « fm » (notre format) ; les sauvegardes d'avant (section « ymfm », l'état de ymfm) restent
 * lisibles par m72_fm_lire_ymfm */
const char *synthese_disque_section(void)
{
	return "fm";
}

size_t synthese_disque_ecrire(uint8_t *tampon, size_t taille)
{
	assurer();
	return m72_fm_disque_ecrire(&g_puce, tampon, taille);
}

int synthese_disque_lire(const uint8_t *octets, size_t taille)
{
	assurer();
	return m72_fm_disque_lire(&g_puce, octets, taille);
}

size_t synthese_disque_taille_ancienne(void)
{
	return M72_FM_TAILLE_YMFM;
}

int synthese_disque_lire_ancienne(const uint8_t *octets, size_t taille)
{
	assurer();
	return m72_fm_lire_ymfm(&g_puce, octets, taille);
}
