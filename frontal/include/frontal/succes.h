/*
 * frontal : les succès et les statistiques (lot F4, FRONTAL.md, « Sauvegardes et suivi »), d'après la section
 * [succes] de la fiche.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Tout se lit dans la mémoire du jeu, rien n'y est écrit : les valeurs d'[infos] (infos.h, lues seulement pendant une
 * partie) et, pour un moment brut, machine->lire. Les évènements de la fiche (une vie perdue, un niveau franchi...)
 * se comptent pour les statistiques, sans aucun temps ; les succès ne se débloquent que dans une partie sans marque
 * (scores_marque() vide : ni entraînement, ni mode, ni 60 Hz, ni interrupteur qui change le jeu). Rien ne tourne
 * pendant les trames hors partie (hors_partie.h).
 *
 * Fichiers, dans le dossier des données : succes.txt (les clés débloquées) et statistiques.txt, puis
 * statistiques-MARQUE.txt pour une partie marquée (comme les tableaux de scores). Écrits à côté puis renommés.
 *
 * Format de la section (voir rtype/fiche.txt) :
 *   evenement = nom | clé passe à V | clé monte | clé baisse | ADRESSE:TAILLE = V
 *   succes = clé | déclencheur [et condition...] | nom français | nom anglais
 *     déclencheur : un évènement, « clé passe à V », « clé atteint V » ; « partie » : le début d'une partie
 *     condition : « clé = V », « sans ÉVÈNEMENT depuis partie|niveau », « dip CLÉ = CHOIX »
 *   statistique = clé | compte ÉVÈNEMENT | plus grand CLÉ | nom français | nom anglais
 */
#ifndef FRONTAL_SUCCES_H
#define FRONTAL_SUCCES_H

#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* Lit la section [succes] du texte de la fiche, puis les fichiers du dossier des données. Rend 0 (section présente
 * ou non), sinon 1 avec le message. */
int succes_brancher(const frontal_machine *m, const char *fiche, const char *dossier_donnees, char *erreur,
	size_t taille);
/* 1 si la fiche a une section [succes] */
int succes_present(void);
/* À chaque mise sous tension : les valeurs précédentes et les compteurs de la partie repartent de zéro */
void succes_mise_sous_tension(void);
/* Au début du VBLANK 'numero', la borne arrêtée, après recettes_trame : 'partie_commence' vient de
 * recettes_partie_commence(), 'dsw' sont les interrupteurs posés. Rend le nombre de succès débloqués à cette trame. */
int succes_trame(uint32_t numero, int partie_commence, uint32_t dsw);

/* L'annonce à l'écran (3 secondes, désactivable) : rend 1 et le texte tant qu'il y en a une à montrer */
int succes_annonce(uint32_t numero, int langue, char *texte, size_t taille);

/* Pour la page Bonus : les succès (« ??? » tant qu'ils ne sont pas débloqués) et les statistiques de la marque en cours */
int succes_nombre(void);
int succes_debloque(int i);
const char *succes_nom(int i, int langue);
int statistique_nombre(void);
const char *statistique_nom(int i, int langue);
int64_t statistique_valeur(int i);

/* Pour les essais et les portes (rejeu) : chaque évènement et chaque succès, avec son VBLANK, dans 'f' (« VBLANK
 * evenement NOM », « VBLANK succes CLÉ ») ; les succès y sont évalués dans toute partie, marquée ou non, et rien n'est
 * écrit dans le dossier des données. NULL : fin du journal. */
void succes_journal(FILE *f);
/* (modes) 1 si l'évènement 'nom' de la fiche est arrivé à la dernière trame (succes_trame) */
int succes_evenement(const char *nom);

#endif
