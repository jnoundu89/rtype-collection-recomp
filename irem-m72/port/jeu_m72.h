/*
 * irem-m72/port : un jeu de la famille M72 dans le frontal d'ArcRecomp, décrit par une table (dettes de code,
 * 2026-12-14). La machine (machine_m72.c), le son (son_m72.c), l'image (image_m72.c), la synthèse (synthese.cpp) et le
 * rejeu sans fenêtre (rejeu_m72.c) sont communs ; chaque jeu ne donne que sa description et son main :
 *
 *   int main(int argc, char *argv[]) { return jeu_m72_lancer(&JEU_RTYPE, argc, argv); }
 *
 * Avant, chaque jeu (rtype/ports/sdl, rtype2/ports/sdl) portait sa copie de ces fichiers, environ 2 000 lignes.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef IREM_PORT_JEU_M72_H
#define IREM_PORT_JEU_M72_H

#include "frontal/frontal.h"
#include "frontal/greffon.h"
#include "frontal/machine.h"
#include "frontal/roms.h"

#include "irem/empreinte.h"
#include "irem/m72.h"
#include "irem/v30.h"

#include <stddef.h>
#include <stdint.h>

/* Les régions des ROM, comme celles de MAME ; une région de taille 0 n'existe pas pour ce jeu */
enum {
	JEU_M72_PROGRAMME,                   /* « maincpu », le programme du V30 */
	JEU_M72_SON,                         /* « soundcpu », la ROM du Z80 (la M84 ; la M72 recopie le programme du Z80) */
	JEU_M72_VOIX,                        /* « samples », les voix du DAC */
	JEU_M72_SPRITES,                     /* « sprites » */
	JEU_M72_TUILES_A,                    /* « tiles0 » (la M84 : les tuiles des deux plans) */
	JEU_M72_TUILES_B,                    /* « tiles1 » */
	JEU_M72_MCU,                         /* « mcu », la ROM interne du i8751 (M72_MODELE_M72_8751) */
	JEU_M72_REGIONS
};

typedef struct jeu_m72 {
	/* ---- le jeu ---- */
	const char *nom;                     /* « R-Type » */
	const char *cle;                     /* « rtype » : le nom de l'exécutable, les dossiers des réglages et des données */
	const char *fiche;                   /* le texte de la fiche (fiche.txt, compilée dans l'exécutable) */
	const frontal_greffon *greffon;      /* NULL : aucun (R-Type : l'affichage d'entraînement) */

	/* ---- la carte ---- */
	int modele;                          /* M72_MODELE_M72, M72_MODELE_M84... */
	uint32_t regions[JEU_M72_REGIONS];   /* la taille de chaque région */
	const frontal_rom *roms;             /* ROM_START de MAME */
	int n_roms;
	const char *zip;                     /* « rtype.zip » : cherché dans un dossier de ROM qui n'a pas les fichiers */
	/* Met la carte sous tension (m72_initialiser, ou m72_initialiser_modele) et lui donne ses ROM, à chaque mise sous
	 * tension ; le reste (interrupteurs, son, image, horloge) est fait par la machine commune */
	void (*preparer_carte)(m72_carte *carte, uint8_t *const regions[JEU_M72_REGIONS]);
	const frontal_dip *dips;             /* les interrupteurs de MAME (INPUT_PORTS du jeu) */
	int n_dips;
	uint32_t dsw_repos;                  /* leurs valeurs par défaut */

	/* ---- le programme du V30 traduit (programme.h, écrit par tools/recompile.py) ---- */
	const v30_entree *entrees;
	size_t n_entrees;
	const v30_reprise *reprises;
	size_t n_reprises;

	/* ---- le son ---- */
	int haut_parleur;                    /* 0 : les deux sorties du YM2151 mêlées directement (R-Type) ; 1 : le
	                                      * haut-parleur de MAME avec le DAC des voix (son_m72.h) */
	const frontal_puce_son *puces_son;   /* les puces réglables à part (le haut-parleur : YM2151 puis DAC) ; NULL, 0 */
	int n_puces_son;

	/* ---- la police de la borne : des tuiles du plan A aux codes ASCII ---- */
	const char *police_signes;           /* les signes pris aux tuiles de leur code */
	uint8_t police_fond;                 /* le stylo du fond, transparent dans le menu */
	uint8_t police_trait, police_ombre;  /* les stylos du trait et de l'ombre (couleurs du menu) */
	int police_deux_points;              /* la tuile du « : » s'il n'est pas à son code (R-Type : 0x3B), sinon -1 */

	/* ---- l'écoute en lecture du V30, de 0x80 (le vecteur de l'interruption de trame, pour les empreintes du rejeu) à
	 * 'lecture_fin' ; 'lecture' reçoit chaque autre mot lu dans cette plage (R-Type : la table des boîtes de collision
	 * de l'affichage d'entraînement), ou NULL ---- */
	uint32_t lecture_fin;
	void (*lecture)(uint32_t mot);

	/* ---- l'état sur disque : la version du sens des sections du jeu (pas de leur disposition, que la section
	 * « dispos » contrôle seule) ---- */
	uint32_t version_disque;

	/* ---- le rejeu (comme l'oracle de MAME, tools/game_profile.py) ---- */
	const m72_zone *zones;
	int n_zones;
	const m72_temoin *temoins;
	int n_temoins;
	uint32_t adresse_reentree;           /* l'octet des ralentissements (--temoin-trame) */
	uint16_t boucle_ps, boucle_ip_debut, boucle_ip_fin;   /* la boucle de fond (l'étude de --essai-etat) */

	/* ---- (Image Fight) ajouts de la fin : 0 partout pour R-Type et R-Type II ---- */
	int rotation;                        /* l'écran de la borne tourné (270 : vertical, ROT270) ; l'image reste dans le sens
	                                      * de la carte, le frontal la tourne */
	int police_couchee;                  /* 1 : les tuiles de la police sont couchées dans la ROM (écran tourné) : chaque
	                                      * glyphe est redressé d'un quart de tour à gauche */
	uint32_t vblank_acceleration;        /* « Sans ralentissements » ne joue qu'à partir de ce VBLANK (Image Fight : 600, après
	                                      * la protection du 8751, que l'accélération dès la mise sous tension fait échouer) ;
	                                      * 0 : dès la mise sous tension. Un état relu avant ce VBLANK reprend au facteur 1. */
} jeu_m72;

/* Le i8751 (modele == M72_MODELE_M72_8751) : notre MCS-51 est branché par la machine commune, la ROM de son programme est
 * la région JEU_M72_MCU, le DAC de ses voix (son port 1) est écouté par son_m72_dac */

/* Le câblage des boutons d'un jeu qui n'a pas les deux boutons habituels (Ninja Spirit : trois). 'bits' : pour chaque
 * bouton de sa fiche ([boutons], dans son ordre), son bit de IN0 (0x80, 0x40, 0x20, 0x10 : BUTTON1 à BUTTON4 de MAME), 0
 * pour aucun ; le premier est celui du tir automatique. À appeler par la description du jeu (jeu_nspirit()) ; sans cet
 * appel : 0x80 et 0x40. (Un appel et non un champ de jeu_m72 : les descriptions des autres jeux ne changent pas.) */
void jeu_m72_cabler_boutons(const jeu_m72 *jeu, const uint8_t bits[4]);

/* Le main d'un jeu : le jeu (le frontal), ou le rejeu sans fenêtre d'un scénario (--scenario, voir rejeu_m72.c) */
int jeu_m72_lancer(const jeu_m72 *jeu, int argc, char *argv[]);

/* Le jeu, pour le main d'une collection (frontal_lancer_jeux, frontal/frontal.h) */
frontal_collection_jeu jeu_m72_collection(const jeu_m72 *jeu);

/* Le jeu lancé, sa machine pour le frontal et sa carte (pour le rejeu et les greffons) */
const jeu_m72 *jeu_m72_actif(void);
const frontal_machine *jeu_m72_machine(void);
m72_carte *jeu_m72_carte(void);

#endif
