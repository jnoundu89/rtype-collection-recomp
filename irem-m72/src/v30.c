/*
 * irem-m72 : le runtime du programme traduit du NEC V30 (voir include/irem/v30.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Ce que fait chaque fonction est décrit d'après le cœur NEC de MAME 0.289 (nec.cpp : execute_run, external_int,
 * nec_interrupt, device_reset ; necinstr.hxx : i_hlt, les do_rep*, cont_rep ; necmacro.h : ADD4S, SUB4S, CMP4S),
 * lu et décrit, sans en reprendre le code.
 *
 * Le programme traduit garde la main : quand son budget est épuisé, il appelle m72_v30_rendre (ordonnanceur.c), qui
 * fait passer le Z80 et les minuteurs comme l'ordonnanceur de MAME, puis rend le budget suivant. La fin du scénario
 * (m72_v30_rendre rend 0) ramène à v30_executer par longjmp, comme une erreur fatale.
 *
 * L'interpréteur de secours (plus bas) refait execute_run une étape à la fois : préfixes, l'instruction par sa forme
 * (v30_formes.inc, écrit depuis le lift), PREPARE, le pas à pas de BRK, do_prefetch, puis la frontière.
 *
 * Un seul runtime pour les familles Irem (2026-12-16) : sans option, celui du V30 des M72 et M84. Avec -DIREM_M92, celui du
 * V33 de la M92 (bus par la table nec_bus, file à 1 cycle par octet, ses colonnes de cycles) ; avec -DNEC_V35 en plus, celui
 * de son V35 (interruptions INTP0 et INTP1, zone interne, RESET du V25, déchiffrement des opcodes, le programme sur sa propre
 * pile). Ce que la M92 a en propre est dans irem-m92/src/nec_*.inc ; NEC_FORMES y nomme les formes de l'interpréteur (pour le
 * V30 : v30_formes.inc). Les symboles v30* de chaque compilation de la M92 sont ensuite renommés (v33*, v35*) par objcopy.
 */
#include "irem/v30.h"

#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#ifdef NEC_V35
#include <stdlib.h>
#include "frontal/coroutine.h"
#endif

#if !defined(IREM_M92) && !defined(NEC_FORMES)
#define NEC_FORMES "v30_formes.inc"
#endif

v30_etat v30;

#ifndef NEC_V35
static jmp_buf sortie;
#endif
#if defined(IREM_M92) && defined(NEC_FORMES)
static jmp_buf sortie_pas;      /* le banc pas à pas : une erreur fatale de l'étape (un état non modélisé) la rend à l'hôte */
static int garde_pas;
#endif
static int code_sortie;

void v30_fatal(const char *format, ...)
{
	va_list arguments;
	fputs("v30 : erreur fatale : ", stderr);
	va_start(arguments, format);
	vfprintf(stderr, format, arguments);
	va_end(arguments);
	fputc('\n', stderr);
	code_sortie = 3;
#if defined(IREM_M92) && defined(NEC_FORMES)
	if (garde_pas)
		longjmp(sortie_pas, 1);
#endif
#ifdef NEC_V35
	exit(3);        /* sur la pile du V35 : pas de longjmp vers celle de l'hôte */
#else
	longjmp(sortie, 1);
#endif
}

uint16_t v30_psw(void)
{
#ifdef NEC_V35
	/* CompressFlags du V25 : IBRK (bit 1), F0 (bit 3) et F1 (bit 5) sont de vrais drapeaux, MD (bit 15) aussi */
	return (uint16_t)(v30.cy | (v30.ibrk << 1) | (v30.p << 2) | (v30.f0 << 3) | (v30.ac << 4) | (v30.f1 << 5) | (v30.z << 6)
		| (v30.s << 7) | (v30.brk << 8) | (v30.ie << 9) | (v30.dir << 10) | (v30.ov << 11) | 0x7000u | (v30.md << 15));
#else
	return (uint16_t)(v30.cy | 0x02u | (v30.p << 2) | (v30.ac << 4) | (v30.z << 6) | (v30.s << 7) | (v30.brk << 8)
		| (v30.ie << 9) | (v30.dir << 10) | (v30.ov << 11) | 0x7000u | (v30.md << 15));
#endif
}

/* ---- le processeur vu de la carte (m72_processeur, m92_processeur) ---- */

static int32_t cycles_faits(void *contexte)
{
	(void)contexte;
	return v30.demandes - v30.icount;
}

/* abort_timeslice : le reste du budget est retiré, le V30 s'arrête après son instruction */
static void abandonner(void *contexte)
{
	(void)contexte;
	if (v30.icount > 0)
	{
		v30.demandes -= v30.icount;
		v30.icount = 0;
	}
}

#ifdef NEC_V35
#include "nec_v35_interruptions.inc"
#endif

/* set_int_line : la ligne INT ; une ligne levée réveille un V30 arrêté par HALT */
#ifdef IREM_M92
static void ligne_int(void *contexte, int ligne, int etat)
#else
static void ligne_int(void *contexte, int etat)
#endif
{
	(void)contexte;
#ifdef NEC_V35
	/* execute_set_input du V25 : un front de INTP0 ou INTP1 lève la demande (les lignes ne l'effacent jamais) */
	if (ligne == M92_LIGNE_INTP0 || ligne == M92_LIGNE_INTP1)
	{
		const unsigned n = (unsigned)(ligne - M92_LIGNE_INTP0);
		if (v35i.etat_intp[n] == (etat != 0))
			return;
		v35i.etat_intp[n] = (uint8_t)(etat != 0);
		if (etat)
			v35i.pend |= (uint8_t)(1u << n);
		v35_recalculer();
	}
	return;
#endif
#ifdef IREM_M92
	if (ligne != M92_LIGNE_INT)
		return;
#endif
	v30.ligne = (uint8_t)(etat != 0);
	if (etat)
	{
		v30.irq = 1;
		v30.arrete = 0;
	}
	else
		v30.irq = 0;
}

/* ---- le temps ---- */

#ifndef NEC_V35      /* (celui du V35 rend la main à sa coroutine : nec_v35_interruptions.inc) */
void v30_rendre(void)
{
	do
	{
		const int32_t budget = V30_RENDRE_CARTE(v30.demandes - v30.icount);
		if (budget <= 0)
			longjmp(sortie, 1);
		v30.demandes = budget;
		v30.icount = budget;
		if (v30.arrete)
			v30.icount = 0;       /* HALT : l'exécution mange tout son budget */
	} while (v30.icount <= 0);
}
#endif

void v30_rendre_protegee(void)
{
	v30_rendre();
	if (v30.irq && v30.ie)
		v30.differees++;
}

void v30_halte(void)
{
	v30.arrete = 1;
	v30.icount = 0;
}

/* ---- les entrées du programme traduit ---- */

/* L'entrée traduite de PS:ip pour ce CS, ou NULL */
static const v30_entree *trouver(uint16_t ps, uint16_t ip)
{
	const uint32_t adresse = (((uint32_t)ps << 4) + ip) & 0xFFFFFu;
	size_t bas = 0, haut = v30.nombre_entrees;
	while (bas < haut)
	{
		const size_t milieu = (bas + haut) / 2;
		if (v30.entrees[milieu].adresse < adresse)
			bas = milieu + 1;
		else
			haut = milieu;
	}
	if (bas == v30.nombre_entrees || v30.entrees[bas].adresse != adresse || v30.entrees[bas].cs != ps)
		return NULL;
	return &v30.entrees[bas];
}

static const v30_entree *chercher(uint16_t ps, uint16_t ip)
{
	const uint32_t adresse = (((uint32_t)ps << 4) + ip) & 0xFFFFFu;
	size_t bas = 0, haut = v30.nombre_entrees;
	while (bas < haut)
	{
		const size_t milieu = (bas + haut) / 2;
		if (v30.entrees[milieu].adresse < adresse)
			bas = milieu + 1;
		else
			haut = milieu;
	}
	if (bas == v30.nombre_entrees || v30.entrees[bas].adresse != adresse)
		v30_fatal("aucune entrée traduite en %04X:%04X (%05X)", ps, ip, (unsigned)adresse);
	if (v30.entrees[bas].cs != ps)
		v30_fatal("l'entrée %05X est traduite pour CS %04X, atteinte sous %04X:%04X", (unsigned)adresse,
			v30.entrees[bas].cs, ps, ip);
	return &v30.entrees[bas];
}

#ifdef NEC_FORMES
static void interpreter(void);
#ifdef NEC_V35
static void perdre_v35(void);   /* (nec_v35.inc) sans table de déchiffrement : le V35 repart du RESET, sans revenir ici */
#endif
#endif

/* PS:ip : la fonction traduite de cette entrée, ou l'interpréteur de secours (une erreur fatale sans lui) */
static void aller(uint16_t ps, uint16_t ip)
{
	const v30_entree *entree = trouver(ps, ip);
	if (entree)
	{
		entree->fonction();
		return;
	}
#ifdef NEC_FORMES
	if (v30.sans_interprete || v30.lisible)
		chercher(ps, ip);
	v30.ps = ps;
	v30.ip = ip;
	interpreter();
#else
	chercher(ps, ip);       /* sans interpréteur : une erreur fatale qui donne l'adresse */
#endif
}

void v30_sauter(uint16_t ip)
{
	v30.appels_calcules++;
	if (v30.ecoute_appel)
		v30.ecoute_appel(v30.contexte, (((uint32_t)v30.ps << 4) + ip) & 0xFFFFFu);
	aller(v30.ps, ip);
}

void v30_appeler(uint16_t ip)
{
	v30.appels_calcules++;
	if (v30.ecoute_appel)
		v30.ecoute_appel(v30.contexte, (((uint32_t)v30.ps << 4) + ip) & 0xFFFFFu);
	aller(v30.ps, ip);
}

#ifndef IREM_M92        /* (le C lisible n'existe que pour le V30) */
/* irem/lisible.h : l'adresse de retour d'un appel par adresse du C lisible */
uint32_t lisible_retour;

void v30_appeler_lineaire(uint32_t adresse)
{
	size_t bas = 0, haut = v30.nombre_entrees;
	adresse &= 0xFFFFFu;
	v30.appels_calcules++;
	if (v30.ecoute_appel)
		v30.ecoute_appel(v30.contexte, adresse);
	while (bas < haut)
	{
		const size_t milieu = (bas + haut) / 2;
		if (v30.entrees[milieu].adresse < adresse)
			bas = milieu + 1;
		else
			haut = milieu;
	}
	if (bas == v30.nombre_entrees || v30.entrees[bas].adresse != adresse)
		v30_fatal("aucune entrée en %05X (appel par adresse du C lisible)", (unsigned)adresse);
	v30.entrees[bas].fonction();
}
#endif

/* ---- les interruptions ---- */

static void pousser(uint16_t valeur)
{
	v30.sp = (uint16_t)(v30.sp - 2u);
	V30_ECRIRE16(((uint32_t)v30.ss << 4) + v30.sp, valeur);
}

/* external_int pour INT : nec_interrupt(-1, INT_IRQ), puis la demande effacée ; le gestionnaire est appelé, son RETI
 * revient ici après avoir traité la frontière qui suit. Rend 1 s'il est revenu ailleurs qu'en PS:ip. */
static int interruption(uint16_t ip)
{
	const uint16_t ps = v30.ps;
#ifdef NEC_V35
	unsigned vecteur35, rang35, source35;
	if (!v35_choisir(&vecteur35, &rang35, &source35))
		return 0;                           /* bloquée par une interruption en cours : rien ne se passe */
#endif
	v30.ip = ip;
	if (!v30.lisible)
		pousser(v30_psw());                 /* i_pushf */
	V30_CYCLES(V30_CYCLES_PUSHF);
	v30.brk = 0;
	v30.ie = 0;
#ifdef NEC_V35
	v30.md = v30.mode_etat;                 /* m_MF = m_mode_state : sécurisé (0) */
	v35i.pend &= (uint8_t)~source35;         /* la demande est prise */
	v35i.ispr |= (uint8_t)(1u << rang35);
	const uint8_t vecteur = (uint8_t)vecteur35;
#else
	v30.md = 1;
	const uint8_t vecteur = V30_ACQUITTER();
#endif
	if (v30.ecoute_interruption)
		v30.ecoute_interruption(v30.contexte, vecteur);
	const uint16_t decalage = V30_LIRE16((uint32_t)vecteur * 4u);
	const uint16_t segment = V30_LIRE16((uint32_t)vecteur * 4u + 2u);
	if (!v30.lisible)
	{
		pousser(ps);
		pousser(ip);
	}
	v30.ip = decalage;
	v30.ps = segment;
	v30.vider = 1;                          /* CHANGE_PC */
	v30.ligne = 0;
#ifdef NEC_V35
	v35_recalculer();
#else
	v30.irq = 0;
#endif
	v30.interruptions++;
	if (v30.lisible)
		chercher(segment, decalage)->fonction();
	else
		aller(segment, decalage);
	if (v30.lisible)
	{
		/* le C lisible revient toujours là où il a été interrompu (son IRET n'est pas écrit) */
		v30.ip = ip;
		v30.ps = ps;
		v30.ie = 1;
		return 0;
	}
	if (v30.ip != ip || v30.ps != ps)
	{
		v30.retours_ailleurs++;
		return 1;
	}
	return 0;
}

int v30_frontiere(uint16_t ip)
{
	v30.ip = ip;
	if (v30.icount <= 0)
		v30_rendre();
	else if (v30.irq && v30.ie)
		v30.prises_sans_rendre++;
	if (v30.irq && v30.ie)
		return interruption(ip);
	return 0;
}

int v30_attendre(uint16_t ip)
{
	v30.ip = ip;
	v30.attentes++;
	if (v30.ecoute_attente)
		v30.ecoute_attente(v30.contexte);
	if (!v30.ie && !v30.lisible)
		v30_fatal("point d'attente en %04X:%04X avec IE = 0 : aucune interruption ne peut y être prise", v30.ps, ip);
	/* comme HALT : tant qu'aucune interruption n'est demandée, le V30 mange tout son budget et la carte avance */
	while (!v30.irq)
	{
		v30.arrete = 1;
		v30.icount = 0;
		v30_rendre();
	}
	return interruption(ip);
}

int v30_coupure(uint16_t ip_debut)
{
	v30.ip = ip_debut;                      /* m_ip = m_prev_ip */
	v30.rep_coupes++;
	if (v30.ecoute_rep)
		v30.ecoute_rep(v30.contexte);
	v30_rendre();
#ifdef V30_TRACE
	v30_trace(ip_debut);
#endif
	v30.cur = 0;
	if (v30.irq && v30.ie)
		return interruption(ip_debut) ? 2 : 1;
	return 0;
}

/* ---- les chaînes décimales (ADD4S, SUB4S, CMP4S de necmacro.h) : 19 cycles par octet ---- */

/* 'source' et 'destination' : les adresses du premier octet (base + IX, DS1 << 4 + IY), avancées sans être ramenées
 * à 16 bits ; 'chiffres' : CL */
static void decimale_de(int sorte, uint32_t source, uint32_t destination, uint32_t chiffres)
{
	const uint32_t nombre = ((chiffres & 0xFFu) + 1u) / 2u;
	const uint32_t base = 0, base1 = 0;
	uint32_t zero = 0, retenue = 0;
	for (uint32_t i = 0; i < nombre; i++)
	{
		uint32_t premier, second;
		int32_t resultat;
		V30_CYCLES_G(sorte == 2 ? V30_CYCLES_CMP4S : V30_CYCLES_DECIMAL);
		if (sorte == 0)
		{
			premier = V30_LIRE8(base + source);
			second = V30_LIRE8(base1 + destination);
		}
		else
		{
			premier = V30_LIRE8(base1 + destination);
			second = V30_LIRE8(base + source);
		}
		const int32_t v1 = (int32_t)((premier >> 4) * 10u + (premier & 0xFu));
		const int32_t v2 = (int32_t)((second >> 4) * 10u + (second & 0xFu));
		if (sorte == 0)
		{
			resultat = v1 + v2 + (int32_t)retenue;
			retenue = resultat > 99;
			resultat %= 100;
		}
		else if (v1 < v2 + (int32_t)retenue)
		{
			resultat = v1 + 100 - (v2 + (int32_t)retenue);
			retenue = 1;
		}
		else
		{
			resultat = v1 - (v2 + (int32_t)retenue);
			retenue = 0;
		}
		const uint32_t emballe = (uint32_t)(((resultat / 10) << 4) | (resultat % 10));
		if (sorte != 2)
			V30_ECRIRE8(base1 + destination, (uint8_t)emballe);
		if (emballe)
			zero = 1;
		source++;
		destination++;
	}
	v30.z = (uint8_t)(zero == 0);
	v30.cy = (uint8_t)retenue;
}

static void decimale(int sorte, uint32_t base)
{
	decimale_de(sorte, base + v30.ix, ((uint32_t)v30.ds1 << 4) + v30.iy, v30.cw);
}

void v30_add4s(uint32_t base) { decimale(0, base); }
void v30_sub4s(uint32_t base) { decimale(1, base); }
void v30_cmp4s(uint32_t base) { decimale(2, base); }

#ifndef IREM_M92
/* le C lisible (irem/lisible.h) : les mêmes, ses adresses déjà calculées */
void bcd_add(uint32_t source, uint32_t destination, uint32_t chiffres) { decimale_de(0, source, destination, chiffres); }
void bcd_sub(uint32_t source, uint32_t destination, uint32_t chiffres) { decimale_de(1, source, destination, chiffres); }
void bcd_compare(uint32_t source, uint32_t destination, uint32_t chiffres)
{
	decimale_de(2, source, destination, chiffres);
}
#endif

#ifdef NEC_FORMES
#ifdef NEC_V35
#define NEC_MD_INTERRUPTION ((unsigned)v30.mode_etat)   /* m_MF = m_mode_state : sécurisé (0) sauf pour un banc */
#else
#define NEC_MD_INTERRUPTION 1u
#endif

/* ---- l'interpréteur de secours ----
 *
 * Une étape d'execute_run : m_cur_cycles à zéro (v30.cur), les préfixes, l'instruction, do_prefetch (v30_file sur les
 * octets lus). L'instruction est faite par sa forme (v30_formes.inc), choisie par l'opcode (et le second octet de 0F)
 * puis, s'il y a un ModRM, par lui ; ses octets de déplacement et d'immédiat sont lus d'avance dans vi.o. Les octets
 * sont lus par m72_regarder8, comme MAME les lit (m_dr8), sans écoute. */

typedef struct v30i_forme {
	void (*fonction)(void);
	uint8_t longueur;                   /* les octets lus à partir de l'opcode */
	uint8_t drapeaux;
} v30i_forme;

/* la suite d'une forme (3 bits), et ses drapeaux */
#define V30I_SUIVANTE 0u
#define V30I_SAUT 1u
#define V30I_APPEL 2u
#define V30I_RETOUR 3u
#define V30I_HALTE 4u
#define V30I_SUITES 7u
#define V30I_LIT 8u                     /* lit la mémoire : v30.ip est posé avant, comme le traducteur le fait */
#define V30I_VIDE 16u                   /* CHANGE_PC */
#define V30I_PROTEGE 32u                /* m_no_interrupt : la frontière qui suit ne prend pas d'interruption */
/* les tables d'opcodes */
#define V30I_MODRM 0x8000u
#define V30I_HORS 0xFFFFu
/* ce que rend une instruction en plus de sa suite */
#define V30I_RECOMMENCER 8u             /* une chaîne coupée, interrompue, revenue à son début */
#define V30I_AILLEURS 9u                /* une chaîne coupée, interrompue, revenue ailleurs */

static struct {
	uint16_t ip;                        /* m_ip pendant l'étape : le prochain octet à lire */
	uint16_t ip_debut;                  /* m_prev_ip : le début de l'instruction, préfixes compris */
	uint16_t ipo;                       /* l'opcode (0F compris) */
	uint16_t cible;                     /* la suite que pose la forme */
	uint16_t ip_interruption;           /* le gestionnaire d'une interruption prise dans l'instruction */
	int32_t octets;                     /* les octets lus dans l'étape (m_prefetch_count les retire) */
	uint32_t base;                      /* m_prefix_base */
	uint8_t prefixe;                    /* m_seg_prefix */
	uint8_t modrm;
	uint8_t o[6];
	uint8_t pas_a_pas;                  /* POPF ou RETI demandent le pas à pas (nec_trap) */
	uint8_t interrompu;                 /* une interruption prise dans l'instruction (BRK, DIV, CHKIND, BRKV, BRKEM) */
	uint8_t protege;                    /* la frontière qui suit est protégée */
	uint8_t apres_protegee;             /* la frontière d'avant l'était */
} vi;

static uint16_t *const V30I_R16[8] = { &v30.aw, &v30.cw, &v30.dw, &v30.bw, &v30.sp, &v30.bp, &v30.ix, &v30.iy };

/* les registres choisis par un champ du ModRM à l'exécution : 16 bits (AW CW DW BW SP BP IX IY), 8 bits (AL CL DL BL
 * AH CH DH BH) */
static uint32_t v30i_r16(uint32_t n) { return *V30I_R16[n & 7u]; }
static uint32_t v30i_r8(uint32_t n)
{
	const uint16_t mot = *V30I_R16[n & 3u];
	return (n & 4u) ? (uint32_t)(mot >> 8) : (uint32_t)(mot & 0xFFu);
}
static void v30i_ecrire16(uint32_t n, uint16_t valeur) { *V30I_R16[n & 7u] = valeur; }
static void v30i_ecrire8(uint32_t n, uint8_t valeur)
{
	uint16_t *mot = V30I_R16[n & 3u];
	*mot = (n & 4u) ? (uint16_t)((*mot & 0x00FFu) | ((uint16_t)valeur << 8)) : (uint16_t)((*mot & 0xFF00u) | valeur);
}

/* l'adresse effective choisie par rm (mod 1 et 2, et mod 0 hors rm 6) : le décalage de ses registres (16 bits), et
 * DefaultBase de son segment (SS pour BP, DS0 sinon ; celle du préfixe s'il y en a un) */
static uint32_t v30i_eo(uint32_t rm)
{
	switch (rm & 7u)
	{
	case 0: return (uint16_t)(v30.bw + v30.ix);
	case 1: return (uint16_t)(v30.bw + v30.iy);
	case 2: return (uint16_t)(v30.bp + v30.ix);
	case 3: return (uint16_t)(v30.bp + v30.iy);
	case 4: return v30.ix;
	case 5: return v30.iy;
	case 6: return v30.bp;
	default: return v30.bw;
	}
}
static uint32_t v30i_base(uint32_t rm)
{
	rm &= 7u;
	if (vi.prefixe)
		return vi.base;
	return (rm == 2u || rm == 3u || rm == 6u) ? (uint32_t)v30.ss << 4 : (uint32_t)v30.ds0 << 4;
}

/* nec_interrupt (source BRK) dans une instruction : PSW poussé (8 cycles), BRK et IE effacés, MD mis, le vecteur lu,
 * PS et IP poussés, CHANGE_PC ; la suite de l'instruction se fait, puis le gestionnaire remplace sa suite */
static void v30i_interruption(uint8_t vecteur, uint16_t ip)
{
	pousser(v30_psw());
	V30_CYCLES_G(V30_CYCLES_PUSHF);
	v30.brk = 0;
	v30.ie = 0;
	v30.md = NEC_MD_INTERRUPTION;
	const uint16_t decalage = V30_LIRE16((uint32_t)vecteur * 4u);
	const uint16_t segment = V30_LIRE16((uint32_t)vecteur * 4u + 2u);
	pousser(v30.ps);
	pousser(ip);
	v30.ps = segment;
	vi.interrompu = 1;
	vi.ip_interruption = decalage;
	v30.vider = 1;
}

#ifdef NEC_V35
/* BRKN et BRKS (V35) : nec_interrupt avec le mode demandé (1 : natif, 0 : sécurisé) */
static void __attribute__((unused)) v30i_interruption_mode(uint8_t vecteur, uint16_t ip, uint32_t mode)
{
	v30i_interruption(vecteur, ip);
	v30.md = (uint8_t)mode;
}
#endif

/* nec_brk (BRKEM) sur un V30 : MD effacé (le mode 8080, que l'interpréteur refuse ensuite), PSW, PS et IP poussés,
 * puis le vecteur lu */
static void __attribute__((unused)) v30i_brkem(uint8_t vecteur, uint16_t ip)
{
	v30.md = 0;
	pousser(v30_psw());
	V30_CYCLES_G(V30_CYCLES_PUSHF);
	pousser(v30.ps);
	pousser(ip);
	const uint16_t decalage = V30_LIRE16((uint32_t)vecteur * 4u);
	const uint16_t segment = V30_LIRE16((uint32_t)vecteur * 4u + 2u);
	v30.ps = segment;
	vi.interrompu = 1;
	vi.ip_interruption = decalage;
	v30.vider = 1;
}

/* INS (0F 31, 0F 39) : le champ de AW en DS1:IY, à partir du bit 'decalage', sur 'longueur' bits */
static void __attribute__((unused)) v30i_ins(uint32_t decalage, uint32_t longueur)
{
	const uint32_t base = (uint32_t)v30.ds1 << 4;
	const uint32_t champ = (1u << longueur) - 1u;
	uint32_t mot = V30_LIRE16(base + v30.iy);
	V30_ECRIRE16(base + v30.iy, (uint16_t)((mot & ~(champ << decalage)) | ((v30.aw & champ) << decalage)));
	if (decalage + longueur > 15u)
	{
		const uint32_t reste = (1u << (longueur - (16u - decalage))) - 1u;
		v30.iy = (uint16_t)(v30.iy + 2u);
		mot = V30_LIRE16(base + v30.iy);
		V30_ECRIRE16(base + v30.iy, (uint16_t)((mot & ~reste) | (((uint32_t)v30.aw >> (16u - decalage)) & reste)));
	}
}

/* EXT (0F 33, 0F 3B) : le champ de BASE:IX dans AW, IX + 2 s'il déborde du mot */
static void __attribute__((unused)) v30i_ext(uint32_t decalage, uint32_t longueur, uint32_t base)
{
	uint32_t aw = ((uint32_t)V30_LIRE16(base + v30.ix) >> decalage) & 0xFFFFu;
	if (decalage + longueur > 15u)
	{
		v30.ix = (uint16_t)(v30.ix + 2u);
		aw = (aw | ((uint32_t)V30_LIRE16(base + v30.ix) << (16u - decalage))) & 0xFFFFu;
	}
	v30.aw = (uint16_t)(aw & ((1u << longueur) - 1u));
}

#include NEC_FORMES

/* fetch et fetchop : l'octet en PS:m_ip, m_ip avançant sur 16 bits */
static uint8_t v30i_octet(void)
{
	const uint8_t octet = V30_REGARDER8((((uint32_t)v30.ps << 4) + vi.ip) & 0xFFFFFu);
	vi.ip = (uint16_t)(vi.ip + 1u);
	vi.octets++;
	return octet;
}

#ifdef NEC_V35
/* fetchop : l'opcode, et l'octet après un préfixe ; le V35 en mode sécurisé (MF = 0) le déchiffre par la table */
static uint8_t v30i_octet_op(void)
{
	const uint8_t octet = v30i_octet();
	return (v30.table && !v30.md) ? v30.table[octet] : octet;
}
#else
#define v30i_octet_op v30i_octet
#endif

static int v30i_segment(unsigned octet, uint32_t *base)
{
	switch (octet)
	{
	case 0x26: *base = (uint32_t)v30.ds1 << 4; return 1;
	case 0x2E: *base = (uint32_t)v30.ps << 4; return 1;
	case 0x36: *base = (uint32_t)v30.ss << 4; return 1;
	case 0x3E: *base = (uint32_t)v30.ds0 << 4; return 1;
	default: return 0;
	}
}

static int v30i_repetition(unsigned octet)
{
	switch (octet)
	{
	case 0xF2: return 0;
	case 0xF3: return 1;
	case 0x64: return 2;
	case 0x65: return 3;
	default: return -1;
	}
}

/* une chaîne répétée (do_rep*), comme le traducteur l'écrit : la fonction de chaîne tant qu'elle est coupée par le
 * budget ; coupée, la file est faite et la carte passe ; une interruption prise là fait recommencer l'instruction à son
 * début, ou part ailleurs */
static unsigned v30i_repeter(int rep, unsigned opcode)
{
	const uint16_t debut = vi.ip_debut, suivant = vi.ip;
	const uint32_t base = vi.prefixe ? vi.base : (uint32_t)v30.ds0 << 4;
	int (*const chaine)(uint32_t) = V30I_CHAINES[rep][opcode];
	v30.ip = suivant;
	while (chaine(base))
	{
		v30_file(v30.cur, vi.octets);
		vi.octets = 0;
		switch (v30_coupure(debut))
		{
		case 1:
			vi.ip_debut = debut;
			return V30I_RECOMMENCER;
		case 2:
			return V30I_AILLEURS;
		default:
			break;
		}
		vi.octets = 0;
		v30.ip = suivant;
	}
	v30.ip = suivant;
	return V30I_SUIVANTE;
}

/* PREPARE (C8) : la boucle d'affichage de do_prepare (lift.py), son niveau lu à l'exécution */
static unsigned v30i_prepare(void)
{
	const uint32_t taille = (uint32_t)v30i_octet() | ((uint32_t)v30i_octet() << 8);
	const uint32_t niveau = v30i_octet();
	const uint16_t suivant = vi.ip;
	if (niveau > 1u)
		v30.ip = suivant;
	V30_CYCLES_G(23);
	pousser(v30.bp);
	v30.bp = v30.sp;
	v30.sp = (uint16_t)(v30.sp - taille);
	for (uint32_t n = 1; n < niveau; n++)
	{
		const uint32_t base = vi.prefixe ? vi.base : (uint32_t)v30.ss << 4;
		const uint32_t adresse = (base + v30.bp - 2u * n) & 0xFFFFFu;
		v30.sp = (uint16_t)(v30.sp - 2u);
		const uint16_t valeur = V30_LIRE16(adresse);
		V30_ECRIRE16((((uint32_t)v30.ss << 4) + v30.sp) & 0xFFFFFu, valeur);
		V30_CYCLES_G(16);
	}
	if (niveau)
		pousser(v30.bp);
	v30.ip = suivant;
	vi.protege = 0;
	return V30I_SUIVANTE;
}

/* une instruction, préfixes compris, depuis vi.ip ; v30.ip est posé sur sa suite, et vi.protege dit sa frontière */
static unsigned v30i_instruction(void)
{
	unsigned octet = v30i_octet_op();
	unsigned code;
	uint32_t base;
	for (;;)
	{
		int rep;
		if (v30i_segment(octet, &base))
		{
			vi.prefixe = 1;
			vi.base = base;
			V30_CYCLES_G(2);
			octet = v30i_octet_op();
			continue;
		}
		rep = v30i_repetition(octet);
		if (rep >= 0)
		{
			unsigned suivant = v30i_octet_op();
			if (v30i_segment(suivant, &base))
			{
				vi.prefixe = 1;
				vi.base = base;
				suivant = v30i_octet_op();
				V30_CYCLES_G(2);
			}
			if (V30I_CHAINES[rep][suivant])
			{
				vi.protege = 0;
				return v30i_repeter(rep, suivant);
			}
			octet = suivant;               /* REP sans chaîne : l'octet est exécuté seul (« REP... invalid ») */
			continue;
		}
		break;
	}
	vi.ipo = (uint16_t)(vi.ip - 1u);
	if (octet == 0xC8)
		return v30i_prepare();
	code = octet == 0x0F ? V30I_OPCODES_0F[v30i_octet()] : V30I_OPCODES[octet];
	if (code & V30I_MODRM)
	{
		vi.modrm = v30i_octet();
		code = V30I_SELON_MODRM[code & 0x7FFFu][vi.modrm];
	}
	const v30i_forme *forme = &V30I_FORMES[code];
	for (unsigned k = 0; k < sizeof(vi.o); k++)
		vi.o[k] = V30_REGARDER8((((uint32_t)v30.ps << 4) + (uint16_t)(vi.ip + k)) & 0xFFFFFu);
	const uint16_t suivant = (uint16_t)(vi.ipo + forme->longueur);
	vi.octets += forme->longueur - (uint16_t)(vi.ip - vi.ipo);
	vi.ip = suivant;
	if (forme->drapeaux & V30I_LIT)
		v30.ip = suivant;
	vi.cible = suivant;
	forme->fonction();
	if (forme->drapeaux & V30I_VIDE)
		v30.vider = 1;
	unsigned suite = forme->drapeaux & V30I_SUITES;
	vi.protege = (forme->drapeaux & V30I_PROTEGE) != 0;
	v30.ip = vi.cible;
	if (vi.interrompu)
	{
		vi.interrompu = 0;
		v30.ip = vi.ip_interruption;
		suite = V30I_SAUT;
	}
	if (vi.pas_a_pas)
	{
		vi.pas_a_pas = 0;
		if (v30.brk)
		{
			/* nec_trap : l'instruction suivante dans la même étape (avec le préfixe en cours), puis l'interruption 1 */
			vi.ip = v30.ip;
			if (v30i_instruction() >= V30I_RECOMMENCER)
				v30_fatal("pas à pas (BRK) sur une chaîne coupée en %04X:%04X", v30.ps, v30.ip);
			v30i_interruption(1, v30.ip);
			vi.interrompu = 0;
			v30.ip = vi.ip_interruption;
			suite = V30I_SAUT;
			vi.protege = 0;
		}
	}
	return suite;
}

void v30_interpreteur_initialiser(void)
{
	memset(&vi, 0, sizeof(vi));
}

int v30_interpreteur_pas(void)
{
	vi.ip_debut = vi.ip = v30.ip;
	vi.octets = 0;
	vi.prefixe = 0;
	v30.cur = 0;
#ifdef IREM_M92
	garde_pas = 1;
	if (setjmp(sortie_pas))
	{
		garde_pas = 0;
		return 2;                      /* une erreur fatale : l'état n'est pas modélisé */
	}
	(void)v30i_instruction();
	garde_pas = 0;
#else
	(void)v30i_instruction();
#endif
	v30_file(v30.cur, vi.octets);
	return v30.arrete;
}

/* L'interpréteur depuis PS:ip, la frontière d'avant déjà faite, comme une fonction traduite qu'on appelle : il rend la
 * main au RET qui sort de sa fonction (profondeur 0). Une entrée traduite qu'il atteint est appelée ; si elle est
 * atteinte par un appel, son RET revient à lui (profondeur). Une interruption prise à sa frontière appelle le
 * gestionnaire (traduit ou interprété) ; revenu ailleurs, il continue là. */
static void interpreter(void)
{
	int profondeur = 0;
#ifdef NEC_V35
	if (!v30.table && !v30.md)
		perdre_v35();
#endif
	v30.interpretations++;
	if (v30.ecoute_interpretation)
		v30.ecoute_interpretation(v30.contexte, (((uint32_t)v30.ps << 4) + v30.ip) & 0xFFFFFu);
	vi.apres_protegee = 0;
	for (;;)
	{
		if (!vi.apres_protegee)
		{
			/* (pas juste après une frontière protégée : la fonction traduite ne regarderait pas la demande à la
			 * frontière suivante, que l'interpréteur regarde) */
			const v30_entree *entree = trouver(v30.ps, v30.ip);
			if (entree)
			{
				entree->fonction();
				if (profondeur == 0)
					return;
				profondeur--;
				continue;
			}
		}
#ifndef NEC_V35
		if (!v30.md)
			v30_fatal("mode 8080 (après BRKEM) non pris en charge en %04X:%04X", v30.ps, v30.ip);
#endif
		unsigned suite;
		do
		{
			vi.ip_debut = vi.ip = v30.ip;
			vi.octets = 0;
			vi.prefixe = 0;
			v30.cur = 0;
			v30.interpretees++;
			{
				const uint32_t adresse = (((uint32_t)v30.ps << 4) + v30.ip) & 0xFFFFFu;
				if (adresse < v30.interpretee_min)
					v30.interpretee_min = adresse;
				if (adresse > v30.interpretee_max)
					v30.interpretee_max = adresse;
			}
			suite = v30i_instruction();
		} while (suite == V30I_RECOMMENCER && (v30.ip = vi.ip_debut, 1));
		if (suite == V30I_AILLEURS)
		{
			vi.apres_protegee = 0;
			continue;
		}
		v30_file(v30.cur, vi.octets);
		const int protegee = vi.protege;
#ifndef V30_SANS_TEMPS
		/* la frontière : protégée, ou la demande regardée à chaque fois (V30_VERIFIER) */
		if (protegee)
		{
			if (v30.icount <= 0)
				v30_rendre_protegee();
		}
		else if (v30.icount <= 0 || (v30.irq && v30.ie))
			(void)v30_frontiere(v30.ip);
#endif
		vi.apres_protegee = (uint8_t)protegee;
		if (suite == V30I_APPEL)
			profondeur++;
		else if (suite == V30I_RETOUR)
		{
			if (profondeur == 0)
				return;
			profondeur--;
		}
	}
}

void v30_interpreter(uint16_t ip)
{
	v30.ip = ip;
	interpreter();
}

#endif /* NEC_FORMES */

/* ---- la mise en route ---- */

#ifndef NEC_V35
#ifdef IREM_M92
#include "nec_v33.inc"
#endif

uint32_t v30_reprise_cible;

/* v30_executer (sauve NULL : device_start et device_reset, puis le RESET) et v30_reprendre (sauve : l'état d'un point de
 * reprise, puis la fonction qui le porte) */
static int demarrer(nec_carte *carte, const nec_ecoutes *ecoutes, const v30_entree *entrees, size_t nombre_entrees,
	const v30_etat *sauve, const v30_reprise *reprise)
{
	static nec_processeur processeur;
	void *contexte = v30.contexte;
	void (*ecoute_interruption)(void *, uint8_t) = v30.ecoute_interruption;
	void (*ecoute_rep)(void *) = v30.ecoute_rep;
	void (*ecoute_attente)(void *) = v30.ecoute_attente;
	void (*ecoute_appel)(void *, uint32_t) = v30.ecoute_appel;
	void (*ecoute_interpretation)(void *, uint32_t) = v30.ecoute_interpretation;
	void (*ecoute_reprise)(void *, uint32_t) = v30.ecoute_reprise;
	const uint8_t lisible = v30.lisible, sans_interprete = v30.sans_interprete;

	if (sauve)
		v30 = *sauve;
	else
	{
		/* device_start et device_reset : tout à zéro, PS = FFFF, MD = 1 ; S, Z, P, AC, V et CY valent 0 */
		memset(&v30, 0, sizeof(v30));
		v30.ps = 0xFFFFu;
		v30.md = 1;
	}
	if (!v30.interpretations)
		v30.interpretee_min = 0xFFFFFFFFu;
	v30.carte = carte;
#ifdef IREM_M92
	v30.bus = &bus_v33;
	v30.pref = 1;                    /* v33_base_device : 6 octets, 1 cycle (« complete guess » de MAME) */
	v30.cycles_pushf = 3;            /* i_pushf : CLKS(12, 8, 3), colonne du V33 */
	v30.cycles_cmp4s = 14;           /* CMP4S : table {14, 19, 19}, colonne du V33 */
	v30.cycles_decimal = 18;         /* ADD4S, SUB4S : table {18, 19, 19} de necmacro.h, mesurée à 18 par octet sur le V33 */
#endif
	v30.entrees = entrees;
	v30.nombre_entrees = nombre_entrees;
	v30.contexte = contexte;
	v30.ecoute_interruption = ecoute_interruption;
	v30.ecoute_rep = ecoute_rep;
	v30.lisible = lisible;
	v30.ecoute_attente = ecoute_attente;
	v30.ecoute_appel = ecoute_appel;
	v30.ecoute_interpretation = ecoute_interpretation;
	v30.ecoute_reprise = ecoute_reprise;
	v30.sans_interprete = sans_interprete;
#ifdef NEC_FORMES
	memset(&vi, 0, sizeof(vi));
#endif

	processeur.contexte = NULL;
	processeur.executer = NULL;     /* le programme traduit garde la main (V30_RENDRE_CARTE), jamais executer */
	processeur.cycles_faits = cycles_faits;
	processeur.abandonner = abandonner;
#ifdef IREM_M92
	processeur.ligne = ligne_int;
	processeur.minuteur = NULL;
	processeur.reinitialiser = NULL;
	carte->v33 = processeur;
	carte->ecoutes = *ecoutes;
#else
	processeur.ligne_int = ligne_int;
	processeur.reinitialiser = NULL;
	m72_brancher(carte, &processeur, ecoutes);
#endif

	code_sortie = 0;
	if (setjmp(sortie))
	{
		v30_reprise_cible = 0;
		return code_sortie;
	}
	if (reprise)
	{
		/* la frontière du point d'attente est faite : la fonction saute à l'étiquette de la reprise, avec le budget
		 * en cours ; si elle revient un jour, la suite est celle de v30_executer */
		v30_reprise_cible = reprise->adresse;
		reprise->fonction();
		if (v30_reprise_cible)
			v30_fatal("la fonction de %05X n'a pas rejoint son point de reprise", (unsigned)reprise->adresse);
		v30.retours_ailleurs++;
	}
	else
		v30_rendre();
	for (;;)
	{
		/* au départ le RESET (FFFF:0000) ; ensuite, un retour que personne n'attendait : l'entrée de cette adresse */
		if (v30.lisible)
			chercher(v30.ps, v30.ip)->fonction();
		else
			aller(v30.ps, v30.ip);
		v30.retours_ailleurs++;
	}
}

int v30_executer(nec_carte *carte, const nec_ecoutes *ecoutes, const v30_entree *entrees, size_t nombre_entrees)
{
	return demarrer(carte, ecoutes, entrees, nombre_entrees, NULL, NULL);
}

int v30_reprendre(nec_carte *carte, const nec_ecoutes *ecoutes, const v30_entree *entrees, size_t nombre_entrees,
	const v30_reprise *reprises, size_t nombre_reprises, const v30_etat *sauve)
{
	const uint32_t adresse = (((uint32_t)sauve->ps << 4) + sauve->ip) & 0xFFFFFu;
	for (size_t i = 0; i < nombre_reprises; i++)
		if (reprises[i].adresse == adresse && reprises[i].cs == sauve->ps)
			return demarrer(carte, ecoutes, entrees, nombre_entrees, sauve, &reprises[i]);
	fprintf(stderr, "v30 : %04X:%04X n'est pas un point de reprise\n", sauve->ps, sauve->ip);
	return 3;
}

#else   /* NEC_V35 */
uint32_t v30_reprise_cible;
#include "nec_v35.inc"
#endif
