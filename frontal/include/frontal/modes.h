/*
 * frontal : les modes de jeu (bonus), d'après la section [modes] de la fiche : Arcade avec bilan, boss rush, second
 * tour direct.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Rien n'est écrit dans la mémoire du jeu en dehors des recettes d'entraînement (recettes.c, vérifiées contre MAME) :
 * les modes mettent des pièces et appuient sur Départ comme un joueur (les entrées posées après la trame), et lisent
 * la partie par infos.c et les évènements de [succes].
 *
 * - Arcade : la borne remise sous tension ; à la trame « pieces », autant de pièces que de crédits choisis (une toutes
 *   les 12 trames, tenue 6), puis la pièce ne répond plus jusqu'à la fin de la partie (retour à l'attente) ; un bilan.
 * - Boss rush : une courte partie par boss, reprise de l'état gardé juste avant lui (boss.h : l'équipement de la fiche,
 *   la musique du niveau où elle en serait), que le joueur règle avant chaque départ. Mourir laisse voir l'explosion, puis
 *   reprend le même départ avec un vaisseau de moins ; le dernier perdu,
 *   l'écran CONTINUE du jeu (une pièce y est mise), qui reprend le même boss avec tous les vaisseaux. Le niveau qui
 *   change (le boss battu) fige l'image derrière un carton « Boss suivant ». Le score est la somme. Un bilan à la fin.
 *   [modes] vies_icones = ADRESSE, PAS, PLEINE, VIDE : la tuile du premier vaisseau en réserve dans le bandeau, le pas de
 *   l'un à l'autre, la tuile d'un vaisseau et celle d'une case vide.
 * - Second tour : la borne arrive sans image à la trame de « lancement », une pièce, Départ, la recette
 *   « second_tour » ; un bilan à la fin de la partie.
 * Une partie dans un mode est marquée (records à part, pas de succès).
 */
#ifndef FRONTAL_MODES_H
#define FRONTAL_MODES_H

#include <stddef.h>
#include <stdint.h>

#include "frontal/machine.h"
#include "frontal/recettes.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { MODE_AUCUN, MODE_ARCADE, MODE_BOSS, MODE_TOUR, MODE_DEPART, MODE_DEFI, MODE_NOMBRE };
/* Ce que demande modes_trame */
enum { MODES_RIEN, MODES_CARTON, MODES_REPRENDRE, MODES_BILAN };

#define MODES_CREDITS 8

/* Lit [modes] dans le texte de la fiche (section absente : aucun mode). Rend 0, ou 1 avec le message. */
int modes_brancher(const frontal_machine *m, const char *texte_fiche, char *erreur, size_t taille);
int modes_present(void);
/* Le mode est-il possible avec cette fiche ? */
int modes_disponible(int mode);
int modes_n_credits(void);
int modes_credits(int i);
/* Les crédits choisis dans le menu (un indice de la liste) */
int modes_credits_index(void);
void modes_credits_regler(int i);

/* Le menu choisit un mode (credits : l'indice dans la liste) : il partira à la prochaine mise sous tension */
void modes_choisir(int mode, int credits);
/* (debug, « Aller à ») Une partie qui commence avec ces recettes, lancée sans image ; le mode s'arrête dès qu'elle commence, sans
 * bilan. Rend 0 si la fiche n'a pas de lancement. */
int modes_choisir_depart(const frontal_recettes_choix *c);
int modes_choisi(void);
/* À chaque mise sous tension, après scores_mise_sous_tension : un mode choisi devient actif (sa marque est posée), sinon
 * le mode en cours s'arrête sans bilan (Recommencer, un chargement). */
void modes_mise_sous_tension(void);
int modes_actif(void);
/* La trame où la borne arrive, sans image, avant que le mode ne commence (0 : aucune) */
uint32_t modes_preparation(void);
/* La borne y est arrivée (avant d'y poser les entrées) : la pièce et Départ suivent */
void modes_lancer(void);
/* Le boss en cours (0 : le premier), ou -1 hors du boss rush : le départ que le frontal reprend (boss_etat) */
int modes_boss(void);
/* Les vaisseaux en réserve du boss rush, ou -1 (pas encore lus) */
int modes_reserve(void);
/* Son état vient d'être repris : au lancement, après un carton (c'est alors le boss suivant), ou après MODES_REPRENDRE */
void modes_boss_repris(void);
/* Les recettes du mode (NULL : celles des réglages) */
const frontal_recettes_choix *modes_recettes(void);
/* Les entrées de la trame, posées après elle : les pièces et Départ du mode, la pièce bloquée en Arcade */
void modes_entrees(uint32_t numero, uint32_t joueurs[FRONTAL_JOUEURS]);
/* À la fin de la trame (après succes_trame) : 'mort' et 'continuation', les évènements de [succes] de la trame */
int modes_trame(int mort, int continuation);
/* Le texte du carton « Boss suivant » (rend 0 sans carton) */
int modes_carton(char *texte, size_t taille, int langue);
/* Arrête le mode en cours (menu) ; le bilan reste lisible */
void modes_arreter(void);

typedef struct modes_bilan {
	int mode;
	int64_t score;                      /* -1 : inconnu */
	int vies_perdues, continues;
	int boss_battus, n_boss;            /* boss rush */
	char lieu[64];                      /* le plus loin atteint ("" : inconnu) */
	int fini;                           /* boss rush : tous les boss battus */
} modes_bilan;
/* Le bilan du dernier mode fini (rend 0 s'il n'y en a pas) */
int modes_bilan_lire(modes_bilan *b);
const char *modes_nom(int mode, int langue);

#ifdef __cplusplus
}
#endif

#endif
