/*
 * irem-m92/port : la machine d'un jeu de la famille M92 pour le frontal (frontal/machine.h), conduite par sa description
 * (jeu_m92.h) : la carte d'irem-m92, les programmes du V33 et du V35 traduits (le C exact), le son (son_m92.c) et l'image
 * (image_m92.c). Même rôle que irem-m72/port/machine_m72.h.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef IREM_PORT_MACHINE_M92_H
#define IREM_PORT_MACHINE_M92_H

#include "jeu_m92.h"

/* Remplit la machine d'après la description du jeu (une fois, avant tout usage) */
void machine_m92_preparer(const jeu_m92 *jeu);

/* Les écoutes du rejeu, en plus de celles du jeu (nulles : aucune). Les mêmes que celles de la carte (m92_ecoutes) : la
 * lecture d'un mot du vecteur d'interruption de trame (0x20) prend l'empreinte, comme l'oracle de MAME. */
typedef struct machine_m92_ecoutes {
	void (*lecture)(m92_carte *carte, uint32_t mot);
	void (*port)(m92_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque);
	void (*son)(m92_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque);
	void (*registre)(m92_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque);
} machine_m92_ecoutes;

void machine_m92_rejeu(const machine_m92_ecoutes *ecoutes);

#endif
