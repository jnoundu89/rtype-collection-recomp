/*
 * frontal : les sauvegardes sur disque (lot F2c) : « Continuer » et 9 emplacements.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les fichiers sont dans le dossier des données du jeu (reglages_dossier_donnees), sous-dossier « etats » :
 * continuer.etat (pris en quittant), emplacement-1.etat à emplacement-9.etat, et rapide.etat (la sauvegarde rapide,
 * Select + RB ou F2 ; son chargement, Select + LB ou F3). Le format est celui de etat.h.
 * L'en-tête et la vignette d'un emplacement sont relus à la demande (le menu les montre).
 */
#ifndef FRONTAL_SAUVEGARDES_H
#define FRONTAL_SAUVEGARDES_H

#include "frontal/etat.h"
#include "frontal/fiche.h"
#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

#define SAUVEGARDES_EMPLACEMENTS 9
#define SAUVEGARDE_CONTINUER 0          /* le numéro de « Continuer » ; 1 à 9 : les emplacements */
#define SAUVEGARDE_RAPIDE (SAUVEGARDES_EMPLACEMENTS + 1)   /* l'emplacement « Rapide » */
#define SAUVEGARDES_FICHIERS (SAUVEGARDES_EMPLACEMENTS + 2) /* Continuer, les 9, Rapide */

void sauvegardes_brancher(const frontal_machine *m, const frontal_fiche *f, const char *dossier_donnees);
/* L'en-tête et la vignette d'un emplacement (relus quand le fichier a changé) ; NULL s'il est vide ou illisible */
const frontal_etat_entete *sauvegardes_entete(int n);
const uint16_t *sauvegardes_vignette(int n);
/* « niveau 3, 2e tour » d'après la fiche ([lieu]), dans la langue du menu ; rend 0 si aucune partie n'est en cours */
int sauvegardes_lieu(char *texte, size_t taille);
/* La date d'une sauvegarde, dans la langue du menu */
void sauvegardes_date(int64_t date, char *texte, size_t taille);
/* Écrit l'état de la machine dans l'emplacement n : la borne doit être arrêtée à son point de reprise. Rend 0, ou -1
 * avec le message. */
int sauvegardes_ecrire(int n, const uint32_t *image, uint32_t trame, const char *marque, char *erreur,
	size_t taille_erreur);
/* Le bloc des sections d'un emplacement (à libérer par free), ou NULL avec le message ; *e reçoit son en-tête */
uint8_t *sauvegardes_lire(int n, frontal_etat_entete *e, size_t *taille, char *erreur, size_t taille_erreur);
int sauvegardes_effacer(int n);

#endif
