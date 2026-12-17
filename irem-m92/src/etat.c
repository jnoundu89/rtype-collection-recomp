/*
 * irem-m92 : l'état de la carte M92 dans un tampon (voir include/irem/m92_etat.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "irem/m92_etat.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FIN(champ) (offsetof(m92_carte, champ) + sizeof(((m92_carte *)0)->champ))

typedef struct segment { size_t debut, fin; } segment;

/* Ce qui se sauve : tout sauf les ROM, les pointeurs (cœurs, puce du son, écoutes, et les deux 'cpu' de l'ordonnanceur, remis
 * un à un) et l'anneau du GA20 (gardé à part, la partie utile seulement) */
static const segment SEGMENTS[] = {
	{ offsetof(m92_carte, vram), offsetof(m92_carte, rom_son) },
	{ offsetof(m92_carte, ram_son), offsetof(m92_carte, ech) },
	{ offsetof(m92_carte, ga20), offsetof(m92_carte, ga20_anneau) },
	{ offsetof(m92_carte, son_en_reset), offsetof(m92_carte, ord) },
	{ offsetof(m92_carte, ord), offsetof(m92_carte, v33) },
	{ offsetof(m92_carte, ym_fin_occupation), sizeof(m92_carte) },
};
#define N_SEGMENTS ((int)(sizeof(SEGMENTS) / sizeof(SEGMENTS[0])))

/* L'anneau du GA20 garde une place fixe (le rembobinage compare des blocs de même taille) : au plus 32 768 échantillons non mêlés (le haut-parleur
 * en mêle toutes les 20 ms, soit au plus 17 898 plus ceux des accès entre deux) */
#define ANNEAU_ETAT 32768u

typedef struct entete { uint64_t depuis, fin; uint32_t taille_carte, reserve; } entete;

static size_t taille_segments(void)
{
	size_t n = 0;
	for (int i = 0; i < N_SEGMENTS; i++)
		n += SEGMENTS[i].fin - SEGMENTS[i].debut;
	return n;
}

static uint64_t debut_utile(const m92_carte *carte, uint64_t depuis)
{
	/* jamais plus de l'anneau, jamais avant le début */
	if (carte->ga20_ecrits > M92_GA20_ANNEAU && depuis + M92_GA20_ANNEAU < carte->ga20_ecrits)
		depuis = carte->ga20_ecrits - M92_GA20_ANNEAU;
	return depuis > carte->ga20_ecrits ? carte->ga20_ecrits : depuis;
}

size_t m92_etat_carte_taille(const m92_carte *carte, uint64_t depuis)
{
	(void)carte;
	(void)depuis;
	return sizeof(entete) + taille_segments() + (size_t)ANNEAU_ETAT * sizeof(int32_t);
}

void m92_etat_carte_ecrire(const m92_carte *carte, uint64_t depuis, void *tampon)
{
	char *p = (char *)tampon;
	entete e;
	memset(&e, 0, sizeof(e));
	e.depuis = debut_utile(carte, depuis);
	e.fin = carte->ga20_ecrits;
	if (e.fin - e.depuis > ANNEAU_ETAT)
	{
		fprintf(stderr, "m92 : %llu échantillons du GA20 attendent le haut-parleur, plus que la place de l'état\n",
			(unsigned long long)(e.fin - e.depuis));
		abort();
	}
	e.taille_carte = (uint32_t)sizeof(m92_carte);
	memcpy(p, &e, sizeof(e));
	p += sizeof(e);
	for (int i = 0; i < N_SEGMENTS; i++)
	{
		memcpy(p, (const char *)carte + SEGMENTS[i].debut, SEGMENTS[i].fin - SEGMENTS[i].debut);
		p += SEGMENTS[i].fin - SEGMENTS[i].debut;
	}
	for (uint64_t k = e.depuis; k < e.fin; k++)
	{
		memcpy(p, &carte->ga20_anneau[k % M92_GA20_ANNEAU], sizeof(int32_t));
		p += sizeof(int32_t);
	}
	memset(p, 0, (size_t)(ANNEAU_ETAT - (e.fin - e.depuis)) * sizeof(int32_t));
}

size_t m92_etat_carte_taille_de(const void *tampon)
{
	entete e;
	memcpy(&e, tampon, sizeof(e));
	(void)e;
	return sizeof(e) + taille_segments() + (size_t)ANNEAU_ETAT * sizeof(int32_t);
}

int m92_etat_carte_lire(m92_carte *carte, const void *tampon, size_t taille)
{
	const char *p = (const char *)tampon;
	entete e;
	if (taille < sizeof(e))
		return -1;
	memcpy(&e, p, sizeof(e));
	if (e.taille_carte != sizeof(m92_carte) || e.fin < e.depuis || e.fin - e.depuis > ANNEAU_ETAT
		|| taille != sizeof(e) + taille_segments() + (size_t)ANNEAU_ETAT * sizeof(int32_t))
		return -1;
	p += sizeof(e);
	/* les pointeurs de l'ordonnanceur gardent ceux d'aujourd'hui */
	const m92_processeur *cpu33 = carte->ord.v33.cpu, *cpu35 = carte->ord.v35.cpu;
	for (int i = 0; i < N_SEGMENTS; i++)
	{
		memcpy((char *)carte + SEGMENTS[i].debut, p, SEGMENTS[i].fin - SEGMENTS[i].debut);
		p += SEGMENTS[i].fin - SEGMENTS[i].debut;
	}
	carte->ord.v33.cpu = cpu33;
	carte->ord.v35.cpu = cpu35;
	for (uint64_t k = e.depuis; k < e.fin; k++)
	{
		memcpy(&carte->ga20_anneau[k % M92_GA20_ANNEAU], p, sizeof(int32_t));
		p += sizeof(int32_t);
	}
	return 0;
}

uint32_t m92_etat_disposition(void)
{
	uint32_t h = 2166136261u;
	for (int i = 0; i < N_SEGMENTS; i++)
	{
		h = (h ^ (uint32_t)SEGMENTS[i].debut) * 16777619u;
		h = (h ^ (uint32_t)SEGMENTS[i].fin) * 16777619u;
	}
	h = (h ^ (uint32_t)sizeof(m92_carte)) * 16777619u;
	h = (h ^ (uint32_t)sizeof(m92_ordonnanceur)) * 16777619u;
	return h;
}
