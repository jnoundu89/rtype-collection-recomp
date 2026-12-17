/*
 * frontal : la vitrine de chaque jeu, ce que le menu et le carrousel en montrent, même s'il n'a jamais été lancé : son logo,
 * une démonstration entière avec son son, la police de sa borne, quelques petits bruitages pour le menu.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Tout vient du jeu lui-même, par un processus enfant à basse priorité (processus.h) : la borne mise sous tension,
 * interrupteurs au repos, sans fenêtre ni réglages. Le résultat est dans DONNÉES/apercus (vitrine.dat et demo.dat), refait si la
 * fiche change ; jamais dans git. Rien n'attend : le menu montre ce qui est prêt.
 *
 * La section [vitrine] de la fiche :
 *   accent = 0xRRGGBB                      la couleur du jeu dans le menu et le carrousel
 *   logo = VBLANK | X, Y, L, H             l'écran titre, et le rectangle du logo dans l'image (son coin : le fond)
 *   demo = VBLANK, TRAMES                  une scène de la démonstration
 *   efface = ADRESSE:TAILLE = VALEUR[, N]  écrit avant chaque trame de la scène (ses N premières) : y ôte un texte de la borne
 *   piece = COMMANDE                      le bruit de la pièce, quand le jeu est choisi dans le carrousel
 *   sons = DÉPLACER, VALIDER, REVENIR      des commandes du pilote son, jouées dans le lieu calme du jukebox ([son])
 */
#ifndef FRONTAL_VITRINE_H
#define FRONTAL_VITRINE_H

#include "frontal/borne.h"
#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

#define VITRINES_MAX 8
enum { VITRINE_DEPLACER, VITRINE_VALIDER, VITRINE_REVENIR, VITRINE_PIECE, VITRINE_SONS };

/* Un jeu, pour vitrines_brancher (les textes restent à l'appelant) */
typedef struct vitrine_jeu {
	const char *cle;                    /* la clé du jeu, que l'enfant reçoit par « --jeu » (NULL : un jeu seul) */
	const char *fiche;                  /* le texte de sa fiche */
	const char *dossier, *roms;         /* ses données ; ses ROM ("" : l'enfant les cherche) */
	const borne *borne;                 /* (carrousel.h), ou NULL */
} vitrine_jeu;

void vitrines_brancher(int n, const vitrine_jeu *jeux);
/* Les ROM d'un jeu viennent d'être trouvées (l'écran des ROM) : sa vitrine, qui avait échoué sans elles, est retentée */
void vitrine_retenter(int rang, const char *roms);
/* De temps en temps, pendant le jeu ou le menu : lit les vitrines prêtes et lance le calcul de la suivante qui manque.
 * Rend 1 tant qu'il en reste à calculer (le processus enfant est pris). */
int vitrines_suivre(void);
/* La couleur du jeu (0xRRGGBB) */
uint32_t vitrine_accent(int rang);
/* Sa borne dans le carrousel, ou NULL */
const borne *vitrine_borne(int rang);
/* Le logo (ARGB8888, transparent hors du dessin), ou NULL s'il n'est pas prêt */
const uint32_t *vitrine_logo(int rang, int *l, int *h);
/* Les démonstrations, en boucle : elles repartent du début ; elles avancent de 'ms' ; l'image où en est celle du jeu (ARGB8888, dans
 * le sens de l'écran), ou NULL ; son temps (secondes) ; son son (mono, NULL s'il n'y en a pas) et son niveau moyen (1 : le plus
 * fort). Elles sont en mémoire tant qu'on les fait avancer. */
void vitrines_rembobiner(void);
void vitrines_avancer(double ms);
const uint32_t *vitrine_demo(int rang, int *l, int *h);
double vitrine_demo_temps(int rang);
const int16_t *vitrine_demo_son(int rang, size_t *n, int *frequence, double *niveau);
/* La police de la borne du jeu, ou NULL */
const frontal_police *vitrine_police(int rang);
/* Un bruitage du menu (mono), ou NULL ; *frequence : ses échantillons par seconde */
const int16_t *vitrine_son(int rang, int son, size_t *n, int *frequence);
void vitrines_fermer(void);

/* Côté enfant (« jeu --vitrine DOSSIER --roms ... ») : calcule et écrit la vitrine de la machine. Rend 0, ou 1. */
int vitrine_calculer(const frontal_machine *m, const char *fiche, const char *dossier);

#endif
