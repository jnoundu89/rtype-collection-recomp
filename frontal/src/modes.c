/*
 * frontal : les modes de jeu (voir modes.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/modes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "frontal/boss.h"
#include "frontal/defis.h"
#include "frontal/fiche_f4.h"
#include "frontal/infos.h"
#include "frontal/reglages.h"
#include "frontal/sauvegardes.h"
#include "frontal/scores.h"

/* La pièce de l'Arcade : tenue 6 trames, une toutes les 12 (mesuré : R-Type et R-Type II les comptent toutes) */
#define PIECE_TENUE 6u
#define PIECE_PAS 12u
/* La fin de la partie : hors partie tant de trames de suite */
#define FIN_TRAMES 60u
/* Après une mort, le temps de voir l'explosion avant de reprendre le départ du boss */
#define APRES_MORT 110u

static const frontal_machine *machine;
static int present;
static int credits[MODES_CREDITS], n_credits;
static uint32_t pieces;
static uint32_t lancement_piece, lancement_depart;
static char second_tour[128];

/* l'état */
static int choisi = MODE_AUCUN, credits_choisis;
static int actif = MODE_AUCUN;
static int credits_mode;
static int segment;                     /* boss rush : le boss en cours */
static int segment_neuf;                /* le départ du boss vient d'être repris : sa première trame */
static uint32_t t_tour;                 /* trames depuis le lancement (second tour) */
static int tour_lance;                  /* la borne est arrivée à la trame du lancement (second tour) */
static int64_t vies, vies_pleines;      /* boss rush : les vaisseaux en réserve, gardés d'un départ à l'autre (-1 : pas lus) */
static struct { uint32_t adresse, pas, pleine, vide; } icones;   /* les vaisseaux du bandeau (adresse 0 : aucun) */
static int relance_due;                 /* CONTINUE pris : le même boss repart quand le vaisseau revient */
static frontal_reglages recettes_mode;
static int partie_vue, lieu_depart_ok, carton;
static uint32_t lieu_depart_n, lieu_depart_t, hors_trames, piece_continuation, attente;
static uint32_t plus_loin;              /* tour * 1000 + niveau, le plus loin atteint */
static int64_t score_segment, score_base, score_total;
static modes_bilan bilan;
static int bilan_present;

static const char *const NOMS[MODE_NOMBRE][2] = {
	{ "", "" }, { "Arcade", "Arcade" }, { "Boss rush", "Boss rush" }, { "Second tour", "Second loop" }, { "", "" }, { "", "" },
};
static const char *const MARQUES[MODE_NOMBRE] = { "", "arcade", "boss_rush", "second_tour", "entrainement", "defi" };
static frontal_recettes_choix depart_direct;

/* ---- la fiche ---- */

static int ligne(void *contexte, const char *cle, char *valeur)
{
	(void)contexte;
	char *parts[4];
	if (!strcmp(cle, "arcade_credits"))
	{
		n_credits = 0;
		for (char *p = strtok(valeur, ","); p && n_credits < MODES_CREDITS; p = strtok(NULL, ","))
		{
			uint32_t v = 0;
			if (fiche_f4_nombre(fiche_f4_rogner(p), &v) != 0 || v < 1 || v > 9)
				return 1;
			credits[n_credits++] = (int)v;
		}
		return n_credits == 0;
	}
	if (!strcmp(cle, "vies_icones"))
	{
		uint32_t *const v[4] = { &icones.adresse, &icones.pas, &icones.pleine, &icones.vide };
		char *p = strtok(valeur, ",");
		for (int i = 0; i < 4; i++, p = strtok(NULL, ","))
			if (!p || fiche_f4_nombre(fiche_f4_rogner(p), v[i]) != 0)
				return 1;
		return 0;
	}
	if (!strcmp(cle, "pieces"))
		return fiche_f4_nombre(valeur, &pieces);
	if (!strcmp(cle, "lancement"))
	{
		if (fiche_f4_morceaux(valeur, parts, 4) != 2 || fiche_f4_nombre(parts[0], &lancement_piece) != 0
			|| fiche_f4_nombre(parts[1], &lancement_depart) != 0 || lancement_depart <= lancement_piece)
			return 1;
		return 0;
	}
	if (!strcmp(cle, "second_tour"))
	{
		snprintf(second_tour, sizeof(second_tour), "%s", valeur);
		return 0;
	}
	return boss_lire_ligne(machine, cle, valeur) != 1;
}

/* Les recettes du mode : celles de la liste (« clé=valeur,... »), comme --recettes du rejeu */
static int recettes_de(const char *cles)
{
	char liste[512];
	recettes_defaut(&recettes_mode.entrainement);
	snprintf(liste, sizeof(liste), "%s", cles);
	for (char *p = strtok(liste, ","); p; p = strtok(NULL, ","))
	{
		char *egal = strchr(p, '=');
		if (!egal)
			return 1;
		*egal = 0;
		if (reglages_lire_entrainement(&recettes_mode, fiche_f4_rogner(p), fiche_f4_rogner(egal + 1)) != 0)
			return 1;
	}
	return 0;
}

int modes_brancher(const frontal_machine *m, const char *texte_fiche, char *erreur, size_t taille)
{
	machine = m;
	present = n_credits = 0;
	boss_oublier();
	pieces = lancement_piece = lancement_depart = 0;
	second_tour[0] = 0;
	memset(&icones, 0, sizeof(icones));
	actif = choisi = MODE_AUCUN;
	if (fiche_f4_section(texte_fiche, "modes", ligne, NULL, &present, erreur, taille) != 0)
	{
		present = 0;
		return 1;
	}
	if (!present)
		return 0;
	/* chaque recette doit se lire (une faute de la fiche se voit au lancement, pas au milieu d'un boss rush) */
	const int refuse = boss_verifier(lancement_piece, lancement_depart);
	if (refuse)
	{
		snprintf(erreur, taille, "[modes] : boss %d refusé (recette, équipement ou VBLANK)", refuse);
		present = 0;
		return 1;
	}
	if (second_tour[0] && recettes_de(second_tour) != 0)
	{
		snprintf(erreur, taille, "[modes] : recette du second tour refusée : %s", second_tour);
		present = 0;
		return 1;
	}
	return 0;
}

int modes_present(void)
{
	return present;
}

int modes_disponible(int mode)
{
	if (!present || !machine->lire)
		return 0;
	switch (mode)
	{
	case MODE_ARCADE: return n_credits > 0 && pieces > 0;
	case MODE_BOSS: return boss_nombre() > 0 && lancement_piece > 0;
	case MODE_TOUR: return second_tour[0] && lancement_piece > 0;
	case MODE_DEPART: return lancement_piece > 0;
	case MODE_DEFI: return lancement_piece > 0 && defis_nombre() > 0;
	default: return 0;
	}
}

int modes_n_credits(void)
{
	return n_credits;
}

int modes_credits(int i)
{
	return i >= 0 && i < n_credits ? credits[i] : 0;
}

int modes_credits_index(void)
{
	return credits_choisis;
}

void modes_credits_regler(int i)
{
	credits_choisis = i >= 0 && i < n_credits ? i : 0;
}

const char *modes_nom(int mode, int langue)
{
	return mode > 0 && mode < MODE_NOMBRE ? NOMS[mode][langue ? 1 : 0] : "";
}

/* ---- le mode en cours ---- */

/* Le mode repart d'un état pris juste avant un boss, ou d'une pièce et de Départ */
static int par_etat(void)
{
	return actif == MODE_BOSS || (actif == MODE_DEFI && defis_boss() >= 0);
}

static int par_lancement(void)
{
	return actif == MODE_TOUR || actif == MODE_DEPART || (actif == MODE_DEFI && defis_boss() < 0);
}

static void commencer_segment(void)
{
	t_tour = 0;
	partie_vue = lieu_depart_ok = carton = relance_due = 0;
	hors_trames = piece_continuation = attente = 0;
	score_segment = score_base = -1;
	segment_neuf = 1;
	if (actif == MODE_TOUR)
		recettes_de(second_tour);
	else if (actif == MODE_DEPART)
		recettes_mode.entrainement = depart_direct;
	else if (actif == MODE_DEFI && par_lancement())
	{
		recettes_de(defis_recettes());
		recettes_mode.entrainement.depart = defis_depart();
	}
	else
		recettes_defaut(&recettes_mode.entrainement);   /* l'Arcade et les boss : rien de l'entraînement */
}

/* Le score gagné depuis le départ du boss (ou depuis le début de la partie), ajouté au total */
static void compter_score(void)
{
	if (score_segment > (score_base > 0 ? score_base : 0))
		score_total += score_segment - (score_base > 0 ? score_base : 0);
	score_segment = -1;
}

void modes_choisir(int mode, int c)
{
	choisi = modes_disponible(mode) ? mode : MODE_AUCUN;
	credits_choisis = c >= 0 && c < n_credits ? c : 0;
}

int modes_choisi(void)
{
	return choisi;
}

int modes_choisir_depart(const frontal_recettes_choix *c)
{
	if (!modes_disponible(MODE_DEPART))
		return 0;
	depart_direct = *c;
	choisi = MODE_DEPART;
	return 1;
}

void modes_mise_sous_tension(void)
{
	carton = tour_lance = 0;
	if (choisi == MODE_AUCUN)
	{
		actif = MODE_AUCUN;
		return;
	}
	actif = choisi;
	choisi = MODE_AUCUN;
	memset(&bilan, 0, sizeof(bilan));
	bilan.mode = actif;
	bilan.score = -1;
	bilan.n_boss = actif == MODE_BOSS ? boss_nombre() : 0;
	bilan_present = 0;
	if (actif == MODE_DEFI)
		defis_commencer();
	segment = actif == MODE_DEFI && par_etat() ? defis_boss() : 0;
	vies = vies_pleines = -1;
	boss_choix_oublier();
	score_total = 0;
	plus_loin = 0;
	credits_mode = credits[credits_choisis];
	commencer_segment();
	scores_marquer(MARQUES[actif]);
}

int modes_actif(void)
{
	return actif;
}

int modes_boss(void)
{
	return par_etat() ? segment + (carton ? 1 : 0) : -1;
}

int modes_reserve(void)
{
	return actif == MODE_BOSS ? (int)vies : -1;
}

uint32_t modes_preparation(void)
{
	return par_lancement() && !tour_lance ? lancement_piece : 0;
}

void modes_lancer(void)
{
	tour_lance = 1;
	t_tour = 0;
}

const frontal_recettes_choix *modes_recettes(void)
{
	return actif ? &recettes_mode.entrainement : NULL;
}

void modes_entrees(uint32_t numero, uint32_t joueurs[FRONTAL_JOUEURS])
{
	if (!actif)
		return;
	/* les pièces viennent du mode seul */
	for (int j = 0; j < FRONTAL_JOUEURS; j++)
		joueurs[j] &= ~(uint32_t)FRONTAL_PIECE;
	if (actif == MODE_ARCADE)
	{
		if (numero >= pieces && numero < pieces + PIECE_PAS * (uint32_t)credits_mode
			&& (numero - pieces) % PIECE_PAS < PIECE_TENUE)
			joueurs[0] |= FRONTAL_PIECE;
		return;
	}
	if (actif == MODE_DEFI)
		defis_entrees(&joueurs[0]);
	if (par_lancement() && tour_lance)
	{
		const uint32_t t = t_tour++, d = lancement_depart - lancement_piece;
		if (t < PIECE_TENUE)
			joueurs[0] |= FRONTAL_PIECE;
		if (t >= d && t < d + PIECE_TENUE)
			joueurs[0] |= FRONTAL_DEPART;
	}
	if (piece_continuation)
	{
		joueurs[0] |= FRONTAL_PIECE;
		piece_continuation--;
	}
}

static void finir(void)
{
	compter_score();
	bilan.score = score_total;
	bilan_present = 1;
	actif = MODE_AUCUN;
	carton = 0;
}

/* La première trame d'un départ de boss : son score et son niveau, d'où l'on compte, et les vaisseaux qui restent */
static void premiere_trame(void)
{
	segment_neuf = 0;
	if (!infos_lire("score", &score_base))
		score_base = 0;
	lieu_depart_ok = infos_lieu(&lieu_depart_n, &lieu_depart_t);
	if (vies_pleines < 0 && infos_lire("vies", &vies_pleines))
		vies = vies_pleines;
	else if (vies >= 0)
	{
		/* le jeu ne redessine son bandeau qu'à une nouvelle vie : les vaisseaux perdus sont effacés ici */
		infos_ecrire("vies", vies);
		for (int64_t i = 0; icones.adresse && i < vies_pleines; i++)
			fiche_ecrire(machine, icones.adresse + (uint32_t)i * icones.pas, 2, i < vies ? icones.pleine : icones.vide);
	}
}

/* Boss rush : la mort, le CONTINUE, le boss battu */
static int trame_boss(int mort, int continuation)
{
	uint32_t n = 0, t = 0;
	int64_t v = 0;
	if (infos_lire("vies", &v) && v > vies)
		vies = v;                               /* une vie gagnée au score */
	if (mort && vies > 0)
	{
		/* il reste un vaisseau : le même boss repart, sans repasser par le point de reprise du niveau */
		vies--;
		compter_score();
		attente = APRES_MORT;
		return MODES_RIEN;
	}
	if (continuation)
	{
		piece_continuation = PIECE_TENUE;       /* le CONTINUE est permis : une pièce est mise */
		relance_due = 1;
	}
	if (relance_due && recettes_entre_en_jeu())
	{
		vies = vies_pleines;
		compter_score();
		return MODES_REPRENDRE;
	}
	if (!lieu_depart_ok || !infos_lieu(&n, &t) || (n == lieu_depart_n && t == lieu_depart_t))
		return MODES_RIEN;
	/* le niveau a changé : le boss est battu */
	compter_score();
	bilan.boss_battus++;
	if (segment + 1 >= boss_nombre())
	{
		bilan.fini = 1;
		finir();
		return MODES_BILAN;
	}
	carton = 1;
	return MODES_CARTON;
}

int modes_trame(int mort, int continuation)
{
	if (!actif || carton || (par_lancement() && !tour_lance))
		return MODES_RIEN;
	if (actif == MODE_DEPART)
	{
		/* (la partie a commencé, ses recettes sont posées) */
		if (recettes_partie_vue())
			actif = MODE_AUCUN;
		return MODES_RIEN;
	}
	if (attente)
		return --attente ? MODES_RIEN : MODES_REPRENDRE;
	if (par_etat() && segment_neuf)
		premiere_trame();
	/* seulement après le début d'une partie : au démarrage, le test de la mémoire passe un instant pour une partie */
	const int en_partie = infos_en_partie() && recettes_partie_vue();
	if (!en_partie)
	{
		if (!partie_vue || ++hors_trames < FIN_TRAMES)
			return MODES_RIEN;
		if (actif == MODE_DEFI)
			defis_trame(0, 0, 0);
		finir();
		return MODES_BILAN;
	}
	partie_vue = 1;
	hors_trames = 0;
	bilan.vies_perdues += mort ? 1 : 0;
	bilan.continues += continuation ? 1 : 0;
	infos_lire("score", &score_segment);
	if (actif == MODE_BOSS)
		return trame_boss(mort, continuation);
	if (actif == MODE_DEFI)
	{
		const int r = defis_trame(mort, continuation, 1);
		if (r == DEFI_RIEN)
			return MODES_RIEN;
		if (r == DEFI_FINI)
		{
			finir();
			return MODES_BILAN;
		}
		vies -= r == DEFI_REPRENDRE;
		carton = r == DEFI_SUIVANT;
		attente = carton ? 0 : APRES_MORT;
		return carton ? MODES_CARTON : MODES_RIEN;
	}
	uint32_t n = 0, t = 0;
	if (infos_lieu(&n, &t) && t * 1000u + n > plus_loin)
	{
		plus_loin = t * 1000u + n;
		sauvegardes_lieu(bilan.lieu, sizeof(bilan.lieu));
	}
	return MODES_RIEN;
}

int modes_carton(char *texte, size_t taille, int langue)
{
	if (!carton || segment + 1 >= boss_nombre())
		return 0;
	snprintf(texte, taille, langue ? "Next boss: %s" : "Boss suivant : %s", boss_nom(segment + 1, langue));
	return 1;
}

void modes_boss_repris(void)
{
	segment += carton ? 1 : 0;
	commencer_segment();
	if (actif == MODE_DEFI)
		defis_segment();
}

void modes_arreter(void)
{
	if (actif == MODE_DEFI)
		defis_arreter();
	if (actif)
		finir();
	choisi = MODE_AUCUN;
}

int modes_bilan_lire(modes_bilan *b)
{
	if (!bilan_present)
		return 0;
	*b = bilan;
	return 1;
}
