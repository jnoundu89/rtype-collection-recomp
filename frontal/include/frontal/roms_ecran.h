/*
 * frontal : les ROM du joueur, cherchées là où il les range, et l'écran qui les demande quand elles manquent (version
 * publique, 2026-12-16 : avant, un message d'erreur et la fin du programme).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * L'écran s'ouvre dans la fenêtre du jeu, sans borne : il dit quels jeux ont leurs ROM, prend les zips (ou les dossiers)
 * déposés sur la fenêtre, et sait chercher de nouveau (au Steam Deck en mode Jeu, rien ne se dépose : on copie les
 * fichiers, puis « Chercher de nouveau »). Un seul jeu suffit pour jouer.
 */
#ifndef FRONTAL_ROMS_ECRAN_H
#define FRONTAL_ROMS_ECRAN_H

#include <SDL.h>
#include <stddef.h>

#define ROMS_JEUX_MAX 8

typedef struct roms_jeu {
	const char *nom, *cle;              /* « R-Type II », « rtype2 » (le zip : rtype2.zip) */
	int present;                        /* ses ROM sont trouvées et vérifiées */
	char chemin[1024];                  /* où (présent) */
	char erreur[512];                   /* pourquoi pas (un fichier trouvé ou déposé qui ne convient pas), vide sinon */
} roms_jeu;

/* Le travail du frontal pour l'écran */
typedef struct roms_outils {
	/* Essaie 'chemin' pour le jeu k (chaque puce vérifiée) ; rend 0 s'il convient */
	int (*essayer)(int k, const char *chemin, char *erreur, size_t taille);
	/* Le joueur a donné ce chemin au jeu k : le retenir dans ses réglages */
	void (*retenir)(int k, const char *chemin);
	/* Le script d'essai (NULL : aucun) : appelé à chaque image montrée, avec les ms depuis l'ouverture de l'écran ; rend un
	 * chemin à déposer, ou NULL (un SDL_DROPFILE fabriqué par SDL_PushEvent fait planter sdl2-compat) */
	const char *(*essai)(Uint32 ms);
	double duree;                       /* --duree : quitter après tant de secondes (0 : jamais) */
} roms_outils;

/* Cherche les ROM du jeu k : le chemin de ses réglages, à côté du programme (et dans son dossier roms), dans les
 * téléchargements, puis dans les dossiers d'EmuDeck et de RetroDECK. Remplit 'j' ; rend 1 si elles y sont. */
int roms_chercher(roms_jeu *j, int k, const char *regle, const roms_outils *o);

/* L'écran. 'voulu' : le jeu demandé (celui que « Jouer » ouvre s'il est là). 'regles' : le chemin des réglages de chaque
 * jeu. 'titre' : le nom de la collection. Rend le rang du jeu à ouvrir, ou -1 : quitter. */
int roms_demander(const char *titre, roms_jeu *jeux, int n, int voulu, const char *const *regles, const roms_outils *o);

#endif
