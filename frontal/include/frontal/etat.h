/*
 * frontal : l'état de la borne sur disque (FRONTAL.md, sections 3 et 5 ; lot F2).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Deux étages.
 * - Les sections : la machine écrit son état en sections nommées (8 signes au plus, puis la taille sur 4 octets, puis
 *   les octets), sans aucun pointeur ni rien qui dépende du processus. Elle relit les siennes par leur nom ; une
 *   section absente ou de la mauvaise taille est une erreur, jamais un chargement à moitié.
 * - Le fichier : un en-tête (le jeu, la version du format, la date, la trame, ce que la fiche sait dire du lieu :
 *   « niveau 3, 2e tour »), une vignette de l'image (moitié de la taille, 16 bits par point), puis le bloc des
 *   sections de la machine, et une somme de contrôle (CRC-32) de tout le fichier. Écrit à côté puis renommé : un
 *   fichier n'est jamais à moitié écrit.
 * Tout est en petit-boutiste, quelle que soit la machine qui écrit.
 */
#ifndef FRONTAL_ETAT_H
#define FRONTAL_ETAT_H

#include <stddef.h>
#include <stdint.h>

/* ---- les sections ---- */

typedef struct frontal_sections {
	uint8_t *octets;
	size_t taille, capacite;
	int erreur;                         /* plus de mémoire : le bloc est inutilisable */
	int leger;                          /* 1 : sans ce qui se refait en une trame (les images du rendu), pour le
	                                     * rembobinage ; la machine relit un bloc léger sans s'en plaindre */
} frontal_sections;

void sections_ouvrir(frontal_sections *s);
/* Repart d'un bloc vide en gardant la place (une trame après l'autre) */
void sections_vider(frontal_sections *s);
void sections_ajouter(frontal_sections *s, const char *nom, const void *octets, size_t taille);
/* Ajoute une section de 'taille' octets et rend sa place, pour l'écrire sans copie (NULL après une erreur) */
void *sections_reserver(frontal_sections *s, const char *nom, size_t taille);
/* Le bloc (rendu à l'appelant, à libérer par free) ; NULL après une erreur */
uint8_t *sections_prendre(frontal_sections *s, size_t *taille);
void sections_liberer(frontal_sections *s);
/* La section 'nom' d'un bloc (NULL si absente) ; *taille reçoit sa taille */
const void *sections_trouver(const uint8_t *bloc, size_t taille_bloc, const char *nom, size_t *taille);
/* Recopie la section 'nom' dans 'sortie' si elle existe et fait exactement 'taille' octets ; rend 0, sinon écrit
 * pourquoi dans 'erreur' et rend -1 */
int sections_lire(const uint8_t *bloc, size_t taille_bloc, const char *nom, void *sortie, size_t taille, char *erreur,
	size_t taille_erreur);

/* ---- le fichier ---- */

#define ETAT_VERSION 1                  /* la version du format du fichier (l'en-tête et la vignette) */
#define ETAT_VIGNETTE_MAX (512 * 512)   /* points de la vignette au plus */

typedef struct frontal_etat_entete {
	char jeu[16];                       /* la clé du jeu (« rtype ») */
	uint32_t version_machine;           /* la version du format des sections de la machine */
	int64_t date;                       /* secondes depuis 1970 (UTC) */
	uint32_t trame;                     /* le VBLANK où l'état a été pris */
	char lieu[64];                      /* « niveau 3, 2e tour », ou rien */
	char marque[64];                    /* la marque des scores de la partie (« », « 60hz »...) */
	uint16_t vignette_l, vignette_h;
} frontal_etat_entete;

/* Écrit le fichier (la vignette : l'image XRGB8888 'image' de l × h, réduite de moitié). Rend 0, ou -1 avec le
 * message dans 'erreur'. */
int etat_fichier_ecrire(const char *chemin, const frontal_etat_entete *e, const uint32_t *image, int l, int h,
	const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur);
/* Lit l'en-tête et la vignette (RGB565, vignette_l × vignette_h points, ETAT_VIGNETTE_MAX au plus ; 'vignette' peut
 * être nul). Rend 0, ou -1 avec le message. */
int etat_fichier_entete(const char *chemin, frontal_etat_entete *e, uint16_t *vignette, char *erreur,
	size_t taille_erreur);
/* Lit tout le fichier, vérifie sa somme et le jeu, et rend le bloc des sections (à libérer par free), ou NULL avec le
 * message */
uint8_t *etat_fichier_lire(const char *chemin, const char *jeu, frontal_etat_entete *e, size_t *taille, char *erreur,
	size_t taille_erreur);

#endif
