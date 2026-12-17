/*
 * rtype/ports/sdl : R-Type, le jeu. Sa description pour le port commun de la famille M72 (irem-m72/port/jeu_m72.h) :
 * la carte M72 et ses ROM, les interrupteurs, le programme du V30 traduit par ArcRecomp (le C exact de la phase P5,
 * build/generated/), la police de la borne, l'affichage d'entraînement (entrainement.c) et ce que le rejeu compare à
 * l'oracle de MAME. Tout le reste (machine, son, image, rejeu) est commun (dettes de code, 2026-12-14).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les interrupteurs DIP sont ceux de R-Type dans MAME 0.289 (INPUT_PORTS rtype, COIN_MODE_1 et COIN_MODE_2_A de
 * m72.cpp), avec les mêmes valeurs par défaut (0xFDFB).
 *
 * La police de la borne : les tuiles du plan A (ROM « tiles0 ») aux codes ASCII, relevées le 2026-12-09 : l'espace,
 * « ! », « , », « . », « / », les chiffres, « ; », « ? » et les capitales (pas de deux-points : la tuile
 * 0x3A est un autre dessin ; la tuile 0x2D est un trait en bas de case, pas le tiret : le tiret vient de la petite
 * police du frontal). Stylo 1 : le fond (transparent dans le menu), 2 : le trait, 3 : l'ombre.
 */
#include "entrainement.h"
#include "jeu_rtype.h"
#include "programme.h"
#include "roms_rtype.h"

/* La fiche du jeu (rtype/fiche.txt), compilée par construire.sh */
extern const char FICHE_RTYPE[];

/* ---- interrupteurs DIP ---- */

#define CHOIX(nom, fr, en, v) { nom, { fr, en }, v }
static const frontal_choix VIES[] = {
	CHOIX("3", "3", "3", 0x0003), CHOIX("2", "2", "2", 0x0002), CHOIX("4", "4", "4", 0x0001), CHOIX("5", "5", "5", 0x0000),
};
static const frontal_choix OUI_BAS[] = { CHOIX("oui", "oui", "on", 0x0000), CHOIX("non", "non", "off", 0xFFFF) };
static const frontal_choix NON_BAS[] = { CHOIX("non", "non", "off", 0xFFFF), CHOIX("oui", "oui", "on", 0x0000) };
static const frontal_choix OUI_HAUT[] = { CHOIX("oui", "oui", "yes", 0xFFFF), CHOIX("non", "non", "no", 0x0000) };
static const frontal_choix BONUS[] = {
	CHOIX("100K", "100K 200K 350K 500K 700K", "100K 200K 350K 500K 700K", 0x0008),
	CHOIX("50K", "50K 150K 250K 400K 600K", "50K 150K 250K 400K 600K", 0x0000),
};
static const frontal_choix MODE_PIECES[] = {
	CHOIX("1", "1 (un réglage)", "1 (one setting)", 0x0400), CHOIX("2", "2 (pièces A et B)", "2 (coins A and B)", 0x0000),
};
static const frontal_choix PIECES[] = {
	CHOIX("1C_1C", "1 pièce, 1 crédit", "1 coin 1 credit", 0x00F0),
	CHOIX("2C_1C", "2 pièces, 1 crédit", "2 coins 1 credit", 0x00E0),
	CHOIX("3C_1C", "3 pièces, 1 crédit", "3 coins 1 credit", 0x00D0),
	CHOIX("4C_1C", "4 pièces, 1 crédit", "4 coins 1 credit", 0x00C0),
	CHOIX("5C_1C", "5 pièces, 1 crédit", "5 coins 1 credit", 0x00B0),
	CHOIX("6C_1C", "6 pièces, 1 crédit", "6 coins 1 credit", 0x00A0),
	CHOIX("8C_3C", "8 pièces, 3 crédits", "8 coins 3 credits", 0x0010),
	CHOIX("5C_3C", "5 pièces, 3 crédits", "5 coins 3 credits", 0x0020),
	CHOIX("3C_2C", "3 pièces, 2 crédits", "3 coins 2 credits", 0x0030),
	CHOIX("2C_3C", "2 pièces, 3 crédits", "2 coins 3 credits", 0x0040),
	CHOIX("1C_2C", "1 pièce, 2 crédits", "1 coin 2 credits", 0x0090),
	CHOIX("1C_3C", "1 pièce, 3 crédits", "1 coin 3 credits", 0x0080),
	CHOIX("1C_4C", "1 pièce, 4 crédits", "1 coin 4 credits", 0x0070),
	CHOIX("1C_5C", "1 pièce, 5 crédits", "1 coin 5 credits", 0x0060),
	CHOIX("1C_6C", "1 pièce, 6 crédits", "1 coin 6 credits", 0x0050),
	CHOIX("gratuit", "jeu gratuit", "free play", 0x0000),
};
static const frontal_choix PIECE_A[] = {
	CHOIX("1C_1C", "1 pièce, 1 crédit", "1 coin 1 credit", 0x0030),
	CHOIX("2C_1C", "2 pièces, 1 crédit", "2 coins 1 credit", 0x0020),
	CHOIX("3C_1C", "3 pièces, 1 crédit", "3 coins 1 credit", 0x0010),
	CHOIX("5C_1C", "5 pièces, 1 crédit", "5 coins 1 credit", 0x0000),
};
static const frontal_choix PIECE_B[] = {
	CHOIX("1C_2C", "1 pièce, 2 crédits", "1 coin 2 credits", 0x00C0),
	CHOIX("1C_3C", "1 pièce, 3 crédits", "1 coin 3 credits", 0x0080),
	CHOIX("1C_5C", "1 pièce, 5 crédits", "1 coin 5 credits", 0x0040),
	CHOIX("1C_6C", "1 pièce, 6 crédits", "1 coin 6 credits", 0x0000),
};
static const frontal_choix MEUBLE[] = {
	CHOIX("debout", "debout", "upright", 0x0000), CHOIX("cocktail", "cocktail", "cocktail", 0x0200),
};
static const frontal_choix DIFFICULTE[] = {
	CHOIX("normal", "normale", "normal", 0x0800), CHOIX("difficile", "difficile", "hard", 0x0000),
};
#undef CHOIX

#define N(t) ((int)(sizeof(t) / sizeof((t)[0])))
/* clé, textes, emplacement, masque, condition (masque, valeur), choix, change le jeu, lu au démarrage seulement */
static const frontal_dip DIPS[] = {
	{ "vies", { "Vies", "Lives" }, "SW1:1,2", 0x0003, 0, 0, VIES, N(VIES), 0, 0 },
	{ "difficulte", { "Difficulté", "Difficulty" }, "SW2:4", 0x0800, 0, 0, DIFFICULTE, N(DIFFICULTE), 0, 0 },
	{ "bonus", { "Vies en plus", "Bonus life" }, "SW1:4", 0x0008, 0, 0, BONUS, N(BONUS), 0, 0 },
	{ "continuer", { "Continuer", "Allow continue" }, "SW2:5", 0x1000, 0, 0, OUI_HAUT, N(OUI_HAUT), 0, 0 },
	{ "sons_demo", { "Son en démo", "Demo sounds" }, "SW1:3", 0x0004, 0, 0, OUI_BAS, N(OUI_BAS), 0, 0 },
	{ "mode_pieces", { "Monnayeur", "Coin mode" }, "SW2:3", 0x0400, 0, 0, MODE_PIECES, N(MODE_PIECES), 0, 0 },
	{ "pieces", { "Prix", "Coinage" }, "SW1:5-8", 0x00F0, 0x0400, 0x0400, PIECES, N(PIECES), 0, 0 },
	{ "piece_a", { "Pièce A", "Coin A" }, "SW1:5,6", 0x0030, 0x0400, 0x0000, PIECE_A, N(PIECE_A), 0, 0 },
	{ "piece_b", { "Pièce B", "Coin B" }, "SW1:7,8", 0x00C0, 0x0400, 0x0000, PIECE_B, N(PIECE_B), 0, 0 },
	{ "ecran_retourne", { "Écran retourné", "Flip screen" }, "SW2:1", 0x0100, 0, 0, NON_BAS, N(NON_BAS), 0, 0 },
	{ "meuble", { "Meuble", "Cabinet" }, "SW2:2", 0x0200, 0, 0, MEUBLE, N(MEUBLE), 0, 0 },
	{ "mode_arret", { "Mode arrêt", "Stop mode" }, "SW2:6",
	  0x2000, 0, 0, NON_BAS, N(NON_BAS), 0, 0 },
	{ "invulnerable", { "Invulnérabilité", "Invulnerability" }, "SW2:7", 0x4000, 0, 0, NON_BAS, N(NON_BAS), 1, 0 },
	{ "mode_test", { "Mode test", "Service mode" }, "SW2:8", 0x8000, 0, 0, NON_BAS, N(NON_BAS), 0, 1 },
};

/* ---- la carte : la M72, le programme en quatre ROM de 64 Ko ---- */

static void preparer_carte(m72_carte *carte, uint8_t *const regions[JEU_M72_REGIONS])
{
	const uint8_t *p = regions[JEU_M72_PROGRAMME];
	m72_initialiser(carte);
	m72_charger_programme(carte, p, p + 0x10000, p + 0x20000, p + 0x30000);
}

/* ---- ce que le rejeu compare à l'oracle de MAME (tools/game_profile.py) ---- */

static const m72_temoin TEMOINS[] = {
	{ "niveau", 0x42FCD }, { "boucle", 0x42F2D }, { "vaisseau_x", 0x40024 }, { "vaisseau_y", 0x40028 },
	{ "port0_lu", 0x42040 }, { "commandes", 0x42F21 },
};

static const jeu_m72 JEU_RTYPE = {
	"R-Type", "rtype", FICHE_RTYPE, &greffon_entrainement,
	M72_MODELE_M72,
	{ RTYPE_TAILLE_PROGRAMME, 0, 0, RTYPE_TAILLE_SPRITES, RTYPE_TAILLE_TUILES, RTYPE_TAILLE_TUILES },
	ROMS_RTYPE, 0, "rtype.zip", preparer_carte,
	DIPS, N(DIPS), M72_DSW_REPOS,
	programme_entrees, 0, programme_reprises, 0,
	0, NULL, 0,                          /* le mélange direct : une seule puce du son */
	" !,./0123456789;?ABCDEFGHIJKLMNOPQRSTUVWXYZ", 1, 2, 3, -1,   /* (pas de « : » : le frontal le compose) */
	/* l'écoute en lecture va jusqu'à la table des boîtes de collision (collision_boites), pour l'affichage
	 * d'entraînement */
	0x1FFFF, entrainement_lecture,
	2,                                   /* 2 : le V30 avec m_EA (ea), et le point de reprise */
	M72_ZONES_RTYPE, 7, TEMOINS, N(TEMOINS), 0x42F18,
	0x0040, 0x00D0, 0x00DD,              /* la boucle de fond, le point d'attente de P6 */
	0, 0,                                /* l'écran de la borne dans son sens, la police droite */
	0,                                   /* « Sans ralentissements » dès la mise sous tension */
};

const jeu_m72 *jeu_rtype(void)
{
	/* (les nombres des tables écrites ailleurs ne sont pas des constantes en C : posés ici) */
	static jeu_m72 jeu;
	if (!jeu.nom)
	{
		jeu = JEU_RTYPE;
		jeu.n_roms = N_ROMS_RTYPE;
		jeu.n_entrees = programme_nombre_entrees;
		jeu.n_reprises = programme_nombre_reprises;
	}
	return &jeu;
}
