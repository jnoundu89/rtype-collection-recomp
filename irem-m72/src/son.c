/*
 * irem-m72 : le haut-parleur des cartes M72 et M84 (phase R2c), voir irem/son.h.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les calculs en flottant sont faits dans le même ordre et avec les mêmes types que MAME (float pour les échantillons,
 * double là où MAME écrit une constante double), pour donner les mêmes arrondis. Le C99 sur x86-64 calcule en simple
 * précision et ne fusionne pas les multiplications et additions (-ffp-contract=off en mode ISO). À construire sans
 * -ffast-math et sans -mfma ni -march=native : une multiplication-addition fusionnée changerait les arrondis.
 */
#include "irem/son.h"

#include <string.h>

/* ---- les deux tables d'interpolation du rééchantillonneur « lofi » (4 097 coefficients chacune) ---- */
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
	/* au-delà du milieu : la somme des quatre coefficients vaut 1 (calculée en double, comme la constante 1.0) */
	for (uint32_t i = 2049; i != 4096; i++)
		table1[i] = (float)(1.0 + table0[i] + table0[4096 - i] - table1[4096 - i]);
	table0[0] = 0.0f;
	table0[0x1000] = 0.0f;
	table1[0] = 0.0f;
	table1[0x1000] = 1.0f;
	tables_pretes = 1;
}

void m72_son_initialiser(m72_son *son, int modele)
{
	memset(son, 0, sizeof(*son));
	/* la M84 (le Z80, port 0x82) et la M72 avec un i8751 (le port 1 du MCU, I5 : Image Fight) */
	son->dac = modele == M72_MODELE_M84 || modele == M72_MODELE_M72_8751;
	son->dac_valeur = -1.0f;              /* m_curval = 0 : -1 + 0 × 2 */
	preparer_tables();
}

/* floor(t × f), comme muldivu_64 de MAME : sans débordement, en coupant les attosecondes en deux */
static uint64_t indice(m72_temps t, uint64_t f)
{
	const uint64_t haut = (uint64_t)t.atto / 1000000000u, bas = (uint64_t)t.atto % 1000000000u;
	return (uint64_t)t.secondes * f + (haut * f + bas * f / 1000000000u) / 1000000000u;
}

uint64_t m72_son_echantillons(m72_temps t)
{
	if (t.secondes == 0 && t.atto == 0)
		return 0;
	return indice(t, M72_SON_FREQUENCE) + 1;
}

void m72_son_dac(m72_son *son, m72_temps t, uint8_t valeur)
{
	son->ecritures_dac++;
	if (son->ecriture_n == M72_SON_ECRITURES)
	{
		son->ecritures_perdues++;
		return;
	}
	/* le flot du DAC est mis à jour jusqu'à l'échantillon du temps présent compris, puis la valeur change ; s'il était
	 * déjà produit plus loin (une mise à jour passée avec le Z80 en retard), la valeur ne vaut qu'après */
	uint64_t debut = indice(t, M72_SON_FREQUENCE_DAC) + 1;
	if (debut < son->dac_mis_a_jour)
		debut = son->dac_mis_a_jour;
	son->dac_mis_a_jour = debut;
	if (debut < son->dac_prochain)
		son->ecritures_en_retard++;       /* déjà compté avec l'ancienne valeur : ne doit pas arriver */
	const uint32_t i = (son->ecriture_tete + son->ecriture_n) % M72_SON_ECRITURES;
	son->ecriture_debut[i] = debut;
	son->ecriture_valeur[i] = valeur;
	son->ecriture_n++;
}

void m72_son_mise_a_jour(m72_son *son, m72_temps t)
{
	const uint64_t produits = indice(t, M72_SON_FREQUENCE_DAC) + 1;
	if (produits > son->dac_mis_a_jour)
		son->dac_mis_a_jour = produits;
}

/* La moyenne du groupe g (échantillons 28 g à 28 g + 27 du DAC) ; avant l'échantillon 0, l'historique du flot vaut 0 */
static float groupe(m72_son *son, int64_t g)
{
	if (g < 0)
		return 0.0f;
	while (son->groupes_calcules <= g)
	{
		float somme = 0.0f;
		for (uint32_t k = 0; k < M72_SON_GROUPE; k++)
		{
			while (son->ecriture_n && son->ecriture_debut[son->ecriture_tete] <= son->dac_prochain)
			{
				/* dac_mapper_unsigned × dac_gain_r2r : valeur / 256 ; sortie : -1 + v × (1 - -1) */
				const float v = (float)son->ecriture_valeur[son->ecriture_tete] * (float)(1.0 / 256.0f);
				son->dac_valeur = -1.0f + v * (1.0f - -1.0f);
				son->ecriture_tete = (son->ecriture_tete + 1) % M72_SON_ECRITURES;
				son->ecriture_n--;
			}
			somme += son->dac_valeur;
			son->dac_prochain++;
		}
		son->groupes[son->groupes_calcules % M72_SON_GROUPES] = somme / (float)M72_SON_GROUPE;
		son->groupes_calcules++;
	}
	return son->groupes[g % M72_SON_GROUPES];
}

/* Le début d'une mise à jour du haut-parleur, au premier échantillon d (apply de audio_resampler_lofi) */
static void commencer(m72_son *son, uint64_t d)
{
	const uint64_t fs = M72_SON_FREQUENCE_DAC, ft = M72_SON_FREQUENCE;
	const uint64_t secondes = d / ft, dsamp = d % ft;
	const uint64_t ssamp = (dsamp * fs * 0x1000u) / ft;
	int64_t ssample = (int64_t)((ssamp >> 12) + fs * secondes);
	uint32_t phase = (uint32_t)(ssamp & 0xFFFu);
	const uint32_t delta = (uint32_t)((uint64_t)ssample % M72_SON_GROUPE);
	phase = (phase | (delta << 12)) / M72_SON_GROUPE;
	ssample -= delta;
	ssample -= 4 * (int64_t)M72_SON_GROUPE;   /* deux échantillons de retard, disent les commentaires de MAME */
	/* (ssample est un multiple de 28 : le groupe se lit par une division exacte, même en dessous de 0) */
	son->groupe_suivant = ssample / (int64_t)M72_SON_GROUPE;
	son->s0 = groupe(son, son->groupe_suivant++);
	son->s1 = groupe(son, son->groupe_suivant++);
	son->s2 = groupe(son, son->groupe_suivant++);
	son->s3 = groupe(son, son->groupe_suivant++);
	son->phase = phase << 12;
}

void m72_son_produire(m72_son *son, const int32_t *ym, size_t n, float *sortie)
{
	/* m_step : u64(fs) × 2^24 / ft / 28 */
	const uint32_t pas = (uint32_t)((uint64_t)M72_SON_FREQUENCE_DAC * 0x1000000u / M72_SON_FREQUENCE / M72_SON_GROUPE);
	const float gain = 0.33f;
	for (size_t i = 0; i < n; i++)
	{
		if (son->produits == son->fin_mise_a_jour)
		{
			/* la mise à jour suivante de MAME : au temps k × 20 ms, il a produit floor(k × ft / 50) + 1 échantillons */
			son->mise_a_jour++;
			son->fin_mise_a_jour = son->mise_a_jour * M72_SON_FREQUENCE / 50u + 1u;
			if (son->dac)
				commencer(son, son->produits);
		}
		/* la somme du haut-parleur, route par route : 0, puis les deux sorties du YM2151, puis le DAC */
		float m = 0.0f;
		m += (float)((double)ym[2 * i] / 32768) * gain;
		m += (float)((double)ym[2 * i + 1] / 32768) * gain;
		if (son->dac)
		{
			/* Le groupe suivant n'est lu qu'au moment de s'en servir (I5) : MAME le lit à la fin de l'échantillon, mais
			 * chaque mise à jour du haut-parleur repart de zéro (apply), et ce groupe lu d'avance ne sert jamais. Ici, le
			 * haut-parleur est produit aussi aux VBLANK, au milieu d'une mise à jour : lire ce groupe à la fin d'un
			 * appel compterait des échantillons du DAC au-delà du temps présent, et une écriture qui suit (le 8751, qui
			 * passe le dernier, peut l'écrire juste après le VBLANK) vaudrait trop tard. Le décalage attend donc dans le
			 * bit 24 de la phase, jusqu'à l'échantillon suivant de la même mise à jour. */
			if (son->phase & 0x1000000u)
			{
				son->phase &= 0xFFFFFFu;
				son->s0 = son->s1;
				son->s1 = son->s2;
				son->s2 = son->s3;
				son->s3 = groupe(son, son->groupe_suivant++);
			}
			const uint32_t c = son->phase >> 12;
			m += gain * (-son->s0 * table0[0x1000 - c] + son->s1 * table1[0x1000 - c] + son->s2 * table1[c]
				- son->s3 * table0[c]);
			son->phase += pas;
		}
		sortie[i] = m;
		son->produits++;
	}
}

int16_t m72_son_16bits(float x)
{
	const float y = x * 32768;
	/* int(y) de MAME : vers zéro ; puis borné (un flottant hors des entiers de 32 bits n'arrive pas ici) */
	if (y >= 32767.0f)
		return 32767;
	if (y <= -32768.0f)
		return -32768;
	return (int16_t)(int)y;
}
