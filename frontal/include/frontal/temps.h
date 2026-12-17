/*
 * frontal : le temps (lot F3) : la vitesse du jeu de 25 à 400 %, l'accéléré tant qu'un bouton est tenu, l'avance image
 * par image en pause, et le run-ahead (une ou deux images de latence en moins).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Rien ici ne touche à la borne elle-même : la vitesse ne change que le moment où les trames sont jouées et le pas du
 * rééchantillonnage du son (le son suit le jeu, hauteur comprise, comme une bande qu'on accélère) ; le run-ahead joue
 * des trames d'avance sur une copie de l'état en mémoire (coeur.h), puis remet l'état exact de la trame réelle : la
 * partie suivie est celle de la borne, seule l'image montrée vient de l'avance.
 *
 * Le run-ahead : après la trame réelle N et la pose de ses entrées (lues par le jeu à partir du VBLANK N + 1),
 * temps_run_ahead prend l'état, joue K trames avec ces mêmes entrées (ni son gardé, ni greffon, ni scores, ni
 * entraînement : seulement la borne), copie l'image de la dernière, et remet l'état. L'image montrée est donc celle de
 * la trame N + K telle que la borne la donnerait si les entrées ne changeaient pas d'ici là ; quand elles changent, la
 * prévision se corrige à la trame suivante. Le joueur voit le résultat de son geste K trames plus tôt.
 *
 * Les trames d'avance sont « hors partie » (hors_partie.h) : le drapeau commun est levé pendant elles, et tout ce qui
 * suit la partie le respecte (les écoutes du rejeu : empreintes, ports, scénario ; un greffon, des statistiques). Le
 * frontal, lui, n'appelle pendant l'avance ni les entrées, ni les recettes, ni les scores, ni le rembobinage, ni le
 * retour éclair. Une sauvegarde en attente de son point de reprise interdit l'avance (la trame d'avance pourrait s'y
 * arrêter), et le rembobinage aussi (il rejoue déjà des trames).
 *
 * La vitesse s'applique au rythme d'origine de la borne (55,0176 images par seconde pour la M72) : 200 %, c'est
 * 110,04 images par seconde.
 *
 * Le son : il suit la vitesse de 25 à 200 % ; au-delà, et pendant l'accéléré, il est coupé (la file reçoit du silence
 * au même débit, pour que le rythme tienne et qu'aucun trou ne craque au retour). Chaque coupure et chaque reprise est
 * un fondu de 20 ms, échantillon par échantillon (temps_son_filtrer), jamais un saut. Le pas à pas est muet.
 *
 * La pause et le menu : la file finit par une descente de 20 ms vers le silence (temps_son_eteindre) ; la reprise,
 * qui vide le rééchantillonneur, remonte par un fondu de 20 ms (temps_son_reprendre).
 *
 * La mesure du son (la porte de F3) : temps_son_filtrer voit chaque paire stéréo envoyée à la carte son.
 * - Les trous : la file contenait moins d'un tampon de la carte au moment d'ajouter (la carte a pu manquer), ou rien
 *   du tout (elle a manqué).
 * - Les sauts : le plus grand écart entre deux échantillons qui se suivent sur un même canal, compté à part dans les
 *   40 ms qui suivent un changement (de vitesse, de gain, une reprise, une pause) et en régime (gain plein, loin de
 *   tout changement). Un claquement est un saut aux changements plus grand que ce que la musique fait d'elle-même :
 *   la porte demande saut aux changements <= saut en régime, et aucun trou.
 */
#ifndef FRONTAL_TEMPS_H
#define FRONTAL_TEMPS_H

#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TEMPS_VITESSE_MIN 25
#define TEMPS_VITESSE_MAX 400
#define TEMPS_RUN_AHEAD_MAX 2
#define TEMPS_SON_JUSQUA 200            /* au-delà, le son est coupé */

/* Branche le temps sur la machine (pour le run-ahead : son image et son son), avec la fréquence de la carte son (0 :
 * pas de son). Rend 0, ou -1 (plus de mémoire). */
int temps_ouvrir(const frontal_machine *m, uint32_t frequence_sortie);
void temps_fermer(void);

/* Les réglages : la vitesse (en %, de 25 à 400, ramenée dans ces bornes), celle de l'accéléré (en %), le run-ahead
 * (0, 1 ou 2 trames). */
void temps_regler(int vitesse, int vitesse_acceleree, int run_ahead);
/* L'accéléré, à chaque trame : 1 tant que son bouton est tenu */
void temps_accelerer(int tenu);
/* La vitesse en cours (1,0 : la borne d'origine), accéléré compris */
double temps_facteur(void);
/* La vitesse en pour cent, accéléré compris ; l'accéléré est-il tenu */
int temps_pourcent(void);
int temps_accelere_tenu(void);
/* 1 si la vitesse n'est pas celle d'origine (le rythme se prend alors sur le son ou l'horloge, jamais sur l'écran) */
int temps_hors_origine(void);

/* Au-dessus de 100 %, une image montrée au plus par balayage de l'écran : 1 si la trame jouée à l'instant 'secondes'
 * (une horloge qui ne recule pas) doit être montrée, l'écran étant à 'frequence_ecran' Hz (0 : inconnue, 60 pris). */
int temps_montrer(double secondes, double frequence_ecran);

/* Le pas à pas, en pause : demander une image de plus ; temps_pas_prendre rend 1 (et retire la demande) quand une
 * trame est à jouer */
void temps_pas_demander(void);
int temps_pas_prendre(void);

/* Le run-ahead, juste après la pose des entrées de la trame réelle (voir plus haut). 'trame' fait jouer une trame à
 * la borne et rend son numéro, ou 0 si elle s'arrête (le coeur : frontal_coeur_trame). Rend 1 si une image d'avance
 * est prête (temps_image), 0 sans run-ahead, -1 si l'état n'a pu être pris ou remis (rien n'est changé à la partie). */
int temps_run_ahead(uint32_t (*trame)(int *code));
/* L'image à montrer : celle de l'avance si temps_run_ahead vient d'en préparer une, sinon NULL (l'image de la
 * machine) */
const uint32_t *temps_image(void);
/* Oublie l'image d'avance (une trame jouée sans run-ahead, le rembobinage, une mise sous tension) */
void temps_image_oublier(void);
/* Le run-ahead réglé (0, 1 ou 2) */
int temps_run_ahead_trames(void);

/* Le son envoyé à la carte : 'paires' échantillons stéréo de 16 bits, juste avant de les mettre dans la file, qui en
 * contient 'file_octets' ; 'tampon_octets' : la taille d'un tampon de la carte son (0 : pas de file, le rejeu).
 * Applique le fondu des coupures et des reprises, et mesure trous et sauts. Sans temps_ouvrir : rien. */
void temps_son_filtrer(int16_t *stereo, size_t paires, uint32_t file_octets, uint32_t tampon_octets);
/* La file va rester sans suite (pause, menu) : écrit dans 'stereo' (au plus 'paires_max') la descente de 20 ms du
 * dernier échantillon envoyé vers zéro, à mettre au bout de la file ; rend le nombre de paires */
size_t temps_son_eteindre(int16_t *stereo, size_t paires_max);
/* Le rééchantillonneur vient d'être vidé, la file amorcée de silence : le son remonte par un fondu */
void temps_son_reprendre(void);

typedef struct temps_bilan_son {
	uint64_t paires;                  /* paires vues */
	uint64_t trous, vides;            /* ajouts avec moins d'un tampon dans la file ; avec la file vide */
	int saut_regime, saut_changement; /* le plus grand saut en régime ; dans les 40 ms après un changement */
	uint64_t changements;             /* changements vus (vitesse, coupure, reprise, pause) */
} temps_bilan_son;
void temps_son_bilan(temps_bilan_son *b);

#ifdef __cplusplus
}
#endif

#endif
