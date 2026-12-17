/*
 * irem-m72/port : l'image de la carte par le rendu des phases P7a et R2c (voir image_m72.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "image_m72.h"

#include "irem/empreinte.h"
#include "irem/video.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static m72_video video;
static unsigned sans;                    /* (debug) les calques cachés : un choix du frontal, pas l'état de la borne */
static int charge;

void image_brancher(m72_carte *carte, const uint8_t *sprites, size_t taille_sprites, const uint8_t *tuiles_a,
	size_t taille_a, const uint8_t *tuiles_b, size_t taille_b)
{
	if (!charge)
	{
		m72_video_initialiser(&video);
		if (m72_video_charger(&video, sprites, taille_sprites, tuiles_a, taille_a, tuiles_b, taille_b) != 0)
		{
			fprintf(stderr, "image : impossible de décoder les ROM graphiques\n");
			exit(1);
		}
		charge = 1;
	}
	m72_video_brancher(&video, carte);
}

void image_oublier(void)
{
	if (charge)
		m72_video_liberer(&video);
	memset(&video, 0, sizeof(video));
	charge = 0;
}

const uint32_t *image_pixels(void)
{
	return m72_video_image(&video);
}

uint64_t image_empreinte(void)
{
	return m72_fnv(m72_video_image(&video), (size_t)M72_IMAGE_LARGEUR * M72_IMAGE_HAUTEUR * 4u, M72_FNV_BASE);
}

const uint8_t *image_tuile(int plan, unsigned numero)
{
	if (!charge || plan < 0 || plan > 1 || numero >= video.n_tuiles[plan])
		return NULL;
	return video.tuiles[plan] + (size_t)numero * 64u;
}

/* Chaque plan du décor dessiné seul, aux mêmes moments que l'image (le défilement change en cours de route) : dès la première demande,
 * donc à partir de l'image d'après */
static m72_video *plan_seul[2];
static m72_ecran ecran_image;

static void plans_debut(void *c, m72_carte *carte)
{
	ecran_image.debut_image(c, carte);
	for (int p = 0; p < 2; p++)
		m72_video_debut_image(plan_seul[p]);
}

static void plans_raster(void *c, m72_carte *carte, int ligne)
{
	m72_video_etat etat;
	ecran_image.ligne_raster(c, carte, ligne);
	m72_video_etat_carte(carte, &etat);
	for (int p = 0; p < 2; p++)
		m72_video_dessiner(plan_seul[p], &etat, ligne);
}

static void plans_fin(void *c, m72_carte *carte, uint32_t numero)
{
	m72_video_etat etat;
	m72_video_etat_carte(carte, &etat);
	for (int p = 0; p < 2; p++)
		m72_video_dessiner(plan_seul[p], &etat, M72_IMAGE_HAUTEUR - 1);
	ecran_image.fin_image(c, carte, numero);
}

static int brancher_plans(m72_carte *carte)
{
	for (int p = 0; p < 2; p++)
		if (!plan_seul[p])
		{
			if (!(plan_seul[p] = malloc(sizeof(m72_video))))
				return -1;
			memcpy(plan_seul[p], &video, sizeof(video));
			plan_seul[p]->sans = 4u | (p ? 1u : 2u);
		}
	/* (une borne rouverte ou reprise de la mémoire a ses crochets d'origine) */
	if (carte->ecran.debut_image != plans_debut)
	{
		ecran_image = carte->ecran;
		carte->ecran.debut_image = plans_debut;
		carte->ecran.ligne_raster = plans_raster;
		carte->ecran.fin_image = plans_fin;
	}
	return 0;
}

void image_dessiner_sprites(m72_carte *carte, const uint8_t *choisis, int plans, uint32_t *argb, int l, int h, int x0, int y0)
{
	m72_video_etat etat;
	uint32_t couleurs[256];
	m72_video_etat_carte(carte, &etat);
	for (int i = 0; i < 256; i++)
		couleurs[i] = m72_video_couleur(&etat, i);
	memset(argb, 0, (size_t)l * (size_t)h * sizeof(uint32_t));
	/* (comme dessiner_sprites d'irem-m72/src/video.c, sans les plans ni leurs priorités ; la première entrée reste devant) */
	for (int i = 0, larg = 0; i < 0x200; i += larg * 4)
	{
		const uint8_t *b = carte->sprites + 2 * i;
		const uint16_t s[4] = { (uint16_t)(b[0] | b[1] << 8), (uint16_t)(b[2] | b[3] << 8), (uint16_t)(b[4] | b[5] << 8), (uint16_t)(b[6] | b[7] << 8) };
		larg = 1 << (s[2] >> 14 & 3);
		if (!choisis[i / 4])
			continue;
		const int haut = 1 << (s[2] >> 12 & 3), mx = s[2] >> 11 & 1, my = s[2] >> 10 & 1;
		const int sx = -256 + (s[3] & 0x3FF) - M72_IMAGE_X0 - x0, sy = 384 - (s[0] & 0x1FF) - 16 * haut - y0;
		for (int y = 0; y < 16 * haut; y++)
			for (int x = 0; x < 16 * larg; x++)
			{
				const int dx = sx + x, dy = sy + y;
				if (dx < 0 || dx >= l || dy < 0 || dy >= h || argb[dy * l + dx])
					continue;                       /* (hors de l'image, ou un sprite de devant est déjà là) */
				const int px = mx ? 16 * larg - 1 - x : x, py = my ? 16 * haut - 1 - y : y;
				const uint32_t c = ((uint32_t)s[1] + (uint32_t)(8 * (px / 16) + py / 16)) % video.n_sprites;
				const uint8_t stylo = video.sprites[(size_t)c * 256u + (size_t)((py & 15) * 16 + (px & 15))];
				if (stylo)
					argb[dy * l + dx] = couleurs[(s[2] & 15u) * 16u + stylo];
			}
	}
	if (!plans || brancher_plans(carte) != 0)
		return;
	for (int p = 0; p < 2; p++)
		for (int dy = 0; plans >> p & 1 && dy < h; dy++)
			for (int dx = 0; dx < l; dx++)
			{
				const int x = dx + x0, y = dy + y0;
				/* (les dernières lignes : le bandeau du score) */
				if (x < 0 || x >= M72_IMAGE_LARGEUR || y < 0 || y >= M72_IMAGE_HAUTEUR - 18 || argb[dy * l + dx])
					continue;
				const int stylo = plan_seul[p]->stylos[y][x];
				if (stylo < 512 && (stylo & 15))
					argb[dy * l + dx] = m72_video_couleur(&etat, stylo);
			}
}

/* Les graphismes décodés et les écoutes ne changent pas : la structure entière, dans le même processus */
void image_sans_calques(uint32_t bits)
{
	video.sans = sans = bits;
}

size_t image_etat_taille(void)
{
	return sizeof(video);
}

void image_etat_sauver(void *tampon)
{
	memcpy(tampon, &video, sizeof(video));
}

void image_etat_restaurer(const void *tampon)
{
	memcpy(&video, tampon, sizeof(video));
	video.sans = sans;
}

/* ---- l'état pour le disque ---- */

void image_disque_ecrire(frontal_sections *s)
{
	const uint32_t ligne = (uint32_t)video.prochaine_ligne;
	if (!s->leger)
	{
		/* (au début du VBLANK, la trame suivante redessine toutes ses lignes : le rembobinage s'en passe) */
		sections_ajouter(s, "img.styl", video.stylos, sizeof(video.stylos));
		sections_ajouter(s, "img.prio", video.priorite, sizeof(video.priorite));
		sections_ajouter(s, "img.fini", video.image, sizeof(video.image));
	}
	sections_ajouter(s, "img.lign", &ligne, sizeof(ligne));
	sections_ajouter(s, "img.num", &video.numero, sizeof(video.numero));
}

int image_disque_lire(const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur)
{
	static m72_video lu;                  /* (grand : hors de la pile) */
	uint32_t ligne = 0;
	size_t n = 0;
	/* un bloc léger (le rembobinage) n'a pas les images : les trois sont là ensemble, ou aucune */
	const int images = sections_trouver(bloc, taille, "img.fini", &n) != NULL;
	if ((images && (sections_lire(bloc, taille, "img.styl", lu.stylos, sizeof(lu.stylos), erreur, taille_erreur) != 0
			|| sections_lire(bloc, taille, "img.prio", lu.priorite, sizeof(lu.priorite), erreur, taille_erreur) != 0
			|| sections_lire(bloc, taille, "img.fini", lu.image, sizeof(lu.image), erreur, taille_erreur) != 0))
		|| sections_lire(bloc, taille, "img.lign", &ligne, sizeof(ligne), erreur, taille_erreur) != 0
		|| sections_lire(bloc, taille, "img.num", &lu.numero, sizeof(lu.numero), erreur, taille_erreur) != 0)
		return -1;
	if (images)
	{
		memcpy(video.stylos, lu.stylos, sizeof(video.stylos));
		memcpy(video.priorite, lu.priorite, sizeof(video.priorite));
		memcpy(video.image, lu.image, sizeof(video.image));
	}
	video.prochaine_ligne = (int)ligne;
	video.numero = lu.numero;
	return 0;
}
