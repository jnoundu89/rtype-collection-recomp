/*
 * rtype2/ports/sdl : R-Type II, le jeu. Sa description pour le port commun de la famille M72
 * (irem-m72/port/jeu_m72.h) : la carte M84 et ses ROM, les interrupteurs, le programme du V30 traduit par ArcRecomp
 * (le C exact, build/generated/), le son par le haut-parleur avec les voix du DAC (musique et voix réglables à part),
 * la police de la borne et ce que le rejeu compare à l'oracle de MAME. Tout le reste (machine, son, image, rejeu) est
 * commun (dettes de code, 2026-12-14).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les interrupteurs DIP sont ceux de R-Type II dans MAME 0.289 (INPUT_PORTS rtype2, COIN_MODE_1 et COIN_MODE_2_A de
 * m72.cpp), avec les mêmes valeurs par défaut (M84_DSW_REPOS, 0xF7FF). R-Type II n'a pas d'interrupteur
 * d'invulnérabilité : l'entraînement la tient en mémoire (fiche.txt).
 *
 * La carte M84 diffère de la M72 de R-Type (P8b) : le programme de 512 Ko, la ROM du Z80 et celle des voix
 * (m72_charger_m84), le DAC des voix (le haut-parleur de son_m72.c), le rendu des plans (le format de tuile de la M84).
 *
 * La police de la borne : les tuiles aux codes ASCII de la région des tuiles, relevées le 2026-12-10 (écran titre :
 * « 1 PLAYER 1 COIN », « CREDIT 00 », « IREM CORP. ») : l'espace, « ! », « , », « . », « / », les chiffres et les
 * capitales. Le deux-points, « ? » et le tiret n'y sont pas (tuiles vides) : la petite police du frontal les dessine.
 * Stylos : 0xA le fond (transparent dans le menu), 1 le trait, 4 l'ombre.
 */
#include "jeu_rtype2.h"
#include "programme.h"
#include "roms_rtype2.h"

/* La fiche du jeu (rtype2/fiche.txt), compilée par construire.sh */
extern const char FICHE_RTYPE2[];

/* ---- interrupteurs DIP ---- */

#define CHOIX(nom, fr, en, v) { nom, { fr, en }, v }
static const frontal_choix VIES[] = {
	CHOIX("3", "3", "3", 0x0003), CHOIX("2", "2", "2", 0x0002), CHOIX("4", "4", "4", 0x0001), CHOIX("5", "5", "5", 0x0000),
};
static const frontal_choix DIFFICULTE[] = {
	CHOIX("normal", "normale", "normal", 0x000C), CHOIX("facile", "facile", "easy", 0x0008),
	CHOIX("difficile", "difficile", "hard", 0x0004), CHOIX("tres_difficile", "très difficile", "hardest", 0x0000),
};
static const frontal_choix NON_BAS[] = { CHOIX("non", "non", "off", 0xFFFF), CHOIX("oui", "oui", "on", 0x0000) };
static const frontal_choix OUI_HAUT[] = { CHOIX("oui", "oui", "on", 0xFFFF), CHOIX("non", "non", "off", 0x0000) };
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
	CHOIX("debout", "debout", "upright", 0x1000), CHOIX("debout_2j", "debout, 2 joueurs", "upright (2P)", 0x0000),
	CHOIX("cocktail", "cocktail", "cocktail", 0x1800),
};
#undef CHOIX

#define N(t) ((int)(sizeof(t) / sizeof((t)[0])))
/* clé, textes, emplacement, masque, condition (masque, valeur), choix, change le jeu, lu au démarrage seulement */
static const frontal_dip DIPS[] = {
	{ "vies", { "Vies", "Lives" }, "SW1:1,2", 0x0003, 0, 0, VIES, N(VIES), 0, 0 },
	{ "difficulte", { "Difficulté", "Difficulty" }, "SW1:3,4", 0x000C, 0, 0, DIFFICULTE, N(DIFFICULTE), 0, 0 },
	{ "sons_demo", { "Son en démo", "Demo sounds" }, "SW2:2", 0x0200, 0, 0, OUI_HAUT, N(OUI_HAUT), 0, 0 },
	{ "mode_pieces", { "Monnayeur", "Coin mode" }, "SW2:3", 0x0400, 0, 0, MODE_PIECES, N(MODE_PIECES), 0, 0 },
	{ "pieces", { "Prix", "Coinage" }, "SW1:5-8", 0x00F0, 0x0400, 0x0400, PIECES, N(PIECES), 0, 0 },
	{ "piece_a", { "Pièce A", "Coin A" }, "SW1:5,6", 0x0030, 0x0400, 0x0000, PIECE_A, N(PIECE_A), 0, 0 },
	{ "piece_b", { "Pièce B", "Coin B" }, "SW1:7,8", 0x00C0, 0x0400, 0x0000, PIECE_B, N(PIECE_B), 0, 0 },
	{ "ecran_retourne", { "Écran retourné", "Flip screen" }, "SW2:1", 0x0100, 0, 0, NON_BAS, N(NON_BAS), 0, 0 },
	{ "meuble", { "Meuble", "Cabinet" }, "SW2:4,5", 0x1800, 0, 0, MEUBLE, N(MEUBLE), 0, 0 },
	{ "mode_arret", { "Mode arrêt", "Stop mode" }, "SW2:6",
	  0x2000, 0, 0, NON_BAS, N(NON_BAS), 0, 0 },
	{ "mode_test", { "Mode test", "Service mode" }, "SW2:8", 0x8000, 0, 0, NON_BAS, N(NON_BAS), 0, 1 },
};

/* ---- les puces du son : la musique (YM2151) et les voix (DAC), réglables à part (son_m72.c, son_m72_gains) ---- */

static const frontal_puce_son PUCES_SON[] = {
	{ "musique", { "Musique", "Music" }, 0 },
	/* -3 dB par défaut, le choix de l'utilisateur : plus d'écrêtage dans la sortie (longue : 19 échantillons à 0 dB, aucun
	 * à -3 dB) */
	{ "voix", { "Voix", "Voices" }, -3 },
};

/* ---- la carte : la M84 ---- */

static void preparer_carte(m72_carte *carte, uint8_t *const regions[JEU_M72_REGIONS])
{
	m72_initialiser_modele(carte, M72_MODELE_M84);
	m72_charger_m84(carte, regions[JEU_M72_PROGRAMME], regions[JEU_M72_SON], regions[JEU_M72_VOIX]);
}

/* ---- ce que le rejeu compare à l'oracle de MAME (tools/game_profile.py) : le vaisseau en jeu, l'octet de
 * réentrée ---- */

static const m72_temoin TEMOINS[] = { { "vivant", 0xE0010 }, { "reentree", 0xE3803 } };

static const jeu_m72 JEU_RTYPE2 = {
	"R-Type II", "rtype2", FICHE_RTYPE2, NULL,
	M72_MODELE_M84,
	{ RTYPE2_TAILLE_PROGRAMME, RTYPE2_TAILLE_SON, RTYPE2_TAILLE_VOIX, RTYPE2_TAILLE_SPRITES, RTYPE2_TAILLE_TUILES, 0 },
	ROMS_RTYPE2, 0, "rtype2.zip", preparer_carte,
	DIPS, N(DIPS), M84_DSW_REPOS,
	programme_entrees, 0, programme_reprises, 0,
	1, PUCES_SON, N(PUCES_SON),          /* le haut-parleur : la musique (YM2151) et les voix (DAC) */
	" !,./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ", 0xA, 1, 4, -1,
	0x81, NULL,                          /* l'écoute en lecture : le seul vecteur de l'interruption de trame */
	1,
	M72_ZONES_RTYPE2, 7, TEMOINS, N(TEMOINS), 0xE3803,
	0x1040, 0x00F3, 0x00F4,              /* la boucle de fond (0x104F4, « BR 104F4h » après EI), le point d'attente de
	                                      * R2d */
	0, 0,                                /* l'écran de la borne dans son sens, la police droite */
	0,                                   /* « Sans ralentissements » dès la mise sous tension */
};

const jeu_m72 *jeu_rtype2(void)
{
	/* (les nombres des tables écrites ailleurs ne sont pas des constantes en C : posés ici) */
	static jeu_m72 jeu;
	if (!jeu.nom)
	{
		jeu = JEU_RTYPE2;
		jeu.n_roms = N_ROMS_RTYPE2;
		jeu.n_entrees = programme_nombre_entrees;
		jeu.n_reprises = programme_nombre_reprises;
	}
	return &jeu;
}
