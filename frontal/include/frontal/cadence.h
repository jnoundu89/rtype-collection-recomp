/*
 * frontal : la cadence de l'écran choisie par le jeu (2026-12-16, sa décision : aucun réglage à faire sur aucun appareil).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Un jeu à 55,02 images par seconde (R-Type) ou à 60,01 (R-Type Leo) n'est régulier que sur un écran à cette fréquence, ou à un
 * multiple entier (165 Hz : chaque image de R-Type reste 3 balayages). À l'ouverture de chaque jeu, le frontal :
 *   1. sous gamescope (le mode Jeu de SteamOS), lui demande la fréquence qui convient ;
 *   2. en plein écran sur un bureau qui le permet (Windows, une session X11), prend un mode de l'écran qui convient, si celui en
 *      cours ne convient pas (ecran.c, ecran_choisir_mode) ;
 *   3. se cale sur l'écran s'il tourne à un multiple entier de la cadence du jeu, mesuré, pas seulement annoncé ;
 *   4. sinon garde le rythme du son (une synchronisation adaptative suit alors le jeu ; un écran fixe double des images).
 *
 * gamescope. La demande passe par son interface Wayland « gamescope_control » (set_app_target_refresh_cycle), celle dont Steam
 * se sert pour le menu Performance. Ses auteurs la disent privée : elle peut changer avec SteamOS. Tout ici est donc facultatif :
 * au premier mot inattendu, la connexion se ferme, et le jeu tourne comme sans elle. Le protocole de Wayland est parlé
 * directement sur la prise (quelques mots de 32 bits), sans bibliothèque. Deux faits lus dans gamescope 3.16 :
 *   - il ne dit pas au jeu que la fréquence a changé (le RandR de son Xwayland garde celle du lancement) : elle se mesure ;
 *   - Steam écrit la même valeur, au lancement d'un jeu et quand le joueur touche au réglage : la dernière écrite gagne.
 */
#ifndef FRONTAL_CADENCE_H
#define FRONTAL_CADENCE_H

/* Le nombre de balayages par image du jeu sur un écran à 'ecran' Hz (1, 2, 3...), ou 0 si aucun multiple ne convient. Un écran
 * annonce sa fréquence en entier (59 ou 60 pour 59,94) : 2 % de marge ; la mesure tranche ensuite. */
int cadence_balayages(double ecran, double jeu);
/* La meilleure fréquence de la liste pour ce jeu (la plus haute qui convient), ou 0 */
int cadence_meilleure(const int *frequences, int n, double jeu);

/* gamescope : se connecte s'il est là (variable GAMESCOPE_WAYLAND_DISPLAY) ; à appeler avant SDL_Init. Rend 1 s'il accepte nos
 * demandes. Un petit processus gardien remet le réglage d'origine si le jeu est tué. */
int cadence_gamescope_ouvrir(void);
/* Demande la fréquence qui convient à un jeu à 'jeu' images par seconde ; rend celle que l'écran doit prendre (en moins d'une
 * seconde), ou 0 s'il n'en a aucune qui convienne (le réglage d'origine est alors rendu) */
int cadence_gamescope_demander(double jeu);
/* Les nouvelles de gamescope (un écran branché ou débranché) ; rend 1 si l'écran a changé : refaire la demande */
int cadence_gamescope_relever(void);
/* Rend le réglage d'origine et ferme */
void cadence_gamescope_fermer(void);

#endif
