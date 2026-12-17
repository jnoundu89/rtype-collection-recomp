/*
 * frontal : la sortie du son (voir son.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * La position dans le flot d'entrée est tenue en virgule fixe, 32 bits de fraction : à 55 930 Hz, l'erreur d'arrondi
 * du pas est inférieure à un échantillon par jour.
 */
#include "frontal/son.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define DEMI_LARGEUR 16
#define POINTS (2 * DEMI_LARGEUR)
#define BITS_PHASE 9
#define PHASES (1 << BITS_PHASE)

static uint32_t frequence_entree, frequence_sortie;
static float noyau[PHASES + 1][POINTS];
static float *entree;
static size_t entree_n, entree_capacite;
static uint64_t entree_debut;               /* indice absolu du premier échantillon gardé */
static uint64_t produits_entree;            /* échantillons d'entrée reçus */
static uint64_t position;                   /* entier : indice d'entrée ; fraction : 32 bits bas */
static int16_t *sortie;
static size_t sortie_capacite, sortie_lecture, sortie_n;

static double bessel_i0(double x)
{
	double somme = 1.0, terme = 1.0;
	for (int k = 1; k < 40; k++)
	{
		terme *= (x / (2.0 * k)) * (x / (2.0 * k));
		somme += terme;
	}
	return somme;
}

void son_sortie_preparer(uint32_t fe, uint32_t fs)
{
	const double pi = 3.14159265358979323846, beta = 8.0;
	frequence_entree = fe;
	frequence_sortie = fs;
	const double coupure = 0.45 * (double)(fs < fe ? fs : fe) / (double)fe;
	for (int p = 0; p <= PHASES; p++)
	{
		const double fraction = (double)p / PHASES;
		double somme = 0.0;
		for (int i = 0; i < POINTS; i++)
		{
			const double x = (double)(i - DEMI_LARGEUR + 1) - fraction;
			const double y = 2.0 * coupure * x;
			const double sinc = fabs(y) < 1e-12 ? 1.0 : sin(pi * y) / (pi * y);
			const double r = x / DEMI_LARGEUR;
			const double fenetre = fabs(r) >= 1.0 ? 0.0 : bessel_i0(beta * sqrt(1.0 - r * r)) / bessel_i0(beta);
			noyau[p][i] = (float)(sinc * fenetre);
			somme += sinc * fenetre;
		}
		for (int i = 0; i < POINTS; i++)
			noyau[p][i] = (float)(noyau[p][i] / somme);
	}
	if (!sortie)
	{
		sortie_capacite = 1u << 16;
		sortie = (int16_t *)malloc(sortie_capacite * 2 * sizeof(int16_t));
	}
	son_sortie_vider();
}

void son_sortie_vider(void)
{
	entree_n = 0;
	entree_debut = 0;
	produits_entree = 0;
	position = 0;
	sortie_lecture = sortie_n = 0;
}

void son_sortie_ajouter(const float *echantillons, size_t n)
{
	if (entree_n + n > entree_capacite)
	{
		entree_capacite = (entree_n + n) * 2;
		entree = (float *)realloc(entree, entree_capacite * sizeof(float));
	}
	memcpy(entree + entree_n, echantillons, n * sizeof(float));
	entree_n += n;
	produits_entree += n;
}

static float lire(uint64_t indice)
{
	if (indice < entree_debut || indice >= entree_debut + entree_n)
		return 0.0f;
	return entree[indice - entree_debut];
}

static void ajouter_sortie(float v)
{
	if (sortie_n == sortie_capacite)
	{
		sortie_lecture = (sortie_lecture + 1) % sortie_capacite;
		sortie_n--;
	}
	float x = v * 32768.0f;
	if (x > 32767.0f)
		x = 32767.0f;
	else if (x < -32768.0f)
		x = -32768.0f;
	const int16_t s = (int16_t)x;            /* vers zéro, comme MAME */
	const size_t i = (sortie_lecture + sortie_n) % sortie_capacite;
	sortie[2 * i] = s;
	sortie[2 * i + 1] = s;
	sortie_n++;
}

void son_sortie_produire(double vitesse, float volume)
{
	if (!frequence_sortie)
		return;
	const double pas = vitesse * (double)frequence_entree / (double)frequence_sortie;
	const uint64_t pas_fixe = (uint64_t)(pas * 4294967296.0 + 0.5);
	const uint64_t fin = entree_debut + entree_n;
	while ((position >> 32) + DEMI_LARGEUR < fin)
	{
		const uint64_t entier = position >> 32;
		const uint32_t fraction = (uint32_t)position;
		const uint32_t p = fraction >> (32 - BITS_PHASE);
		const float t = (float)(fraction & ((1u << (32 - BITS_PHASE)) - 1u)) / (float)(1u << (32 - BITS_PHASE));
		const uint64_t premier = entier - DEMI_LARGEUR + 1;   /* sous 0 au début : lire rend 0 */
		float a = 0.0f, b = 0.0f;
		for (int i = 0; i < POINTS; i++)
		{
			const float e = lire(premier + (uint64_t)i);
			a += noyau[p][i] * e;
			b += noyau[p + 1][i] * e;
		}
		ajouter_sortie((a + (b - a) * t) * volume);
		position += pas_fixe;
	}
	const uint64_t garder = (position >> 32) >= DEMI_LARGEUR ? (position >> 32) - DEMI_LARGEUR + 1 : 0;
	if (garder > entree_debut)
	{
		size_t retirer = (size_t)(garder - entree_debut);
		if (retirer > entree_n)
			retirer = entree_n;
		memmove(entree, entree + retirer, (entree_n - retirer) * sizeof(float));
		entree_n -= retirer;
		entree_debut += retirer;
	}
}

size_t son_sortie_prendre(int16_t *stereo, size_t paires_max)
{
	size_t n = 0;
	while (n < paires_max && sortie_n > 0)
	{
		stereo[2 * n] = sortie[2 * sortie_lecture];
		stereo[2 * n + 1] = sortie[2 * sortie_lecture + 1];
		sortie_lecture = (sortie_lecture + 1) % sortie_capacite;
		sortie_n--;
		n++;
	}
	return n;
}
