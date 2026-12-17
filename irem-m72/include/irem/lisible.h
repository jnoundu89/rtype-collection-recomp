/*
 * irem-m72 : ce que le C lisible du programme du NEC V30 (phase P6 d'ArcRecomp, écrit par tools/core/v30/decompile.py)
 * appelle en plus de son propre C : la RAM de travail, la ROM du programme, les mémoires et les ports de la carte, le
 * point d'attente et les appels par adresse.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le C lisible tourne sur la carte (m72_carte) en mode sans temps, avec le runtime du V30 (irem/v30.h, v30.lisible) :
 * - la RAM de travail (40000h-43FFFh) est celle de la carte, lue et écrite en place (RAM8, RAM16 : des lvalues sur ses
 *   octets ; le C se compile avec -fno-strict-aliasing, comme les jeux d'arcade-decomp) ;
 * - la ROM du programme est lue en place dans la ROM chargée (ROM8, ROM16, et ses tables par leur nom) ; une adresse
 *   que le code calcule passe par le bus, comme le V30 la lit : la somme de contrôle du démarrage lit 80h et 81h, que
 *   l'écoute du vecteur de la trame entend aussi ;
 * - une adresse que le code calcule, et les mémoires de la carte (sprites, palettes, plans, RAM du Z80), passent par
 *   le bus (mem_read8, mem_write16... : les noms d'arcade-decomp) ; les ports par port_in8, port_out16... ;
 * - wait_interrupt : le point d'attente du profil (la boucle de fond trouve sa file vide) ; la carte avance jusqu'à la
 *   prochaine interruption, que le runtime prend en appelant le C de son gestionnaire ;
 * - call_code : un appel à l'adresse linéaire d'un code (un pointeur de code), par la table des entrées.
 */
#ifndef IREM_LISIBLE_H
#define IREM_LISIBLE_H

#include "irem/m72.h"
#include "irem/v30.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- la RAM de travail ---- */

static inline uint8_t *ram_place(uint32_t adresse, uint32_t taille)
{
	const uint32_t place = adresse - M72_RAM_DEBUT;
	if (place > M72_TAILLE_RAM - taille)
		v30_fatal("C lisible : %u octets hors de la RAM de travail en %05X", (unsigned)taille, (unsigned)adresse);
	return &v30.carte->ram[place];
}

/* la place d'une adresse de la RAM de travail (une variable lue comme un tableau : NOM[i]) */
static inline uint8_t *ram(uint32_t adresse) { return ram_place(adresse, 1u); }

#define RAM8(adresse) (*(uint8_t *)ram_place((adresse), 1u))
#define RAM16(adresse) (*(uint16_t *)ram_place((adresse), 2u))
#define RAM8S(adresse) (*(int8_t *)ram_place((adresse), 1u))
#define RAM16S(adresse) (*(int16_t *)ram_place((adresse), 2u))

/* la place d'une adresse de la ROM du programme, chargée au lancement (une table lue comme un tableau : NOM[i]) */
static inline const uint8_t *rom(uint32_t adresse)
{
	if (adresse >= M72_TAILLE_ROM)
		v30_fatal("C lisible : table hors de la ROM en %05X", (unsigned)adresse);
	return &v30.carte->rom[adresse];
}

/* Une partie d'une variable, ou une variable lue avec une autre largeur : 'decalage' octets depuis son début */
#define AS8(variable) (*(uint8_t *)&(variable))
#define AS16(variable) (*(uint16_t *)&(variable))
#define AT8(variable, decalage) (*(uint8_t *)((uint8_t *)&(variable) + (decalage)))
#define AT16(variable, decalage) (*(uint16_t *)((uint8_t *)&(variable) + (decalage)))

/* ---- la ROM du programme et le bus de la carte ---- */

static inline uint32_t mem_read8(uint32_t adresse) { return m72_lire8(v30.carte, adresse & 0xFFFFFu); }
static inline uint32_t mem_read16(uint32_t adresse) { return m72_lire16(v30.carte, adresse & 0xFFFFFu); }
static inline void mem_write8(uint32_t adresse, uint32_t valeur)
{
	m72_ecrire8(v30.carte, adresse & 0xFFFFFu, (uint8_t)valeur);
}
static inline void mem_write16(uint32_t adresse, uint32_t valeur)
{
	m72_ecrire16(v30.carte, adresse & 0xFFFFFu, (uint16_t)valeur);
}

/* une donnée de la ROM par son adresse (une table de rtype.h) : lue en place dans la ROM chargée, en lvalue (AS16) */
#define ROM8(adresse) (*(const uint8_t *)rom(adresse))
#define ROM16(adresse) (*(const uint16_t *)rom(adresse))
#define ROM8S(adresse) (*(const int8_t *)rom(adresse))
#define ROM16S(adresse) (*(const int16_t *)rom(adresse))

/* les registres et mémoires de la carte, par leur nom (rtype.h) */
#define io_read8(adresse) mem_read8(adresse)
#define io_read16(adresse) mem_read16(adresse)
#define io_write8(adresse, valeur) mem_write8((adresse), (valeur))
#define io_write16(adresse, valeur) mem_write16((adresse), (valeur))

/* ---- les ports ---- */

static inline uint32_t port_in8(uint32_t port) { return m72_port_lire8(v30.carte, port & 0xFFFFu); }
static inline uint32_t port_in16(uint32_t port) { return m72_port_lire16(v30.carte, port & 0xFFFFu); }
static inline void port_out8(uint32_t port, uint32_t valeur)
{
	m72_port_ecrire8(v30.carte, port & 0xFFFFu, (uint8_t)valeur);
}
static inline void port_out16(uint32_t port, uint32_t valeur)
{
	m72_port_ecrire16(v30.carte, port & 0xFFFFu, (uint16_t)valeur);
}

/* ---- les drapeaux que le C garde (là où le code les teste) ---- */

/* P : 1 quand l'octet bas a un nombre pair de bits à 1 (v30_carry_add8... et v30_h_NOM sont dans irem/v30.h) */
static inline uint32_t parity8(uint32_t v) { return v30_parite(v); }

/* ---- le temps et les appels par adresse ---- */

/* le point d'attente : la carte avance jusqu'à la prochaine interruption, qui est prise */
#define wait_interrupt() ((void)v30_attendre(0u))

/* un appel au code d'une adresse linéaire (un pointeur de code) : la table des entrées (entrees.c) ; 'retour' est
 * l'IP que le V30 pousse, qu'une fonction qui lit son adresse de retour trouve dans lisible_retour */
extern uint32_t lisible_retour;
#define call_code(adresse, retour) (lisible_retour = (retour), v30_appeler_lineaire(adresse))
/* le défaut d'un switch sur une table de code : une adresse qui n'est aucun de ses cas arrête le programme */
#define invalid_jump(adresse) v30_fatal("C lisible : saut vers %05X, hors de sa table", (unsigned)(adresse))

/* ---- ADD4S, SUB4S et CMP4S (les chaînes décimales de necmacro.h, comme v30.c les fait) ---- */

void bcd_add(uint32_t source, uint32_t destination, uint32_t chiffres);
void bcd_sub(uint32_t source, uint32_t destination, uint32_t chiffres);
void bcd_compare(uint32_t source, uint32_t destination, uint32_t chiffres);

#ifdef __cplusplus
}
#endif

#endif
