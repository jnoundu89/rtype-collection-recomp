/*
 * irem-m92 : la vidéo de la carte M92 (phase L4c d'ArcRecomp), en C99 sans dépendance : trois plans de tuiles (512 × 512 ou 1 024 × 512
 * points, défilement par plan ou par ligne), des sprites de 16 × 16 points assemblés en colonnes et en lignes, les priorités de MAME 0.289
 * (irem/m92_v.cpp, emu/tilemap.cpp, emu/drawgfx.cpp, lus et décrits ici, aucune ligne reprise).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * MAME dessine l'image par morceaux de lignes : au début de la ligne raster (update_partial, jusqu'à elle comprise, avec l'état du moment :
 * défilements, VRAM, tampon de sprites), puis au début du VBLANK (jusqu'à la ligne visible 247). Chaque morceau refait les tuiles puis les
 * sprites de ses lignes, dans un tableau d'indices de couleur (couleur × 16 + stylo). À chaque VBLANK, MAME présente ce tableau et en prend
 * l'autre ; la couleur de chaque point est lue dans la palette du moment où l'image est lue.
 *
 * Utilisation : m92_video_initialiser(v, tuiles 2 Mo, sprites 4 Mo) ; à chaque début de ligne, m92_video_ligne(v, carte, ligne) avant tout effet
 * de la ligne ; à chaque début de VBLANK, m92_video_vblank(v, carte) puis, pour lire l'image précédente avec la palette du moment,
 * m92_video_image(v, carte, sortie).
 */
#ifndef IREM_M92_VIDEO_H
#define IREM_M92_VIDEO_H

#include "irem/m92.h"

#ifdef __cplusplus
extern "C" {
#endif

#define M92_VIDEO_LARGEUR 320
#define M92_VIDEO_HAUTEUR 240
#define M92_VIDEO_X0 80                  /* la première colonne visible, en coordonnées de l'écran brut (424 × 262) */
#define M92_VIDEO_Y0 8                   /* la première ligne visible */

typedef struct m92_video {
	uint8_t *tuiles;                     /* 65 536 tuiles de 8 × 8 stylos (un octet chacun) */
	uint8_t *sprites;                    /* 32 768 sprites de 16 × 16 stylos */
	uint16_t image[2][M92_VIDEO_HAUTEUR][M92_VIDEO_LARGEUR];     /* indices de couleur ; [courant] se dessine, l'autre est présenté */
	uint8_t priorite[M92_VIDEO_HAUTEUR][M92_VIDEO_LARGEUR];
	int courant;
	int derniere;                        /* m_last_partial_scan : la prochaine ligne visible à dessiner */
	uint64_t mises_a_jour;
} m92_video;

/* Décode les deux régions graphiques de MAME (gfx1 : tuiles, 2 Mo ; gfx2 : sprites, 4 Mo). Rend 0, ou -1 (mémoire). */
int m92_video_initialiser(m92_video *v, const uint8_t *gfx1, const uint8_t *gfx2);
void m92_video_liberer(m92_video *v);
/* Le début de la ligne 'ligne' de l'écran (0 à 261) : si c'est la ligne raster, un morceau est dessiné jusqu'à elle (update_partial). */
void m92_video_ligne(m92_video *v, const m92_carte *carte, int ligne);
/* Le début du VBLANK : le reste de l'image est dessiné, puis l'image courante est présentée (échangée avec l'autre). */
void m92_video_vblank(m92_video *v, const m92_carte *carte);
/* L'image que lit screen:pixels() de MAME au début du VBLANK (appelée après m92_video_vblank) : celle du VBLANK précédent, le tableau
 * que MAME vient de rendre à l'écran (le tableau de l'image qui vient d'être dessinée est le suivant). Points, en 320 × 240 points 0xFFRRGGBB, avec la palette de la carte du moment. */
void m92_video_image(const m92_video *v, const m92_carte *carte, uint32_t *sortie);

#ifdef __cplusplus
}
#endif

#endif
