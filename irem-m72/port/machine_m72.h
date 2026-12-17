/*
 * irem-m72/port : la machine d'un jeu de la famille pour le frontal (frontal/machine.h), conduite par sa description
 * (jeu_m72.h) : la carte d'irem-m72, le programme du V30 traduit (le C exact), le son (son_m72.c) et l'image
 * (image_m72.c). Venue de rtype/ports/sdl/machine_rtype.c et rtype2/ports/sdl/machine_rtype2.c (dettes de code,
 * 2026-12-14).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef IREM_PORT_MACHINE_M72_H
#define IREM_PORT_MACHINE_M72_H

#include "jeu_m72.h"

/* Remplit la machine d'après la description du jeu (une fois, avant tout usage) */
void machine_m72_preparer(const jeu_m72 *jeu);

/* Les écoutes du rejeu, en plus de celles du jeu (nulles : aucune). L'empreinte est prise à la lecture du vecteur de
 * l'interruption de trame (mot 0x80), comme l'oracle de MAME. */
typedef struct machine_m72_ecoutes {
	void (*empreinte)(m72_carte *carte);
	void (*port)(m72_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque);
	void (*port_z80)(m72_carte *carte, uint32_t port, uint8_t donnee);
	/* (épreuves, 2026-12-14) chaque mot lu par le V30 comme donnée (pas les instructions) dans [0, lecture_fin] :
	 * l'adresse paire du mot. Nulle : l'écoute de la carte garde sa plage d'avant (0x80 à jeu->lecture_fin). Elle ne
	 * change rien à la carte. */
	void (*lecture)(m72_carte *carte, uint32_t mot);
	uint32_t lecture_fin;
	/* (8751) les écritures du MCU vers les voix (adresse de la voix, DAC) : ce que l'oracle note dans « dac » */
	void (*mcu)(m72_carte *carte, uint32_t adresse, uint8_t donnee);
} machine_m72_ecoutes;

/* (8751) Le texte des registres du MCU, dans l'ordre de registres_mcu de l'oracle (pour l'empreinte du rejeu) */
const char *machine_m72_registres_mcu(void);

void machine_m72_rejeu(const machine_m72_ecoutes *ecoutes);

#endif
