/*
 * irem-m92/port : un jeu de la famille M92 dans le frontal d'ArcRecomp, décrit par une table (même rôle que
 * irem-m72/port/jeu_m72.h). La machine (machine_m92.c), le son (son_m92.c), l'image (image_m92.c) et le rejeu sans
 * fenêtre (rejeu_m92.c) sont communs ; chaque jeu ne donne que sa description et son main :
 *
 *   int main(int argc, char *argv[]) { return jeu_m92_lancer(jeu_rtypeleo(), argc, argv); }
 *
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef IREM_PORT_JEU_M92_H
#define IREM_PORT_JEU_M92_H

#include "frontal/frontal.h"
#include "frontal/greffon.h"
#include "frontal/machine.h"
#include "frontal/roms.h"
#include "irem/m92.h"
#include "irem/v30.h"

#include <stddef.h>
#include <stdint.h>

/* Les régions des ROM, comme celles de MAME ; toutes existent pour un jeu M92 */
enum {
	JEU_M92_PROGRAMME,                   /* « maincpu » : 0x00000-0xBFFFF, ce que la carte remplit (768 Ko) */
	JEU_M92_SON,                         /* « soundcpu » : la ROM chiffrée du V35 (128 Ko) */
	JEU_M92_TUILES,                      /* « gfx1 » : 2 Mo */
	JEU_M92_SPRITES,                     /* « gfx2 » : 4 Mo */
	JEU_M92_ECHANTILLONS,                /* « irem » : les échantillons du GA20 (512 Ko) */
	JEU_M92_REGIONS
};

typedef struct jeu_m92 {
	/* ---- le jeu ---- */
	const char *nom;                     /* « R-Type Leo » */
	const char *cle;                     /* « rtypeleo » */
	const char *fiche;                   /* le texte de la fiche (fiche.txt, compilée dans l'exécutable) */
	const frontal_greffon *greffon;      /* NULL : aucun */
	/* ---- les ROM (ROM_START de MAME), cherchées dans « zip » si le dossier ne les a pas ---- */
	uint32_t regions[JEU_M92_REGIONS];
	const frontal_rom *roms;
	int n_roms;
	const char *zip;
	/* ---- les interrupteurs de MAME (INPUT_PORTS du jeu) et leurs valeurs par défaut ---- */
	const frontal_dip *dips;
	int n_dips;
	uint32_t dsw_repos;
	/* ---- les programmes traduits (programme.h de chaque processeur, écrits par tools/recompile.py) ---- */
	const v30_entree *entrees_v33;
	size_t n_entrees_v33;
	const v30_reprise *reprises_v33;
	size_t n_reprises_v33;
	const v30_entree *entrees_v35;       /* (renommées v35p_ : le runtime du V35 est une seconde compilation de nec.c) */
	size_t n_entrees_v35;
	const v30_reprise *reprises_v35;
	size_t n_reprises_v35;
	const uint8_t *table_v35;            /* le déchiffrement des opcodes du V35 (256 octets), pour l'interpréteur de secours ; NULL : sans lui
	                                      * (une adresse non traduite fait repartir le V35 du RESET : nec_v35.inc) */
	uint32_t point_attente_v35;          /* l'adresse linéaire du point d'attente du V35 (0x841 : RTYPELEO_WAITS) */
	/* ---- la police de la borne : des tuiles aux codes ASCII (gfx1, tuiles de 8 x 8) ---- */
	const char *police_signes;
	uint8_t police_fond;
	uint8_t police_ombre;                /* (tous les autres stylos sont le trait) */
	int police_deux_points;              /* la tuile du « : » s'il n'est pas à son code, sinon -1 */
	/* ---- l'état sur disque : la version du sens des sections du jeu ---- */
	uint32_t version_disque;
	/* ---- les puces réglables à part : le YM2151, puis le GA20 ; NULL, 0 : un seul volume ---- */
	const frontal_puce_son *puces_son;
	int n_puces_son;
	uint32_t vblank_acceleration;        /* « Sans ralentissements » ne joue qu'à partir de ce VBLANK (comme jeu_m72) */
} jeu_m92;

/* Le main d'un jeu : le jeu (le frontal), ou le rejeu sans fenêtre d'un scénario (--scenario, voir rejeu_m92.c) */
int jeu_m92_lancer(const jeu_m92 *jeu, int argc, char *argv[]);

/* Le jeu, pour le main d'une collection (frontal_lancer_jeux, frontal/frontal.h) */
frontal_collection_jeu jeu_m92_collection(const jeu_m92 *jeu);

/* Le jeu lancé, sa machine pour le frontal et sa carte (pour le rejeu et les greffons) */
const jeu_m92 *jeu_m92_actif(void);
const frontal_machine *jeu_m92_machine(void);
m92_carte *jeu_m92_carte(void);

#endif
