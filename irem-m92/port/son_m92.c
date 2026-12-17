/*
 * irem-m92/port : le son de la borne M92 (voir son_m92.h). Branché comme le YM2151 « nous » du banc de référence
 * (arcrecomp/irem/reference/m92ref.cpp, nous_*), dont le flot égale celui de MAME à l'échantillon près.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "son_m92.h"

#include "irem/ym2151_voix.h"

#include "frontal/hors_partie.h"
#include "frontal/textes.h"
#include "irem/son.h"
#include "irem/ym2151.h"
#include "irem/ym2151_fm.h"

#include <stdlib.h>
#include <string.h>

static m92_carte *carte_son;
static m92_ym2151 puce_ym;                 /* le temps de la puce */
static m92_puce_son puce_temps;
static m72_fm fm;                          /* la synthèse */
static uint64_t fm_produits;               /* échantillons produits par la synthèse */
static m92_son haut_parleur;
/* Les échantillons de la puce produits et pas encore mêlés (paires gauche, droite) : une mise à jour de 20 ms, plus ce qu'un
 * accès de plus produit */
static int32_t *paires;
static size_t paires_n, paires_capacite;
static float *natif;                       /* mêlés et pas encore pris, avec les gains du frontal */
static float *borne;                       /* les mêmes, au niveau de la borne (le WAV natif) : le dernier mélange seulement */
static float gain_ym2151 = 1.0f, gain_ga20 = 1.0f;
static size_t natif_n, natif_capacite;
static FILE *wav;
static uint32_t octets_wav;

static void reserver_paires(size_t n)
{
	if (paires_n + n <= paires_capacite)
		return;
	paires_capacite = (paires_n + n) * 2 + 4096;
	paires = (int32_t *)realloc(paires, 2 * paires_capacite * sizeof(int32_t));
	if (!paires)
		abort();
}

/* La synthèse jusqu'au nombre d'échantillons que le temps de la puce a comptés */
static void produire(void)
{
	while (fm_produits < puce_ym.echantillons)
	{
		const size_t n = (size_t)(puce_ym.echantillons - fm_produits > 256 ? 256 : puce_ym.echantillons - fm_produits);
		reserver_paires(n);
		m72_fm_generer(&fm, paires + 2 * paires_n, n);
		paires_n += n;
		fm_produits += n;
	}
}

/* Mêle ce qui est produit avec le GA20 jusqu'au temps présent, et le range dans le flot natif */
static void meler(void)
{
	if (!paires_n)
		return;
	if (natif_n + paires_n > natif_capacite)
	{
		natif_capacite = (natif_n + paires_n) * 2 + 4096;
		natif = (float *)realloc(natif, natif_capacite * sizeof(float));
		borne = (float *)realloc(borne, natif_capacite * sizeof(float));
		if (!natif || !borne)
			abort();
	}
	m92_son_produire_regle(&haut_parleur, carte_son, paires, paires_n, borne, natif + natif_n, gain_ym2151, gain_ga20);
	if (wav && !frontal_est_hors_partie())
		for (size_t i = 0; i < paires_n; i++)
		{
			const int16_t e = m92_son_16bits(borne[i]);
			const uint8_t o[2] = { (uint8_t)e, (uint8_t)((uint16_t)e >> 8) };
			fwrite(o, 1, 2, wav);
			octets_wav += 2;
		}
	natif_n += paires_n;
	paires_n = 0;
}

static uint8_t puce_lire(void *contexte, uint32_t decalage)
{
	(void)contexte;
	const uint8_t v = puce_temps.lire(puce_temps.contexte, decalage);
	produire();
	return v;
}

/* (debug) les registres du YM2151 */
static ym2151_voix voix_ym;

int son_m92_voix(frontal_voix *v, int max)
{
	int n = 0;
	for (; n < 8 && n < max; n++)
	{
		snprintf(v[n].nom, sizeof(v[n].nom), "FM %d", n + 1);
		v[n].jouee = ym2151_voix_lire(&voix_ym, n, &v[n].note, &v[n].niveau);
	}
	return n;
}

static void puce_ecrire(void *contexte, uint32_t decalage, uint8_t donnee)
{
	(void)contexte;
	ym2151_voix_ecrire(&voix_ym, decalage, donnee);
	puce_temps.ecrire(puce_temps.contexte, decalage, donnee);
	produire();
	m72_fm_ecrire(&fm, decalage & 1u, donnee);
}

static void puce_minuteur(void *contexte, int numero) { (void)contexte; puce_temps.minuteur(puce_temps.contexte, numero); }
static void puce_mode(void *contexte, uint8_t donnee) { (void)contexte; puce_temps.mode(puce_temps.contexte, donnee); }
static void puce_interruptions(void *contexte) { (void)contexte; puce_temps.interruptions(puce_temps.contexte); }

/* La mise à jour périodique de MAME (toutes les 20 ms) : tous les flots jusqu'au présent, puis le haut-parleur */
static void puce_mise_a_jour(void *contexte)
{
	(void)contexte;
	puce_temps.mise_a_jour(puce_temps.contexte);
	produire();
	m92_ga20_mettre_a_jour(carte_son);
	meler();
}

void son_m92_brancher(m92_carte *carte)
{
	static m92_puce_son puce;
	carte_son = carte;
	m92_ym2151_initialiser(&puce_ym, carte);
	puce_temps = m92_ym2151_puce(&puce_ym);
	m72_fm_initialiser(&fm);
	fm_produits = 0;
	m92_son_initialiser(&haut_parleur);
	puce.contexte = NULL;
	puce.lire = puce_lire;
	puce.ecrire = puce_ecrire;
	puce.minuteur = puce_minuteur;
	puce.mode = puce_mode;
	puce.interruptions = puce_interruptions;
	puce.mise_a_jour = puce_mise_a_jour;
	carte->ym = puce;
	paires_n = natif_n = 0;
}

size_t son_m92_prendre(float *echantillons, size_t max)
{
	const size_t n = natif_n < max ? natif_n : max;
	memcpy(echantillons, natif, n * sizeof(float));
	memmove(natif, natif + n, (natif_n - n) * sizeof(float));
	natif_n -= n;
	return n;
}

void son_m92_gains(float ym2151, float ga20)
{
	gain_ym2151 = ym2151;
	gain_ga20 = ga20;
}

uint64_t son_m92_produits(void)
{
	return haut_parleur.produits;
}

void son_m92_vider(void)
{
	if (carte_son)
		puce_mise_a_jour(NULL);
}

void son_m92_wav(FILE *f)
{
	static const uint8_t vide[44];
	wav = f;
	octets_wav = 0;
	if (wav)
		fwrite(vide, 1, sizeof(vide), wav);
}

static void u32le(uint8_t *o, uint32_t v)
{
	o[0] = (uint8_t)v; o[1] = (uint8_t)(v >> 8); o[2] = (uint8_t)(v >> 16); o[3] = (uint8_t)(v >> 24);
}

void son_m92_fermer_wav(void)
{
	uint8_t e[44];
	if (!wav)
		return;
	memcpy(e, "RIFF", 4); u32le(e + 4, 36 + octets_wav);
	memcpy(e + 8, "WAVEfmt ", 8); u32le(e + 16, 16);
	e[20] = 1; e[21] = 0; e[22] = 1; e[23] = 0;
	u32le(e + 24, M92_SON_FREQUENCE); u32le(e + 28, M92_SON_FREQUENCE * 2);
	e[32] = 2; e[33] = 0; e[34] = 16; e[35] = 0;
	memcpy(e + 36, "data", 4); u32le(e + 40, octets_wav);
	fseek(wav, 0, SEEK_SET);
	fwrite(e, 1, sizeof(e), wav);
	fclose(wav);
	wav = NULL;
}

void son_m92_commande(uint8_t commande)
{
	m92_verrou_ecrit(carte_son, commande);
}

uint64_t son_m92_debut_anneau(void)
{
	return haut_parleur.groupes_calcules > 0 ? (uint64_t)haut_parleur.groupes_calcules * M92_SON_GROUPE : 0;
}

/* ---- l'état en mémoire : la puce (temps et synthèse), le haut-parleur, les échantillons en attente ---- */

/* Les échantillons en attente ont une place fixe (le rembobinage compare des blocs de même taille) : 8 192 paires, dont une mise à jour de
 * 20 ms en laisse au plus 1 119 */
#define PAIRES_ETAT 8192u

size_t son_m92_etat_taille(void)
{
	return sizeof(puce_ym) + sizeof(fm) + sizeof(fm_produits) + sizeof(haut_parleur) + sizeof(size_t)
		+ PAIRES_ETAT * 2 * sizeof(int32_t);
}

void son_m92_etat_sauver(void *tampon)
{
	char *p = (char *)tampon;
	memcpy(p, &puce_ym, sizeof(puce_ym)); p += sizeof(puce_ym);
	memcpy(p, &fm, sizeof(fm)); p += sizeof(fm);
	memcpy(p, &fm_produits, sizeof(fm_produits)); p += sizeof(fm_produits);
	memcpy(p, &haut_parleur, sizeof(haut_parleur)); p += sizeof(haut_parleur);
	if (paires_n > PAIRES_ETAT)
	{
		fprintf(stderr, "son : %zu paires du YM2151 attendent le haut-parleur, plus que la place de l'état\n", paires_n);
		abort();
	}
	memcpy(p, &paires_n, sizeof(size_t)); p += sizeof(size_t);
	memset(p, 0, PAIRES_ETAT * 2 * sizeof(int32_t));
	memcpy(p, paires, paires_n * 2 * sizeof(int32_t));
}

void son_m92_etat_restaurer(const void *tampon)
{
	const char *p = (const char *)tampon;
	memcpy(&puce_ym, p, sizeof(puce_ym)); p += sizeof(puce_ym);
	memcpy(&fm, p, sizeof(fm)); p += sizeof(fm);
	memcpy(&fm_produits, p, sizeof(fm_produits)); p += sizeof(fm_produits);
	memcpy(&haut_parleur, p, sizeof(haut_parleur)); p += sizeof(haut_parleur);
	size_t n;
	memcpy(&n, p, sizeof(size_t)); p += sizeof(size_t);
	paires_n = 0;
	reserver_paires(n);
	memcpy(paires, p, n * 2 * sizeof(int32_t));
	paires_n = n;
	natif_n = 0;
}

/* ---- l'état sur disque ---- */

uint32_t son_m92_disposition(void)
{
	return (uint32_t)(sizeof(m92_ym2151) * 31u) ^ (uint32_t)(sizeof(m92_son) * 131u) ^ (uint32_t)(m72_fm_disque_ecrire(&fm, NULL, 0) * 7u);
}

/* Les champs du temps de la puce, sans pointeur */
typedef struct ym_disque
{
	uint8_t adresse, etat, irq, en_marche[2], registres[256];
	uint64_t echantillons;
} ym_disque;

void son_m92_disque_ecrire(frontal_sections *s)
{
	ym_disque d;
	memset(&d, 0, sizeof(d));
	d.adresse = puce_ym.adresse;
	d.etat = puce_ym.etat;
	d.irq = puce_ym.irq;
	memcpy(d.en_marche, puce_ym.en_marche, 2);
	memcpy(d.registres, puce_ym.registres, 256);
	d.echantillons = puce_ym.echantillons;
	uint8_t *tampon = (uint8_t *)sections_reserver(s, "fm", m72_fm_disque_ecrire(&fm, NULL, 0));
	if (tampon)
		m72_fm_disque_ecrire(&fm, tampon, m72_fm_disque_ecrire(&fm, NULL, 0));
	sections_ajouter(s, "ym.temps", &d, sizeof(d));
	sections_ajouter(s, "fm.prod", &fm_produits, sizeof(fm_produits));
	sections_ajouter(s, "hp", &haut_parleur, sizeof(haut_parleur));
	sections_ajouter(s, "paires.n", &paires_n, sizeof(paires_n));
	{
		static int32_t fixe[PAIRES_ETAT * 2];
		if (paires_n > PAIRES_ETAT)
			abort();
		memset(fixe, 0, sizeof(fixe));
		memcpy(fixe, paires, paires_n * 2 * sizeof(int32_t));
		sections_ajouter(s, "paires", fixe, sizeof(fixe));
	}
}

int son_m92_disque_lire(const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur)
{
	static m92_son hp;
	static ym_disque d;
	uint64_t produits;
	size_t n = 0;
	const size_t taille_fm = m72_fm_disque_ecrire(&fm, NULL, 0);
	const uint8_t *octets_fm = (const uint8_t *)sections_trouver(bloc, taille, "fm", &n);
	if (!octets_fm || n != taille_fm)
	{
		snprintf(erreur, taille_erreur, TX("la section « fm » manque ou n'a pas la bonne taille", "section \"fm\" is missing or has the wrong size"));
		return -1;
	}
	if (sections_lire(bloc, taille, "ym.temps", &d, sizeof(d), erreur, taille_erreur) != 0
		|| sections_lire(bloc, taille, "fm.prod", &produits, sizeof(produits), erreur, taille_erreur) != 0
		|| sections_lire(bloc, taille, "hp", &hp, sizeof(hp), erreur, taille_erreur) != 0)
		return -1;
	size_t np = 0;
	const int32_t *p = (const int32_t *)sections_trouver(bloc, taille, "paires", &n);
	if (!p || n != PAIRES_ETAT * 2 * sizeof(int32_t)
		|| sections_lire(bloc, taille, "paires.n", &np, sizeof(np), erreur, taille_erreur) != 0 || np > PAIRES_ETAT)
	{
		snprintf(erreur, taille_erreur, TX("la section « paires » manque ou n'a pas la bonne taille", "section \"paires\" is missing or has the wrong size"));
		return -1;
	}
	if (m72_fm_disque_lire(&fm, octets_fm, taille_fm) != 0)
	{
		snprintf(erreur, taille_erreur, TX("la synthèse du YM2151 n'accepte pas son état", "the YM2151 synthesis rejects its saved state"));
		return -1;
	}
	puce_ym.adresse = d.adresse;
	puce_ym.etat = d.etat;
	puce_ym.irq = d.irq;
	memcpy(puce_ym.en_marche, d.en_marche, 2);
	memcpy(puce_ym.registres, d.registres, 256);
	puce_ym.echantillons = d.echantillons;
	fm_produits = produits;
	haut_parleur = hp;
	paires_n = 0;
	reserver_paires(np);
	memcpy(paires, p, np * 2 * sizeof(int32_t));
	paires_n = np;
	natif_n = 0;
	return 0;
}
