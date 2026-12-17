/*
 * irem-m72 : un Z80 en C99, découpé en étapes comme le cœur Z80 de MAME 0.289.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Phase P5a d'ArcRecomp. Le comportement reproduit est celui du cœur Z80 de MAME 0.289 (src/devices/cpu/z80/,
 * BSD-3-Clause, Juergen Buchmueller et Andre I. Holub ; ses étapes sont décrites dans z80.lst et écrites par
 * z80make.py), lu et décrit ici sans qu'aucune ligne n'en soit reprise : ce dépôt deviendra le moteur du jeu
 * traduit, où le code de MAME n'entre pas (docs/arcrecomp/REGLES.md).
 *
 * Ce qu'il faut savoir pour s'en servir :
 * - le temps est compté en étapes. Une instruction est une suite d'étapes (la lecture de l'opcode en fait deux de
 *   2 cycles, un accès à la mémoire une de 3, un accès à un port une de 4, un cycle interne une de 1...) ; après
 *   chaque étape, ses cycles sont retranchés du budget, et le processeur s'arrête dès que le budget est épuisé,
 *   au milieu de l'instruction s'il le faut. Il reprend là au prochain appel de z80_executer. C'est ce découpage,
 *   et l'ordre des accès dans les étapes, qui donne les mêmes instants que MAME aux écritures du Z80 ;
 * - un accès est fait au début de son étape, avant que ses cycles ne soient retranchés : z80_cycles_faits rend
 *   donc, pendant un accès, les cycles des étapes précédentes ;
 * - les interruptions sont prises au début d'une instruction (pas au milieu), après celle qui suit EI ;
 * - les registres F, Q et WZ (MEMPTR) suivent ceux de MAME bit pour bit, X et Y compris.
 */
#ifndef IREM_Z80_H
#define IREM_Z80_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Le bus vu du Z80. Les adresses de mémoire et de port sont sur 16 bits. */
typedef struct z80_bus {
	void *contexte;
	uint8_t (*lire_opcode)(void *contexte, uint16_t adresse);     /* cycle M1 : un opcode ou un préfixe */
	uint8_t (*lire_argument)(void *contexte, uint16_t adresse);   /* octet qui suit l'opcode (n, nn, d) */
	uint8_t (*lire)(void *contexte, uint16_t adresse);            /* donnée, pile comprise */
	void (*ecrire)(void *contexte, uint16_t adresse, uint8_t valeur);
	uint8_t (*entree)(void *contexte, uint16_t port);
	void (*sortie)(void *contexte, uint16_t port, uint8_t valeur);
	/* Cycle d'acquittement d'interruption : ce que le périphérique place sur le bus. En mode 0, une instruction
	 * (RST n, ou CALL et JP sous la forme 0xCDnnnn et 0xC3nnnn) ; en mode 2, l'octet bas du vecteur. */
	int32_t (*acquitter)(void *contexte);
} z80_bus;

/* Les registres de 8 bits, dans z80.r : l'ordre du champ « r » des opcodes (B C D E H L - A), F à la place de
 * (HL), puis IX et IY. Une paire est (r[i] << 8) | r[i + 1]. */
enum {
	Z80R_B, Z80R_C, Z80R_D, Z80R_E, Z80R_H, Z80R_L, Z80R_F, Z80R_A,
	Z80R_IXH, Z80R_IXL, Z80R_IYH, Z80R_IYL,
	Z80R_NOMBRE
};

typedef struct z80 {
	/* --- registres --- */
	uint8_t r[Z80R_NOMBRE];
	uint8_t prime[8];            /* le jeu secondaire, même ordre : B' C' D' E' H' L' F' A' */
	uint16_t pc, sp, wz;
	uint8_t i;
	uint8_t r_bas;               /* compteur de rafraîchissement : R = (r_bas & 0x7F) | r_haut */
	uint8_t r_haut;              /* le bit 7 de R, que seul LD R,A change */
	uint8_t im, iff1, iff2;
	uint8_t halte;
	uint8_t q, qt;               /* Q : 0x28 si l'instruction précédente n'a pas touché F (sert à SCF et CCF) */
	uint8_t apres_ei;            /* l'instruction qui suit EI ne peut pas être interrompue */
	uint8_t nmi_attente, ligne_nmi, ligne_irq;

	/* --- l'instruction en cours (état de reprise) --- */
	int32_t point;               /* où reprendre (début d'une instruction, ou étape au milieu) */
	uint8_t op;                  /* l'opcode qui se décode (après ses préfixes) */
	uint8_t xy;                  /* la paire qui tient lieu de HL : Z80R_H, Z80R_IXH ou Z80R_IYH (préfixe DD, FD) */
	const uint8_t *carte;        /* les registres du champ « r », H et L remplacés sous DD et FD */
	uint8_t tl, th;              /* la donnée en transit (TDAT de MAME) */
	uint16_t t2;                 /* l'adresse d'un port calculée (TDAT2) */
	uint16_t ea;                 /* l'adresse effective ((IX+d), nn, cible d'un CALL) */
	int32_t vecteur;             /* ce que l'acquittement a rendu */
	int32_t attente;             /* étapes d'un cycle qui restent (ATTENDRE) */
	uint16_t pc_instruction;     /* adresse de l'instruction en cours (pour les traces) */

	/* --- le budget de la tranche en cours (comme l'ordonnanceur de MAME le donne) --- */
	int32_t icount;              /* cycles qui restent ; <= 0 : le processeur s'arrête à la fin de l'étape */
	int32_t demandes, voles;
	int en_tranche;

	z80_bus bus;
} z80;

/* Mise en route (device_start de MAME) : tout à zéro sauf IX = IY = 0xFFFF et F = 0x40 ; puis remise à zéro. */
void z80_initialiser(z80 *z, const z80_bus *bus);
/* Remise à zéro (device_reset) : PC, WZ, I, R, IFF1, IFF2 à 0, plus d'arrêt ni de NMI en attente ; l'instruction
 * en cours est abandonnée. IM, SP, AF et les autres registres gardent leur valeur. */
void z80_reinitialiser(z80 *z);
/* Une tranche : exécute jusqu'à la première fin d'étape où le budget est épuisé. Rend les cycles consommés (le
 * budget, plus le dépassement de la dernière étape, moins ce qu'un abandon a retiré). */
int32_t z80_executer(z80 *z, int32_t cycles);
/* Cycles consommés depuis le début de la tranche en cours. */
int32_t z80_cycles_faits(const z80 *z);
/* Fin de tranche demandée pendant l'exécution (abort_timeslice) : le reste du budget est retiré, le processeur
 * s'arrête à la fin de l'étape en cours. */
void z80_abandonner(z80 *z);
/* Lignes d'entrée : IRQ (niveau) et NMI (front montant). */
void z80_ligne_irq(z80 *z, int etat);
void z80_ligne_nmi(z80 *z, int etat);

/* Après une copie de l'état venue d'un autre processus (l'état sur disque, irem/etat.h) : refait le pointeur vers la
 * table des registres du préfixe en cours (z->carte), qui suit z->xy. Le bus reste à la charge de l'appelant. */
void z80_refaire_pointeurs(z80 *z);

/* Lecture des registres composés, pour les traces et les bancs */
uint16_t z80_paire(const z80 *z, int haut);   /* haut : Z80R_B, Z80R_D, Z80R_H, Z80R_IXH, Z80R_IYH, ou Z80R_A (AF) */
uint8_t z80_registre_r(const z80 *z);

#ifdef __cplusplus
}
#endif

#endif
