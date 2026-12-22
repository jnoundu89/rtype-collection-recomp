/*
 * frontal : clavier, manettes et souris.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les manettes passent par SDL_GameController (sur le Steam Deck, Steam Input présente une manette Xbox) : la première
 * branchée est celle du joueur 1, la deuxième celle du joueur 2 ; les actions du frontal répondent à toutes. Le clavier
 * se lit par scancodes (position physique). Comme le levier de la borne (PORT_8WAY de MAME), deux directions
 * contraires appuyées ensemble s'annulent.
 *
 * Un accord (LB + RB ouvre le menu) ne fait jamais agir ses boutons seuls : vu, il les verrouille jusqu'à leur
 * relâchement ; et un bouton qui fait partie d'un accord n'agit seul qu'après trois trames tenues (55 ms) : le temps
 * que l'autre bouton arrive.
 *
 * Le tir automatique (action « tir_auto ») appuie le bouton 1 du joueur pendant la première moitié de chaque période
 * de reglages.tir_auto_trames trames, dès la trame de l'appui.
 *
 * Le menu a sa propre lecture (entrees_navigation) : croix, levier gauche, A, B, Y, flèches, Entrée, Échap, Suppr,
 * souris ; avec répétition quand on maintient une direction. Il ne dépend pas des boutons Steam et « ... » du Deck.
 */
#ifndef FRONTAL_ENTREES_H
#define FRONTAL_ENTREES_H

#include "frontal/reglages.h"

#include <SDL.h>
#include <stdint.h>

void entrees_initialiser(const frontal_reglages *r);
/* Chaque évènement SDL passe ici (manettes branchées et débranchées, capture d'un lien, souris, navigation) */
void entrees_evenement(const SDL_Event *e);
/* Relève l'état des actions (une fois par trame) */
void entrees_relever(void);
/* Départ met-il en pause en ce moment (pause_depart de la fiche) ? À dire avant chaque entrees_relever. Si oui, un
 * appui de Départ (manette ou touche) devient un appui de Pause, et Départ ne va pas au jeu jusqu'à son relâchement ;
 * sinon, l'appui entier va au jeu. 'joueurs' : bit 0 pour le joueur 1, bit 1 pour le joueur 2 (deux joueurs ensemble :
 * celui qui ne joue pas encore a besoin de Départ pour entrer dans la partie). */
void entrees_depart_pause(int joueurs);
/* La famille de la manette d'un joueur (FAMILLE_XBOX...), pour nommer ses boutons : PlayStation selon SDL ; Steam
 * Deck pour la manette du Deck, ou la manette de Steam Input quand le jeu tourne sur un Deck ; Xbox sinon. Sans
 * manette : Deck sur un Deck, Xbox ailleurs. */
int entrees_famille(int joueur);
/* 1 si le jeu tourne sur un Steam Deck (SteamDeck=1, ou la carte mère Jupiter ou Galileo) */
int entrees_sur_un_deck(void);
/* Les entrées logiques des deux joueurs (FRONTAL_HAUT...) et de la carte (FRONTAL_SERVICE) */
void entrees_joueurs(uint32_t joueurs[2], uint32_t *carte);
/* Front montant d'une action du frontal (au dernier relevé) */
int entrees_vient_d_appuyer(int action);
/* L'action est tenue (au dernier relevé) */
int entrees_tenue(int action);
/* Oublie tout ce qui est appuyé (à la fermeture du menu : la touche qui l'a fermé ne passe pas au jeu) */
void entrees_ignorer_jusqu_au_relachement(void);

/* ---- le menu ---- */
enum { NAV_RIEN, NAV_HAUT, NAV_BAS, NAV_GAUCHE, NAV_DROITE, NAV_VALIDER, NAV_RETOUR, NAV_EFFACER, NAV_CLIC,
	NAV_CLIC_DROIT, NAV_MOLETTE_HAUT, NAV_MOLETTE_BAS,
	/* (refonte du menu) X : sauver ici ; L1 ou R1 appuyé seul, ou Page préc. / Page suiv. : l'onglet voisin */
	NAV_X, NAV_ONGLET_GAUCHE, NAV_ONGLET_DROIT, NAV_PRECEDENTE, NAV_SUIVANTE };
/* Oublie la navigation en attente (à l'ouverture du menu : un A ou un Entrée du jeu ne valide rien) */
void entrees_navigation_vider(void);
/* (la barre de debug) La croix, les boutons, les tranches et les gâchettes, les flèches et les touches du menu ne vont plus au jeu ;
 * le levier gauche et les autres touches, oui */
void entrees_retenir(int oui);
/* Une gâchette tenue : -1 la gauche, 1 la droite, 0 aucune (ou les deux) */
int entrees_gachettes(void);
/* Le prochain évènement de navigation (NAV_RIEN : aucun). Les directions maintenues se répètent. */
int entrees_navigation(void);
/* La dernière direction rendue, gauche ou droite, est-elle une répétition : tenue, ou un levier pas revenu vers le centre ?
 * (le carrousel l'ignore : un appui, une borne) */
int entrees_navigation_repetee(void);
/* La souris : sa position dans la fenêtre, et si elle a bougé depuis le dernier appel */
int entrees_souris(int *x, int *y);

/* ---- la capture d'un lien (menu des commandes) ---- */
/* Commence à attendre une touche (manette = 0) ou un bouton (manette = 1) */
void entrees_capture_commencer(int manette);
/* 1 tant qu'on attend ; *lien reçoit le lien capturé quand c'est fini (rend alors 0 ; *lien vaut -9 si rien) */
int entrees_capture_en_cours(int32_t *lien);
/* Les secondes qui restent avant l'abandon de la capture */
int entrees_capture_secondes(void);

/* ---- le script d'essai (--essai) ---- */
/* La manette d'essai remplace les manettes branchées : elle est la manette du joueur 1, de la famille donnée */
void entrees_essai_commencer(void);
void entrees_essai_famille(int famille);
/* L'état voulu des boutons, des axes et des touches ; chaque changement passe aussi comme un évènement */
void entrees_essai_poser(const uint8_t boutons[SDL_CONTROLLER_BUTTON_MAX], const int16_t axes[SDL_CONTROLLER_AXIS_MAX],
	const uint8_t touches[SDL_NUM_SCANCODES]);

void entrees_fermer(void);

#endif
