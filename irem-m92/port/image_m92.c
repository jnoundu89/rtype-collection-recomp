/*
 * irem-m92/port : le pont vers le rendu de l'image de la carte M92 (voir image_m92.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "image_m92.h"

#include <stdlib.h>
#include <string.h>

static m92_video video;                 /* (grand : statique) */
static int decode;
static uint32_t pixels[M92_VIDEO_LARGEUR * M92_VIDEO_HAUTEUR];

int image_m92_brancher(const uint8_t *gfx1, const uint8_t *gfx2)
{
	if (decode)
		return 0;
	if (m92_video_initialiser(&video, gfx1, gfx2) != 0)
		return -1;
	decode = 1;
	return 0;
}

void image_m92_oublier(void)
{
	if (decode)
		m92_video_liberer(&video);
	decode = 0;
}

void image_m92_reinitialiser(void)
{
	if (!decode)
		return;
	memset(video.image, 0, sizeof(video.image));
	memset(video.priorite, 0, sizeof(video.priorite));
	video.courant = 0;
	video.derniere = 0;
	video.mises_a_jour = 0;
	memset(pixels, 0, sizeof(pixels));
}

void image_m92_ligne(const m92_carte *carte, int ligne)
{
	m92_video_ligne(&video, carte, ligne);
}

void image_m92_vblank(const m92_carte *carte, uint32_t numero)
{
	/* le notifieur de trame de MAME : l'image N - 1, lue avec la palette du moment (oracle_image_m92.lua) */
	m92_video_vblank(&video, carte);
	if (numero >= 2)
		m92_video_image(&video, carte, pixels);
}

const uint32_t *image_m92_pixels(void)
{
	return pixels;
}

uint64_t image_m92_empreinte(void)
{
	uint64_t h = 0xcbf29ce484222325ull;
	for (size_t i = 0; i + 1 < (size_t)(M92_VIDEO_LARGEUR * M92_VIDEO_HAUTEUR); i += 2)
		h = (h ^ ((uint64_t)pixels[i] | (uint64_t)pixels[i + 1] << 32)) * 0x100000001b3ull;
	return h;
}

const uint8_t *image_m92_tuile(unsigned numero)
{
	return decode && numero < 65536u ? video.tuiles + (size_t)numero * 64u : NULL;
}

/* ---- l'état ---- */

/* Du rendu : tout ce qui précède ses deux pointeurs (les graphismes décodés restent ceux du processus) */
#define PARTIE_RENDU (offsetof(m92_video, image))

size_t image_m92_etat_taille(void)
{
	return sizeof(video) - PARTIE_RENDU + sizeof(pixels);
}

void image_m92_etat_sauver(void *tampon)
{
	char *p = (char *)tampon;
	memcpy(p, (char *)&video + PARTIE_RENDU, sizeof(video) - PARTIE_RENDU);
	memcpy(p + sizeof(video) - PARTIE_RENDU, pixels, sizeof(pixels));
}

void image_m92_etat_restaurer(const void *tampon)
{
	const char *p = (const char *)tampon;
	memcpy((char *)&video + PARTIE_RENDU, p, sizeof(video) - PARTIE_RENDU);
	memcpy(pixels, p + sizeof(video) - PARTIE_RENDU, sizeof(pixels));
}

void image_m92_disque_ecrire(frontal_sections *s)
{
	sections_ajouter(s, "img.deux", video.image, sizeof(video.image));
	sections_ajouter(s, "img.prio", video.priorite, sizeof(video.priorite));
	sections_ajouter(s, "img.fini", pixels, sizeof(pixels));
	const uint32_t etat[4] = { (uint32_t)video.courant, (uint32_t)video.derniere, (uint32_t)video.mises_a_jour,
		(uint32_t)(video.mises_a_jour >> 32) };
	sections_ajouter(s, "img.etat", etat, sizeof(etat));
}

int image_m92_disque_lire(const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur)
{
	static uint16_t deux[2][M92_VIDEO_HAUTEUR][M92_VIDEO_LARGEUR];
	static uint8_t prio[M92_VIDEO_HAUTEUR][M92_VIDEO_LARGEUR];
	static uint32_t fini[M92_VIDEO_LARGEUR * M92_VIDEO_HAUTEUR];
	uint32_t etat[4];
	if (sections_lire(bloc, taille, "img.deux", deux, sizeof(deux), erreur, taille_erreur) != 0
		|| sections_lire(bloc, taille, "img.prio", prio, sizeof(prio), erreur, taille_erreur) != 0
		|| sections_lire(bloc, taille, "img.fini", fini, sizeof(fini), erreur, taille_erreur) != 0
		|| sections_lire(bloc, taille, "img.etat", etat, sizeof(etat), erreur, taille_erreur) != 0)
		return -1;
	if (etat[0] > 1u || etat[1] > (uint32_t)M92_VIDEO_HAUTEUR)
	{
		strncpy(erreur, "l'état de l'image n'a pas de sens", taille_erreur);
		return -1;
	}
	memcpy(video.image, deux, sizeof(deux));
	memcpy(video.priorite, prio, sizeof(prio));
	memcpy(pixels, fini, sizeof(fini));
	video.courant = (int)etat[0];
	video.derniere = (int)etat[1];
	video.mises_a_jour = (uint64_t)etat[2] | (uint64_t)etat[3] << 32;
	return 0;
}
