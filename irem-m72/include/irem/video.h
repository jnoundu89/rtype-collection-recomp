/*
 * irem-m72 : l'image des cartes M72 (phase P7a d'ArcRecomp) et M84 (R2c), en C99 sans dépendance.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Ce que fait la carte, et quand MAME 0.289 le dessine (irem/m72_v.cpp, emu/screen.cpp, emu/tilemap.cpp,
 * emu/drawgfx.cpp, lus et décrits ici, aucune ligne reprise) :
 *
 * - L'écran : 512 × 284 points par trame (8 MHz), zone visible des colonnes 64 à 447 et des lignes 0 à 255, soit
 *   384 × 256. L'image se dessine par morceaux de lignes (mises à jour partielles de MAME) : au début de la ligne
 *   raster (port 0x06) si elle est visible, les lignes non encore dessinées jusqu'à elle comprise, avec l'état de
 *   ce moment-là ; au début du VBLANK (ligne 256), les lignes qui restent. Au début de la ligne 0, on repart de la
 *   ligne 0. Les écritures des défilements, des plans, des palettes et du port 0x02 ne dessinent rien d'elles-mêmes.
 * - Une image est un tableau d'indices de couleur (0-255 : palette des sprites, 256-511 : palette des tuiles,
 *   512 : le noir de l'image coupée). Les couleurs ne sont appliquées qu'à la fin de l'image, avec les palettes du
 *   début du VBLANK : c'est l'image que MAME présente. Avant sa première écriture, un stylo a la couleur que MAME
 *   donne au départ à toute palette (un arc-en-ciel de 8 couleurs) : on la voit pendant les tests du démarrage.
 * - Deux plans de 64 × 64 tuiles de 8 × 8 (A en 0xD0000, B en 0xD8000), avec leurs priorités par tuile, puis les
 *   sprites de la liste copiée par le DMA (port 0x04), dans l'ordre de dessin du matériel.
 * - La M84 (R-Type II : video_start rtype2, gfx_rtype2) ne change que les plans : B en 0xD4000, une seule région de
 *   tuiles pour les deux, un autre format de tuile (numéro sur 16 bits, miroirs et groupe dans le mot d'attributs),
 *   et un décalage de 4 points vers la droite (16 lignes de plus sur un écran retourné). Le reste est commun.
 *
 * Utilisation par un frontal :
 *   m72_initialiser(&carte);                       (efface la carte : brancher l'image après)
 *   m72_video_initialiser(&video);
 *   m72_video_charger(&video, sprites, 0x80000, tuiles_a, 0x20000, tuiles_b, 0x20000);
 *                                                  (M84 : m72_video_charger(&video, sprites, 0x80000, tuiles,
 *                                                   0x100000, NULL, 0))
 *   m72_video_brancher(&video, &carte);            (pose les crochets de balayage de la carte)
 *   ... le programme tourne ; à chaque début de VBLANK, l'écoute image_prete reçoit l'image N complète, avant
 *   l'écoute vblank N de la carte. Dans l'écoute vblank N, m72_video_image(&video) est aussi l'image N.
 *   m72_video_liberer(&video);
 */
#ifndef IREM_VIDEO_H
#define IREM_VIDEO_H

#include "irem/m72.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- L'image présentée ---- */
#define M72_IMAGE_LARGEUR 384
#define M72_IMAGE_HAUTEUR 256
#define M72_IMAGE_X0 64              /* première colonne visible dans la ligne de 512 points */
#define M72_STYLO_NOIR 512           /* l'image coupée (port 0x02, bit 3) */

/* ---- Les régions graphiques, comme les ROM_REGION de MAME (R-Type : 0x80000, 0x20000, 0x20000 ; R-Type II :
 * 0x80000 et une seule région de tuiles, 0x100000) ---- */
#define M72_GFX_SPRITES_RTYPE 0x80000u
#define M72_GFX_TUILES_RTYPE 0x20000u
#define M84_GFX_TUILES_RTYPE2 0x100000u

/* L'état de la carte qui compte pour le dessin, à l'instant d'une mise à jour partielle */
typedef struct m72_video_etat {
	const uint8_t *plan[2];          /* 0x4000 octets : [0] plan A (0xD0000), [1] plan B (0xD8000) */
	const uint16_t *sprites;         /* 0x200 mots : la liste copiée par le DMA */
	uint16_t defilement_x[2], defilement_y[2];
	int video_coupee, ecran_retourne;
	/* les couleurs, lues à la fin de l'image seulement : les mots des deux palettes (m72_carte.palette), et pour
	 * chaque stylo 1 s'il a reçu une écriture (m72_carte.stylo_ecrit) ; un stylo jamais écrit a la couleur de départ
	 * de MAME, un arc-en-ciel : rouge = bit 0 de son numéro, vert = bit 1, bleu = bit 2 (0x00 ou 0xFF) */
	const uint16_t (*palette)[M72_TAILLE_PALETTE / 2];
	const uint8_t *stylo_ecrit;      /* 512 octets */
	/* la carte (m72_carte.modele) : M72_MODELE_M84 change le format des tuiles et le décalage des plans */
	int modele;
} m72_video_etat;

typedef struct m72_video {
	/* graphismes décodés, un octet (stylo de 0 à 15) par point */
	uint8_t *sprites;                /* n_sprites × 16 × 16 */
	uint32_t n_sprites;
	uint8_t *tuiles[2];              /* [0] plan A (« tiles0 »), [1] plan B (« tiles1 ») : n × 8 × 8 */
	uint32_t n_tuiles[2];

	/* l'image en cours de dessin */
	uint16_t stylos[M72_IMAGE_HAUTEUR][M72_IMAGE_LARGEUR];
	uint8_t priorite[M72_IMAGE_HAUTEUR][M72_IMAGE_LARGEUR];   /* priorités des points (screen.priority de MAME) */
	int prochaine_ligne;             /* première ligne pas encore dessinée (m_last_partial_scan de MAME) */

	/* la dernière image complète, XRGB8888 (0xFFRRGGBB), ligne par ligne */
	uint32_t image[M72_IMAGE_HAUTEUR * M72_IMAGE_LARGEUR];
	uint32_t numero;                 /* le VBLANK qui l'a terminée (0 : aucune encore) */

	/* écoute : une image est prête (au début du VBLANK, avant l'écoute vblank de la carte) */
	void *contexte;
	void (*image_prete)(void *contexte, const uint32_t *image, uint32_t numero);

	/* mesures */
	uint64_t mises_a_jour, lignes_dessinees;

	/* (debug) les calques qui ne se dessinent pas : 1 le plan A, 2 le plan B, 4 les sprites ; 0 : l'image de la carte */
	unsigned sans;
} m72_video;

void m72_video_initialiser(m72_video *video);
/* Décode les régions graphiques (tailles multiples de 4 × 128 et de 4 × 32 octets). Rend 0, ou -1 (taille ou mémoire).
 * La M84 (R-Type II, gfx_rtype2) n'a qu'une région de tuiles pour les deux plans : tuiles_b nul, ou égal à tuiles_a. */
int m72_video_charger(m72_video *video, const uint8_t *sprites, size_t taille_sprites, const uint8_t *tuiles_a,
	size_t taille_a, const uint8_t *tuiles_b, size_t taille_b);
void m72_video_liberer(m72_video *video);
/* Pose les crochets de balayage de la carte (m72_brancher_ecran) : à appeler après m72_initialiser. */
void m72_video_brancher(m72_video *video, m72_carte *carte);
/* La dernière image complète (M72_IMAGE_LARGEUR × M72_IMAGE_HAUTEUR points XRGB8888, sans marge entre les lignes) */
const uint32_t *m72_video_image(const m72_video *video);

/* ---- Le dessin seul, sans carte (le banc du rendu isolé, et les crochets de m72_video_brancher) ---- */
/* Début de la ligne 0 : la prochaine mise à jour partira de la ligne 0. */
void m72_video_debut_image(m72_video *video);
/* Mise à jour partielle : dessine les lignes de prochaine_ligne à 'ligne' comprise (bornée à 255), avec l'état
 * donné ; rien si 'ligne' est déjà dessinée ou hors de l'image. */
void m72_video_dessiner(m72_video *video, const m72_video_etat *etat, int ligne);
/* Fin de l'image au début du VBLANK 'numero' : les lignes qui restent, puis les couleurs de ce moment, puis l'écoute
 * image_prete. */
void m72_video_finir(m72_video *video, const m72_video_etat *etat, uint32_t numero);
/* L'état de dessin d'une carte, à cet instant */
void m72_video_etat_carte(const m72_carte *carte, m72_video_etat *etat);
/* La couleur d'un stylo (0 à 512), XRGB8888 : les 5 bits bas de chaque mot étendus à 8 bits ((v << 3) | (v >> 2),
 * pal5bit de MAME), ou l'arc-en-ciel de départ pour un stylo jamais écrit ; 512 est noir. */
uint32_t m72_video_couleur(const m72_video_etat *etat, int stylo);

#ifdef __cplusplus
}
#endif

#endif
