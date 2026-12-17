/*
 * irem-m72 : un microcontrôleur Intel 8751 (famille MCS-51) en C99, comme le cœur MCS-51 de MAME 0.289.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Phase I2 d'Image Fight (développé et validé à part, dans arcrecomp/irem/mcs51/), entré dans irem-m72 en I3 pour la
 * carte M72 avec un i8751 (M72_MODELE_M72_8751). Le comportement reproduit est celui du cœur de MAME 0.289 (src/devices/cpu/mcs51/, BSD-3-Clause, Steve
 * Ellenoff, Manuel Abadia et Couriersud), lu et décrit ici sans qu'aucune ligne n'en soit reprise : ce code
 * deviendra le moteur du jeu traduit, où le code de MAME n'entre pas (docs/arcrecomp/REGLES.md).
 *
 * Ce qu'il faut savoir pour s'en servir :
 * - le temps est compté en cycles machine (12 périodes d'horloge). Une instruction s'exécute entière, ses accès au
 *   bus compris, puis ses cycles sont retranchés du budget un par un, chacun faisant avancer les minuteurs et le
 *   port série. Le processeur s'arrête donc entre deux instructions, quand le budget est épuisé ; il peut le
 *   dépasser de la longueur de sa dernière instruction ;
 * - pendant un accès, mcs51_cycles_faits rend les cycles des instructions précédentes de la tranche : un accès est
 *   daté du début de son instruction ;
 * - une interruption est regardée avant chaque instruction. Prise, elle empile PC, saute au vecteur et coûte deux
 *   cycles, comptés avec la première instruction du gestionnaire, exécutée tout de suite ;
 * - les registres spéciaux sont ceux du 8751 : P0-P3, SP, DPTR, PCON, TCON, TMOD, TL0, TL1, TH0, TH1, SCON, SBUF,
 *   IE, IP, PSW, ACC, B. Une lecture ailleurs rend 0, une écriture s'y perd. La RAM interne a 128 octets ; une
 *   lecture indirecte au-delà rend 0, une écriture s'y perd ;
 * - les quirks de MAME sont reproduits et listés dans mcs51.c (en tête).
 */
#ifndef IREM_MCS51_H
#define IREM_MCS51_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Les lignes d'entrée (execute_set_input de MAME) */
enum {
	MCS51_LIGNE_INT0 = 0,      /* P3.2, active : niveau bas sur la broche */
	MCS51_LIGNE_INT1 = 1,      /* P3.3 */
	MCS51_LIGNE_T0 = 2,        /* P3.4 : compte les fronts montants quand le minuteur 0 est un compteur */
	MCS51_LIGNE_T1 = 3,        /* P3.5 */
	MCS51_LIGNE_T2 = 4,        /* 8052 seulement : notée, sans effet */
	MCS51_LIGNE_T2EX = 5
};

/* Le bus vu du MCU */
typedef struct mcs51_bus {
	void *contexte;
	uint8_t (*lire_programme)(void *contexte, uint16_t adresse);   /* opcodes, arguments, MOVC */
	uint8_t (*lire_externe)(void *contexte, uint16_t adresse);     /* MOVX en lecture */
	void (*ecrire_externe)(void *contexte, uint16_t adresse, uint8_t valeur);
	uint8_t (*lire_port)(void *contexte, int port);                /* les broches du port 0 à 3 */
	void (*ecrire_port)(void *contexte, int port, uint8_t valeur); /* le verrou du port 0 à 3, à chaque écriture */
	void (*acquitter)(void *contexte, int ligne);                  /* INT0 (0) ou INT1 (1) prise : peut être nul */
} mcs51_bus;

typedef struct mcs51_uart {
	uint8_t donnee_sortie, donnee_entree;
	uint8_t bit_emission, txd, bit_reception, rb8;
	int smod_div, horloge_reception, horloge_emission;
} mcs51_uart;

typedef struct mcs51 {
	mcs51_bus bus;
	/* --- registres --- */
	uint16_t pc, ppc, dptr;
	uint8_t a, b, psw, sp;
	uint8_t pcon, tcon, tmod, scon, sbuf, ie, ip;
	uint8_t p[4];                /* les verrous des ports */
	uint8_t tl0, th0, tl1, th1;
	uint8_t ram[128];            /* la RAM interne : registres R0-R7 des quatre banques, bits, pile */
	/* --- état interne, comme dans MAME --- */
	uint8_t lecture_ecriture;    /* m_rwm : l'instruction lit le verrou d'un port, pas ses broches */
	uint8_t dernier_op, dernier_bit;
	uint32_t lignes;             /* état des lignes d'entrée, un bit par ligne */
	int compte_t0, compte_t1;    /* fronts sur T0 et T1 pas encore comptés */
	int prio_courante;           /* priorité de l'interruption en cours, -1 sans */
	uint8_t irq_actives;         /* niveaux de priorité en cours de service */
	mcs51_uart uart;
	/* --- tranche --- */
	int icount;
	int cycles_instruction;
	int demandes, voles, en_tranche;
} mcs51;

/* Mise en route (device_start puis device_reset de MAME) ; le bus est copié */
void mcs51_initialiser(mcs51 *m, const mcs51_bus *bus);
/* RESET (device_reset) : les ports sont écrits à 0xFF (P3, P2, P1 puis P0), comme dans MAME */
void mcs51_reinitialiser(mcs51 *m);
/* Une tranche de 'cycles' cycles machine (device_scheduler::timeslice) : rend les cycles réellement consommés */
int mcs51_executer(mcs51 *m, int cycles);
/* Pendant une tranche : les cycles déjà consommés (pour dater un accès) ; 0 hors d'une tranche */
int mcs51_cycles_faits(const mcs51 *m);
/* abort_timeslice : le reste du budget est rendu, le MCU s'arrête après son instruction */
void mcs51_abandonner(mcs51 *m);
/* Une ligne d'entrée change (0 : relâchée, autre : tenue) */
void mcs51_ligne(mcs51 *m, int ligne, int etat);

#ifdef __cplusplus
}
#endif

#endif
