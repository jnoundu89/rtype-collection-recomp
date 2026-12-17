/*
 * irem-m72 : un Z80 en C99, découpé en étapes comme le cœur Z80 de MAME 0.289.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Source du comportement : le cœur Z80 de MAME 0.289 (src/devices/cpu/z80/z80.cpp, z80.lst, z80make.py ;
 * BSD-3-Clause, Juergen Buchmueller et Andre I. Holub). Il a été lu comme une description : découpage de chaque
 * instruction en étapes, ordre des accès, cycles, drapeaux (X et Y compris), WZ, Q, R, interruptions. Aucune de
 * ses lignes n'est reprise ici ; l'organisation est la nôtre (familles d'opcodes, drapeaux calculés tout de suite
 * au lieu des drapeaux paresseux de MAME). Le banc pas à pas irem/reference/oracle_z80_step.cpp (le cœur de MAME)
 * et irem/reference/banc_z80.c (celui-ci) vérifient l'égalité, coupure de budget par coupure de budget.
 *
 * Le découpage en étapes. Dans MAME, chaque ligne « N !! accès » de z80.lst fait l'accès, retranche N cycles et
 * s'arrête si le budget est épuisé ; chaque ligne « + N » retranche N cycles et s'arrête de même. Le cœur reprend
 * ensuite à la ligne suivante. On fait pareil avec ETAPE(n) (une étape de n cycles, après l'accès écrit sur la
 * même ligne) et ATTENDRE(n) (n étapes d'un cycle, les « nomreq » de MAME). Le point de reprise est la ligne du
 * source : toutes les instructions sont des « case » d'un seul switch (la manière du Duff's device, en C99
 * standard), et les étapes y ajoutent leurs propres « case ». D'où trois règles pour qui modifie ce fichier :
 * - une seule ETAPE ou ATTENDRE par ligne ;
 * - pas de switch dans le code qui contient des étapes (leurs « case » y seraient pris) : des if ;
 * - pas de variable locale gardée d'une étape à l'autre : tout ce qui doit survivre à une coupure est dans z80.
 *
 * Ce que MAME fait et qu'on reproduit, même quand le vrai Z80 diffère peut-être :
 * - la lecture d'un opcode coûte deux étapes de 2 cycles, et PC, R et Q n'avancent qu'après la seconde ;
 * - l'instruction sans étape propre (LD B,C, EI...) s'exécute après la seconde étape de sa lecture : si le budget
 *   s'épuise là, elle s'exécute au début de la tranche suivante ;
 * - en mode 0, seules les instructions RST, CALL nn (0xCDnnnn), JP nn (0xC3nnnn) et EI sont comprises ; une autre
 *   ne fait rien. EI pris ainsi ne retarde pas l'interruption suivante ;
 * - le préfixe DD ou FD devant un opcode qui n'en a pas l'usage le fait exécuter tel quel (EX DE,HL compris) ;
 * - CPL, POP AF et EX AF,AF' ne remettent pas Q à zéro ; SCF et CCF prennent X et Y de (F & Q) | A ;
 * - INIR, INDR, OTIR et OTDR qui se répètent recalculent H et P/V (block_io_interrupted_flags de MAME) ;
 * - HALT laisse PC après l'instruction ; à l'arrêt, le processeur relit l'opcode en PC toutes les 4 périodes ;
 * - pas de défaut « LD A,I/LD A,R interrompu » (HAS_LDAIR_QUIRK vaut 0 dans MAME 0.289).
 */
#include "irem/z80.h"

#include <string.h>

/* ---- drapeaux ---- */
enum {
	FS = 0x80, FZ = 0x40, FY = 0x20, FH = 0x10, FX = 0x08, FP = 0x04, FN = 0x02, FC = 0x01,
	FYX = FY | FX
};

#define A (z->r[Z80R_A])
#define F (z->r[Z80R_F])
#define B (z->r[Z80R_B])
#define C (z->r[Z80R_C])
#define L (z->r[Z80R_L])

static uint16_t paire(const z80 *z, int haut)
{
	return (uint16_t)((z->r[haut] << 8) | z->r[haut + 1]);
}

static void poser_paire(z80 *z, int haut, unsigned valeur)
{
	z->r[haut] = (uint8_t)(valeur >> 8);
	z->r[haut + 1] = (uint8_t)valeur;
}

#define BC paire(z, Z80R_B)
#define DE paire(z, Z80R_D)
#define HL paire(z, Z80R_H)
#define T16 ((uint16_t)((z->th << 8) | z->tl))

/* Un octet lu comme déplacement signé, sans dépendre de la conversion vers int8_t */
static int signe8(uint8_t v)
{
	return (int)v - ((v & 0x80) << 1);
}

static int parite_paire(uint8_t v)
{
	v ^= (uint8_t)(v >> 4);
	v ^= (uint8_t)(v >> 2);
	v ^= (uint8_t)(v >> 1);
	return !(v & 1);
}

/* S, Y et X recopiés de v ; Z si v est nul ; P/V selon la parité */
static uint8_t szyx(uint8_t v)
{
	return (uint8_t)((v & (FS | FYX)) | (v ? 0 : FZ));
}

static uint8_t szyxp(uint8_t v)
{
	return (uint8_t)(szyx(v) | (parite_paire(v) ? FP : 0));
}

/* Les registres du champ « r » selon le préfixe : H et L deviennent IXh et IXl sous DD, IYh et IYl sous FD */
static const uint8_t CARTE_R[3][8] = {
	{ Z80R_B, Z80R_C, Z80R_D, Z80R_E, Z80R_H, Z80R_L, Z80R_F, Z80R_A },
	{ Z80R_B, Z80R_C, Z80R_D, Z80R_E, Z80R_IXH, Z80R_IXL, Z80R_F, Z80R_A },
	{ Z80R_B, Z80R_C, Z80R_D, Z80R_E, Z80R_IYH, Z80R_IYL, Z80R_F, Z80R_A }
};

/* Les paires du champ « p » : BC, DE, HL (ou IX, IY), SP */
static uint16_t lire_rp(const z80 *z, int p, int hl)
{
	if (p == 3)
		return z->sp;
	return paire(z, p == 2 ? hl : 2 * p);
}

static void poser_rp(z80 *z, int p, int hl, unsigned valeur)
{
	if (p == 3)
		z->sp = (uint16_t)valeur;
	else
		poser_paire(z, p == 2 ? hl : 2 * p, valeur);
}

/* Les conditions du champ « cc » : NZ Z NC C PO PE P M */
static int condition(const z80 *z, int cc)
{
	static const uint8_t MASQUE[4] = { FZ, FC, FP, FS };
	const int vrai = (F & MASQUE[cc >> 1]) != 0;
	return (cc & 1) ? vrai : !vrai;
}

/* ---- opérations et leurs drapeaux ---- */

static void inc8(z80 *z, uint8_t *r)
{
	const uint8_t v = (uint8_t)(*r + 1);
	*r = v;
	z->qt = 0;
	F = (uint8_t)((F & FC) | szyx(v) | (v == 0x80 ? FP : 0) | ((v & 0x0F) == 0x00 ? FH : 0));
}

static void dec8(z80 *z, uint8_t *r)
{
	const uint8_t v = (uint8_t)(*r - 1);
	*r = v;
	z->qt = 0;
	F = (uint8_t)((F & FC) | szyx(v) | (v == 0x7F ? FP : 0) | ((v & 0x0F) == 0x0F ? FH : 0) | FN);
}

/* ADD ADC SUB SBC AND XOR OR CP, selon le champ y */
static void alu(z80 *z, int y, uint8_t v)
{
	const unsigned a = A;
	const unsigned retenue = F & FC;
	unsigned res;
	z->qt = 0;
	if (y == 0 || y == 1)
	{
		res = a + v + (y ? retenue : 0);
		F = (uint8_t)(szyx((uint8_t)res) | ((a ^ v ^ res) & FH) | (((a ^ res) & (v ^ res) & 0x80) ? FP : 0)
			| ((res >> 8) & FC));
		A = (uint8_t)res;
	}
	else if (y == 2 || y == 3 || y == 7)
	{
		res = (a - v - (y == 3 ? retenue : 0)) & 0xFFFFu;
		F = (uint8_t)((res & FS) | ((res & 0xFF) ? 0 : FZ) | ((a ^ v ^ res) & FH)
			| (((a ^ v) & (a ^ res) & 0x80) ? FP : 0) | FN | ((res >> 8) & FC));
		if (y == 7)
			F = (uint8_t)((F & ~FYX) | (v & FYX));   /* CP : X et Y viennent de l'opérande */
		else
		{
			F = (uint8_t)((F & (unsigned)~FYX) | (res & FYX));
			A = (uint8_t)res;
		}
	}
	else
	{
		if (y == 4)
			A = (uint8_t)(a & v);
		else if (y == 5)
			A = (uint8_t)(a ^ v);
		else
			A = (uint8_t)(a | v);
		F = (uint8_t)(szyxp(A) | (y == 4 ? FH : 0));
	}
}

static void daa(z80 *z)
{
	const uint8_t a0 = A;
	uint8_t a = a0;
	const int ajuste_bas = (F & FH) || (a0 & 0x0F) > 9;
	const int ajuste_haut = (F & FC) || a0 > 0x99;
	if (F & FN)
	{
		if (ajuste_bas)
			a = (uint8_t)(a - 0x06);
		if (ajuste_haut)
			a = (uint8_t)(a - 0x60);
	}
	else
	{
		if (ajuste_bas)
			a = (uint8_t)(a + 0x06);
		if (ajuste_haut)
			a = (uint8_t)(a + 0x60);
	}
	z->qt = 0;
	F = (uint8_t)((F & FN) | szyxp(a) | ((a0 ^ a) & FH) | (ajuste_haut ? FC : 0));
	A = a;
}

/* RLC RRC RL RR SLA SRA SLL SRL, selon le champ y (préfixe CB) */
static uint8_t rotation(z80 *z, int y, uint8_t v)
{
	uint8_t res, retenue;
	if (y & 1)
	{
		retenue = (uint8_t)(v & 1);
		res = (uint8_t)(v >> 1);
		if (y == 1)
			res |= (uint8_t)(v << 7);
		else if (y == 3)
			res |= (uint8_t)((F & FC) << 7);
		else if (y == 5)
			res |= (uint8_t)(v & 0x80);
	}
	else
	{
		retenue = (uint8_t)(v >> 7);
		res = (uint8_t)(v << 1);
		if (y == 0)
			res |= retenue;
		else if (y == 2)
			res |= (uint8_t)(F & FC);
		else if (y == 6)
			res |= 1;
	}
	z->qt = 0;
	F = (uint8_t)(szyxp(res) | retenue);
	return res;
}

/* Rotation, RES ou SET (préfixes CB, DDCB, FDCB), selon l'opcode */
static uint8_t modifier(z80 *z, uint8_t op, uint8_t v)
{
	const int y = (op >> 3) & 7;
	if (op < 0x40)
		return rotation(z, y, v);
	if (op < 0xC0)
		return (uint8_t)(v & ~(1u << y));
	return (uint8_t)(v | (1u << y));
}

/* BIT y,v : X et Y viennent de 'yx' (le registre, l'octet haut de WZ, ou celui de l'adresse (IX+d)) */
static void bit(z80 *z, int y, uint8_t v, uint8_t yx)
{
	const uint8_t m = (uint8_t)(v & (1u << y));
	z->qt = 0;
	F = (uint8_t)((F & FC) | (m & FS) | (m ? 0 : FZ | FP) | FH | (yx & FYX));
}

/* ADD HL,rp (ou IX, IY) */
static void add16(z80 *z, int hl, uint16_t v)
{
	const uint16_t d = paire(z, hl);
	const uint32_t res = (uint32_t)d + v;
	z->wz = (uint16_t)(d + 1);
	z->qt = 0;
	F = (uint8_t)((F & (FS | FZ | FP)) | ((res >> 8) & FYX) | (((d ^ res ^ v) >> 8) & FH) | ((res >> 16) & FC));
	poser_paire(z, hl, res);
}

/* ADC HL,rp et SBC HL,rp */
static void adc_sbc_hl(z80 *z, uint16_t v, int soustraire)
{
	const uint32_t hl = HL;
	const uint32_t retenue = F & FC;
	const uint32_t res = soustraire ? hl - v - retenue : hl + v + retenue;
	const int debord = soustraire ? ((v ^ hl) & (hl ^ res) & 0x8000) != 0
		: ((v ^ hl ^ 0x8000) & (v ^ res) & 0x8000) != 0;
	z->wz = (uint16_t)(hl + 1);
	z->qt = 0;
	F = (uint8_t)(((res >> 8) & FS) | ((res & 0xFFFF) ? 0 : FZ) | ((res >> 8) & FYX) | (((hl ^ res ^ v) >> 8) & FH)
		| (debord ? FP : 0) | (soustraire ? FN : 0) | ((res >> 16) & FC));
	poser_paire(z, Z80R_H, res);
}

/* LDI, LDD : X et Y viennent de A + la donnée copiée */
static void drapeaux_ldi(z80 *z)
{
	const unsigned n = (unsigned)A + z->tl;
	z->qt = 0;
	F = (uint8_t)((F & (FS | FZ | FC)) | ((n & 0x02) << 4) | (n & FX) | (BC ? FP : 0));
}

/* CPI, CPD */
static void drapeaux_cpi(z80 *z)
{
	const uint8_t res = (uint8_t)(A - z->tl);
	const uint8_t h = (uint8_t)((A ^ z->tl ^ res) & FH);
	const uint8_t n = (uint8_t)(h ? res - 1 : res);
	z->qt = 0;
	F = (uint8_t)((F & FC) | (res & FS) | (res ? 0 : FZ) | h | ((n & 0x02) << 4) | (n & FX) | (BC ? FP : 0) | FN);
}

/* INI, IND, OUTI, OUTD : k = (C ± 1) & 0xFF pour une entrée, L (déjà avancé) pour une sortie */
static void drapeaux_es(z80 *z, unsigned k)
{
	const unsigned t = k + z->tl;
	z->qt = 0;
	F = (uint8_t)(szyx(B) | ((t & 0x100) ? FH | FC : 0) | (parite_paire((uint8_t)((t & 7) ^ B)) ? FP : 0)
		| ((z->tl & 0x80) ? FN : 0));
}

/* INIR, INDR, OTIR, OTDR qui se répètent : X et Y de PC, H et P/V recalculés */
static void drapeaux_es_repete(z80 *z)
{
	uint8_t f = (uint8_t)((F & ~FYX) | ((z->pc >> 8) & FYX));
	const int p_avant = (f & FP) != 0;
	uint8_t pv;
	if (f & FC)
	{
		f &= (uint8_t)~FH;
		if (z->tl & 0x80)
		{
			pv = (uint8_t)((B - 1) & 7);
			if ((B & 0x0F) == 0x00)
				f |= FH;
		}
		else
		{
			pv = (uint8_t)((B + 1) & 7);
			if ((B & 0x0F) == 0x0F)
				f |= FH;
		}
	}
	else
		pv = (uint8_t)(B & 7);
	f &= (uint8_t)~FP;
	if (p_avant == parite_paire(pv))
		f |= FP;
	F = f;
}

/* ---- familles d'instructions ---- */
enum {
	F_LECTURE,
	/* sans préfixe (et sous DD, FD quand H, L ou HL deviennent IX, IY) */
	F_NOP, F_LD_RP_NN, F_LD_IND_A, F_LD_A_IND, F_INC_RP, F_DEC_RP, F_INC_R, F_DEC_R, F_INC_IHL, F_DEC_IHL,
	F_LD_R_N, F_LD_IHL_N, F_RLCA, F_RRCA, F_RLA, F_RRA, F_DAA, F_CPL, F_SCF, F_CCF, F_EX_AF, F_ADD_HL,
	F_DJNZ, F_JR, F_JR_CC, F_LD_INN_HL, F_LD_HL_INN, F_LD_INN_A, F_LD_A_INN,
	F_LD_R_R, F_LD_R_IHL, F_LD_IHL_R, F_HALT, F_ALU_R, F_ALU_IHL,
	F_RET_CC, F_POP, F_POP_AF, F_JP_CC, F_JP, F_CALL_CC, F_CALL, F_PUSH, F_PUSH_AF, F_ALU_N, F_RST, F_RET,
	F_OUT_N_A, F_EXX, F_IN_A_N, F_EX_ISP_HL, F_JP_HL, F_EX_DE_HL, F_DI, F_LD_SP_HL, F_EI,
	F_PREFIXE_CB, F_PREFIXE_DD, F_PREFIXE_ED, F_PREFIXE_FD,
	/* préfixe CB */
	F_CB_R, F_CB_BIT_R, F_CB_IHL, F_CB_BIT_IHL,
	/* préfixe ED */
	F_ED_RIEN, F_IN_R_C, F_OUT_C_R, F_SBC_HL, F_ADC_HL, F_LD_INN_RP, F_LD_RP_INN, F_NEG, F_RETN, F_IM,
	F_LD_I_A, F_LD_R_A, F_LD_A_I, F_LD_A_R, F_RRD, F_RLD, F_LDI, F_CPI, F_INI, F_OUTI,
	/* préfixes DD et FD : les formes (IX+d) */
	F_INC_IXY, F_DEC_IXY, F_LD_IXY_N, F_LD_R_IXY, F_LD_IXY_R, F_ALU_IXY, F_PREFIXE_XYCB,
	/* préfixes DDCB et FDCB */
	F_XYCB, F_XYCB_BIT,
	F_NOMBRE
};

/* Le premier point de reprise au milieu d'une instruction ; les suivants sont décalés du numéro de ligne */
#define P_REPRISE 128
typedef char verifier_familles[F_NOMBRE <= P_REPRISE ? 1 : -1];

static const uint8_t FAMILLE_BASE[256] = {
	/* 0x00 */ F_NOP, F_LD_RP_NN, F_LD_IND_A, F_INC_RP, F_INC_R, F_DEC_R, F_LD_R_N, F_RLCA,
	           F_EX_AF, F_ADD_HL, F_LD_A_IND, F_DEC_RP, F_INC_R, F_DEC_R, F_LD_R_N, F_RRCA,
	/* 0x10 */ F_DJNZ, F_LD_RP_NN, F_LD_IND_A, F_INC_RP, F_INC_R, F_DEC_R, F_LD_R_N, F_RLA,
	           F_JR, F_ADD_HL, F_LD_A_IND, F_DEC_RP, F_INC_R, F_DEC_R, F_LD_R_N, F_RRA,
	/* 0x20 */ F_JR_CC, F_LD_RP_NN, F_LD_INN_HL, F_INC_RP, F_INC_R, F_DEC_R, F_LD_R_N, F_DAA,
	           F_JR_CC, F_ADD_HL, F_LD_HL_INN, F_DEC_RP, F_INC_R, F_DEC_R, F_LD_R_N, F_CPL,
	/* 0x30 */ F_JR_CC, F_LD_RP_NN, F_LD_INN_A, F_INC_RP, F_INC_IHL, F_DEC_IHL, F_LD_IHL_N, F_SCF,
	           F_JR_CC, F_ADD_HL, F_LD_A_INN, F_DEC_RP, F_INC_R, F_DEC_R, F_LD_R_N, F_CCF,
	/* 0x40 */ F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_IHL, F_LD_R_R,
	           F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_IHL, F_LD_R_R,
	/* 0x50 */ F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_IHL, F_LD_R_R,
	           F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_IHL, F_LD_R_R,
	/* 0x60 */ F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_IHL, F_LD_R_R,
	           F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_IHL, F_LD_R_R,
	/* 0x70 */ F_LD_IHL_R, F_LD_IHL_R, F_LD_IHL_R, F_LD_IHL_R, F_LD_IHL_R, F_LD_IHL_R, F_HALT, F_LD_IHL_R,
	           F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_R, F_LD_R_IHL, F_LD_R_R,
	/* 0x80 */ F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_IHL, F_ALU_R,
	           F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_IHL, F_ALU_R,
	/* 0x90 */ F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_IHL, F_ALU_R,
	           F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_IHL, F_ALU_R,
	/* 0xA0 */ F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_IHL, F_ALU_R,
	           F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_IHL, F_ALU_R,
	/* 0xB0 */ F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_IHL, F_ALU_R,
	           F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_R, F_ALU_IHL, F_ALU_R,
	/* 0xC0 */ F_RET_CC, F_POP, F_JP_CC, F_JP, F_CALL_CC, F_PUSH, F_ALU_N, F_RST,
	           F_RET_CC, F_RET, F_JP_CC, F_PREFIXE_CB, F_CALL_CC, F_CALL, F_ALU_N, F_RST,
	/* 0xD0 */ F_RET_CC, F_POP, F_JP_CC, F_OUT_N_A, F_CALL_CC, F_PUSH, F_ALU_N, F_RST,
	           F_RET_CC, F_EXX, F_JP_CC, F_IN_A_N, F_CALL_CC, F_PREFIXE_DD, F_ALU_N, F_RST,
	/* 0xE0 */ F_RET_CC, F_POP, F_JP_CC, F_EX_ISP_HL, F_CALL_CC, F_PUSH, F_ALU_N, F_RST,
	           F_RET_CC, F_JP_HL, F_JP_CC, F_EX_DE_HL, F_CALL_CC, F_PREFIXE_ED, F_ALU_N, F_RST,
	/* 0xF0 */ F_RET_CC, F_POP_AF, F_JP_CC, F_DI, F_CALL_CC, F_PUSH_AF, F_ALU_N, F_RST,
	           F_RET_CC, F_LD_SP_HL, F_JP_CC, F_EI, F_CALL_CC, F_PREFIXE_FD, F_ALU_N, F_RST
};

/* Sous DD ou FD, la famille de base convient partout (avec H, L et HL remplacés), sauf pour les formes (HL), qui
 * deviennent (IX+d) ou (IY+d), et pour CB. Les opcodes « illégaux » de MAME ne touchent ni H, ni L, ni HL (EX DE,HL
 * mis à part, qui prend toujours HL) : la famille de base les exécute tels quels, comme MAME. */
static int famille_xy(uint8_t op)
{
	const int zz = op & 7, y = (op >> 3) & 7;
	if (op == 0x34)
		return F_INC_IXY;
	if (op == 0x35)
		return F_DEC_IXY;
	if (op == 0x36)
		return F_LD_IXY_N;
	if (op == 0xCB)
		return F_PREFIXE_XYCB;
	if (op >= 0x40 && op < 0x80 && op != 0x76)
	{
		if (zz == 6)
			return F_LD_R_IXY;
		if (y == 6)
			return F_LD_IXY_R;
	}
	if (op >= 0x80 && op < 0xC0 && zz == 6)
		return F_ALU_IXY;
	return FAMILLE_BASE[op];
}

static uint8_t FAMILLE_XY[256];

/* Le préfixe ED : 0x40-0x7F et les instructions de bloc ; le reste ne fait rien */
static int famille_ed(uint8_t op)
{
	const int zz = op & 7, y = (op >> 3) & 7;
	if (op >= 0x40 && op < 0x80)
	{
		switch (zz)
		{
		case 0: return F_IN_R_C;
		case 1: return F_OUT_C_R;
		case 2: return (y & 1) ? F_ADC_HL : F_SBC_HL;
		case 3: return (y & 1) ? F_LD_RP_INN : F_LD_INN_RP;
		case 4: return F_NEG;
		case 5: return F_RETN;
		case 6: return F_IM;
		default:
			if (y < 6)
			{
				static const uint8_t SEPT[6] = { F_LD_I_A, F_LD_R_A, F_LD_A_I, F_LD_A_R, F_RRD, F_RLD };
				return SEPT[y];
			}
			return F_ED_RIEN;
		}
	}
	if (op >= 0xA0 && op < 0xC0 && y >= 4 && zz < 4)
	{
		static const uint8_t BLOC[4] = { F_LDI, F_CPI, F_INI, F_OUTI };
		return BLOC[zz];
	}
	return F_ED_RIEN;
}

static uint8_t FAMILLE_ED[256];
static int tables_pretes = 0;

static void preparer_tables(void)
{
	int op;
	if (tables_pretes)
		return;
	for (op = 0; op < 256; op++)
	{
		FAMILLE_XY[op] = (uint8_t)famille_xy((uint8_t)op);
		FAMILLE_ED[op] = (uint8_t)famille_ed((uint8_t)op);
	}
	tables_pretes = 1;
}

/* ---- le bus ---- */
#define LIRE_OPCODE() z->bus.lire_opcode(z->bus.contexte, z->pc)
#define LIRE_ARGUMENT() z->bus.lire_argument(z->bus.contexte, z->pc)
#define LIRE(adresse) z->bus.lire(z->bus.contexte, (uint16_t)(adresse))
#define ECRIRE(adresse, valeur) z->bus.ecrire(z->bus.contexte, (uint16_t)(adresse), (uint8_t)(valeur))
#define ENTREE(port) z->bus.entree(z->bus.contexte, (uint16_t)(port))
#define SORTIE(port, valeur) z->bus.sortie(z->bus.contexte, (uint16_t)(port), (uint8_t)(valeur))

/* ---- les étapes ---- */

/* n étapes d'un cycle : rend 1 si le budget s'épuise sur l'une d'elles (il en reste alors z->attente) */
static int attendre(z80 *z)
{
	int32_t faites;
	if (z->attente <= 0)
		return 0;
	if (z->icount > z->attente)
	{
		z->icount -= z->attente;
		z->attente = 0;
		return 0;
	}
	faites = z->icount > 0 ? z->icount : 1;
	z->icount -= faites;
	z->attente -= faites;
	return 1;
}

enum { LIGNE_BASE = __LINE__ };
#define ICI (P_REPRISE + __LINE__ - LIGNE_BASE)

/* Une étiquette par ligne : le « goto » qui y mène dit au compilateur que l'arrivée sur le « case » de reprise
 * est voulue (rien n'est produit : l'étiquette suit immédiatement) */
#define COLLER2(a, b) a##b
#define COLLER(a, b) COLLER2(a, b)
#define SUITE COLLER(suite_, __LINE__)

/* Fin d'une étape de n cycles : budget épuisé, on s'arrête et l'on reprendra juste après */
#define ETAPE(n) \
	if ((z->icount -= (n)) <= 0) { z->point = ICI; return; } \
	goto SUITE; \
	case ICI: SUITE: ;

/* n étapes d'un cycle */
#define ATTENDRE(n) \
	z->attente = (n); \
	goto SUITE; \
	case ICI: SUITE: \
	if (attendre(z)) { z->point = ICI; return; }

/* Après la seconde étape de la lecture d'un opcode */
#define OPCODE_LU() \
	do { z->pc++; z->r_bas++; z->q = z->qt; z->qt = FYX; } while (0)

static void executer(z80 *z)
{
	for (;;)
	{
		switch (z->point)
		{
		/* ---- lecture de l'instruction suivante, et interruptions ---- */
		case F_LECTURE:
		lecture:
			if (z->icount <= 0)
			{
				z->point = F_LECTURE;
				return;
			}
			if (z->nmi_attente)
			{
				z->halte = 0;
				z->iff1 = 0;
				z->r_bas++;
				ETAPE(5)
				z->sp--;
				ECRIRE(z->sp, z->pc >> 8); ETAPE(3)
				z->sp--;
				ECRIRE(z->sp, z->pc); ETAPE(3)
				z->pc = 0x0066;
				z->wz = z->pc;
				z->nmi_attente = 0;
			}
			else if (z->ligne_irq && z->iff1 && !z->apres_ei)
			{
				z->halte = 0;
				z->iff1 = z->iff2 = 0;
				z->r_bas++;
				z->vecteur = z->bus.acquitter(z->bus.contexte);
				ETAPE(2)
				if (z->im == 2)
				{
					ETAPE(5)
					z->sp--;
					ECRIRE(z->sp, z->pc >> 8); ETAPE(3)
					z->sp--;
					ECRIRE(z->sp, z->pc); ETAPE(3)
					z->vecteur = (z->vecteur & 0xFF) | (z->i << 8);
					z->tl = LIRE(z->vecteur); ETAPE(3)
					z->th = LIRE(z->vecteur + 1); ETAPE(3)
					z->pc = T16;
				}
				else if (z->im == 1)
				{
					ETAPE(5)
					z->sp--;
					ECRIRE(z->sp, z->pc >> 8); ETAPE(3)
					z->sp--;
					ECRIRE(z->sp, z->pc); ETAPE(3)
					z->pc = 0x0038;
				}
				else if (z->vecteur != 0)
				{
					if ((z->vecteur & 0xFF0000) == 0xCD0000)
					{
						ETAPE(11)
						z->sp--;
						ECRIRE(z->sp, z->pc >> 8); ETAPE(3)
						z->sp--;
						ECRIRE(z->sp, z->pc); ETAPE(3)
						z->pc = (uint16_t)z->vecteur;
					}
					else if ((z->vecteur & 0xFF0000) == 0xC30000)
					{
						ETAPE(10)
						z->pc = (uint16_t)z->vecteur;
					}
					else if ((z->vecteur & 0xC7) == 0xC7)
					{
						ETAPE(5)
						z->sp--;
						ECRIRE(z->sp, z->pc >> 8); ETAPE(3)
						z->sp--;
						ECRIRE(z->sp, z->pc); ETAPE(3)
						z->pc = (uint16_t)(z->vecteur & 0x38);
					}
					else if (z->vecteur == 0xFB)
					{
						ETAPE(4)
						z->iff1 = z->iff2 = 1;
						z->apres_ei = 1;
					}
				}
				z->wz = z->pc;
			}
			z->apres_ei = 0;
			if (z->halte)
			{
				z->tl = LIRE_OPCODE(); ETAPE(2)
				ETAPE(2)
				OPCODE_LU();
				z->pc--;
				goto lecture;
			}
			z->pc_instruction = z->pc;
			z->tl = LIRE_OPCODE(); ETAPE(2)
			ETAPE(2)
			OPCODE_LU();
			z->op = z->tl;
			z->carte = CARTE_R[0];
			z->xy = Z80R_H;
			z->point = FAMILLE_BASE[z->op];
			continue;

		/* ---- préfixes ---- */
		case F_PREFIXE_CB:
			z->tl = LIRE_OPCODE(); ETAPE(2)
			ETAPE(2)
			OPCODE_LU();
			z->op = z->tl;
			if ((z->op & 7) == 6)
				z->point = (z->op >> 6) == 1 ? F_CB_BIT_IHL : F_CB_IHL;
			else
				z->point = (z->op >> 6) == 1 ? F_CB_BIT_R : F_CB_R;
			continue;

		case F_PREFIXE_ED:
			z->tl = LIRE_OPCODE(); ETAPE(2)
			ETAPE(2)
			OPCODE_LU();
			z->op = z->tl;
			z->point = FAMILLE_ED[z->op];
			continue;

		case F_PREFIXE_DD:
			z->tl = LIRE_OPCODE(); ETAPE(2)
			ETAPE(2)
			OPCODE_LU();
			z->op = z->tl;
			z->carte = CARTE_R[1];
			z->xy = Z80R_IXH;
			z->point = FAMILLE_XY[z->op];
			continue;

		case F_PREFIXE_FD:
			z->tl = LIRE_OPCODE(); ETAPE(2)
			ETAPE(2)
			OPCODE_LU();
			z->op = z->tl;
			z->carte = CARTE_R[2];
			z->xy = Z80R_IYH;
			z->point = FAMILLE_XY[z->op];
			continue;

		/* ---- sans préfixe ---- */
		case F_NOP:
			goto lecture;

		case F_LD_RP_NN:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->th = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			poser_rp(z, z->op >> 4, z->xy, T16);
			goto lecture;

		case F_LD_IND_A:
			z->tl = A;
			ECRIRE(paire(z, z->op & 0x10 ? Z80R_D : Z80R_B), z->tl); ETAPE(3)
			z->wz = (uint16_t)((A << 8) | ((paire(z, z->op & 0x10 ? Z80R_D : Z80R_B) + 1) & 0xFF));
			goto lecture;

		case F_LD_A_IND:
			z->tl = LIRE(paire(z, z->op & 0x10 ? Z80R_D : Z80R_B)); ETAPE(3)
			A = z->tl;
			z->wz = (uint16_t)(paire(z, z->op & 0x10 ? Z80R_D : Z80R_B) + 1);
			goto lecture;

		case F_INC_RP:
			ATTENDRE(2)
			poser_rp(z, z->op >> 4, z->xy, lire_rp(z, z->op >> 4, z->xy) + 1u);
			goto lecture;

		case F_DEC_RP:
			ATTENDRE(2)
			poser_rp(z, z->op >> 4, z->xy, lire_rp(z, z->op >> 4, z->xy) - 1u);
			goto lecture;

		case F_INC_R:
			inc8(z, &z->r[z->carte[(z->op >> 3) & 7]]);
			goto lecture;

		case F_DEC_R:
			dec8(z, &z->r[z->carte[(z->op >> 3) & 7]]);
			goto lecture;

		case F_INC_IHL:
		case F_DEC_IHL:
			z->tl = LIRE(HL); ETAPE(3)
			ETAPE(1)
			if (z->op & 1)
				dec8(z, &z->tl);
			else
				inc8(z, &z->tl);
			ECRIRE(HL, z->tl); ETAPE(3)
			goto lecture;

		case F_LD_R_N:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->r[z->carte[(z->op >> 3) & 7]] = z->tl;
			goto lecture;

		case F_LD_IHL_N:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			ECRIRE(HL, z->tl); ETAPE(3)
			goto lecture;

		case F_RLCA:
			A = (uint8_t)((A << 1) | (A >> 7));
			z->qt = 0;
			F = (uint8_t)((F & (FS | FZ | FP)) | (A & FYX) | (A & FC));
			goto lecture;

		case F_RRCA:
			z->qt = 0;
			F = (uint8_t)((F & (FS | FZ | FP)) | (A & FC));
			A = (uint8_t)((A >> 1) | (A << 7));
			F = (uint8_t)(F | (A & FYX));
			goto lecture;

		case F_RLA:
		{
			const uint8_t res = (uint8_t)((A << 1) | (F & FC));
			z->qt = 0;
			F = (uint8_t)((F & (FS | FZ | FP)) | (res & FYX) | (A >> 7));
			A = res;
			goto lecture;
		}

		case F_RRA:
		{
			const uint8_t res = (uint8_t)(((F & FC) << 7) | (A >> 1));
			z->qt = 0;
			F = (uint8_t)((F & (FS | FZ | FP)) | (res & FYX) | (A & FC));
			A = res;
			goto lecture;
		}

		case F_DAA:
			daa(z);
			goto lecture;

		case F_CPL:
			A = (uint8_t)~A;
			F = (uint8_t)((F & (FS | FZ | FP | FC)) | (A & FYX) | FH | FN);
			goto lecture;

		case F_SCF:
			z->qt = 0;
			F = (uint8_t)((F & (FS | FZ | FP)) | (((F & z->q) | A) & FYX) | FC);
			goto lecture;

		case F_CCF:
			z->qt = 0;
			F = (uint8_t)((F & (FS | FZ | FP)) | (((F & z->q) | A) & FYX) | ((F & FC) << 4) | ((F & FC) ^ FC));
			goto lecture;

		case F_EX_AF:
		{
			const uint8_t a = A, f = F;
			A = z->prime[Z80R_A];
			F = z->prime[Z80R_F];
			z->prime[Z80R_A] = a;
			z->prime[Z80R_F] = f;
			goto lecture;
		}

		case F_ADD_HL:
			ATTENDRE(7)
			add16(z, z->xy, lire_rp(z, z->op >> 4, z->xy));
			goto lecture;

		case F_DJNZ:
			ETAPE(1)
			if (--B)
			{
				z->tl = LIRE_ARGUMENT(); ETAPE(3)
				z->pc++;
				ATTENDRE(5)
				z->pc = (uint16_t)(z->pc + signe8(z->tl));
				z->wz = z->pc;
			}
			else
			{
				z->tl = LIRE_ARGUMENT(); ETAPE(3)
				z->pc++;
			}
			goto lecture;

		case F_JR:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			ATTENDRE(5)
			z->pc = (uint16_t)(z->pc + signe8(z->tl));
			z->wz = z->pc;
			goto lecture;

		case F_JR_CC:
			if (condition(z, (z->op >> 3) & 3))
			{
				z->tl = LIRE_ARGUMENT(); ETAPE(3)
				z->pc++;
				ATTENDRE(5)
				z->pc = (uint16_t)(z->pc + signe8(z->tl));
				z->wz = z->pc;
			}
			else
			{
				z->tl = LIRE_ARGUMENT(); ETAPE(3)
				z->pc++;
			}
			goto lecture;

		case F_LD_INN_HL:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->th = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = T16;
			z->tl = z->r[z->xy + 1];
			z->th = z->r[z->xy];
			ECRIRE(z->ea, z->tl); ETAPE(3)
			ECRIRE(z->ea + 1, z->th); ETAPE(3)
			z->wz = (uint16_t)(z->ea + 1);
			goto lecture;

		case F_LD_HL_INN:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->th = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = T16;
			z->tl = LIRE(z->ea); ETAPE(3)
			z->th = LIRE(z->ea + 1); ETAPE(3)
			poser_paire(z, z->xy, T16);
			z->wz = (uint16_t)(z->ea + 1);
			goto lecture;

		case F_LD_INN_A:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->th = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = T16;
			z->tl = A;
			ECRIRE(z->ea, z->tl); ETAPE(3)
			z->wz = (uint16_t)((A << 8) | ((z->ea + 1) & 0xFF));
			goto lecture;

		case F_LD_A_INN:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->th = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = T16;
			z->tl = LIRE(z->ea); ETAPE(3)
			A = z->tl;
			z->wz = (uint16_t)(z->ea + 1);
			goto lecture;

		case F_LD_R_R:
			z->r[z->carte[(z->op >> 3) & 7]] = z->r[z->carte[z->op & 7]];
			goto lecture;

		case F_LD_R_IHL:
			z->tl = LIRE(HL); ETAPE(3)
			z->r[(z->op >> 3) & 7] = z->tl;
			goto lecture;

		case F_LD_IHL_R:
			z->tl = z->r[z->op & 7];
			ECRIRE(HL, z->tl); ETAPE(3)
			goto lecture;

		case F_HALT:
			z->halte = 1;
			goto lecture;

		case F_ALU_R:
			alu(z, (z->op >> 3) & 7, z->r[z->carte[z->op & 7]]);
			goto lecture;

		case F_ALU_IHL:
			z->tl = LIRE(HL); ETAPE(3)
			alu(z, (z->op >> 3) & 7, z->tl);
			goto lecture;

		case F_RET_CC:
			ETAPE(1)
			if (condition(z, (z->op >> 3) & 7))
			{
				z->tl = LIRE(z->sp); ETAPE(3)
				z->sp++;
				z->th = LIRE(z->sp); ETAPE(3)
				z->sp++;
				z->pc = T16;
				z->wz = z->pc;
			}
			goto lecture;

		case F_RET:
			z->tl = LIRE(z->sp); ETAPE(3)
			z->sp++;
			z->th = LIRE(z->sp); ETAPE(3)
			z->sp++;
			z->pc = T16;
			z->wz = z->pc;
			goto lecture;

		case F_POP:
			z->tl = LIRE(z->sp); ETAPE(3)
			z->sp++;
			z->th = LIRE(z->sp); ETAPE(3)
			z->sp++;
			poser_rp(z, (z->op >> 4) & 3, z->xy, T16);
			goto lecture;

		case F_POP_AF:
			z->tl = LIRE(z->sp); ETAPE(3)
			z->sp++;
			z->th = LIRE(z->sp); ETAPE(3)
			z->sp++;
			A = z->th;
			F = z->tl;
			goto lecture;

		case F_JP_CC:
			if (condition(z, (z->op >> 3) & 7))
			{
				z->tl = LIRE_ARGUMENT(); ETAPE(3)
				z->pc++;
				z->th = LIRE_ARGUMENT(); ETAPE(3)
				z->pc++;
				z->pc = T16;
				z->wz = z->pc;
			}
			else
			{
				z->tl = LIRE_ARGUMENT(); ETAPE(3)
				z->pc++;
				z->th = LIRE_ARGUMENT(); ETAPE(3)
				z->pc++;
				z->wz = T16;
			}
			goto lecture;

		case F_JP:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->th = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->pc = T16;
			z->wz = z->pc;
			goto lecture;

		case F_CALL_CC:
			if (!condition(z, (z->op >> 3) & 7))
			{
				z->tl = LIRE_ARGUMENT(); ETAPE(3)
				z->pc++;
				z->th = LIRE_ARGUMENT(); ETAPE(3)
				z->pc++;
				z->wz = T16;
				goto lecture;
			}
			/* fall through */
		case F_CALL:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->th = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = T16;
			ETAPE(1)
			z->wz = z->ea;
			z->sp--;
			ECRIRE(z->sp, z->pc >> 8); ETAPE(3)
			z->sp--;
			ECRIRE(z->sp, z->pc); ETAPE(3)
			z->pc = z->ea;
			goto lecture;

		case F_PUSH:
			ETAPE(1)
			z->sp--;
			ECRIRE(z->sp, lire_rp(z, (z->op >> 4) & 3, z->xy) >> 8); ETAPE(3)
			z->sp--;
			ECRIRE(z->sp, lire_rp(z, (z->op >> 4) & 3, z->xy)); ETAPE(3)
			goto lecture;

		case F_PUSH_AF:
			ETAPE(1)
			z->sp--;
			ECRIRE(z->sp, A); ETAPE(3)
			z->sp--;
			ECRIRE(z->sp, F); ETAPE(3)
			goto lecture;

		case F_ALU_N:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			alu(z, (z->op >> 3) & 7, z->tl);
			goto lecture;

		case F_RST:
			ETAPE(1)
			z->sp--;
			ECRIRE(z->sp, z->pc >> 8); ETAPE(3)
			z->sp--;
			ECRIRE(z->sp, z->pc); ETAPE(3)
			z->pc = (uint16_t)(z->op & 0x38);
			z->wz = z->pc;
			goto lecture;

		case F_OUT_N_A:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->t2 = (uint16_t)(z->tl | (A << 8));
			z->tl = A;
			SORTIE(z->t2, z->tl); ETAPE(4)
			z->wz = (uint16_t)((A << 8) | ((z->t2 + 1) & 0xFF));
			goto lecture;

		case F_IN_A_N:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->t2 = (uint16_t)(z->tl | (A << 8));
			z->tl = ENTREE(z->t2); ETAPE(4)
			A = z->tl;
			z->wz = (uint16_t)(z->t2 + 1);
			goto lecture;

		case F_EXX:
		{
			uint8_t echange[6];
			memcpy(echange, z->r, 6);
			memcpy(z->r, z->prime, 6);
			memcpy(z->prime, echange, 6);
			goto lecture;
		}

		case F_EX_ISP_HL:
			z->tl = LIRE(z->sp); ETAPE(3)
			z->sp++;
			z->th = LIRE(z->sp); ETAPE(3)
			z->sp++;
			ETAPE(1)
			z->sp--;
			ECRIRE(z->sp, z->r[z->xy]); ETAPE(3)
			z->sp--;
			ECRIRE(z->sp, z->r[z->xy + 1]); ETAPE(3)
			poser_paire(z, z->xy, T16);
			ATTENDRE(2)
			z->wz = T16;
			goto lecture;

		case F_JP_HL:
			z->pc = paire(z, z->xy);
			goto lecture;

		case F_EX_DE_HL:
		{
			const uint16_t de = DE;
			poser_paire(z, Z80R_D, HL);
			poser_paire(z, Z80R_H, de);
			goto lecture;
		}

		case F_DI:
			z->iff1 = z->iff2 = 0;
			goto lecture;

		case F_EI:
			z->iff1 = z->iff2 = 1;
			z->apres_ei = 1;
			goto lecture;

		case F_LD_SP_HL:
			ATTENDRE(2)
			z->sp = paire(z, z->xy);
			goto lecture;

		/* ---- préfixe CB ---- */
		case F_CB_R:
			z->r[z->op & 7] = modifier(z, z->op, z->r[z->op & 7]);
			goto lecture;

		case F_CB_BIT_R:
			bit(z, (z->op >> 3) & 7, z->r[z->op & 7], z->r[z->op & 7]);
			goto lecture;

		case F_CB_IHL:
			z->tl = LIRE(HL); ETAPE(3)
			ETAPE(1)
			z->tl = modifier(z, z->op, z->tl);
			ECRIRE(HL, z->tl); ETAPE(3)
			goto lecture;

		case F_CB_BIT_IHL:
			z->tl = LIRE(HL); ETAPE(3)
			ETAPE(1)
			bit(z, (z->op >> 3) & 7, z->tl, (uint8_t)(z->wz >> 8));
			goto lecture;

		/* ---- préfixe ED (HL y est toujours HL, même après DD ou FD) ---- */
		case F_ED_RIEN:
			goto lecture;

		case F_IN_R_C:
			z->tl = ENTREE(BC); ETAPE(4)
			z->qt = 0;
			F = (uint8_t)((F & FC) | szyxp(z->tl));
			if (((z->op >> 3) & 7) != 6)
				z->r[(z->op >> 3) & 7] = z->tl;
			z->wz = (uint16_t)(BC + 1);
			goto lecture;

		case F_OUT_C_R:
			z->tl = ((z->op >> 3) & 7) == 6 ? 0 : z->r[(z->op >> 3) & 7];
			SORTIE(BC, z->tl); ETAPE(4)
			z->wz = (uint16_t)(BC + 1);
			goto lecture;

		case F_SBC_HL:
		case F_ADC_HL:
			ATTENDRE(7)
			adc_sbc_hl(z, lire_rp(z, (z->op >> 4) & 3, Z80R_H), !(z->op & 0x08));
			goto lecture;

		case F_LD_INN_RP:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->th = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = T16;
			z->tl = (uint8_t)lire_rp(z, (z->op >> 4) & 3, Z80R_H);
			z->th = (uint8_t)(lire_rp(z, (z->op >> 4) & 3, Z80R_H) >> 8);
			ECRIRE(z->ea, z->tl); ETAPE(3)
			ECRIRE(z->ea + 1, z->th); ETAPE(3)
			z->wz = (uint16_t)(z->ea + 1);
			goto lecture;

		case F_LD_RP_INN:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->th = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = T16;
			z->tl = LIRE(z->ea); ETAPE(3)
			z->th = LIRE(z->ea + 1); ETAPE(3)
			poser_rp(z, (z->op >> 4) & 3, Z80R_H, T16);
			z->wz = (uint16_t)(z->ea + 1);
			goto lecture;

		case F_NEG:
		{
			const uint8_t v = A;
			A = 0;
			alu(z, 2, v);
			goto lecture;
		}

		case F_RETN:
			z->tl = LIRE(z->sp); ETAPE(3)
			z->sp++;
			z->th = LIRE(z->sp); ETAPE(3)
			z->sp++;
			z->pc = T16;
			z->wz = z->pc;
			z->iff1 = z->iff2;
			goto lecture;

		case F_IM:
		{
			static const uint8_t MODE[8] = { 0, 0, 1, 2, 0, 0, 1, 2 };
			z->im = MODE[(z->op >> 3) & 7];
			goto lecture;
		}

		case F_LD_I_A:
			ETAPE(1)
			z->i = A;
			goto lecture;

		case F_LD_R_A:
			ETAPE(1)
			z->r_bas = A;
			z->r_haut = (uint8_t)(A & 0x80);
			goto lecture;

		case F_LD_A_I:
		case F_LD_A_R:
			ETAPE(1)
			A = (z->op & 0x08) ? (uint8_t)((z->r_bas & 0x7F) | z->r_haut) : z->i;
			z->qt = 0;
			F = (uint8_t)((F & FC) | szyx(A) | (z->iff2 ? FP : 0));
			goto lecture;

		case F_RRD:
		case F_RLD:
			z->tl = LIRE(HL); ETAPE(3)
			z->wz = (uint16_t)(HL + 1);
			ATTENDRE(4)
			z->th = z->tl;
			if (z->op & 0x08)
				z->tl = (uint8_t)((z->tl << 4) | (A & 0x0F));
			else
				z->tl = (uint8_t)((z->tl >> 4) | (A << 4));
			ECRIRE(HL, z->tl); ETAPE(3)
			if (z->op & 0x08)
				A = (uint8_t)((A & 0xF0) | (z->th >> 4));
			else
				A = (uint8_t)((A & 0xF0) | (z->th & 0x0F));
			z->qt = 0;
			F = (uint8_t)((F & FC) | szyxp(A));
			goto lecture;

		/* LDI LDD LDIR LDDR : bit 3 de l'opcode, vers le bas ; bit 4, répétition */
		case F_LDI:
			z->tl = LIRE(HL); ETAPE(3)
			ECRIRE(DE, z->tl); ETAPE(3)
			ATTENDRE(2)
			poser_paire(z, Z80R_H, HL + (z->op & 8 ? 0xFFFFu : 1u));
			poser_paire(z, Z80R_D, DE + (z->op & 8 ? 0xFFFFu : 1u));
			poser_paire(z, Z80R_B, BC - 1u);
			drapeaux_ldi(z);
			if ((z->op & 0x10) && BC != 0)
			{
				ATTENDRE(5)
				z->pc = (uint16_t)(z->pc - 2);
				z->wz = (uint16_t)(z->pc + 1);
				F = (uint8_t)((F & ~FYX) | ((z->pc >> 8) & FYX));
			}
			goto lecture;

		case F_CPI:
			z->tl = LIRE(HL); ETAPE(3)
			ATTENDRE(5)
			z->wz = (uint16_t)(z->wz + (z->op & 8 ? 0xFFFFu : 1u));
			poser_paire(z, Z80R_H, HL + (z->op & 8 ? 0xFFFFu : 1u));
			poser_paire(z, Z80R_B, BC - 1u);
			drapeaux_cpi(z);
			if ((z->op & 0x10) && BC != 0 && !(F & FZ))
			{
				ATTENDRE(5)
				z->pc = (uint16_t)(z->pc - 2);
				z->wz = (uint16_t)(z->pc + 1);
				F = (uint8_t)((F & ~FYX) | ((z->pc >> 8) & FYX));
			}
			goto lecture;

		case F_INI:
			ETAPE(1)
			z->tl = ENTREE(BC); ETAPE(4)
			z->wz = (uint16_t)(BC + (z->op & 8 ? 0xFFFFu : 1u));
			B--;
			ECRIRE(HL, z->tl); ETAPE(3)
			poser_paire(z, Z80R_H, HL + (z->op & 8 ? 0xFFFFu : 1u));
			drapeaux_es(z, (C + (z->op & 8 ? 0xFFu : 1u)) & 0xFFu);
			if ((z->op & 0x10) && B != 0)
			{
				ATTENDRE(5)
				z->pc = (uint16_t)(z->pc - 2);
				drapeaux_es_repete(z);
			}
			goto lecture;

		case F_OUTI:
			ETAPE(1)
			z->tl = LIRE(HL); ETAPE(3)
			B--;
			z->wz = (uint16_t)(BC + (z->op & 8 ? 0xFFFFu : 1u));
			SORTIE(BC, z->tl); ETAPE(4)
			poser_paire(z, Z80R_H, HL + (z->op & 8 ? 0xFFFFu : 1u));
			drapeaux_es(z, L);
			if ((z->op & 0x10) && B != 0)
			{
				ATTENDRE(5)
				z->pc = (uint16_t)(z->pc - 2);
				drapeaux_es_repete(z);
			}
			goto lecture;

		/* ---- préfixes DD et FD : formes (IX+d), (IY+d) ---- */
		case F_INC_IXY:
		case F_DEC_IXY:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = (uint16_t)(paire(z, z->xy) + signe8(z->tl));
			z->wz = z->ea;
			ATTENDRE(5)
			z->tl = LIRE(z->ea); ETAPE(3)
			ETAPE(1)
			if (z->op & 1)
				dec8(z, &z->tl);
			else
				inc8(z, &z->tl);
			ECRIRE(z->ea, z->tl); ETAPE(3)
			goto lecture;

		case F_LD_IXY_N:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = (uint16_t)(paire(z, z->xy) + signe8(z->tl));
			z->wz = z->ea;
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			ATTENDRE(2)
			ECRIRE(z->ea, z->tl); ETAPE(3)
			goto lecture;

		case F_LD_R_IXY:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = (uint16_t)(paire(z, z->xy) + signe8(z->tl));
			z->wz = z->ea;
			ATTENDRE(5)
			z->tl = LIRE(z->ea); ETAPE(3)
			z->r[(z->op >> 3) & 7] = z->tl;
			goto lecture;

		case F_LD_IXY_R:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = (uint16_t)(paire(z, z->xy) + signe8(z->tl));
			z->wz = z->ea;
			ATTENDRE(5)
			z->tl = z->r[z->op & 7];
			ECRIRE(z->ea, z->tl); ETAPE(3)
			goto lecture;

		case F_ALU_IXY:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = (uint16_t)(paire(z, z->xy) + signe8(z->tl));
			z->wz = z->ea;
			ATTENDRE(5)
			z->tl = LIRE(z->ea); ETAPE(3)
			alu(z, (z->op >> 3) & 7, z->tl);
			goto lecture;

		case F_PREFIXE_XYCB:
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			z->ea = (uint16_t)(paire(z, z->xy) + signe8(z->tl));
			z->wz = z->ea;
			z->tl = LIRE_ARGUMENT(); ETAPE(3)
			z->pc++;
			ATTENDRE(2)
			z->op = z->tl;
			z->point = (z->op >> 6) == 1 ? F_XYCB_BIT : F_XYCB;
			continue;

		/* ---- préfixes DDCB et FDCB ---- */
		case F_XYCB_BIT:
			z->tl = LIRE(z->ea); ETAPE(3)
			ETAPE(1)
			bit(z, (z->op >> 3) & 7, z->tl, (uint8_t)(z->ea >> 8));
			goto lecture;

		case F_XYCB:
			z->tl = LIRE(z->ea); ETAPE(3)
			ETAPE(1)
			z->tl = modifier(z, z->op, z->tl);
			if ((z->op & 7) != 6)
				z->r[z->op & 7] = z->tl;
			ECRIRE(z->ea, z->tl); ETAPE(3)
			goto lecture;

		default:
			/* point inconnu : impossible, sauf mémoire écrasée ; on repart d'une instruction */
			z->point = F_LECTURE;
			continue;
		}
	}
}

/* ---- l'interface ---- */

void z80_initialiser(z80 *z, const z80_bus *bus)
{
	preparer_tables();
	memset(z, 0, sizeof(*z));
	z->bus = *bus;
	z->r[Z80R_F] = FZ;              /* set_f(0) puis Z levé */
	z->r[Z80R_IXH] = z->r[Z80R_IXL] = 0xFF;
	z->r[Z80R_IYH] = z->r[Z80R_IYL] = 0xFF;
	z->carte = CARTE_R[0];
	z->xy = Z80R_H;
	z80_reinitialiser(z);
}

void z80_reinitialiser(z80 *z)
{
	z->halte = 0;
	z->point = F_LECTURE;
	z->pc = 0;
	z->wz = 0;
	z->i = 0;
	z->r_bas = 0;
	z->r_haut = 0;
	z->iff1 = z->iff2 = 0;
	z->nmi_attente = 0;
	z->apres_ei = 0;
}

int32_t z80_executer(z80 *z, int32_t cycles)
{
	z->demandes = cycles;
	z->voles = 0;
	z->icount = cycles;
	z->en_tranche = 1;
	executer(z);
	z->en_tranche = 0;
	return cycles - z->icount - z->voles;
}

int32_t z80_cycles_faits(const z80 *z)
{
	return z->demandes - z->icount;
}

void z80_abandonner(z80 *z)
{
	if (z->en_tranche && z->icount > 0)
	{
		z->voles += z->icount;
		z->demandes -= z->icount;
		z->icount = 0;
	}
}

void z80_ligne_irq(z80 *z, int etat)
{
	z->ligne_irq = (uint8_t)(etat != 0);
}

void z80_ligne_nmi(z80 *z, int etat)
{
	if (!z->ligne_nmi && etat)
		z->nmi_attente = 1;
	z->ligne_nmi = (uint8_t)(etat != 0);
}

void z80_refaire_pointeurs(z80 *z)
{
	z->carte = CARTE_R[z->xy == Z80R_IXH ? 1 : z->xy == Z80R_IYH ? 2 : 0];
}

uint16_t z80_paire(const z80 *z, int haut)
{
	if (haut == Z80R_A)
		return (uint16_t)((z->r[Z80R_A] << 8) | z->r[Z80R_F]);
	return paire(z, haut);
}

uint8_t z80_registre_r(const z80 *z)
{
	return (uint8_t)((z->r_bas & 0x7F) | z->r_haut);
}
