/*
 * frontal : le module commun des jeux d'ArcRecomp (chantier F, FRONTAL.md), en C99 avec SDL2. Il ne dépend d'aucune
 * carte : chaque jeu lui donne sa machine (machine.h), sa fiche (fiche.h) et, au besoin, un greffon (greffon.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le jeu appelle frontal_lancer depuis son main. Options reconnues :
 *   --roms CHEMIN          les ROM (sinon celles des réglages)
 *   --reglages FICHIER     un autre fichier de réglages
 *   --plein-ecran, --fenetre, --60hz, --55hz, --ecran N (l'écran où ouvrir la fenêtre)
 *   --donnees DOSSIER      un autre dossier pour les données (tableau des scores gardé)
 *   pour les essais : --duree S (quitter après S secondes), --capture F.bmp (la dernière image de la fenêtre),
 *   --mesure (rythme, part d'un cœur, images doublées), --depuis N (au plus vite jusqu'à la trame N), --essai F (un
 *   script de manette virtuelle, voir frontal.c)
 */
#ifndef FRONTAL_FRONTAL_H
#define FRONTAL_FRONTAL_H

#include "frontal/borne.h"
#include "frontal/fiche.h"
#include "frontal/greffon.h"
#include "frontal/machine.h"

typedef struct frontal_jeu {
	const frontal_machine *machine;
	const char *fiche;                  /* le texte de la fiche */
	const frontal_greffon *greffon;     /* NULL : aucun */
	const borne *borne;                 /* (la collection) sa borne dans le carrousel ; NULL : aucune, l'écran et le logo seuls */
} frontal_jeu;

int frontal_lancer(const frontal_jeu *jeu, int argc, char **argv);

/* (la collection, sa décision du 2026-12-14) Plusieurs jeux dans un même exécutable : un choix du jeu au lancement
 * (sans « premier »), une ligne « Changer de jeu » dans le menu ; chaque jeu garde ses sauvegardes, ses scores et ses
 * succès (son dossier de données, celui de sa clé), ses ROM, ses interrupteurs, son entraînement et le volume de ses
 * puces (borne-CLÉ.txt) ; le reste des réglages est commun (le fichier de la collection). Changer de jeu garde la
 * partie comme en quittant. Les jeux d'une même famille peuvent partager une machine : choisir(i) la prépare pour le
 * jeu i avant tout usage (jeux[i].machine). --reglages F : le fichier commun (les fichiers des bornes à côté) ;
 * --donnees D : D/CLÉ pour chaque jeu. */
typedef struct frontal_collection {
	const char *nom;                    /* « R-Type Collection » : le titre de la fenêtre et du choix */
	const char *cle;                    /* « rtype-collection » : le dossier de ses réglages */
	const frontal_jeu *jeux;
	int n;
	void (*choisir)(int i);
} frontal_collection;

/* 'premier' : le rang du jeu à ouvrir (« --jeu ») ; -1 : le choix du jeu au lancement (le dernier joué choisi) */
int frontal_lancer_collection(const frontal_collection *c, int premier, int argc, char **argv);

/* Un jeu d'une collection, tel que le port de sa famille de cartes le donne (jeu_m72_collection, jeu_m92_collection) : des
 * jeux de familles différentes vont ensemble, chacun avec la machine de sa famille (R-Type Leo, 2026-12-16). */
typedef struct frontal_collection_jeu {
	const char *cle;                    /* « rtype » : --jeu CLÉ */
	frontal_jeu jeu;                    /* sa fiche, son greffon, la machine de sa famille (remplie par preparer) */
	const void *description;            /* celle de sa famille (jeu_m72, jeu_m92), passée aux deux fonctions */
	void (*preparer)(const void *description);
	int (*lancer)(const void *description, int argc, char **argv);   /* le jeu seul : le rejeu d'un scénario */
} frontal_collection_jeu;

/* Le main d'une collection : « --jeu CLÉ » choisit le jeu (pour le rejeu, ou pour ouvrir directement ce jeu) ; sans lui, le
 * premier pour un rejeu, et le choix du jeu au lancement sinon. 'nom' et 'cle' : ceux de la collection. 8 jeux au plus. */
int frontal_lancer_jeux(const char *nom, const char *cle, const frontal_collection_jeu *jeux, int n, int argc, char **argv);

/* Pour le rejeu d'un jeu : le chemin des ROM écrit dans les réglages (sans rien écrire), ou celui par défaut */
void frontal_chemin_roms(const frontal_machine *m, const char *reglages, char *chemin, size_t taille);

#endif
