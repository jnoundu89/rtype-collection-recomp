/*
 * rtypeleo/ports/sdl : R-Type Leo, le jeu. Sa description pour le port commun de la famille M92 (irem-m92/port/jeu_m92.h) :
 * la carte M92 et ses ROM, les interrupteurs, les programmes du V33 et du V35 traduits par ArcRecomp (le C exact,
 * build/gen et build/gen35), la police de la borne.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les interrupteurs DIP sont ceux de R-Type Leo dans MAME 0.289 (INPUT_PORTS m92_2player et rtypeleo de m92.cpp, avec
 * IREM_COIN_MODE_1_NEW_HIGH et IREM_COIN_MODE_2_HIGH de iremipt.h), valeurs par défaut comprises (0xFFBF : 3 vies, difficulté
 * normale, continuer, sons de démo, un monnayeur, 1 pièce 1 crédit). « Flip Screen » et « Coin Slots » ne sont pas offerts :
 * la carte ne retourne pas l'image, et les deux monnayeurs sont communs.
 */
#include "jeu_rtypeleo.h"
#include "collection_rtypeleo.h"

#include "programme.h"
#include "roms_rtypeleo.h"

/* La fiche du jeu (rtypeleo/fiche.txt), compilée par construire.sh */
extern const char FICHE_RTYPELEO[];
/* Le programme du V35 renommé (construire_jeu.sh : v35p_). La table de déchiffrement de ses opcodes n'est pas dans le jeu (elle
 * sort de MAME) : tout le code que l'analyse atteint est traduit, et l'interpréteur de secours n'a jamais servi au V35 (nec_v35.inc,
 * perdre_v35, pour une adresse qui manquerait) */
extern const v30_entree v35p_programme_entrees[];
extern const size_t v35p_programme_nombre_entrees;
extern const v30_reprise v35p_programme_reprises[];
extern const size_t v35p_programme_nombre_reprises;

#define CHOIX(nom, fr, en, v) { nom, { fr, en }, v }
static const frontal_choix VIES[] = {
	CHOIX("3", "3", "3", 0x0003), CHOIX("2", "2", "2", 0x0002), CHOIX("4", "4", "4", 0x0001), CHOIX("5", "5", "5", 0x0000),
};
static const frontal_choix DIFFICULTE[] = {
	CHOIX("normal", "normale", "normal", 0x000C), CHOIX("facile", "facile", "easy", 0x0008),
	CHOIX("difficile", "difficile", "hard", 0x0004), CHOIX("tres_facile", "très facile", "very easy", 0x0000),
};
static const frontal_choix OUI_HAUT[] = { CHOIX("oui", "oui", "yes", 0xFFFF), CHOIX("non", "non", "no", 0x0000) };
static const frontal_choix SONS_DEMO[] = { CHOIX("oui", "oui", "on", 0x0000), CHOIX("non", "non", "off", 0xFFFF) };
static const frontal_choix MODE_PIECES[] = {
	CHOIX("1", "1 (un réglage)", "1 (one setting)", 0x0800), CHOIX("2", "2 (pièces A et B)", "2 (coins A and B)", 0x0000),
};
static const frontal_choix PIECES[] = {
	CHOIX("1C_1C", "1 pièce, 1 crédit", "1 coin 1 credit", 0xF000),
	CHOIX("2C_1C", "2 pièces, 1 crédit", "2 coins 1 credit", 0xE000),
	CHOIX("3C_1C", "3 pièces, 1 crédit", "3 coins 1 credit", 0xD000),
	CHOIX("4C_1C", "4 pièces, 1 crédit", "4 coins 1 credit", 0xC000),
	CHOIX("5C_1C", "5 pièces, 1 crédit", "5 coins 1 credit", 0xB000),
	CHOIX("6C_1C", "6 pièces, 1 crédit", "6 coins 1 credit", 0xA000),
	CHOIX("3C_2C", "3 pièces, 2 crédits", "3 coins 2 credits", 0x3000),
	CHOIX("4C_3C", "4 pièces, 3 crédits", "4 coins 3 credits", 0x2000),
	CHOIX("2C_3C", "2 pièces, 3 crédits", "2 coins 3 credits", 0x4000),
	CHOIX("1C_2C", "1 pièce, 2 crédits", "1 coin 2 credits", 0x9000),
	CHOIX("1C_3C", "1 pièce, 3 crédits", "1 coin 3 credits", 0x8000),
	CHOIX("1C_4C", "1 pièce, 4 crédits", "1 coin 4 credits", 0x7000),
	CHOIX("1C_5C", "1 pièce, 5 crédits", "1 coin 5 credits", 0x6000),
	CHOIX("1C_6C", "1 pièce, 6 crédits", "1 coin 6 credits", 0x5000),
	CHOIX("2_pour_commencer", "2 pièces pour commencer, 1 pour continuer", "2 coins to start, 1 to continue", 0x1000),
	CHOIX("jeu_libre", "jeu libre", "free play", 0x0000),
};
static const frontal_choix PIECE_A[] = {
	CHOIX("1C_1C", "1 pièce, 1 crédit", "1 coin 1 credit", 0x3000),
	CHOIX("2C_1C", "2 pièces, 1 crédit", "2 coins 1 credit", 0x2000),
	CHOIX("3C_1C", "3 pièces, 1 crédit", "3 coins 1 credit", 0x1000),
	CHOIX("5C_1C", "5 pièces, 1 crédit", "5 coins 1 credit", 0x0000),
};
static const frontal_choix PIECE_B[] = {
	CHOIX("1C_2C", "1 pièce, 2 crédits", "1 coin 2 credits", 0xC000),
	CHOIX("1C_3C", "1 pièce, 3 crédits", "1 coin 3 credits", 0x8000),
	CHOIX("1C_5C", "1 pièce, 5 crédits", "1 coin 5 credits", 0x4000),
	CHOIX("1C_6C", "1 pièce, 6 crédits", "1 coin 6 credits", 0x0000),
};
#undef CHOIX

#define N(t) ((int)(sizeof(t) / sizeof((t)[0])))
/* clé, textes, emplacement, masque, condition (masque, valeur), choix, change le jeu, lu au démarrage seulement */
static const frontal_dip DIPS[] = {
	{ "vies", { "Vies", "Lives" }, "SW1:1,2", 0x0003, 0, 0, VIES, N(VIES), 0, 0 },
	{ "difficulte", { "Difficulté", "Difficulty" }, "SW1:3,4", 0x000C, 0, 0, DIFFICULTE, N(DIFFICULTE), 0, 0 },
	{ "continuer", { "Continuer", "Allow continue" }, "SW1:6", 0x0020, 0, 0, OUI_HAUT, N(OUI_HAUT), 0, 0 },
	{ "sons_demo", { "Son en démo", "Demo sounds" }, "SW1:7", 0x0040, 0, 0, SONS_DEMO, N(SONS_DEMO), 0, 0 },
	{ "mode_pieces", { "Monnayeur", "Coin mode" }, "SW2:4", 0x0800, 0, 0, MODE_PIECES, N(MODE_PIECES), 0, 0 },
	{ "pieces", { "Prix", "Coinage" }, "SW2:5-8", 0xF000, 0x0800, 0x0800, PIECES, N(PIECES), 0, 0 },
	{ "piece_a", { "Pièce A", "Coin A" }, "SW2:5,6", 0x3000, 0x0800, 0x0000, PIECE_A, N(PIECE_A), 0, 0 },
	{ "piece_b", { "Pièce B", "Coin B" }, "SW2:7,8", 0xC000, 0x0800, 0x0000, PIECE_B, N(PIECE_B), 0, 0 },
};

/* ---- les puces du son : la musique (YM2151) et les bruitages (GA20, qui porte aussi les percussions de la musique :
 * mesuré, 5 ou 6 échantillons par fenêtre de 160 trames sur chaque musique) ---- */
static const frontal_puce_son PUCES_SON[] = {
	{ "musique", { "Musique", "Music" }, 0 },
	{ "bruitages", { "Bruitages", "Effects" }, 0 },
};

/* La police de la borne : les tuiles aux codes ASCII de gfx1 (relevées le 2026-12-16), fond au stylo 0, ombre au stylo F, le
 * trait en dégradé (stylos 1, B, C, D) ; chiffres, capitales et le deux-points */
static const char SIGNES[] = " 0123456789:ABCDEFGHIJKLMNOPQRSTUVWXYZ";

static const jeu_m92 JEU_RTYPELEO = {
	"R-Type Leo", "rtypeleo", FICHE_RTYPELEO, NULL,
	{ 0xC0000u, 0x20000u, 0x200000u, 0x400000u, 0x80000u },
	ROMS_RTYPELEO, 0, "rtypeleo.zip",
	DIPS, N(DIPS), 0xFFBFu,
	programme_entrees, 0, programme_reprises, 0,
	v35p_programme_entrees, 0, v35p_programme_reprises, 0,
	NULL, 0x841,
	SIGNES, 0x0, 0xF, -1,
	1,
	PUCES_SON, N(PUCES_SON),
	0,
};

const jeu_m92 *jeu_rtypeleo(void)
{
	/* (les nombres des tables écrites ailleurs ne sont pas des constantes en C : posés ici) */
	static jeu_m92 jeu;
	if (!jeu.nom)
	{
		jeu = JEU_RTYPELEO;
		jeu.n_roms = N_ROMS_RTYPELEO;
		jeu.n_entrees_v33 = programme_nombre_entrees;
		jeu.n_reprises_v33 = programme_nombre_reprises;
		jeu.n_entrees_v35 = v35p_programme_nombre_entrees;
		jeu.n_reprises_v35 = v35p_programme_nombre_reprises;
	}
	return &jeu;
}

frontal_collection_jeu collection_rtypeleo(void)
{
	return jeu_m92_collection(jeu_rtypeleo());
}
