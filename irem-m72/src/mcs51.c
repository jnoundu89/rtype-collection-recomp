/*
 * irem-m72 : un Intel 8751 en C99, comme le cœur MCS-51 de MAME 0.289. Voir include/irem/mcs51.h.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Ce que MAME fait, et que ce cœur refait exprès (un vrai 8751 ferait parfois autrement) :
 * - une instruction s'exécute d'un bloc, puis ses cycles sont brûlés un par un : à chaque cycle, le minuteur 0, le
 *   minuteur 1 et le port série avancent d'un pas ;
 * - une interruption peut être prise juste après RETI ou après une écriture de IE ou IP (le vrai 8051 attend une
 *   instruction de plus) ; prise, elle coûte 2 cycles de plus que la première instruction du gestionnaire ;
 * - quand INT0 (ou INT1) est prise juste après « JB P3.2,rel » (ou P3.3), le retour se fait après le JB, même si le
 *   saut était pris (correctif de MAME contre la latence de la scrutation) ;
 * - IE0 et IE1 ne sont effacés à la prise que si l'interruption est sur front (IT0, IT1) ; sur niveau, ils suivent
 *   la ligne ;
 * - le bit GATE d'un minuteur regarde IE0 ou IE1 (le drapeau), pas la broche ;
 * - en mode 0 (13 bits), les 3 bits hauts de TL0 et TL1 sont remis à zéro à chaque pas ;
 * - OV de MUL AB est le bit 8 du produit (pas « produit > 255 ») ;
 * - DIV AB par 0 met OV et laisse A et B ;
 * - OV de SUBB compare A et (opérande + retenue) pris sur 8 bits signés : 0x7F + 1 y devient -128 ;
 * - DA A met CY si le résultat déborde, ne l'efface jamais ;
 * - POP SP écrit SP puis le décrémente ; PUSH SP empile SP déjà incrémenté ;
 * - MOVC et JMP @A+DPTR font leur somme sur 16 bits, sans retenue au-delà ;
 * - le bit de parité de PSW suit A à chaque écriture de A ; une écriture de PSW ne le change pas ;
 * - les registres spéciaux absents du 8751 lisent 0 et ignorent l'écriture ; la RAM interne au-delà de 0x7F aussi
 *   (lectures et écritures indirectes, pile) ;
 * - lire un port rend « verrou & broches » (& les lignes INT0 et INT1 actives pour P3), sauf pendant une instruction
 *   lecture-modification-écriture (INC, DEC, DJNZ, ANL, ORL, XRL sur un octet direct, JBC, CPL, CLR, SETB et MOV
 *   sur un bit), qui lit le verrou ;
 * - le port série suit le modèle de MAME : horloge par le minuteur 1 (modes 1 et 3) ou par les cycles (mode 2), le
 *   mode 0 en émission seulement ; la réception lit la broche P3.0 directement.
 */
#include "irem/mcs51.h"

#include <string.h>

enum { RS_REPOS, RS_FRONT_DEBUT, RS_DEBUT, RS_D0, RS_D1, RS_D2, RS_D3, RS_D4, RS_D5, RS_D6, RS_D7, RS_D8, RS_FIN };

/* Les bits des registres spéciaux */
#define PSW_CY 0x80u
#define PSW_AC 0x40u
#define PSW_OV 0x04u
#define TCON_TF1 0x80u
#define TCON_TR1 0x40u
#define TCON_TF0 0x20u
#define TCON_TR0 0x10u
#define TCON_IE1 0x08u
#define TCON_IT1 0x04u
#define TCON_IE0 0x02u
#define TCON_IT0 0x01u
#define SCON_SM2 0x20u
#define SCON_REN 0x10u
#define SCON_TB8 0x08u
#define SCON_RB8 0x04u
#define SCON_TI 0x02u
#define SCON_RI 0x01u
#define PCON_SMOD 0x80u

/* Les cycles machine de chaque opcode, d'après le manuel d'Intel : 4 pour MUL et DIV, 2 pour les sauts, appels et
 * retours, MOVC, MOVX, PUSH, POP, les opérations sur DPTR et sur C avec un bit (sauf MOV C,bit), les transferts
 * vers ou depuis un octet direct qui lisent un autre octet que A, et les écritures d'une constante dans un octet
 * direct ; 1 sinon. */
static unsigned char CYCLES[256];

static int cycles_de(int op)
{
	const int bas = op & 0x0F, haut = op >> 4;
	if (op == 0x84 || op == 0xA4)
		return 4;
	if (bas == 0x01)
		return 2;                                         /* AJMP, ACALL */
	switch (op)
	{
	case 0x02: case 0x12: case 0x10: case 0x20: case 0x30: case 0x22: case 0x32:
	case 0x40: case 0x50: case 0x60: case 0x70: case 0x80: case 0x73: case 0x83: case 0x93:
	case 0x90: case 0xA3: case 0x43: case 0x53: case 0x63: case 0x75: case 0x72: case 0xA0:
	case 0x82: case 0xB0: case 0x92: case 0xC0: case 0xD0: case 0xD5:
	case 0xE0: case 0xE2: case 0xE3: case 0xF0: case 0xF2: case 0xF3:
		return 2;
	default:
		break;
	}
	if (haut == 0x8 && bas >= 0x5)
		return 2;                                         /* MOV dir,dir ; MOV dir,@Ri ; MOV dir,Rn */
	if (haut == 0xA && bas >= 0x6)
		return 2;                                         /* MOV @Ri,dir ; MOV Rn,dir */
	if (haut == 0xB && bas >= 0x4)
		return 2;                                         /* CJNE */
	if (haut == 0xD && bas >= 0x8)
		return 2;                                         /* DJNZ Rn */
	return 1;
}

static int parite(uint8_t v)
{
	v ^= (uint8_t)(v >> 4);
	v ^= (uint8_t)(v >> 2);
	v ^= (uint8_t)(v >> 1);
	return v & 1;
}

/* ---- le bus ---- */

static uint8_t programme(mcs51 *m, unsigned adresse)
{
	return m->bus.lire_programme(m->bus.contexte, (uint16_t)adresse);
}

static uint8_t argument(mcs51 *m)
{
	const uint8_t v = programme(m, m->pc);
	m->pc = (uint16_t)(m->pc + 1);
	return v;
}

static void sortie_port(mcs51 *m, int port, uint8_t valeur)
{
	m->bus.ecrire_port(m->bus.contexte, port, valeur);
}

static uint8_t broches(mcs51 *m, int port)
{
	return m->bus.lire_port(m->bus.contexte, port);
}

/* ---- registres ---- */

static void a_ecrire(mcs51 *m, uint8_t v)
{
	m->a = v;
	m->psw = (uint8_t)((m->psw & 0xFE) | parite(v));
}

static void psw_bit(mcs51 *m, unsigned bit, int etat)
{
	if (etat)
		m->psw = (uint8_t)(m->psw | bit);
	else
		m->psw = (uint8_t)(m->psw & ~bit);
}

static uint8_t *rn(mcs51 *m, int n)
{
	return &m->ram[(unsigned)n | (m->psw & 0x18u)];
}

static uint8_t interne_lire(const mcs51 *m, uint8_t adresse)
{
	return adresse < 0x80 ? m->ram[adresse] : 0;
}

static void interne_ecrire(mcs51 *m, uint8_t adresse, uint8_t v)
{
	if (adresse < 0x80)
		m->ram[adresse] = v;
}

/* Lecture d'un port : le verrou pendant une lecture-modification-écriture, sinon verrou & broches */
static uint8_t port_lire(mcs51 *m, int n)
{
	uint8_t v;
	if (m->lecture_ecriture)
		return m->p[n];
	v = (uint8_t)(m->p[n] & broches(m, n));
	if (n == 3)
	{
		if (m->lignes & (1u << MCS51_LIGNE_INT0))
			v &= (uint8_t)~0x04u;
		if (m->lignes & (1u << MCS51_LIGNE_INT1))
			v &= (uint8_t)~0x08u;
	}
	return v;
}

static void port_ecrire(mcs51 *m, int n, uint8_t v)
{
	m->p[n] = v;
	if (n == 3 && !m->uart.txd)
		v &= (uint8_t)~0x02u;            /* P3.1 sort aussi TxD */
	sortie_port(m, n, v);
}

static uint8_t special_lire(mcs51 *m, uint8_t adresse)
{
	switch (adresse)
	{
	case 0x80: return port_lire(m, 0);
	case 0x81: return m->sp;
	case 0x82: return (uint8_t)m->dptr;
	case 0x83: return (uint8_t)(m->dptr >> 8);
	case 0x87: return m->pcon;
	case 0x88: return m->tcon;
	case 0x89: return m->tmod;
	case 0x8A: return m->tl0;
	case 0x8B: return m->tl1;
	case 0x8C: return m->th0;
	case 0x8D: return m->th1;
	case 0x90: return port_lire(m, 1);
	case 0x98: return m->scon;
	case 0x99: return m->sbuf;
	case 0xA0: return port_lire(m, 2);
	case 0xA8: return m->ie;
	case 0xB0: return port_lire(m, 3);
	case 0xB8: return m->ip;
	case 0xD0: return m->psw;
	case 0xE0: return m->a;
	case 0xF0: return m->b;
	default: return 0;
	}
}

static void special_ecrire(mcs51 *m, uint8_t adresse, uint8_t v)
{
	switch (adresse)
	{
	case 0x80: port_ecrire(m, 0, v); break;
	case 0x81: m->sp = v; break;
	case 0x82: m->dptr = (uint16_t)((m->dptr & 0xFF00u) | v); break;
	case 0x83: m->dptr = (uint16_t)((m->dptr & 0x00FFu) | ((unsigned)v << 8)); break;
	case 0x87: m->pcon = v; break;
	case 0x88: m->tcon = v; break;
	case 0x89: m->tmod = v; break;
	case 0x8A: m->tl0 = v; break;
	case 0x8B: m->tl1 = v; break;
	case 0x8C: m->th0 = v; break;
	case 0x8D: m->th1 = v; break;
	case 0x90: port_ecrire(m, 1, v); break;
	case 0x98:
		if (!(m->scon & SCON_REN) && (v & SCON_REN))
			m->uart.bit_reception = RS_REPOS;          /* la réception démarre */
		m->scon = v;
		break;
	case 0x99:
		m->sbuf = v;
		m->uart.donnee_sortie = v;
		m->uart.bit_emission = RS_DEBUT;
		break;
	case 0xA0: port_ecrire(m, 2, v); break;
	case 0xA8: m->ie = v; break;
	case 0xB0: port_ecrire(m, 3, v); break;
	case 0xB8: m->ip = v; break;
	case 0xD0: m->psw = (uint8_t)((m->psw & 0x01u) | (v & 0xFEu)); break;
	case 0xE0: a_ecrire(m, v); break;
	case 0xF0: m->b = v; break;
	default: break;
	}
}

static uint8_t direct_lire(mcs51 *m, uint8_t adresse)
{
	return adresse < 0x80 ? m->ram[adresse] : special_lire(m, adresse);
}

static void direct_ecrire(mcs51 *m, uint8_t adresse, uint8_t v)
{
	if (adresse < 0x80)
		m->ram[adresse] = v;
	else
		special_ecrire(m, adresse, v);
}

/* Les bits : 0x00-0x7F dans les octets 0x20-0x2F, 0x80-0xFF dans les registres spéciaux d'adresse multiple de 8 */
static int bit_lire(mcs51 *m, uint8_t b)
{
	m->dernier_bit = b;
	if (b < 0x80)
		return (m->ram[0x20 + (b >> 3)] >> (b & 7)) & 1;
	return (special_lire(m, (uint8_t)(b & 0xF8)) >> (b & 7)) & 1;
}

static void bit_ecrire(mcs51 *m, uint8_t b, int v)
{
	const uint8_t masque = (uint8_t)(1u << (b & 7));
	if (b < 0x80)
	{
		uint8_t *o = &m->ram[0x20 + (b >> 3)];
		*o = (uint8_t)(v ? (*o | masque) : (*o & ~masque));
	}
	else
	{
		const uint8_t adresse = (uint8_t)(b & 0xF8);
		const uint8_t o = special_lire(m, adresse);
		special_ecrire(m, adresse, (uint8_t)(v ? (o | masque) : (o & ~masque)));
	}
}

static void empiler_pc(mcs51 *m)
{
	m->sp = (uint8_t)(m->sp + 1);
	interne_ecrire(m, m->sp, (uint8_t)m->pc);
	m->sp = (uint8_t)(m->sp + 1);
	interne_ecrire(m, m->sp, (uint8_t)(m->pc >> 8));
}

static void depiler_pc(mcs51 *m)
{
	unsigned haut, bas;
	haut = interne_lire(m, m->sp);
	m->sp = (uint8_t)(m->sp - 1);
	bas = interne_lire(m, m->sp);
	m->sp = (uint8_t)(m->sp - 1);
	m->pc = (uint16_t)((haut << 8) | bas);
}

static void saut_relatif(mcs51 *m, uint8_t rel)
{
	m->pc = (uint16_t)(m->pc + (rel >= 0x80 ? (int)rel - 0x100 : (int)rel));
}

/* L'adresse d'un MOVX : sur 8 bits (@R0, @R1), P2 donne l'octet haut */
static uint16_t externe_adresse8(const mcs51 *m, uint8_t bas)
{
	return (uint16_t)(bas | ((unsigned)m->p[2] << 8));
}

/* ---- arithmétique ---- */

static int signe8(int v)
{
	v &= 0xFF;
	return v >= 0x80 ? v - 0x100 : v;
}

static void addition(mcs51 *m, uint8_t v, int retenue)
{
	const unsigned somme = (unsigned)m->a + v + (unsigned)retenue;
	const int signee = signe8(m->a) + signe8(v) + retenue;
	psw_bit(m, PSW_CY, (somme >> 8) & 1);
	psw_bit(m, PSW_AC, (((m->a & 0x0Fu) + (v & 0x0Fu) + (unsigned)retenue) >> 4) & 1);
	psw_bit(m, PSW_OV, signee < -128 || signee > 127);
	a_ecrire(m, (uint8_t)somme);
}

static void soustraction(mcs51 *m, uint8_t v)
{
	const int retenue = (m->psw & PSW_CY) ? 1 : 0;
	const unsigned difference = (unsigned)((int)m->a - ((int)v + retenue)) & 0xFFFFu;
	const unsigned quartets = (unsigned)((int)(m->a & 0x0F) - ((int)(v & 0x0F) + retenue)) & 0xFFFFu;
	const int signee = signe8(m->a) - signe8(v + retenue);
	psw_bit(m, PSW_CY, (difference >> 8) & 1);
	psw_bit(m, PSW_AC, (quartets >> 4) & 1);
	psw_bit(m, PSW_OV, signee < -128 || signee > 127);
	a_ecrire(m, (uint8_t)difference);
}

/* ---- minuteurs et port série (un pas par cycle machine) ---- */

static void emettre(mcs51 *m, int etat)
{
	if (m->uart.txd != etat)
	{
		m->uart.txd = (uint8_t)etat;
		if (m->p[3] & 0x02)
			sortie_port(m, 3, etat ? m->p[3] : (uint8_t)(m->p[3] & ~0x02u));
	}
}

static void serie(mcs51 *m, int source)
{
	mcs51_uart *u = &m->uart;
	const int mode = ((m->scon >> 7) & 1) << 1 | ((m->scon >> 6) & 1);

	if (source == 1)
		u->smod_div = (m->pcon & PCON_SMOD) ? 0 : ((u->smod_div + 1) & 1);

	switch (mode)
	{
	case 0:
		/* registre à décalage, à la fréquence des cycles : émission seulement */
		if (source == 0)
		{
			switch (u->bit_emission)
			{
			case RS_DEBUT:
				m->p[3] |= 0x03;
				sortie_port(m, 3, m->p[3]);
				u->bit_emission = RS_D0;
				break;
			case RS_D0: case RS_D1: case RS_D2: case RS_D3: case RS_D4: case RS_D5: case RS_D6: case RS_D7:
				m->p[3] &= (uint8_t)~0x03u;
				if ((u->donnee_sortie >> (u->bit_emission - RS_D0)) & 1)
					m->p[3] |= 0x01;
				sortie_port(m, 3, m->p[3]);
				if (u->bit_emission == RS_D7)
				{
					m->scon |= SCON_TI;
					u->bit_emission = RS_FIN;
				}
				else
					u->bit_emission++;
				break;
			case RS_FIN:
				m->p[3] |= 0x03;
				sortie_port(m, 3, m->p[3]);
				u->bit_emission = RS_REPOS;
				break;
			default:
				break;
			}
		}
		return;
	case 1:
	case 3:
		if (source == 1)
		{
			u->horloge_emission += !u->smod_div;
			u->horloge_reception += !u->smod_div;
		}
		break;
	default:
		if (source == 0)
		{
			const int pas = (m->pcon & PCON_SMOD) ? 6 : 3;
			u->horloge_reception += pas;
			u->horloge_emission += pas;
		}
		break;
	}

	if (u->horloge_emission >= 16)
	{
		u->horloge_emission &= 0x0F;
		switch (u->bit_emission)
		{
		case RS_REPOS:
			emettre(m, 1);
			break;
		case RS_DEBUT:
			emettre(m, 0);
			u->bit_emission = RS_D0;
			break;
		case RS_D0: case RS_D1: case RS_D2: case RS_D3: case RS_D4: case RS_D5: case RS_D6: case RS_D7:
			emettre(m, (u->donnee_sortie >> (u->bit_emission - RS_D0)) & 1);
			if (mode == 1 && u->bit_emission == RS_D7)
				u->bit_emission = RS_FIN;
			else
				u->bit_emission++;
			break;
		case RS_D8:
			emettre(m, (m->scon & SCON_TB8) ? 1 : 0);
			u->bit_emission = RS_FIN;
			break;
		case RS_FIN:
			emettre(m, 1);
			m->scon |= SCON_TI;
			u->bit_emission = RS_REPOS;
			break;
		default:
			break;
		}
	}

	if (u->horloge_reception >= 16 || u->bit_reception < RS_DEBUT)
	{
		u->horloge_reception &= 0x0F;
		if (m->scon & SCON_REN)
		{
			const int d = broches(m, 3) & 1;
			switch (u->bit_reception)
			{
			case RS_REPOS:
				if (d)
					u->bit_reception = RS_FRONT_DEBUT;
				break;
			case RS_FRONT_DEBUT:
				if (!d)
				{
					u->bit_reception = RS_DEBUT;
					u->horloge_reception = 8;
				}
				break;
			case RS_DEBUT:
				if (!d)
				{
					u->donnee_entree = 0;
					u->bit_reception = RS_D0;
				}
				else
					u->bit_reception = RS_FRONT_DEBUT;
				break;
			case RS_D0: case RS_D1: case RS_D2: case RS_D3: case RS_D4: case RS_D5: case RS_D6: case RS_D7:
				if (d)
					u->donnee_entree |= (uint8_t)(1u << (u->bit_reception - RS_D0));
				if (mode == 1 && u->bit_reception == RS_D7)
					u->bit_reception = RS_FIN;
				else
					u->bit_reception++;
				break;
			case RS_D8:
				u->rb8 = (uint8_t)d;
				u->bit_reception = RS_FIN;
				break;
			case RS_FIN:
				if (!(m->scon & SCON_RI))
				{
					if (mode == 1)
					{
						m->sbuf = u->donnee_entree;
						if (!(m->scon & SCON_SM2))
						{
							m->scon = (uint8_t)(d ? (m->scon | SCON_RB8) : (m->scon & ~SCON_RB8));
							m->scon |= SCON_RI;
						}
						else if (d)
							m->scon |= SCON_RI;
					}
					else if (mode == 2 || mode == 3)
					{
						m->sbuf = u->donnee_entree;
						m->scon = (uint8_t)(u->rb8 ? (m->scon | SCON_RB8) : (m->scon & ~SCON_RB8));
						if (!(m->scon & SCON_SM2) || (m->scon & SCON_RB8))
							m->scon |= SCON_RI;
					}
				}
				u->bit_reception = d ? RS_FRONT_DEBUT : RS_REPOS;
				break;
			default:
				break;
			}
		}
	}
}

/* Un pas de comptage en mode 0, 1 ou 2 ; rend 1 au débordement */
static int compter(int mode, uint8_t *tl, uint8_t *th, unsigned delta)
{
	unsigned n;
	switch (mode)
	{
	case 0:
		n = (((unsigned)*th << 5) | (*tl & 0x1Fu)) + delta;
		*th = (uint8_t)(n >> 5);
		*tl = (uint8_t)(n & 0x1F);
		return (n & ~0x1FFFu) != 0;
	case 1:
		n = (((unsigned)*th << 8) | *tl) + delta;
		*th = (uint8_t)(n >> 8);
		*tl = (uint8_t)n;
		return (n & ~0xFFFFu) != 0;
	case 2:
		n = (unsigned)*tl + delta;
		if (n & ~0xFFu)
		{
			n += *th;
			*tl = (uint8_t)n;
			return 1;
		}
		*tl = (uint8_t)n;
		return 0;
	default:
		return 0;
	}
}

static void minuteur0(mcs51 *m)
{
	const int mode = m->tmod & 3;
	if (m->tcon & TCON_TR0)
	{
		unsigned delta = (m->tmod & 0x04) ? (unsigned)m->compte_t0 : 1u;
		m->compte_t0 = 0;
		if ((m->tmod & 0x08) && !(m->tcon & TCON_IE0))
			delta = 0;
		if (mode == 3)
		{
			const unsigned n = (unsigned)m->tl0 + delta;
			if (n & ~0xFFu)
				m->tcon |= TCON_TF0;
			m->tl0 = (uint8_t)n;
		}
		else if (compter(mode, &m->tl0, &m->th0, delta))
			m->tcon |= TCON_TF0;
	}
	if ((m->tcon & TCON_TR1) && mode == 3)
	{
		/* la seconde moitié de 8 bits du minuteur 0, en mode 3, prend TR1 et TF1 */
		const unsigned n = (unsigned)m->th0 + 1u;
		if (n & ~0xFFu)
			m->tcon |= TCON_TF1;
		m->th0 = (uint8_t)n;
	}
}

static void minuteur1(mcs51 *m)
{
	const int mode = (m->tmod >> 4) & 3;
	if ((m->tmod & 3) != 3)
	{
		if (m->tcon & TCON_TR1)
		{
			unsigned delta = (m->tmod & 0x40) ? (unsigned)m->compte_t1 : 1u;
			m->compte_t1 = 0;
			if ((m->tmod & 0x80) && !(m->tcon & TCON_IE1))
				delta = 0;
			if (compter(mode, &m->tl1, &m->th1, delta))
			{
				m->tcon |= TCON_TF1;
				serie(m, 1);
			}
		}
	}
	else
	{
		/* le minuteur 0 en mode 3 a pris TR1 et TF1 : le minuteur 1 compte toujours, sans interruption, pour le port
		 * série seulement */
		m->compte_t1 = 0;
		if (compter(mode, &m->tl1, &m->th1, 1u))
			serie(m, 1);
	}
}

static void bruler(mcs51 *m, int cycles)
{
	while (cycles-- > 0)
	{
		m->icount--;
		minuteur0(m);
		minuteur1(m);
		serie(m, 0);
	}
}

/* ---- interruptions ---- */

static void fin_interruption(mcs51 *m)
{
	if (m->prio_courante >= 0)
		m->irq_actives = (uint8_t)(m->irq_actives & ~(1u << m->prio_courante));
	if (m->irq_actives & 4)
		m->prio_courante = 2;
	else if (m->irq_actives & 2)
		m->prio_courante = 1;
	else if (m->irq_actives & 1)
		m->prio_courante = 0;
	else
		m->prio_courante = -1;
}

static void interruptions(mcs51 *m)
{
	unsigned demandes = ((m->tcon & TCON_IE0) ? 0x01u : 0) | ((m->tcon & TCON_TF0) ? 0x02u : 0) |
		((m->tcon & TCON_IE1) ? 0x04u : 0) | ((m->tcon & TCON_TF1) ? 0x08u : 0) |
		((m->scon & (SCON_RI | SCON_TI)) ? 0x10u : 0);
	int priorite = -1, i;
	unsigned vecteur = 0;

	demandes &= (m->ie & 0x80) ? m->ie : 0u;
	if (!demandes)
		return;
	for (i = 0; i < 5; i++)
		if ((demandes >> i) & 1)
		{
			const int p = (m->ip >> i) & 1;
			if (p > priorite)
			{
				priorite = p;
				vecteur = ((unsigned)i << 3) | 3u;
			}
		}
	if (m->irq_actives && priorite <= m->prio_courante)
		return;

	if (vecteur == 0x03 || vecteur == 0x13)
	{
		const int ligne = vecteur == 0x03 ? 0 : 1;
		if (m->dernier_op == 0x20 && m->dernier_bit == (ligne ? 0xB3 : 0xB2))
			m->pc = (uint16_t)(m->ppc + 3);
		if (m->bus.acquitter)
			m->bus.acquitter(m->bus.contexte, ligne);
	}
	empiler_pc(m);
	m->pc = (uint16_t)vecteur;
	m->cycles_instruction += 2;
	m->prio_courante = priorite;
	m->irq_actives = (uint8_t)(m->irq_actives | (1u << priorite));

	switch (vecteur)
	{
	case 0x03:
		if (m->tcon & TCON_IT0)
			m->tcon &= (uint8_t)~TCON_IE0;
		break;
	case 0x0B:
		m->tcon &= (uint8_t)~TCON_TF0;
		break;
	case 0x13:
		if (m->tcon & TCON_IT1)
			m->tcon &= (uint8_t)~TCON_IE1;
		break;
	case 0x1B:
		m->tcon &= (uint8_t)~TCON_TF1;
		break;
	default:
		break;
	}
}

/* ---- les instructions ---- */

static void logique_a(mcs51 *m, int famille, uint8_t v)
{
	switch (famille)
	{
	case 0x4: a_ecrire(m, (uint8_t)(m->a | v)); break;
	case 0x5: a_ecrire(m, (uint8_t)(m->a & v)); break;
	default: a_ecrire(m, (uint8_t)(m->a ^ v)); break;
	}
}

static uint8_t logique(int famille, uint8_t x, uint8_t v)
{
	switch (famille)
	{
	case 0x4: return (uint8_t)(x | v);
	case 0x5: return (uint8_t)(x & v);
	default: return (uint8_t)(x ^ v);
	}
}

/* La valeur de la source d'une opération sur A : 4 #data, 5 direct, 6-7 @Ri, 8-F Rn (après l'opcode) */
static uint8_t source_a(mcs51 *m, int bas)
{
	if (bas == 4)
		return argument(m);
	if (bas == 5)
		return direct_lire(m, argument(m));
	if (bas == 6 || bas == 7)
		return interne_lire(m, *rn(m, bas & 1));
	return *rn(m, bas & 7);
}

static void comparer_sauter(mcs51 *m, uint8_t x, uint8_t y, uint8_t rel)
{
	if (x != y)
		saut_relatif(m, rel);
	psw_bit(m, PSW_CY, x < y);
}

static void executer_op(mcs51 *m, uint8_t op)
{
	const int haut = op >> 4, bas = op & 0x0F;
	uint8_t x, y, z;

	m->dernier_op = op;

	if (bas == 0x01)
	{
		/* AJMP et ACALL : 11 bits dans la page de 2 Ko de l'instruction suivante */
		x = argument(m);
		if (haut & 1)
			empiler_pc(m);
		m->pc = (uint16_t)((m->pc & 0xF800u) | ((unsigned)(op & 0xE0) << 3) | x);
		return;
	}

	/* Les familles régulières (colonnes 4 à F) */
	if (bas >= 4)
	{
		switch (haut)
		{
		case 0x0:   /* INC */
		case 0x1:   /* DEC */
		{
			const int pas = haut == 0 ? 1 : -1;
			if (bas == 4)
				a_ecrire(m, (uint8_t)(m->a + pas));
			else if (bas == 5)
			{
				m->lecture_ecriture = 1;
				x = argument(m);
				direct_ecrire(m, x, (uint8_t)(direct_lire(m, x) + pas));
				m->lecture_ecriture = 0;
			}
			else if (bas < 8)
			{
				y = *rn(m, bas & 1);
				interne_ecrire(m, y, (uint8_t)(interne_lire(m, y) + pas));
			}
			else
				*rn(m, bas & 7) = (uint8_t)(*rn(m, bas & 7) + pas);
			return;
		}
		case 0x2:   /* ADD */
			addition(m, source_a(m, bas), 0);
			return;
		case 0x3:   /* ADDC */
		{
			const int c = (m->psw & PSW_CY) ? 1 : 0;
			addition(m, source_a(m, bas), c);
			return;
		}
		case 0x4: case 0x5: case 0x6:   /* ORL, ANL, XRL avec A */
			logique_a(m, haut, source_a(m, bas));
			return;
		case 0x7:   /* MOV x,#data (et 74 MOV A,#data) */
			if (bas == 4)
				a_ecrire(m, argument(m));
			else if (bas == 5)
			{
				x = argument(m);
				y = argument(m);
				direct_ecrire(m, x, y);
			}
			else if (bas < 8)
			{
				y = argument(m);
				interne_ecrire(m, *rn(m, bas & 1), y);
			}
			else
				*rn(m, bas & 7) = argument(m);
			return;
		case 0x8:   /* 84 DIV ; 85 MOV dir,dir ; MOV dir,@Ri ; MOV dir,Rn */
			if (bas == 4)
			{
				if (m->b == 0)
					psw_bit(m, PSW_OV, 1);
				else
				{
					const uint8_t q = (uint8_t)(m->a / m->b), r = (uint8_t)(m->a % m->b);
					a_ecrire(m, q);
					m->b = r;
					psw_bit(m, PSW_OV, 0);
				}
				psw_bit(m, PSW_CY, 0);
			}
			else if (bas == 5)
			{
				x = argument(m);   /* la source d'abord */
				y = argument(m);
				direct_ecrire(m, y, direct_lire(m, x));
			}
			else if (bas < 8)
			{
				x = argument(m);
				direct_ecrire(m, x, interne_lire(m, *rn(m, bas & 1)));
			}
			else
			{
				x = argument(m);
				direct_ecrire(m, x, *rn(m, bas & 7));
			}
			return;
		case 0x9:   /* SUBB */
			soustraction(m, source_a(m, bas));
			return;
		case 0xA:   /* A4 MUL ; A5 réservé ; MOV @Ri,dir ; MOV Rn,dir */
			if (bas == 4)
			{
				const unsigned p = (unsigned)m->a * m->b;
				m->b = (uint8_t)(p >> 8);
				a_ecrire(m, (uint8_t)p);
				psw_bit(m, PSW_OV, (p >> 8) & 1);
				psw_bit(m, PSW_CY, 0);
			}
			else if (bas == 5)
			{
				/* rien */
			}
			else if (bas < 8)
			{
				x = argument(m);
				interne_ecrire(m, *rn(m, bas & 1), direct_lire(m, x));
			}
			else
			{
				x = argument(m);
				*rn(m, bas & 7) = direct_lire(m, x);
			}
			return;
		case 0xB:   /* CJNE */
			x = argument(m);
			y = argument(m);
			if (bas == 4)
				comparer_sauter(m, m->a, x, y);
			else if (bas == 5)
				comparer_sauter(m, m->a, direct_lire(m, x), y);
			else if (bas < 8)
				comparer_sauter(m, interne_lire(m, *rn(m, bas & 1)), x, y);
			else
				comparer_sauter(m, *rn(m, bas & 7), x, y);
			return;
		case 0xC:   /* C4 SWAP ; XCH */
			if (bas == 4)
				a_ecrire(m, (uint8_t)((m->a << 4) | (m->a >> 4)));
			else if (bas == 5)
			{
				x = argument(m);
				y = direct_lire(m, x);
				z = m->a;
				a_ecrire(m, y);
				direct_ecrire(m, x, z);
			}
			else if (bas < 8)
			{
				x = *rn(m, bas & 1);
				y = interne_lire(m, x);
				z = m->a;
				a_ecrire(m, y);
				interne_ecrire(m, *rn(m, bas & 1), z);
			}
			else
			{
				y = *rn(m, bas & 7);
				z = m->a;
				a_ecrire(m, y);
				*rn(m, bas & 7) = z;
			}
			return;
		case 0xD:   /* D4 DA ; D5 DJNZ dir ; XCHD ; DJNZ Rn */
			if (bas == 4)
			{
				unsigned v = m->a;
				if ((m->psw & PSW_AC) || (v & 0x0F) > 9)
					v += 0x06;
				if ((m->psw & PSW_CY) || (v & 0xF0) > 0x90 || (v & ~0xFFu))
					v += 0x60;
				a_ecrire(m, (uint8_t)v);
				if (v & ~0xFFu)
					m->psw |= PSW_CY;
			}
			else if (bas == 5)
			{
				m->lecture_ecriture = 1;
				x = argument(m);
				y = argument(m);
				z = (uint8_t)(direct_lire(m, x) - 1);
				direct_ecrire(m, x, z);
				if (z)
					saut_relatif(m, y);
				m->lecture_ecriture = 0;
			}
			else if (bas < 8)
			{
				z = m->a;
				y = interne_lire(m, *rn(m, bas & 1));
				a_ecrire(m, (uint8_t)((z & 0xF0) | (y & 0x0F)));
				interne_ecrire(m, *rn(m, bas & 1), (uint8_t)((y & 0xF0) | (z & 0x0F)));
			}
			else
			{
				y = argument(m);
				*rn(m, bas & 7) = (uint8_t)(*rn(m, bas & 7) - 1);
				if (*rn(m, bas & 7))
					saut_relatif(m, y);
			}
			return;
		case 0xE:   /* E4 CLR A ; MOV A,x */
			if (bas == 4)
				a_ecrire(m, 0);
			else if (bas == 5)
				a_ecrire(m, direct_lire(m, argument(m)));
			else if (bas < 8)
				a_ecrire(m, interne_lire(m, *rn(m, bas & 1)));
			else
				a_ecrire(m, *rn(m, bas & 7));
			return;
		default:    /* F4 CPL A ; MOV x,A */
			if (bas == 4)
				a_ecrire(m, (uint8_t)~m->a);
			else if (bas == 5)
				direct_ecrire(m, argument(m), m->a);
			else if (bas < 8)
				interne_ecrire(m, *rn(m, bas & 1), m->a);
			else
				*rn(m, bas & 7) = m->a;
			return;
		}
	}

	/* Les colonnes 0, 2 et 3 */
	switch (op)
	{
	case 0x00:   /* NOP */
		return;
	case 0x02:   /* LJMP */
		x = argument(m);
		y = argument(m);
		m->pc = (uint16_t)(((unsigned)x << 8) | y);
		return;
	case 0x12:   /* LCALL */
		x = argument(m);
		y = argument(m);
		empiler_pc(m);
		m->pc = (uint16_t)(((unsigned)x << 8) | y);
		return;
	case 0x03:   /* RR A */
		a_ecrire(m, (uint8_t)((m->a >> 1) | (m->a << 7)));
		return;
	case 0x13:   /* RRC A */
	{
		const int c = m->a & 1;
		a_ecrire(m, (uint8_t)((m->a >> 1) | ((m->psw & PSW_CY) ? 0x80 : 0)));
		psw_bit(m, PSW_CY, c);
		return;
	}
	case 0x23:   /* RL A */
		a_ecrire(m, (uint8_t)((m->a << 1) | (m->a >> 7)));
		return;
	case 0x33:   /* RLC A */
	{
		const int c = m->a >> 7;
		a_ecrire(m, (uint8_t)((m->a << 1) | ((m->psw & PSW_CY) ? 1 : 0)));
		psw_bit(m, PSW_CY, c);
		return;
	}
	case 0x10:   /* JBC */
		m->lecture_ecriture = 1;
		x = argument(m);
		y = argument(m);
		if (bit_lire(m, x))
		{
			saut_relatif(m, y);
			bit_ecrire(m, x, 0);
		}
		m->lecture_ecriture = 0;
		return;
	case 0x20:   /* JB */
	case 0x30:   /* JNB */
		x = argument(m);
		y = argument(m);
		if (bit_lire(m, x) == (op == 0x20))
			saut_relatif(m, y);
		return;
	case 0x40:   /* JC */
	case 0x50:   /* JNC */
		y = argument(m);
		if (((m->psw & PSW_CY) != 0) == (op == 0x40))
			saut_relatif(m, y);
		return;
	case 0x60:   /* JZ */
	case 0x70:   /* JNZ */
		y = argument(m);
		if ((m->a == 0) == (op == 0x60))
			saut_relatif(m, y);
		return;
	case 0x80:   /* SJMP */
		saut_relatif(m, argument(m));
		return;
	case 0x22:   /* RET */
		depiler_pc(m);
		return;
	case 0x32:   /* RETI */
		depiler_pc(m);
		fin_interruption(m);
		return;
	case 0x42: case 0x52: case 0x62:   /* ORL, ANL, XRL dir,A */
		m->lecture_ecriture = 1;
		x = argument(m);
		direct_ecrire(m, x, logique(haut, direct_lire(m, x), m->a));
		m->lecture_ecriture = 0;
		return;
	case 0x43: case 0x53: case 0x63:   /* ORL, ANL, XRL dir,#data */
		m->lecture_ecriture = 1;
		x = argument(m);
		y = argument(m);
		direct_ecrire(m, x, logique(haut, direct_lire(m, x), y));
		m->lecture_ecriture = 0;
		return;
	case 0x72:   /* ORL C,bit */
		x = argument(m);
		if (bit_lire(m, x))
			m->psw |= PSW_CY;
		return;
	case 0xA0:   /* ORL C,/bit */
		x = argument(m);
		if (!bit_lire(m, x))
			m->psw |= PSW_CY;
		return;
	case 0x82:   /* ANL C,bit */
		x = argument(m);
		if (!bit_lire(m, x))
			m->psw &= (uint8_t)~PSW_CY;
		return;
	case 0xB0:   /* ANL C,/bit */
		x = argument(m);
		if (bit_lire(m, x))
			m->psw &= (uint8_t)~PSW_CY;
		return;
	case 0xA2:   /* MOV C,bit */
		x = argument(m);
		psw_bit(m, PSW_CY, bit_lire(m, x));
		return;
	case 0x92:   /* MOV bit,C */
		m->lecture_ecriture = 1;
		x = argument(m);
		bit_ecrire(m, x, (m->psw & PSW_CY) != 0);
		m->lecture_ecriture = 0;
		return;
	case 0xB2:   /* CPL bit */
		m->lecture_ecriture = 1;
		x = argument(m);
		bit_ecrire(m, x, !bit_lire(m, x));
		m->lecture_ecriture = 0;
		return;
	case 0xC2:   /* CLR bit */
	case 0xD2:   /* SETB bit */
		m->lecture_ecriture = 1;
		x = argument(m);
		bit_ecrire(m, x, op == 0xD2);
		m->lecture_ecriture = 0;
		return;
	case 0xB3:   /* CPL C */
		m->psw ^= PSW_CY;
		return;
	case 0xC3:   /* CLR C */
		m->psw &= (uint8_t)~PSW_CY;
		return;
	case 0xD3:   /* SETB C */
		m->psw |= PSW_CY;
		return;
	case 0x73:   /* JMP @A+DPTR */
		m->pc = (uint16_t)(m->a + m->dptr);
		return;
	case 0x83:   /* MOVC A,@A+PC */
		a_ecrire(m, programme(m, (m->a + m->pc) & 0xFFFFu));
		return;
	case 0x93:   /* MOVC A,@A+DPTR */
		a_ecrire(m, programme(m, (m->a + m->dptr) & 0xFFFFu));
		return;
	case 0x90:   /* MOV DPTR,#data16 */
		x = argument(m);
		y = argument(m);
		m->dptr = (uint16_t)(((unsigned)x << 8) | y);
		return;
	case 0xA3:   /* INC DPTR */
		m->dptr = (uint16_t)(m->dptr + 1);
		return;
	case 0xC0:   /* PUSH */
		x = argument(m);
		m->sp = (uint8_t)(m->sp + 1);
		interne_ecrire(m, m->sp, direct_lire(m, x));
		return;
	case 0xD0:   /* POP */
		x = argument(m);
		direct_ecrire(m, x, interne_lire(m, m->sp));
		m->sp = (uint8_t)(m->sp - 1);
		return;
	case 0xE0:   /* MOVX A,@DPTR */
		a_ecrire(m, m->bus.lire_externe(m->bus.contexte, m->dptr));
		return;
	case 0xE2: case 0xE3:   /* MOVX A,@Ri */
		a_ecrire(m, m->bus.lire_externe(m->bus.contexte, externe_adresse8(m, *rn(m, op & 1))));
		return;
	case 0xF0:   /* MOVX @DPTR,A */
		m->bus.ecrire_externe(m->bus.contexte, m->dptr, m->a);
		return;
	case 0xF2: case 0xF3:   /* MOVX @Ri,A */
		m->bus.ecrire_externe(m->bus.contexte, externe_adresse8(m, *rn(m, op & 1)), m->a);
		return;
	default:
		return;
	}
}

/* ---- l'interface ---- */

void mcs51_reinitialiser(mcs51 *m)
{
	m->lignes = 0;
	m->compte_t0 = 0;
	m->compte_t1 = 0;
	m->irq_actives = 0;
	m->prio_courante = -1;
	m->dernier_op = 0;
	m->dernier_bit = 0;
	m->lecture_ecriture = 0;
	m->ppc = m->pc;
	m->pc = 0;
	m->sp = 7;
	m->psw = 0;
	m->a = 0;
	m->dptr = 0;
	m->b = 0;
	m->ip = 0;
	m->ie = 0;
	m->scon = 0;
	m->tcon = 0;
	m->tmod = 0;
	m->pcon = 0;
	m->th1 = 0;
	m->th0 = 0;
	m->tl1 = 0;
	m->tl0 = 0;
	/* les ports à 1, dans cet ordre ; P3 avec la broche TxD telle qu'elle était */
	port_ecrire(m, 3, 0xFF);
	port_ecrire(m, 2, 0xFF);
	port_ecrire(m, 1, 0xFF);
	port_ecrire(m, 0, 0xFF);
	m->uart.donnee_sortie = 0;
	m->uart.donnee_entree = 0;
	m->uart.horloge_reception = 0;
	m->uart.horloge_emission = 0;
	m->uart.bit_emission = RS_REPOS;
	m->uart.txd = 1;
	m->uart.bit_reception = RS_REPOS;
	m->uart.rb8 = 0;
	m->uart.smod_div = 0;
}

void mcs51_initialiser(mcs51 *m, const mcs51_bus *bus)
{
	int op;
	if (!CYCLES[0])
		for (op = 0; op < 256; op++)
			CYCLES[op] = (unsigned char)cycles_de(op);
	memset(m, 0, sizeof(*m));
	m->bus = *bus;
	m->uart.txd = 1;
	m->sbuf = 0;
	mcs51_reinitialiser(m);
}

int mcs51_executer(mcs51 *m, int cycles)
{
	m->demandes = cycles;
	m->voles = 0;
	m->icount = cycles;
	m->en_tranche = 1;
	do
	{
		uint8_t op;
		interruptions(m);
		m->ppc = m->pc;
		op = argument(m);
		m->cycles_instruction += CYCLES[op];
		executer_op(m, op);
		bruler(m, m->cycles_instruction);
		m->cycles_instruction = 0;
	} while (m->icount > 0);
	m->en_tranche = 0;
	return cycles - m->icount - m->voles;
}

int mcs51_cycles_faits(const mcs51 *m)
{
	return m->en_tranche ? m->demandes - m->icount : 0;
}

void mcs51_abandonner(mcs51 *m)
{
	if (m->en_tranche && m->icount > 0)
	{
		m->voles += m->icount;
		m->demandes -= m->icount;
		m->icount = 0;
	}
}

void mcs51_ligne(mcs51 *m, int ligne, int etat)
{
	const uint32_t bit = 1u << ligne;
	const uint32_t nouvelles = etat ? (m->lignes | bit) : (m->lignes & ~bit);
	const int front = !(m->lignes & bit) && (nouvelles & bit);

	switch (ligne)
	{
	case MCS51_LIGNE_INT0:
		if (etat)
		{
			if (!(m->tcon & TCON_IT0) || front)
				m->tcon |= TCON_IE0;
		}
		else if (!(m->tcon & TCON_IT0))
			m->tcon &= (uint8_t)~TCON_IE0;
		break;
	case MCS51_LIGNE_INT1:
		if (etat)
		{
			if (!(m->tcon & TCON_IT1) || front)
				m->tcon |= TCON_IE1;
		}
		else if (!(m->tcon & TCON_IT1))
			m->tcon &= (uint8_t)~TCON_IE1;
		break;
	case MCS51_LIGNE_T0:
		if (front && (m->tcon & TCON_TR0))
			m->compte_t0++;
		break;
	case MCS51_LIGNE_T1:
		if (front && (m->tcon & TCON_TR1))
			m->compte_t1++;
		break;
	default:
		break;
	}
	m->lignes = nouvelles;
}
