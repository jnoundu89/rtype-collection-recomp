/*
 * frontal : les sections de la fiche ajoutées par le lot F4 ([son], [succes], [modes]), lues dans le texte de la fiche
 * sans passer par fiche.c, qui les ignore.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Mêmes règles que fiche.c (fiche.h) : des sections [nom], des lignes « clé = valeur », « # » commence un commentaire
 * en début de ligne ou après une espace, et toute ligne non vide d'une section doit porter un « = ».
 */
#ifndef FRONTAL_FICHE_F4_H
#define FRONTAL_FICHE_F4_H

#include "frontal/machine.h"

#include <stddef.h>
#include <stdint.h>

/* Appelée pour chaque ligne « clé = valeur » de la section (clé et valeur rognées ; la valeur peut être modifiée) :
 * rend 0, ou 1 si la ligne est fausse. */
typedef int (*fiche_f4_ligne)(void *contexte, const char *cle, char *valeur);

/* Parcourt la section 'section' du texte de la fiche. Rend 0 (aussi quand la section est absente : *presente vaut
 * alors 0), sinon 1 avec le message (« fiche, ligne N : ... »). */
int fiche_f4_section(const char *texte, const char *section, fiche_f4_ligne ligne, void *contexte, int *presente,
	char *erreur, size_t taille);

/* Petits outils pour les lignes : une chaîne rognée (sur place) ; « a | b | c » en morceaux rognés (rend leur
 * nombre) ; un nombre (0x... ou décimal) */
char *fiche_f4_rogner(char *s);
int fiche_f4_morceaux(char *valeur, char **parts, int n);
int fiche_f4_nombre(const char *v, uint32_t *sortie);
/* « clé=choix, clé=choix » : ces choix posés sur les interrupteurs de repos de la machine ; rend 0, ou 1 */
int fiche_f4_interrupteurs(const frontal_machine *m, char *valeur, uint32_t *dsw);
/* Les mêmes, posés sur les interrupteurs *dsw */
int fiche_f4_interrupteurs_sur(const frontal_machine *m, char *valeur, uint32_t *dsw);

#endif
