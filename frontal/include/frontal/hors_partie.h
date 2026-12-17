/*
 * frontal : les trames hors partie, un drapeau commun à tout le frontal (lots F3 et F4).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Certaines trames de la borne ne sont pas la partie suivie : les trames d'avance du run-ahead (temps.c), la séance du
 * jukebox (sa borne redémarrée dans un lieu calme). Pendant elles, rien du suivi de la partie ne tourne : frontal.c ne
 * pose ni ne lit les entrées, et saute les recettes, les scores, la trame retenue du rembobinage, le retour éclair,
 * une sauvegarde en attente et le greffon ; chaque module qui suit la partie depuis l'intérieur de la borne (succès,
 * statistiques, les écoutes du rejeu : empreintes, ports, scénario) le teste lui-même.
 *
 * C'est un compteur : chaque usage l'élève en commençant et le baisse en finissant, et les usages peuvent se recouvrir.
 * Celui qui l'élève remet lui-même l'état de la partie (frontal_coeur_etat_restaurer) avant de le baisser.
 */
#ifndef FRONTAL_HORS_PARTIE_H
#define FRONTAL_HORS_PARTIE_H

#ifdef __cplusplus
extern "C" {
#endif

/* 1 : une trame hors partie commence (le compteur monte) ; 0 : elle finit (il descend, jamais sous zéro) */
void frontal_hors_partie(int oui);
/* Non nul tant qu'un usage est en cours */
int frontal_est_hors_partie(void);

#ifdef __cplusplus
}
#endif

#endif
