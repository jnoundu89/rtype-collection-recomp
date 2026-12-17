/*
 * irem-m92 : le haut-parleur de la carte M92 (phase L4b), voir irem/son.h.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Provenance : adapté d'irem-m72/src/son.c (le rééchantillonneur « lofi » de MAME, ses tables et le découpage en mises à jour de
 * 20 ms) ; ici le flot rééchantillonné est celui du GA20, lu dans l'anneau de la carte, et le haut-parleur ajoute ses deux sorties au
 * YM2151. Les calculs en flottant sont faits dans le même ordre et avec les mêmes types que MAME (float pour les échantillons, double
 * là où MAME écrit une constante double). À construire sans -ffast-math ni -mfma : une multiplication-addition fusionnée changerait
 * les arrondis.
 */
#include "irem/son.h"

#include <string.h>

static float table0[0x1001], table1[0x1001];
static int tables_pretes;

static void preparer_tables(void)
{
	if (tables_pretes)
		return;
	for (uint32_t i = 1; i != 4096; i++)
	{
		const float p = (float)(i / 4096.0);
		table0[i] = (p - p * p * p) / 6;
	}
	for (uint32_t i = 1; i != 2049; i++)
	{
		const float p = (float)(i / 4096.0);
		table1[i] = p + (p * p - p * p * p) / 2;
	}
	for (uint32_t i = 2049; i != 4096; i++)
		table1[i] = (float)(1.0 + table0[i] + table0[4096 - i] - table1[4096 - i]);
	table0[0] = 0.0f;
	table0[0x1000] = 0.0f;
	table1[0] = 0.0f;
	table1[0x1000] = 1.0f;
	tables_pretes = 1;
}

void m92_son_initialiser(m92_son *son)
{
	memset(son, 0, sizeof(*son));
	preparer_tables();
}

/* La moyenne du groupe g (échantillons 17 g à 17 g + 16 du GA20) : la somme en flottant des échantillons, divisée par leur nombre ;
 * avant l'échantillon 0, l'historique du flot vaut 0 */
static float groupe(m92_son *son, const m92_carte *carte, int64_t g)
{
	if (g < 0)
		return 0.0f;
	while (son->groupes_calcules <= g)
	{
		float somme = 0.0f;
		for (uint32_t k = 0; k < M92_SON_GROUPE; k++)
		{
			const uint64_t i = (uint64_t)son->groupes_calcules * M92_SON_GROUPE + k;
			/* put_int : double(sampleout) / (32768 × 4), rangé en flottant */
			somme += (float)((double)carte->ga20_anneau[i % M92_GA20_ANNEAU] / (32768 * 4));
		}
		son->groupes[son->groupes_calcules % M92_SON_GROUPES] = somme / (float)M92_SON_GROUPE;
		son->groupes_calcules++;
	}
	return son->groupes[g % M92_SON_GROUPES];
}

/* Le début d'une mise à jour du haut-parleur, au premier échantillon d (apply de audio_resampler_lofi) */
static void commencer(m92_son *son, const m92_carte *carte, uint64_t d)
{
	const uint64_t fs = M92_SON_FREQUENCE_GA20, ft = M92_SON_FREQUENCE;
	const uint64_t secondes = d / ft, dsamp = d % ft;
	const uint64_t ssamp = (dsamp * fs * 0x1000u) / ft;
	int64_t ssample = (int64_t)((ssamp >> 12) + fs * secondes);
	uint32_t phase = (uint32_t)(ssamp & 0xFFFu);
	const uint32_t delta = (uint32_t)((uint64_t)ssample % M92_SON_GROUPE);
	phase = (phase | (delta << 12)) / M92_SON_GROUPE;
	ssample -= delta;
	ssample -= 4 * (int64_t)M92_SON_GROUPE;
	son->groupe_suivant = ssample / (int64_t)M92_SON_GROUPE;
	son->s0 = groupe(son, carte, son->groupe_suivant++);
	son->s1 = groupe(son, carte, son->groupe_suivant++);
	son->s2 = groupe(son, carte, son->groupe_suivant++);
	son->s3 = groupe(son, carte, son->groupe_suivant++);
	son->phase = phase << 12;
}

void m92_son_produire(m92_son *son, const m92_carte *carte, const int32_t *ym, size_t n, float *sortie)
{
	m92_son_produire_regle(son, carte, ym, n, sortie, NULL, 1.0f, 1.0f);
}

void m92_son_produire_regle(m92_son *son, const m92_carte *carte, const int32_t *ym, size_t n, float *sortie, float *regle,
	float regle_ym, float regle_ga20)
{
	/* m_step : u64(fs) × 2^24 / ft / 17 */
	const uint32_t pas = (uint32_t)((uint64_t)M92_SON_FREQUENCE_GA20 * 0x1000000u / M92_SON_FREQUENCE / M92_SON_GROUPE);
	const float gain_ym = 0.40f, gain_ga20 = 1.0f;
	for (size_t i = 0; i < n; i++)
	{
		if (son->produits == son->fin_mise_a_jour)
		{
			/* la mise à jour suivante de MAME : au temps k × 20 ms, il a produit floor(k × ft / 50) + 1 échantillons */
			son->mise_a_jour++;
			son->fin_mise_a_jour = son->mise_a_jour * M92_SON_FREQUENCE / 50u + 1u;
			commencer(son, carte, son->produits);
		}
		if (son->phase & 0x1000000u)
		{
			son->phase &= 0xFFFFFFu;
			son->s0 = son->s1;
			son->s1 = son->s2;
			son->s2 = son->s3;
			son->s3 = groupe(son, carte, son->groupe_suivant++);
		}
		const uint32_t c = son->phase >> 12;
		const float cubique = -son->s0 * table0[0x1000 - c] + son->s1 * table1[0x1000 - c] + son->s2 * table1[c]
			- son->s3 * table0[c];
		/* la somme du haut-parleur, route par route : 0, les deux sorties du YM2151, les deux sorties du GA20 */
		float m = 0.0f;
		m += (float)((double)ym[2 * i] / 32768) * gain_ym;
		m += (float)((double)ym[2 * i + 1] / 32768) * gain_ym;
		m += gain_ga20 * cubique;
		m += gain_ga20 * cubique;
		sortie[i] = m;
		if (regle)
		{
			/* la même somme, dans le même ordre, chaque route multipliée par le réglage de sa puce */
			float r = 0.0f;
			r += (float)((double)ym[2 * i] / 32768) * gain_ym * regle_ym;
			r += (float)((double)ym[2 * i + 1] / 32768) * gain_ym * regle_ym;
			r += gain_ga20 * cubique * regle_ga20;
			r += gain_ga20 * cubique * regle_ga20;
			regle[i] = r;
		}
		son->phase += pas;
		son->produits++;
	}
}

int16_t m92_son_16bits(float x)
{
	const float y = x * 32768;
	if (y >= 32767.0f)
		return 32767;
	if (y <= -32768.0f)
		return -32768;
	return (int16_t)(int)y;
}
