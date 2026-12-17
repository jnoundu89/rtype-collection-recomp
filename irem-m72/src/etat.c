/*
 * irem-m72 : l'état de la carte en octets, sans aucun pointeur (voir etat.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "irem/etat.h"

#include <string.h>

static uint32_t melanger(uint32_t h, size_t v)
{
	for (int i = 0; i < 8; i++)
	{
		h ^= (uint32_t)(v >> (8 * i)) & 0xFFu;
		h *= 16777619u;
	}
	return h;
}

uint32_t m72_etat_disposition(void)
{
	const size_t champs[] = {
		sizeof(m72_carte), offsetof(m72_carte, rom), offsetof(m72_carte, voix), offsetof(m72_carte, ym),
		offsetof(m72_carte, cpu), offsetof(m72_carte, z80), offsetof(m72_carte, ecoutes), offsetof(m72_carte, ecran),
		offsetof(m72_carte, ord), sizeof(m72_ordonnanceur), offsetof(m72_ordonnanceur, v30),
		offsetof(m72_ordonnanceur, z80), sizeof(m72_appareil), offsetof(m72_appareil, cpu), sizeof(m72_pic),
		sizeof(z80), offsetof(z80, carte), offsetof(z80, bus), sizeof(m72_ym2151), offsetof(m72_ym2151, carte),
		offsetof(m72_ym2151, journal), offsetof(m72_ym2151, contexte_journal),
		/* I3 : la M72 avec un i8751 */
		offsetof(m72_carte, rom_mcu), offsetof(m72_carte, mcu), offsetof(m72_ordonnanceur, mcu), sizeof(mcs51),
		offsetof(mcs51, bus),
	};
	uint32_t h = 2166136261u;
	for (size_t i = 0; i < sizeof(champs) / sizeof(champs[0]); i++)
		h = melanger(h, champs[i]);
	return h;
}

/* ---- la carte ---- */

/* Les morceaux sautés : ce qui vient des ROM (le programme, les voix, la ROM interne du MCU d'Image Fight), que la
 * carte qui relit a déjà chargé. Rangés par place dans la structure. */
#define SAUTE(champ) { offsetof(m72_carte, champ), offsetof(m72_carte, champ) + sizeof(((m72_carte *)0)->champ) }
static const struct { size_t debut, fin; } sautes[] = { SAUTE(rom), SAUTE(voix), SAUTE(rom_mcu) };
#undef SAUTE
#define N_SAUTES (sizeof(sautes) / sizeof(sautes[0]))

/* Rangés une fois pour toutes, sans supposer l'ordre des champs dans m72.h */
static size_t ordre[N_SAUTES];
static int ordre_pret;

static void ranger(void)
{
	if (ordre_pret)
		return;
	for (size_t i = 0; i < N_SAUTES; i++)
		ordre[i] = i;
	for (size_t i = 1; i < N_SAUTES; i++)
		for (size_t j = i; j > 0 && sautes[ordre[j]].debut < sautes[ordre[j - 1]].debut; j--)
		{
			const size_t x = ordre[j];
			ordre[j] = ordre[j - 1];
			ordre[j - 1] = x;
		}
	ordre_pret = 1;
}

size_t m72_etat_carte_taille(void)
{
	size_t n = sizeof(m72_carte);
	for (size_t i = 0; i < N_SAUTES; i++)
		n -= sautes[i].fin - sautes[i].debut;
	return n;
}

/* La place d'un champ de la carte dans le bloc (les morceaux sautés en sont retirés) */
static size_t dans_le_bloc(size_t decalage)
{
	size_t d = decalage;
	for (size_t i = 0; i < N_SAUTES; i++)
		if (decalage >= sautes[i].fin)
			d -= sautes[i].fin - sautes[i].debut;
	return d;
}

/* Copie de la carte vers le bloc (depuis_carte = 1) ou du bloc vers la carte, morceaux sautés exceptés */
static void copier(const uint8_t *source, uint8_t *destination, int depuis_carte)
{
	ranger();
	size_t c = 0, b = 0;
	for (size_t k = 0; k <= N_SAUTES; k++)
	{
		const size_t jusque = k < N_SAUTES ? sautes[ordre[k]].debut : sizeof(m72_carte);
		if (depuis_carte)
			memcpy(destination + b, source + c, jusque - c);
		else
			memcpy(destination + c, source + b, jusque - c);
		b += jusque - c;
		if (k < N_SAUTES)
			c = sautes[ordre[k]].fin;
	}
}

/* Ce que l'hôte branche (processeurs, puce du son, écoutes, écran) : jamais écrit, toujours gardé par la carte qui
 * relit */
#define BRANCHEMENTS(X) \
	X(ym) X(cpu) X(z80) X(ecoutes) X(ecran) X(mcu) X(ord.v30.cpu) X(ord.z80.cpu) X(ord.mcu.cpu)

void m72_etat_carte_ecrire(const m72_carte *carte, uint8_t *sortie)
{
	copier((const uint8_t *)carte, sortie, 1);
	/* les branchements à zéro : le bloc ne dépend pas du processus */
#define EFFACER(champ) memset(sortie + dans_le_bloc(offsetof(m72_carte, champ)), 0, sizeof(carte->champ));
	BRANCHEMENTS(EFFACER)
#undef EFFACER
}

int m72_etat_carte_lire(m72_carte *carte, const uint8_t *octets)
{
	int modele;
	memcpy(&modele, octets + dans_le_bloc(offsetof(m72_carte, modele)), sizeof(modele));
	if (modele != carte->modele)
		return -1;
	/* les branchements de la carte qui relit, mis de côté le temps de la copie */
	const m72_puce_son ym = carte->ym;
	const m72_processeur cpu = carte->cpu, z80 = carte->z80, mcu = carte->mcu;
	const m72_ecoutes ecoutes = carte->ecoutes;
	const m72_ecran ecran = carte->ecran;
	const m72_processeur *v30_cpu = carte->ord.v30.cpu, *z80_cpu = carte->ord.z80.cpu, *mcu_cpu = carte->ord.mcu.cpu;
	copier(octets, (uint8_t *)carte, 0);
	carte->ym = ym;
	carte->cpu = cpu;
	carte->z80 = z80;
	carte->mcu = mcu;
	carte->ecoutes = ecoutes;
	carte->ecran = ecran;
	carte->ord.v30.cpu = v30_cpu;
	carte->ord.z80.cpu = z80_cpu;
	carte->ord.mcu.cpu = mcu_cpu;
	return 0;
}

/* ---- le Z80 ---- */

size_t m72_etat_z80_taille(void)
{
	return sizeof(z80);
}

void m72_etat_z80_ecrire(const z80 *z, uint8_t *sortie)
{
	z80 copie = *z;
	copie.carte = NULL;
	memset(&copie.bus, 0, sizeof(copie.bus));
	memcpy(sortie, &copie, sizeof(copie));
}

void m72_etat_z80_lire(z80 *z, const uint8_t *octets)
{
	z80 lu;
	memcpy(&lu, octets, sizeof(lu));
	lu.bus = z->bus;
	*z = lu;
	z80_refaire_pointeurs(z);
}

/* ---- le temps du YM2151 ---- */

size_t m72_etat_ym2151_taille(void)
{
	return sizeof(m72_ym2151);
}

void m72_etat_ym2151_ecrire(const m72_ym2151 *ym, uint8_t *sortie)
{
	m72_ym2151 copie = *ym;
	copie.carte = NULL;
	copie.journal = NULL;
	copie.contexte_journal = NULL;
	memcpy(sortie, &copie, sizeof(copie));
}

void m72_etat_ym2151_lire(m72_ym2151 *ym, const uint8_t *octets)
{
	m72_ym2151 lu;
	memcpy(&lu, octets, sizeof(lu));
	lu.carte = ym->carte;
	lu.journal = ym->journal;
	lu.contexte_journal = ym->contexte_journal;
	*ym = lu;
}

/* ---- le MCU d'Image Fight (I3) ---- */

size_t m72_etat_mcs51_taille(void)
{
	return sizeof(mcs51);
}

void m72_etat_mcs51_ecrire(const mcs51 *m, uint8_t *sortie)
{
	mcs51 copie = *m;
	memset(&copie.bus, 0, sizeof(copie.bus));
	memcpy(sortie, &copie, sizeof(copie));
}

void m72_etat_mcs51_lire(mcs51 *m, const uint8_t *octets)
{
	mcs51 lu;
	memcpy(&lu, octets, sizeof(lu));
	lu.bus = m->bus;
	*m = lu;
}
