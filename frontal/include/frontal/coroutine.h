/*
 * frontal : une coroutine, pour faire tourner la borne traduite sur sa propre pile.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le programme traduit garde la main : il appelle la carte, qui appelle ses écoutes (le début du VBLANK). Pour que le
 * frontal avance la borne trame par trame (« avancer d'une trame », section 2 de FRONTAL.md), la borne tourne sur une
 * pile à elle, et l'écoute du VBLANK rend la main au frontal (coroutine_ceder) ; le frontal la reprend pour la trame
 * suivante (coroutine_reprendre). Rien ne change pour la borne : mêmes appels, dans le même ordre.
 *
 * Linux (et le Steam Deck) : getcontext, makecontext et swapcontext de la bibliothèque C. Windows x86-64 : un changement
 * de contexte à nous, en assembleur (coroutine.c), qui tient aussi les bornes de pile du TEB que longjmp vérifie.
 */
#ifndef FRONTAL_COROUTINE_H
#define FRONTAL_COROUTINE_H

#include <stddef.h>

typedef struct coroutine coroutine;

/* Crée une coroutine qui exécutera fonction(argument) sur une pile de 'taille' octets ; elle ne démarre qu'au premier
 * coroutine_reprendre. */
coroutine *coroutine_creer(void (*fonction)(void *), void *argument, size_t taille);
/* Exécute la coroutine jusqu'à ce qu'elle cède ou finisse. Rend 1 si elle a cédé, 0 si elle est finie. */
int coroutine_reprendre(coroutine *c);
/* Depuis la coroutine en cours : rend la main à celui qui l'a reprise. */
void coroutine_ceder(void);
void coroutine_detruire(coroutine *c);

/* Pour l'étude de la sauvegarde d'état (FRONTAL.md, section 5) : la partie de la pile en usage quand la coroutine a
 * cédé (du sommet jusqu'à l'adresse la plus basse en usage, marge comprise), et le contexte des registres sauvés (sous
 * Windows, le seul RSP rangé : les registres sont sur la pile). */
void coroutine_pile_en_usage(const coroutine *c, void **debut, size_t *taille);
void coroutine_contexte(coroutine *c, void **contexte, size_t *taille);

#endif
