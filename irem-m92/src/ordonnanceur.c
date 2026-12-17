/*
 * irem-m92 : l'ordonnancement du temps, réglé pour que le V33 et le V35 voient les mêmes frontières que dans MAME 0.289.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Même mécanique qu'irem-m72/src/ordonnanceur.c (décrite là en détail : emu/schedule.cpp et emu/diexec.cpp de MAME) :
 * - une tranche va de la base au plus proche du premier minuteur et de base + quantum (1/60 s : la M92 n'a pas de
 *   quantum de pilote) ; chaque processeur actif reçoit floor(delta / période) cycles, calculés comme MAME
 *   ((delta >> décalage) / diviseur) ; le V33 passe d'abord, le V35 ensuite ; un processeur qui reste en deçà de la cible
 *   la ramène à son temps ; puis la base prend la cible et les minuteurs échus s'exécutent dans l'ordre de leur échéance ;
 * - un minuteur à délai nul prend pour échéance le « maintenant » de MAME, et abandonne la tranche du processeur qui
 *   exécute s'il devient le premier ;
 * - les lignes d'entrée d'un processeur passent par une file (device_input), une par ligne.
 * Ce qui change de la M72 :
 * - deux processeurs : le V33 (9 MHz) et le V35 (14,318181 MHz divisé par PCK : 8 au RESET, 2 après l'écriture de PRC par le
 *   programme du son, ce qui change son nombre de cycles par seconde ; MAME relit son horloge à ce moment) ;
 * - l'écran : 424 x 262 points de 150 000 015 000 as (une trame vaut 16 663 201 666 320 000 as, mesuré) ; le minuteur de
 *   balayage du pilote (scanline_interrupt) tombe au début de chaque ligne à partir de la ligne 0, qui vient 14 lignes
 *   après le temps 0 (262 - 248, comme les 28 lignes de la M72), et le VBLANK de l'écran au début de la ligne 248 ;
 * - pas de RESET du son au démarrage (le V35 tourne dès le temps 0, mesuré : aucune écriture du port 0xC0).
 */
#include "irem/m92.h"

#include <string.h>

m92_temps m92_temps_plus(m92_temps a, m92_temps b)
{
	m92_temps r;
	r.secondes = a.secondes + b.secondes;
	r.atto = a.atto + b.atto;
	if (r.atto >= M92_ATTO_PAR_SECONDE)
	{
		r.atto -= M92_ATTO_PAR_SECONDE;
		r.secondes++;
	}
	return r;
}

m92_temps m92_temps_plus_atto(m92_temps a, int64_t atto)
{
	m92_temps b = { 0, atto };
	if (atto >= M92_ATTO_PAR_SECONDE)
	{
		b.secondes = (int32_t)(atto / M92_ATTO_PAR_SECONDE);
		b.atto = atto % M92_ATTO_PAR_SECONDE;
	}
	return m92_temps_plus(a, b);
}

int m92_temps_cmp(m92_temps a, m92_temps b)
{
	if (a.secondes != b.secondes)
		return a.secondes < b.secondes ? -1 : 1;
	if (a.atto != b.atto)
		return a.atto < b.atto ? -1 : 1;
	return 0;
}

static m92_temps temps_max(m92_temps a, m92_temps b)
{
	return m92_temps_cmp(a, b) >= 0 ? a : b;
}

#define ATTO_QUANTUM_DEFAUT (M92_ATTO_PAR_SECONDE / 60)
#define ATTO_MISE_A_JOUR_SON (M92_ATTO_PAR_SECONDE / 50)
#define JAMAIS INT32_MAX

static void appareil_horloge(m92_appareil *a, uint32_t cycles_par_seconde)
{
	a->cycles_par_seconde = cycles_par_seconde;
	a->atto_par_cycle = M92_ATTO_PAR_SECONDE / cycles_par_seconde;
	int64_t atto = a->atto_par_cycle;
	a->decalage = 0;
	while (atto >= (1LL << 31))
	{
		a->decalage++;
		atto >>= 1;
	}
	a->diviseur = (uint32_t)atto;
	a->atto_local_par_cycle = a->atto_par_cycle;
}

static void appareil_initialiser(m92_appareil *a, uint32_t cycles_par_seconde)
{
	memset(a, 0, sizeof(*a));
	appareil_horloge(a, cycles_par_seconde);
}

/* « Sans ralentissements » : l'horloge du V33 multipliée (1 : la borne d'origine) ; tout le reste garde son temps */
void m92_horloge_v33(m92_carte *carte, int facteur)
{
	appareil_horloge(&carte->ord.v33, M92_HORLOGE_V33 * (uint32_t)(facteur < 1 ? 1 : facteur));
}

/* Le V35 : un cycle vaut `pck` coups de l'horloge de 14,318181 MHz ; la durée d'un cycle pour les tranches vient du nombre
 * de cycles par seconde (clocks_to_cycles), celle d'un accès pendant une tranche de la durée d'un coup d'horloge
 * (clocks_to_attotime(cycles_to_clocks(n)), arrondie une fois par coup) */
void m92_v35_horloge(m92_carte *carte, uint32_t pck)
{
	carte->pck = pck;
	appareil_horloge(&carte->ord.v35, M92_HORLOGE_V35 / pck);
	carte->ord.v35.atto_local_par_cycle = (int64_t)pck * (M92_ATTO_PAR_SECONDE / M92_HORLOGE_V35);
}

/* ---- liste des minuteurs, triée par échéance ; à échéance égale, dans l'ordre de pose ---- */

static int inserer(m92_ordonnanceur *o, m92_temps echeance, int sorte, int32_t param)
{
	int i = o->n_minuteurs;
	while (i > 0 && m92_temps_cmp(o->minuteurs[i - 1].echeance, echeance) > 0)
	{
		o->minuteurs[i] = o->minuteurs[i - 1];
		i--;
	}
	o->minuteurs[i].echeance = echeance;
	o->minuteurs[i].sorte = sorte;
	o->minuteurs[i].param = param;
	o->n_minuteurs++;
	return i;
}

static void retirer(m92_ordonnanceur *o, int i)
{
	memmove(&o->minuteurs[i], &o->minuteurs[i + 1], (size_t)(o->n_minuteurs - i - 1) * sizeof(m92_minuteur));
	o->n_minuteurs--;
}

static const m92_appareil *executant(const m92_ordonnanceur *o)
{
	return o->en_cours == 1 ? &o->v33 : o->en_cours == 2 ? &o->v35 : NULL;
}

m92_temps m92_maintenant(const m92_carte *carte)
{
	const m92_ordonnanceur *o = &carte->ord;
	if (o->dans_minuteur)
		return o->echeance_minuteur;
	const m92_appareil *a = executant(o);
	if (a)
	{
		const int32_t faits = a->cpu->cycles_faits(a->cpu->contexte);
		return m92_temps_plus_atto(a->local, (int64_t)faits * a->atto_local_par_cycle);
	}
	return o->base;
}

int m92_ligne(const m92_carte *carte)
{
	const m92_temps t = m92_maintenant(carte);
	/* seulement pour les journaux de mise au point : la précision d'un double suffit */
	const uint64_t k = (uint64_t)(((double)t.secondes * (double)M92_ATTO_PAR_SECONDE + (double)t.atto) / (double)M92_ATTO_LIGNE);
	return (int)((k + M92_LIGNE_VBLANK) % M92_LIGNES);
}

static void abandonner_si_premier(m92_carte *carte, int position)
{
	const m92_appareil *a = executant(&carte->ord);
	if (position == 0 && a)
	{
		carte->ord.abandons++;
		a->cpu->abandonner(a->cpu->contexte);
	}
}

static int retirer_sorte(m92_ordonnanceur *o, int sorte)
{
	for (int i = 0; i < o->n_minuteurs; i++)
		if (o->minuteurs[i].sorte == sorte)
		{
			retirer(o, i);
			return 1;
		}
	return 0;
}

void m92_ord_synchroniser(m92_carte *carte, int sorte, int32_t param)
{
	m92_ordonnanceur *o = &carte->ord;
	if (o->n_minuteurs >= M92_MAX_MINUTEURS)
		return;
	abandonner_si_premier(carte, inserer(o, m92_maintenant(carte), sorte, param));
}

void m92_ord_reevaluer_pic(m92_carte *carte)
{
	m92_ordonnanceur *o = &carte->ord;
	retirer_sorte(o, M92_MIN_PIC);
	abandonner_si_premier(carte, inserer(o, m92_maintenant(carte), M92_MIN_PIC, 0));
}

void m92_v35_minuteur(m92_carte *carte, int numero, m92_temps duree, int32_t param, m92_temps periode)
{
	m92_ordonnanceur *o = &carte->ord;
	const int sorte = M92_MIN_V35_0 + numero;
	retirer_sorte(o, sorte);
	if (duree.secondes == INT32_MAX)
		return;       /* attotime::never : le minuteur est désarmé */
	carte->v35_param[numero] = param;
	carte->v35_periode[numero] = periode;
	abandonner_si_premier(carte, inserer(o, m92_temps_plus(m92_maintenant(carte), duree), sorte, numero));
}

/* Un minuteur du DMA : réglé une fois, remplacé à chaque réglage (m_dma_timer->adjust) */
void m92_ord_minuteur_dma(m92_carte *carte, int64_t atto_total)
{
	m92_ordonnanceur *o = &carte->ord;
	retirer_sorte(o, M92_MIN_DMA);
	abandonner_si_premier(carte, inserer(o, m92_temps_plus_atto(m92_maintenant(carte), atto_total), M92_MIN_DMA, 0));
}

static m92_temps depuis_periodes(uint64_t ticks, uint32_t horloge)
{
	const int64_t atto_par_tick = M92_ATTO_PAR_SECONDE / horloge;
	m92_temps t;
	t.secondes = (int32_t)(ticks / horloge);
	t.atto = (int64_t)(ticks % horloge) * atto_par_tick;
	return t;
}

void m92_ym_minuteur(m92_carte *carte, int numero, int32_t horloges)
{
	m92_ordonnanceur *o = &carte->ord;
	const int sorte = numero ? M92_MIN_YM_B : M92_MIN_YM_A;
	retirer_sorte(o, sorte);
	if (horloges < 0)
		return;
	const m92_temps echeance = m92_temps_plus(m92_maintenant(carte), depuis_periodes((uint64_t)horloges, M92_HORLOGE_YM2151));
	abandonner_si_premier(carte, inserer(o, echeance, sorte, numero));
}

void m92_ym_synchro_mode(m92_carte *carte, uint8_t donnee)
{
	m92_ord_synchroniser(carte, M92_MIN_YM_MODE, donnee);
}

void m92_ym_synchro_interruptions(m92_carte *carte)
{
	if (carte->ord.en_cours)
		m92_ord_synchroniser(carte, M92_MIN_YM_IRQ, 0);
	else if (carte->ym.interruptions)
		carte->ym.interruptions(carte->ym.contexte);
}

void m92_ym_occupation(m92_carte *carte, uint32_t horloges)
{
	carte->ym_fin_occupation = m92_temps_plus(m92_maintenant(carte), depuis_periodes(horloges, M92_HORLOGE_YM2151));
}

int m92_ym_occupe(const m92_carte *carte)
{
	return m92_temps_cmp(m92_maintenant(carte), carte->ym_fin_occupation) < 0;
}

/* ---- les files des lignes d'entrée ---- */

void m92_ord_ligne_int_v33(m92_carte *carte, int etat)
{
	m92_ordonnanceur *o = &carte->ord;
	if (o->n_file_int >= 8)
		return;
	o->file_int[o->n_file_int++] = etat;
	if (o->n_file_int == 1)
		m92_ord_synchroniser(carte, M92_MIN_INT_V33, 0);
}

void m92_ord_ligne_v35(m92_carte *carte, int ligne, int etat)
{
	m92_ordonnanceur *o = &carte->ord;
	int *file, *n, sorte;
	if (ligne == M92_LIGNE_RESET) { file = o->file_reset; n = &o->n_file_reset; sorte = M92_MIN_RESET_V35; }
	else if (ligne == M92_LIGNE_INTP0) { file = o->file_p0; n = &o->n_file_p0; sorte = M92_MIN_INTP0_V35; }
	else { file = o->file_p1; n = &o->n_file_p1; sorte = M92_MIN_INTP1_V35; }
	if (*n >= 8)
		return;
	file[(*n)++] = etat;
	if (*n == 1)
		m92_ord_synchroniser(carte, sorte, 0);
}

void m92_ord_initialiser(m92_carte *carte)
{
	m92_ordonnanceur *o = &carte->ord;
	memset(o, 0, sizeof(*o));
	appareil_initialiser(&o->v33, M92_HORLOGE_V33);
	appareil_initialiser(&o->v35, M92_HORLOGE_V35 / M92_PCK_DEFAUT);
	carte->pck = M92_PCK_DEFAUT;
	o->v35.atto_local_par_cycle = (int64_t)M92_PCK_DEFAUT * (M92_ATTO_PAR_SECONDE / M92_HORLOGE_V35);
	o->quantum = ATTO_QUANTUM_DEFAUT;
	const m92_temps zero = { 0, 0 };
	inserer(o, m92_temps_plus_atto(zero, ATTO_MISE_A_JOUR_SON), M92_MIN_SON, 0);
	inserer(o, m92_temps_plus_atto(zero, (M92_LIGNES - M92_LIGNE_VBLANK) * M92_ATTO_LIGNE), M92_MIN_LIGNE, 0);
}

static void appliquer_suspensions(m92_ordonnanceur *o)
{
	m92_appareil *appareils[2] = { &o->v33, &o->v35 };
	for (int i = 0; i < 2; i++)
	{
		appareils[i]->suspendu = appareils[i]->prochain_suspendu;
		appareils[i]->mange = appareils[i]->prochain_mange;
	}
	o->changements_suspension = 0;
}

static int32_t demander(const m92_appareil *a, m92_temps cible)
{
	if (!(a->suspendu == 0 || a->mange) || cible.secondes < a->local.secondes)
		return -1;
	int64_t delta = cible.atto - a->local.atto;
	if (delta < 0 && cible.secondes > a->local.secondes)
		delta += M92_ATTO_PAR_SECONDE;
	if (delta < a->atto_par_cycle)
		return -1;
	return (int32_t)(uint32_t)(((uint64_t)delta >> a->decalage) / a->diviseur);
}

static m92_temps finir(const m92_ordonnanceur *o, m92_appareil *a, int32_t faits, m92_temps cible)
{
	a->local = m92_temps_plus_atto(a->local, (int64_t)faits * a->atto_par_cycle);
	if (m92_temps_cmp(a->local, cible) < 0)
		cible = temps_max(a->local, o->base);
	return cible;
}

static m92_temps avancer(m92_carte *carte, m92_appareil *a, int numero, m92_temps cible)
{
	m92_ordonnanceur *o = &carte->ord;
	const int32_t demandes = demander(a, cible);
	if (demandes < 0)
		return cible;
	int32_t faits = demandes;
	if (a->suspendu == 0 && a->cpu)
	{
		o->en_cours = numero;
		a->demandes = demandes;
		faits = a->cpu->executer(a->cpu->contexte, demandes);
	}
	return finir(o, a, faits, cible);
}

static void vider_file(const m92_processeur *cpu, int ligne, int *file, int *n)
{
	for (int i = 0; i < *n; i++)
		if (cpu->ligne)
			cpu->ligne(cpu->contexte, ligne, file[i]);
	*n = 0;
}

static void vider_file_reset(m92_carte *carte)
{
	m92_ordonnanceur *o = &carte->ord;
	for (int i = 0; i < o->n_file_reset; i++)
	{
		if (o->file_reset[i])
		{
			o->v35.prochain_suspendu |= M92_SUSPENDU_RESET;
			o->v35.prochain_mange = 1;
			o->changements_suspension = 1;
			carte->son_en_reset = 1;
		}
		else if (o->v35.prochain_suspendu & M92_SUSPENDU_RESET)
		{
			if (carte->v35.reinitialiser)
				carte->v35.reinitialiser(carte->v35.contexte);
			o->v35.prochain_suspendu = 0;
			o->changements_suspension = 1;
			carte->son_en_reset = 0;
		}
	}
	o->n_file_reset = 0;
}

static void executer_minuteurs(m92_carte *carte)
{
	m92_ordonnanceur *o = &carte->ord;
	while (o->n_minuteurs > 0 && m92_temps_cmp(o->minuteurs[0].echeance, o->base) <= 0)
	{
		const m92_minuteur m = o->minuteurs[0];
		retirer(o, 0);
		o->dans_minuteur = 1;
		o->echeance_minuteur = m.echeance;
		switch (m.sorte)
		{
		case M92_MIN_LIGNE:
		{
			const int ligne = m.param;
			if (ligne == M92_LIGNE_VBLANK)
				m92_debut_vblank(carte);
			m92_debut_ligne(carte, ligne);
			inserer(o, m92_temps_plus_atto(m.echeance, M92_ATTO_LIGNE), M92_MIN_LIGNE, (ligne + 1) % M92_LIGNES);
			break;
		}
		case M92_MIN_SON:
			if (carte->ym.mise_a_jour)
				carte->ym.mise_a_jour(carte->ym.contexte);
			inserer(o, m92_temps_plus_atto(m.echeance, ATTO_MISE_A_JOUR_SON), M92_MIN_SON, 0);
			break;
		case M92_MIN_PIC:
			m92_ord_ligne_int_v33(carte, m92_pic_evaluer(&carte->pic));
			break;
		case M92_MIN_INT_V33:
			vider_file(&carte->v33, M92_LIGNE_INT, o->file_int, &o->n_file_int);
			break;
		case M92_MIN_RESET_V35:
			vider_file_reset(carte);
			break;
		case M92_MIN_INTP0_V35:
			vider_file(&carte->v35, M92_LIGNE_INTP0, o->file_p0, &o->n_file_p0);
			break;
		case M92_MIN_INTP1_V35:
			vider_file(&carte->v35, M92_LIGNE_INTP1, o->file_p1, &o->n_file_p1);
			break;
		case M92_MIN_VERROU:
			m92_verrou_ecrit(carte, (uint8_t)m.param);
			break;
		case M92_MIN_VERROU2:
			m92_verrou2_ecrit(carte, (uint8_t)m.param);
			break;
		case M92_MIN_YM_A:
		case M92_MIN_YM_B:
			if (carte->ym.minuteur)
				carte->ym.minuteur(carte->ym.contexte, (int)m.param);
			break;
		case M92_MIN_YM_MODE:
			if (carte->ym.mode)
				carte->ym.mode(carte->ym.contexte, (uint8_t)m.param);
			break;
		case M92_MIN_YM_IRQ:
			if (carte->ym.interruptions)
				carte->ym.interruptions(carte->ym.contexte);
			break;
		case M92_MIN_DMA:
			m92_dma_fini(carte);
			break;
		case M92_MIN_V35_0:
		case M92_MIN_V35_1:
		case M92_MIN_V35_2:
		case M92_MIN_V35_3:
		{
			const int n = m.sorte - M92_MIN_V35_0;
			if (carte->v35.minuteur)
				carte->v35.minuteur(carte->v35.contexte, n, carte->v35_param[n]);
			/* un minuteur périodique est reposé une période plus loin, après son rappel (schedule_next_period) */
			if (carte->v35_periode[n].secondes != INT32_MAX && !(carte->v35_periode[n].secondes == 0 && carte->v35_periode[n].atto == 0))
				inserer(o, m92_temps_plus(m.echeance, carte->v35_periode[n]), m.sorte, n);
			break;
		}
		}
		o->dans_minuteur = 0;
	}
}

static m92_temps commencer_tranche(m92_ordonnanceur *o)
{
	m92_temps cible = m92_temps_plus_atto(o->base, o->quantum);
	if (m92_temps_cmp(o->minuteurs[0].echeance, cible) < 0)
		cible = o->minuteurs[0].echeance;
	if (o->changements_suspension)
		appliquer_suspensions(o);
	return cible;
}

/* La fin d'une tranche, une fois le V33 passé : le V35, puis la base prend la cible. */
static void finir_tranche(m92_carte *carte, m92_temps cible)
{
	m92_ordonnanceur *o = &carte->ord;
	cible = avancer(carte, &o->v35, 2, cible);
	o->en_cours = 0;
	o->base = cible;
	o->tranches++;
}

int32_t m92_v33_rendre(m92_carte *carte, int32_t faits)
{
	m92_ordonnanceur *o = &carte->ord;
	if (o->v33_garde)
	{
		/* la fin de avancer() pour le V33, puis la fin de sa tranche */
		o->v33_garde = 0;
		finir_tranche(carte, finir(o, &o->v33, faits, o->cible_v33));
	}
	for (;;)
	{
		while (m92_temps_cmp(o->base, o->minuteurs[0].echeance) < 0)
		{
			const m92_temps cible = commencer_tranche(o);
			const int32_t demandes = demander(&o->v33, cible);
			if (demandes >= 0 && o->v33.suspendu == 0 && o->v33.cpu)
			{
				/* le V33 exécute : le programme traduit reprend la main avec ce budget */
				o->en_cours = 1;
				o->v33.demandes = demandes;
				o->cible_v33 = cible;
				o->v33_garde = 1;
				return demandes;
			}
			finir_tranche(carte, demandes < 0 ? cible : finir(o, &o->v33, demandes, cible));
		}
		executer_minuteurs(carte);
		if (carte->arret)
			return 0;
	}
}

int m92_tranche(m92_carte *carte)
{
	m92_ordonnanceur *o = &carte->ord;
	while (m92_temps_cmp(o->base, o->minuteurs[0].echeance) < 0)
	{
		m92_temps cible = commencer_tranche(o);
		cible = avancer(carte, &o->v33, 1, cible);
		cible = avancer(carte, &o->v35, 2, cible);
		o->en_cours = 0;
		o->base = cible;
		o->tranches++;
	}
	executer_minuteurs(carte);
	return !carte->arret;
}
