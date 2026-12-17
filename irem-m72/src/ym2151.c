/*
 * irem-m72 : la partie du YM2151 qui compte pour le temps (minuteurs, état, IRQ), en C99 ; la même pour les familles M72, M84 et
 * M92 (irem/famille.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Source du comportement : le YM2151 (OPM) de ymfm, d'Aaron Giles (BSD-3-Clause), dans la version de MAME 0.289
 * (ymfm_opm.cpp : read, read_status, write_data ; ymfm_fm.ipp : fm_engine_base::reset, write, status,
 * update_timer, engine_timer_expired, engine_check_interrupts, engine_mode_write, set_reset_status), et ce que
 * MAME lui offre (sound/ymfm_mame.h), que la carte refait déjà (m72_ym_minuteur et les suivantes). Lu et décrit,
 * aucune ligne reprise. ymfm.h décrit l'en-tête de ce fichier ; voici les détails qui comptent :
 * - le registre de mode n'est pas rangé à l'écriture : la synchronisation l'apporte, et c'est là que les drapeaux
 *   sont remis à zéro et les minuteurs chargés (B d'abord, puis A) ou arrêtés ;
 * - un minuteur déjà en marche n'est pas rechargé par un nouveau « charger » : il garde son échéance ;
 * - chaque changement des drapeaux passe par la vérification des interruptions (synchronisée si un processeur
 *   exécute) ; l'IRQ ne change que si (drapeaux & 3) != 0 change ;
 * - « occupé » suit chaque écriture de donnée, celle du registre de mode comprise : 32 × 2 périodes.
 */
#include "irem/ym2151.h"

#include <string.h>

enum {
	YM_ADRESSE_A_HAUT = 0x10, YM_ADRESSE_A_BAS = 0x11, YM_ADRESSE_B = 0x12, YM_ADRESSE_MODE = 0x14,
	YM_DRAPEAU_A = 0x01, YM_DRAPEAU_B = 0x02, YM_OCCUPE = 0x80,
	YM_PERIODES_PAR_ECHANTILLON = 64   /* prédiviseur 2 × 32 opérateurs */
};

static void noter(IREM_FAMILLE(ym2151) *ym, const char *quoi, unsigned valeur)
{
	if (ym->journal)
		ym->journal(ym->contexte_journal, quoi, valeur);
}

/* engine_check_interrupts */
static void verifier_interruptions(IREM_FAMILLE(ym2151) *ym)
{
	const uint8_t irq = (uint8_t)((ym->etat & (YM_DRAPEAU_A | YM_DRAPEAU_B)) != 0);
	if (irq != ym->irq)
	{
		ym->irq = irq;
		noter(ym, "irq", irq);
		IREM_FAMILLE(ym_irq)(ym->carte, irq);
	}
}

/* set_reset_status : les drapeaux changent, puis la vérification des interruptions (par la carte) */
static void changer_etat(IREM_FAMILLE(ym2151) *ym, uint8_t lever, uint8_t baisser)
{
	ym->etat = (uint8_t)((ym->etat | lever) & ~(baisser | YM_OCCUPE));
	IREM_FAMILLE(ym_synchro_interruptions)(ym->carte);
}

/* update_timer */
static void regler_minuteur(IREM_FAMILLE(ym2151) *ym, int numero, int charger, int32_t correction)
{
	if (charger && !ym->en_marche[numero])
	{
		int32_t periode;
		if (numero == 0)
			periode = 1024 - ((ym->registres[YM_ADRESSE_A_HAUT] << 2) | (ym->registres[YM_ADRESSE_A_BAS] & 3));
		else
			periode = 16 * (256 - ym->registres[YM_ADRESSE_B]);
		periode += correction;
		IREM_FAMILLE(ym_minuteur)(ym->carte, numero, periode * YM_PERIODES_PAR_ECHANTILLON);
		ym->en_marche[numero] = 1;
	}
	else if (!charger)
	{
		IREM_FAMILLE(ym_minuteur)(ym->carte, numero, -1);
		ym->en_marche[numero] = 0;
	}
}

/* Le flot du son de MAME : les échantillons jusqu'à celui de maintenant compris (aucun au temps 0) */
static void avancer(IREM_FAMILLE(ym2151) *ym)
{
	const IREM_FAMILLE(temps) t = IREM_FAMILLE(maintenant)(ym->carte);
	const uint64_t f = YM_ECHANTILLONS_PAR_SECONDE;
	uint64_t haut, bas, indice;
	if (t.secondes == 0 && t.atto == 0)
		return;
	/* floor(atto × f / 10^18) sans entier de 128 bits : atto = haut × 10^9 + bas */
	haut = (uint64_t)t.atto / 1000000000u;
	bas = (uint64_t)t.atto % 1000000000u;
	indice = (uint64_t)t.secondes * f + (haut * f + bas * f / 1000000000u) / 1000000000u;
	if (indice + 1 > ym->echantillons)
		ym->echantillons = indice + 1;
}

static uint8_t lire(void *contexte, uint32_t decalage)
{
	IREM_FAMILLE(ym2151) *ym = (IREM_FAMILLE(ym2151) *)contexte;
	avancer(ym);
	if (!(decalage & 1))
		return 0xFF;
	return (uint8_t)((ym->etat & ~YM_OCCUPE) | (IREM_FAMILLE(ym_occupe)(ym->carte) ? YM_OCCUPE : 0));
}

static void ecrire(void *contexte, uint32_t decalage, uint8_t donnee)
{
	IREM_FAMILLE(ym2151) *ym = (IREM_FAMILLE(ym2151) *)contexte;
	avancer(ym);
	if (!(decalage & 1))
	{
		ym->adresse = donnee;
		return;
	}
	if (ym->adresse == YM_ADRESSE_MODE)
		IREM_FAMILLE(ym_synchro_mode)(ym->carte, donnee);
	else if (ym->adresse == 0x19)
		ym->registres[0x19 + (donnee >> 7)] = donnee;   /* profondeurs AM et PM : 0x1A garde la seconde */
	else if (ym->adresse != 0x1A)
		ym->registres[ym->adresse] = donnee;
	IREM_FAMILLE(ym_occupation)(ym->carte, 32u * 2u);
}

/* engine_timer_expired */
static void minuteur(void *contexte, int numero)
{
	IREM_FAMILLE(ym2151) *ym = (IREM_FAMILLE(ym2151) *)contexte;
	const uint8_t mode = ym->registres[YM_ADRESSE_MODE];
	numero = numero ? 1 : 0;
	noter(ym, "minuteur", (unsigned)numero);
	if (numero == 0 && (mode & 0x04))
		changer_etat(ym, YM_DRAPEAU_A, 0);
	else if (numero == 1 && (mode & 0x08))
		changer_etat(ym, YM_DRAPEAU_B, 0);
	ym->en_marche[numero] = 0;
	regler_minuteur(ym, numero, 1, 0);
}

/* engine_mode_write */
static void mode(void *contexte, uint8_t donnee)
{
	IREM_FAMILLE(ym2151) *ym = (IREM_FAMILLE(ym2151) *)contexte;
	noter(ym, "mode", donnee);
	ym->registres[YM_ADRESSE_MODE] = donnee;
	changer_etat(ym, 0, (uint8_t)(((donnee & 0x20) ? YM_DRAPEAU_B : 0) | ((donnee & 0x10) ? YM_DRAPEAU_A : 0)));
	regler_minuteur(ym, 1, donnee & 0x02, -(int32_t)(ym->echantillons & 15));
	regler_minuteur(ym, 0, donnee & 0x01, 0);
}

static void interruptions(void *contexte)
{
	verifier_interruptions((IREM_FAMILLE(ym2151) *)contexte);
}

static void mise_a_jour(void *contexte)
{
	avancer((IREM_FAMILLE(ym2151) *)contexte);
}

void IREM_FAMILLE(ym2151_initialiser)(IREM_FAMILLE(ym2151) *ym, IREM_FAMILLE(carte) *carte)
{
	memset(ym, 0, sizeof(*ym));
	ym->carte = carte;
}

void IREM_FAMILLE(ym2151_reinitialiser)(IREM_FAMILLE(ym2151) *ym)
{
	int i;
	changer_etat(ym, 0, 0xFF);
	memset(ym->registres, 0, sizeof(ym->registres));
	for (i = 0x20; i < 0x28; i++)
		ym->registres[i] = 0xC0;
	IREM_FAMILLE(ym_synchro_mode)(ym->carte, 0);
}

IREM_FAMILLE(puce_son) IREM_FAMILLE(ym2151_puce)(IREM_FAMILLE(ym2151) *ym)
{
	IREM_FAMILLE(puce_son) puce;
	puce.contexte = ym;
	puce.lire = lire;
	puce.ecrire = ecrire;
	puce.minuteur = minuteur;
	puce.mode = mode;
	puce.interruptions = interruptions;
	puce.mise_a_jour = mise_a_jour;
	return puce;
}
