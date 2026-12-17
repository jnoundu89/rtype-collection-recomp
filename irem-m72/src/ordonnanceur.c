/*
 * irem-m72 : l'ordonnancement du temps, réglé pour que le V30 et le Z80 voient les mêmes frontières que dans
 * MAME 0.289.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Pourquoi copier le découpage de MAME. Le cœur NEC de MAME interrompt une instruction REP dès que son budget de
 * cycles est épuisé, puis la reprend au tour suivant en payant 2 cycles de plus (CLK(2) de do_repxx). Les
 * frontières des tranches de l'ordonnanceur changent donc la durée des copies et des effacements, donc l'instant
 * où tombe l'interruption de trame, donc les registres relevés. Le Z80 de MAME, lui, s'arrête au milieu d'une
 * instruction quand son budget est épuisé (après l'étape en cours) et reprend là ; ses accès au YM2151 et au
 * verrou posent des minuteurs qui coupent les tranches. Pour égaler MAME, il faut les mêmes tranches. Ce fichier
 * décrit et refait, sans en reprendre le code, ce que font emu/schedule.cpp et emu/diexec.cpp :
 *
 * 1. Une tranche (timeslice) : tant que la base n'a pas atteint le premier minuteur, la cible est
 *    min(base + quantum, premier minuteur). Chaque processeur actif (ou suspendu « qui mange » ses cycles, comme
 *    le Z80 tenu en RESET) reçoit floor(delta / période) cycles, calculés comme MAME : (delta >> décalage) /
 *    diviseur, où le diviseur est la période en attosecondes ramenée sous 2^31. Le V30 passe en premier, le Z80
 *    ensuite (l'ordre des appareils du pilote ; un appareil suspendu irait en fin de liste, mais le V30 ne l'est
 *    jamais). Un processeur dont le temps propre reste en deçà de la cible ramène la cible à son temps (sans
 *    descendre sous la base). Puis la base prend la cible. À la fin, les minuteurs échus s'exécutent dans l'ordre
 *    de leur échéance, et dans l'ordre où ils ont été posés à échéance égale.
 * 2. Le quantum : 1/60 s par défaut ; le pilote m72 en ajoute un de 1,5 µs (MASTER_CLOCK/4/12, exactement 12
 *    cycles du V30) pour 25 s, au temps 0 (synch_callback, posé par machine_reset). Le quantum expiré est retiré
 *    au début d'une tranche seulement. (Le quantum minimal de MAME, la plus petite période après celle du V30,
 *    vaut 1 cycle du Z80 : il ne raccourcit aucun des deux.)
 * 3. Un minuteur à délai nul (synchronize, ou un minuteur d'appareil qu'on règle) prend pour échéance le
 *    « maintenant » de MAME (device_scheduler::time) : l'échéance du minuteur en cours d'exécution s'il y en a
 *    un, sinon le temps propre du processeur qui exécute (temps de début de tranche + cycles déjà faits), sinon la
 *    base. S'il devient le premier de la liste, la tranche du processeur qui exécute est abandonnée : le V30
 *    s'arrête après son instruction, le Z80 après l'étape en cours (abort_timeslice).
 * 4. Les lignes d'entrée d'un processeur passent par une file (device_input) : le premier changement de la file
 *    pose une synchronisation ; elle applique tous les changements en attente, dans l'ordre. La ligne RESET du Z80
 *    le suspend en lui faisant manger ses cycles ; quand elle redescend, le Z80 est remis à zéro et repart.
 * 5. Les minuteurs de la carte : le minuteur de balayage du pilote, au début de chaque ligne à partir de la
 *    ligne 0 de la première trame (28 lignes après le temps 0) ; le VBLANK de l'écran au début de chaque ligne 256
 *    (le premier au temps d'une trame), qui passe avant le minuteur de balayage de la même ligne ; la mise à jour
 *    du son de MAME, toutes les 20 ms à partir de 20 ms (elle génère le son en retard, et termine une tranche) ;
 *    les deux minuteurs du YM2151, réglés en périodes de son horloge (attotime::from_ticks).
 * 6. Les chaînes de synchronisations du son (toutes à délai nul) : écriture du verrou par le V30, puis l'entrée
 *    du tampon RST qui monte, puis la file de la ligne INT du Z80 ; acquittement par le Z80, puis l'entrée qui
 *    descend, puis la file. Le minuteur A du YM2151 lève son état et son IRQ dans son propre minuteur, puis
 *    l'entrée RST 28h, puis la file.
 * 7. Deux façons de faire passer le V30, un seul code. m72_tranche appelle executer, comme MAME appelle execute_run
 *    (m72ref et le cœur NEC). Le programme traduit (P5) ne peut pas rendre la main au milieu d'une fonction : c'est
 *    lui qui appelle m72_v30_rendre quand son budget est épuisé, et la tranche reprend là où executer serait revenu
 *    (la fin de l'avance du V30, le Z80, les tranches et les minuteurs suivants) jusqu'à la prochaine exécution du
 *    V30, dont le budget lui est rendu. Les deux passent par les mêmes morceaux (demander, finir, commencer_tranche,
 *    finir_tranche, executer_minuteurs, retirer_quanta_expires) : m72ref reconstruit ainsi reste identique à celui
 *    de P4, et le programme traduit voit les mêmes tranches.
 * 8. La M84 (P8b) : le Z80 n'est pas tenu en RESET au départ (pas de RAM son à remplir), et il reçoit une NMI
 *    périodique (set_periodic_int du pilote, nmi_line_pulse) : le minuteur de diexec est réglé au RESET pour échoir
 *    toutes les 128 µs à partir de 128 µs ; son rappel, si le Z80 n'est pas suspendu, lève puis baisse la ligne NMI
 *    par la file de la ligne (une synchronisation à délai nul : le Z80 voit le front montant, puis la ligne
 *    redescend) ; le minuteur est reposé après son rappel (schedule_next_period). À échéance égale, l'ordre des
 *    minuteurs est celui de leur pose, comme partout ici.
 * 9. La M72 avec un i8751 (I3) : un troisième processeur, le MCU, passe après le Z80 dans chaque tranche (l'ordre des
 *    appareils de MAME : V30, Z80, MCU). Ses tranches comptent 1 499 999 250 000 as par cycle (666 667 cycles par
 *    seconde : 8 MHz / 12, arrondi au-dessus par execute_clocks_to_cycles) ; mais pendant une tranche, son temps
 *    (local_time, pour dater une synchronisation) compte 12 périodes de son horloge par cycle, soit 1,5 µs exactement
 *    (cycles_to_attotime passe par les horloges). Le quantum minimal de MAME ne change pas : la deuxième plus petite
 *    période reste celle du Z80. Les synchronisations de la DPRAM et des deux verrous, et les files des lignes INT0
 *    et INT1 du MCU, sont des minuteurs à délai nul comme les autres. L'ordre des appareils change quand le Z80 est tenu
 *    en RESET : MAME met les appareils suspendus en fin de liste, le Z80 passe alors après le MCU (voir finir_tranche).
 *    Les synchronisations posées au temps 0 par le
 *    RESET du MB8421 et des verrous (lignes baissées qui l'étaient déjà) ne sont pas refaites : elles ne changent
 *    rien.
 */
#include "irem/m72.h"

#include <string.h>

/* ---- instants ---- */

m72_temps m72_temps_plus(m72_temps a, m72_temps b)
{
	m72_temps r;
	r.secondes = a.secondes + b.secondes;
	r.atto = a.atto + b.atto;
	if (r.atto >= M72_ATTO_PAR_SECONDE)
	{
		r.atto -= M72_ATTO_PAR_SECONDE;
		r.secondes++;
	}
	return r;
}

m72_temps m72_temps_plus_atto(m72_temps a, int64_t atto)
{
	m72_temps b = { 0, atto };
	return m72_temps_plus(a, b);
}

int m72_temps_cmp(m72_temps a, m72_temps b)
{
	if (a.secondes != b.secondes)
		return a.secondes < b.secondes ? -1 : 1;
	if (a.atto != b.atto)
		return a.atto < b.atto ? -1 : 1;
	return 0;
}

double m72_temps_secondes(m72_temps t)
{
	return (double)t.secondes + (double)t.atto * 1e-18;
}

static m72_temps temps_max(m72_temps a, m72_temps b)
{
	return m72_temps_cmp(a, b) >= 0 ? a : b;
}

/* ---- constantes de temps ---- */

#define ATTO_CYCLE_V30 (M72_ATTO_PAR_SECONDE / M72_HORLOGE_V30)          /* 125 000 000 000 */
#define ATTO_LIGNE (ATTO_CYCLE_V30 * M72_CYCLES_PAR_LIGNE)               /* 64 µs */
#define ATTO_QUANTUM_DEFAUT (M72_ATTO_PAR_SECONDE / 60)                  /* attotime::from_hz(60) */
#define ATTO_QUANTUM_M72 1500000000000LL                                 /* from_hz(MASTER_CLOCK/4/12) */
#define ATTO_MISE_A_JOUR_SON (M72_ATTO_PAR_SECONDE / 50)                 /* STREAMS_UPDATE_FREQUENCY */
#define JAMAIS INT32_MAX

/* L'horloge d'un appareil : cycles par seconde, durée d'un cycle, et le diviseur qui convertit un écart de temps en
 * cycles */
static void appareil_horloge(m72_appareil *a, uint32_t horloge)
{
	a->cycles_par_seconde = horloge;
	a->atto_par_cycle = M72_ATTO_PAR_SECONDE / horloge;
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

static void appareil_initialiser(m72_appareil *a, uint32_t horloge)
{
	memset(a, 0, sizeof(*a));
	appareil_horloge(a, horloge);
}

void m72_horloge_v30(m72_carte *carte, int facteur)
{
	if (facteur < 1)
		facteur = 1;
	appareil_horloge(&carte->ord.v30, M72_HORLOGE_V30 * (uint32_t)facteur);
}

/* ---- liste des minuteurs, triée par échéance ; à échéance égale, dans l'ordre de pose ---- */

static int inserer(m72_ordonnanceur *o, m72_temps echeance, int sorte, int32_t param)
{
	int i = o->n_minuteurs;
	while (i > 0 && m72_temps_cmp(o->minuteurs[i - 1].echeance, echeance) > 0)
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

static void retirer(m72_ordonnanceur *o, int i)
{
	memmove(&o->minuteurs[i], &o->minuteurs[i + 1], (size_t)(o->n_minuteurs - i - 1) * sizeof(m72_minuteur));
	o->n_minuteurs--;
}

static const m72_appareil *executant(const m72_ordonnanceur *o)
{
	return o->en_cours == 1 ? &o->v30 : o->en_cours == 2 ? &o->z80 : o->en_cours == 3 ? &o->mcu : NULL;
}

int m72_ord_executant(const m72_carte *carte)
{
	return carte->ord.en_cours;
}

m72_temps m72_maintenant(const m72_carte *carte)
{
	const m72_ordonnanceur *o = &carte->ord;
	if (o->dans_minuteur)
		return o->echeance_minuteur;
	const m72_appareil *a = executant(o);
	if (a)
	{
		const int32_t faits = a->cpu->cycles_faits(a->cpu->contexte);
		return m72_temps_plus_atto(a->local, (int64_t)faits * a->atto_local_par_cycle);
	}
	return o->base;
}

int m72_ligne(const m72_carte *carte)
{
	const m72_temps t = m72_maintenant(carte);
	const int64_t k = (int64_t)t.secondes * 15625 + t.atto / ATTO_LIGNE;
	return (int)((k + M72_LIGNE_VBLANK) % M72_LIGNES);
}

static void abandonner_si_premier(m72_carte *carte, int position)
{
	const m72_appareil *a = executant(&carte->ord);
	if (position == 0 && a)
	{
		carte->ord.abandons++;
		a->cpu->abandonner(a->cpu->contexte);
	}
}

/* Retire le minuteur d'appareil de cette sorte s'il est dans la liste ; rend 1 s'il y était */
static int retirer_sorte(m72_ordonnanceur *o, int sorte)
{
	for (int i = 0; i < o->n_minuteurs; i++)
		if (o->minuteurs[i].sorte == sorte)
		{
			retirer(o, i);
			return 1;
		}
	return 0;
}

void m72_ord_synchroniser(m72_carte *carte, int sorte, int32_t param)
{
	m72_ordonnanceur *o = &carte->ord;
	if (o->n_minuteurs >= M72_MAX_MINUTEURS)
		return;   /* ne devrait jamais arriver : quelques minuteurs au plus */
	abandonner_si_premier(carte, inserer(o, m72_maintenant(carte), sorte, param));
}

void m72_ord_reevaluer_pic(m72_carte *carte)
{
	m72_ordonnanceur *o = &carte->ord;
	retirer_sorte(o, M72_MIN_PIC);
	abandonner_si_premier(carte, inserer(o, m72_maintenant(carte), M72_MIN_PIC, 0));
}

/* attotime::from_ticks pour une horloge en dessous d'une seconde de périodes : ticks × (10^18 / horloge) */
static m72_temps depuis_periodes(uint64_t ticks, uint32_t horloge)
{
	const int64_t atto_par_tick = M72_ATTO_PAR_SECONDE / horloge;
	m72_temps t;
	t.secondes = (int32_t)(ticks / horloge);
	t.atto = (int64_t)(ticks % horloge) * atto_par_tick;
	return t;
}

void m72_ym_minuteur(m72_carte *carte, int numero, int32_t horloges)
{
	m72_ordonnanceur *o = &carte->ord;
	const int sorte = numero ? M72_MIN_YM_B : M72_MIN_YM_A;
	retirer_sorte(o, sorte);
	if (horloges < 0)
		return;   /* enable(false) : le minuteur passe dans la liste des inactifs, sans abandon */
	const m72_temps echeance = m72_temps_plus(m72_maintenant(carte), depuis_periodes((uint64_t)horloges,
		M72_HORLOGE_YM2151));
	abandonner_si_premier(carte, inserer(o, echeance, sorte, numero));
}

void m72_ym_synchro_mode(m72_carte *carte, uint8_t donnee)
{
	m72_ord_synchroniser(carte, M72_MIN_YM_MODE, donnee);
}

void m72_ym_synchro_interruptions(m72_carte *carte)
{
	if (carte->ord.en_cours)
		m72_ord_synchroniser(carte, M72_MIN_YM_IRQ, 0);
	else if (carte->ym.interruptions)
		carte->ym.interruptions(carte->ym.contexte);
}

void m72_ym_occupation(m72_carte *carte, uint32_t horloges)
{
	carte->ym_fin_occupation = m72_temps_plus(m72_maintenant(carte), depuis_periodes(horloges, M72_HORLOGE_YM2151));
}

int m72_ym_occupe(const m72_carte *carte)
{
	return m72_temps_cmp(m72_maintenant(carte), carte->ym_fin_occupation) < 0;
}

void m72_ord_ligne_int_v30(m72_carte *carte, int etat)
{
	m72_ordonnanceur *o = &carte->ord;
	if (o->n_file_int >= 8)
		return;
	o->file_int[o->n_file_int++] = etat;
	if (o->n_file_int == 1)
		m72_ord_synchroniser(carte, M72_MIN_INT_V30, 0);
}

void m72_ord_ligne_reset_z80(m72_carte *carte, int etat)
{
	m72_ordonnanceur *o = &carte->ord;
	if (o->n_file_reset >= 8)
		return;
	o->file_reset[o->n_file_reset++] = etat;
	if (o->n_file_reset == 1)
		m72_ord_synchroniser(carte, M72_MIN_RESET_Z80, 0);
}

void m72_ord_ligne_nmi_z80(m72_carte *carte, int etat)
{
	m72_ordonnanceur *o = &carte->ord;
	if (o->n_file_nmi_z80 >= 8)
		return;
	o->file_nmi_z80[o->n_file_nmi_z80++] = etat;
	if (o->n_file_nmi_z80 == 1)
		m72_ord_synchroniser(carte, M72_MIN_NMI_Z80, 0);
}

void m72_ord_ligne_mcu(m72_carte *carte, int ligne, int etat)
{
	m72_ordonnanceur *o = &carte->ord;
	int *file = ligne ? o->file_int1_mcu : o->file_int0_mcu;
	int *n = ligne ? &o->n_file_int1_mcu : &o->n_file_int0_mcu;
	if (*n >= 8)
		return;
	file[(*n)++] = etat;
	if (*n == 1)
		m72_ord_synchroniser(carte, ligne ? M72_MIN_INT1_MCU : M72_MIN_INT0_MCU, 0);
}

void m72_ord_ligne_int_z80(m72_carte *carte, int etat)
{
	m72_ordonnanceur *o = &carte->ord;
	if (o->n_file_int_z80 >= 8)
		return;
	o->file_int_z80[o->n_file_int_z80++] = etat;
	if (o->n_file_int_z80 == 1)
		m72_ord_synchroniser(carte, M72_MIN_INT_Z80, 0);
}

static void ajouter_quantum(m72_ordonnanceur *o, int64_t atto, m72_temps fin)
{
	int i = o->n_quanta;
	while (i > 0 && o->quanta[i - 1].atto > atto)
	{
		o->quanta[i] = o->quanta[i - 1];
		i--;
	}
	o->quanta[i].atto = atto;
	o->quanta[i].fin = fin;
	o->n_quanta++;
}

void m72_ord_initialiser(m72_carte *carte)
{
	m72_ordonnanceur *o = &carte->ord;
	memset(o, 0, sizeof(*o));
	appareil_initialiser(&o->v30, M72_HORLOGE_V30);
	appareil_initialiser(&o->z80, M72_HORLOGE_Z80);
	if (carte->modele == M72_MODELE_M72_8751)
	{
		appareil_initialiser(&o->mcu, M72_MCU_CYCLES_PAR_SECONDE);
		o->mcu.atto_local_par_cycle = M72_MCU_ATTO_LOCAL_PAR_CYCLE;
	}
	const m72_temps jamais = { JAMAIS, 0 };
	ajouter_quantum(o, ATTO_QUANTUM_DEFAUT, jamais);

	/* Minuteurs posés avant le temps 0 ou au RESET, dans l'ordre de MAME */
	const m72_temps zero = { 0, 0 };
	inserer(o, m72_temps_plus_atto(zero, ATTO_MISE_A_JOUR_SON), M72_MIN_SON, 0);
	inserer(o, m72_temps_plus_atto(zero, 28 * ATTO_LIGNE), M72_MIN_LIGNE, 0);
	inserer(o, zero, M72_MIN_QUANTUM, 0);
	if (carte->modele == M72_MODELE_M84)
		inserer(o, m72_temps_plus_atto(zero, M84_PERIODE_NMI), M72_MIN_NMI, 0);
	else
		m72_ord_ligne_reset_z80(carte, 1);   /* machine_reset : le V30 doit d'abord remplir la RAM son */
}

static void appliquer_suspensions(m72_ordonnanceur *o)
{
	m72_appareil *appareils[2] = { &o->v30, &o->z80 };
	for (int i = 0; i < 2; i++)
	{
		appareils[i]->suspendu = appareils[i]->prochain_suspendu;
		appareils[i]->mange = appareils[i]->prochain_mange;
	}
	o->changements_suspension = 0;
}

/* Le début de l'avance d'un processeur vers la cible : les cycles qu'il reçoit (au moins 1), ou -1 s'il ne bouge pas
 * dans cette tranche (suspendu sans manger ses cycles, ou moins d'un cycle d'écart) */
static int32_t demander(const m72_appareil *a, m72_temps cible)
{
	if (!(a->suspendu == 0 || a->mange) || cible.secondes < a->local.secondes)
		return -1;
	int64_t delta = cible.atto - a->local.atto;
	if (delta < 0 && cible.secondes > a->local.secondes)
		delta += M72_ATTO_PAR_SECONDE;
	if (delta < a->atto_par_cycle)
		return -1;
	return (int32_t)(uint32_t)(((uint64_t)delta >> a->decalage) / a->diviseur);
}

/* La fin de l'avance : le temps propre avance des cycles faits ; rend la cible, ramenée à son temps s'il est resté en
 * deçà (sans descendre sous la base) */
static m72_temps finir(const m72_ordonnanceur *o, m72_appareil *a, int32_t faits, m72_temps cible)
{
	a->local = m72_temps_plus_atto(a->local, (int64_t)faits * a->atto_par_cycle);
	if (m72_temps_cmp(a->local, cible) < 0)
		cible = temps_max(a->local, o->base);
	return cible;
}

/* Fait avancer un processeur vers la cible ; rend la cible, ramenée à son temps s'il est resté en deçà */
static m72_temps avancer(m72_carte *carte, m72_appareil *a, int numero, m72_temps cible)
{
	m72_ordonnanceur *o = &carte->ord;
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
	/* Un processeur sans cœur branché (le Z80 du banc de P4a) prend exactement ses cycles, comme en RESET */
	return finir(o, a, faits, cible);
}

static void vider_file_int(m72_carte *carte)
{
	m72_ordonnanceur *o = &carte->ord;
	for (int i = 0; i < o->n_file_int; i++)
		carte->cpu.ligne_int(carte->cpu.contexte, o->file_int[i]);
	o->n_file_int = 0;
}

static void vider_file_int_z80(m72_carte *carte)
{
	m72_ordonnanceur *o = &carte->ord;
	for (int i = 0; i < o->n_file_int_z80; i++)
		if (carte->z80.ligne_int)
			carte->z80.ligne_int(carte->z80.contexte, o->file_int_z80[i]);
	o->n_file_int_z80 = 0;
}

static void vider_file_nmi_z80(m72_carte *carte)
{
	m72_ordonnanceur *o = &carte->ord;
	for (int i = 0; i < o->n_file_nmi_z80; i++)
		if (carte->z80.ligne_nmi)
			carte->z80.ligne_nmi(carte->z80.contexte, o->file_nmi_z80[i]);
	o->n_file_nmi_z80 = 0;
}

static void vider_file_mcu(m72_carte *carte, int ligne)
{
	m72_ordonnanceur *o = &carte->ord;
	int *file = ligne ? o->file_int1_mcu : o->file_int0_mcu;
	int *n = ligne ? &o->n_file_int1_mcu : &o->n_file_int0_mcu;
	for (int i = 0; i < *n; i++)
		if (carte->mcu.ligne)
			carte->mcu.ligne(carte->mcu.contexte, ligne, file[i]);
	*n = 0;
}

static void vider_file_reset(m72_carte *carte)
{
	m72_ordonnanceur *o = &carte->ord;
	for (int i = 0; i < o->n_file_reset; i++)
	{
		if (o->file_reset[i])
		{
			o->z80.prochain_suspendu |= M72_SUSPENDU_RESET;
			o->z80.prochain_mange = 1;
			o->changements_suspension = 1;
			carte->z80_en_reset = 1;
		}
		else if (o->z80.prochain_suspendu & M72_SUSPENDU_RESET)
		{
			/* Le Z80 sort de son RESET : MAME le remet à zéro (device_t::reset, qui lève toutes les raisons de
			 * suspension) et le relance. */
			if (carte->z80.reinitialiser)
				carte->z80.reinitialiser(carte->z80.contexte);
			o->z80.prochain_suspendu = 0;
			o->changements_suspension = 1;
			carte->z80_en_reset = 0;
			carte->z80_parti = 1;
		}
	}
	o->n_file_reset = 0;
}

static void executer_minuteurs(m72_carte *carte)
{
	m72_ordonnanceur *o = &carte->ord;
	while (o->n_minuteurs > 0 && m72_temps_cmp(o->minuteurs[0].echeance, o->base) <= 0)
	{
		const m72_minuteur m = o->minuteurs[0];
		retirer(o, 0);
		o->dans_minuteur = 1;
		o->echeance_minuteur = m.echeance;
		switch (m.sorte)
		{
		case M72_MIN_LIGNE:
		{
			const int ligne = m.param;
			if (ligne == M72_LIGNE_VBLANK)
				m72_debut_vblank(carte);
			m72_debut_ligne(carte, ligne);
			inserer(o, m72_temps_plus_atto(m.echeance, ATTO_LIGNE), M72_MIN_LIGNE, (ligne + 1) % M72_LIGNES);
			break;
		}
		case M72_MIN_SON:
			/* sound_manager::update : le son est généré jusqu'à maintenant ; le minuteur périodique est
			 * reposé après son rappel (schedule_next_period) */
			if (carte->ym.mise_a_jour)
				carte->ym.mise_a_jour(carte->ym.contexte);
			inserer(o, m72_temps_plus_atto(m.echeance, ATTO_MISE_A_JOUR_SON), M72_MIN_SON, 0);
			break;
		case M72_MIN_PIC:
			m72_ord_ligne_int_v30(carte, m72_pic_evaluer(&carte->pic));
			break;
		case M72_MIN_INT_V30:
			vider_file_int(carte);
			break;
		case M72_MIN_RESET_Z80:
			vider_file_reset(carte);
			break;
		case M72_MIN_VERROU:
			m72_verrou_ecrit(carte, (uint8_t)m.param);
			break;
		case M72_MIN_INT_Z80:
			vider_file_int_z80(carte);
			break;
		case M72_MIN_RST_MONTE:
			m72_rst_monte(carte, (uint8_t)m.param);
			break;
		case M72_MIN_RST_DESCEND:
			m72_rst_descend(carte, (uint8_t)m.param);
			break;
		case M72_MIN_YM_A:
		case M72_MIN_YM_B:
			if (carte->ym.minuteur)
				carte->ym.minuteur(carte->ym.contexte, (int)m.param);
			break;
		case M72_MIN_YM_MODE:
			if (carte->ym.mode)
				carte->ym.mode(carte->ym.contexte, (uint8_t)m.param);
			break;
		case M72_MIN_YM_IRQ:
			if (carte->ym.interruptions)
				carte->ym.interruptions(carte->ym.contexte);
			break;
		case M72_MIN_NMI:
			/* trigger_periodic_interrupt : rien si le Z80 est suspendu ; pulse_input_line(NMI, 0) lève et baisse
			 * la ligne ; puis le minuteur est reposé une période plus loin */
			if (o->z80.suspendu == 0)
			{
				m72_ord_ligne_nmi_z80(carte, 1);
				m72_ord_ligne_nmi_z80(carte, 0);
			}
			inserer(o, m72_temps_plus_atto(m.echeance, M84_PERIODE_NMI), M72_MIN_NMI, 0);
			break;
		case M72_MIN_NMI_Z80:
			vider_file_nmi_z80(carte);
			break;
		case M72_MIN_DPRAM_V30:
			m72_dpram_v30_ecrit(carte, m.param);
			break;
		case M72_MIN_DPRAM_MCU:
			m72_dpram_mcu_ecrit(carte, m.param);
			break;
		case M72_MIN_VERROU2:
			m72_verrou2_ecrit(carte, (uint8_t)m.param);
			break;
		case M72_MIN_VERROU_MCU:
			m72_verrou_mcu_ecrit(carte, (uint8_t)m.param);
			break;
		case M72_MIN_INT0_MCU:
			vider_file_mcu(carte, 0);
			break;
		case M72_MIN_INT1_MCU:
			vider_file_mcu(carte, 1);
			break;
		case M72_MIN_QUANTUM:
		{
			const m72_temps vingt_cinq = { 25, 0 };
			ajouter_quantum(o, ATTO_QUANTUM_M72, m72_temps_plus(m.echeance, vingt_cinq));
			break;
		}
		}
		o->dans_minuteur = 0;
	}
}

/* Les morceaux de la boucle de timeslice, partagés par m72_tranche et m72_v30_rendre */

static void retirer_quanta_expires(m72_ordonnanceur *o)
{
	while (o->n_quanta > 1 && m72_temps_cmp(o->base, o->quanta[0].fin) >= 0)
	{
		memmove(&o->quanta[0], &o->quanta[1], (size_t)(o->n_quanta - 1) * sizeof(m72_quantum));
		o->n_quanta--;
	}
}

/* Le début d'une tranche : la cible, et les suspensions en attente appliquées */
static m72_temps commencer_tranche(m72_ordonnanceur *o)
{
	m72_temps cible = m72_temps_plus_atto(o->base, o->quanta[0].atto);
	if (m72_temps_cmp(o->minuteurs[0].echeance, cible) < 0)
		cible = o->minuteurs[0].echeance;
	if (o->changements_suspension)
		appliquer_suspensions(o);
	return cible;
}

/* La fin d'une tranche, une fois le V30 passé : le Z80, le MCU (I3), puis la base prend la cible. MAME range les
 * appareils suspendus en fin de liste (rebuild_execute_list, quand une suspension change) : le Z80 tenu en RESET passe
 * donc après le MCU. Avec deux processeurs, cela ne changeait rien. */
static void finir_tranche(m72_carte *carte, m72_temps cible)
{
	m72_ordonnanceur *o = &carte->ord;
	if (carte->modele == M72_MODELE_M72_8751 && o->z80.suspendu)
	{
		cible = avancer(carte, &o->mcu, 3, cible);
		cible = avancer(carte, &o->z80, 2, cible);
	}
	else
	{
		cible = avancer(carte, &o->z80, 2, cible);
		if (carte->modele == M72_MODELE_M72_8751)
			cible = avancer(carte, &o->mcu, 3, cible);
	}
	o->en_cours = 0;
	o->base = cible;
	o->tranches++;
}

int m72_tranche(m72_carte *carte)
{
	m72_ordonnanceur *o = &carte->ord;
	retirer_quanta_expires(o);
	while (m72_temps_cmp(o->base, o->minuteurs[0].echeance) < 0)
	{
		m72_temps cible = commencer_tranche(o);
		cible = avancer(carte, &o->v30, 1, cible);
		finir_tranche(carte, cible);
	}
	executer_minuteurs(carte);
	return !carte->arret;
}

int32_t m72_v30_rendre(m72_carte *carte, int32_t faits)
{
	m72_ordonnanceur *o = &carte->ord;
	if (o->v30_garde)
	{
		/* la fin de avancer() pour le V30, puis la fin de sa tranche */
		o->v30_garde = 0;
		finir_tranche(carte, finir(o, &o->v30, faits, o->cible_v30));
	}
	else
		retirer_quanta_expires(o);
	for (;;)
	{
		while (m72_temps_cmp(o->base, o->minuteurs[0].echeance) < 0)
		{
			const m72_temps cible = commencer_tranche(o);
			const int32_t demandes = demander(&o->v30, cible);
			if (demandes >= 0 && o->v30.suspendu == 0 && o->v30.cpu)
			{
				/* le V30 exécute : le programme traduit reprend la main avec ce budget */
				o->en_cours = 1;
				o->v30.demandes = demandes;
				o->cible_v30 = cible;
				o->v30_garde = 1;
				return demandes;
			}
			finir_tranche(carte, demandes < 0 ? cible : finir(o, &o->v30, demandes, cible));
		}
		executer_minuteurs(carte);
		if (carte->arret)
			return 0;
		retirer_quanta_expires(o);
	}
}
