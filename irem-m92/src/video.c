/*
 * irem-m92 : la vidéo de la carte M92 (phase L4c), voir irem/video.h.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "irem/video.h"

#include <stdlib.h>
#include <string.h>

/* ---- les graphismes : MAME les décode en plans de bits (gfx_layout) : quatre plans aux quarts de la région, le premier est le poids fort ---- */

static void decoder(uint8_t *dest, const uint8_t *region, size_t taille, int large, size_t nombre)
{
	const size_t plan = taille / 4;                   /* les octets d'un plan */
	const size_t bits_plan[4] = { plan * 8 * 3, plan * 8 * 2, plan * 8 * 1, 0 };
	const int cote = large ? 16 : 8;
	for (size_t n = 0; n < nombre; n++)
		for (int y = 0; y < cote; y++)
			for (int x = 0; x < cote; x++)
			{
				size_t decalage;
				if (large)                               /* spritelayout : x 0-7 à 0, x 8-15 à 128 ; y tous les 8 bits ; 256 bits par sprite */
					decalage = n * 256 + (size_t)y * 8 + (size_t)(x < 8 ? x : 128 + x - 8);
				else                                     /* charlayout : 64 bits par tuile */
					decalage = n * 64 + (size_t)y * 8 + (size_t)x;
				unsigned stylo = 0;
				for (int p = 0; p < 4; p++)
				{
					const size_t bit = bits_plan[p] + decalage;
					stylo = (stylo << 1) | ((region[bit >> 3] >> (7 - (bit & 7))) & 1u);
				}
				dest[n * (size_t)(cote * cote) + (size_t)(y * cote + x)] = (uint8_t)stylo;
			}
}

int m92_video_initialiser(m92_video *v, const uint8_t *gfx1, const uint8_t *gfx2)
{
	memset(v, 0, sizeof(*v));
	v->tuiles = (uint8_t *)malloc(65536u * 64u);
	v->sprites = (uint8_t *)malloc(32768u * 256u);
	if (!v->tuiles || !v->sprites)
	{
		m92_video_liberer(v);
		return -1;
	}
	decoder(v->tuiles, gfx1, 0x200000u, 0, 65536u);
	decoder(v->sprites, gfx2, 0x400000u, 1, 32768u);
	return 0;
}

void m92_video_liberer(m92_video *v)
{
	free(v->tuiles);
	free(v->sprites);
	v->tuiles = v->sprites = NULL;
}

/* ---- les plans ---- */

static uint16_t mot_vram(const m92_carte *carte, uint32_t mot)
{
	mot &= 0x7FFFu;
	return (uint16_t)(carte->vram[2 * mot] | carte->vram[2 * mot + 1] << 8);
}

/* set_transmask : [plan 2 ?][groupe] -> { fg (transparents devant), bg (transparents derrière) } */
static const uint16_t MASQUES[2][3][2] = {
	{ { 0xFFFF, 0x0001 }, { 0x00FF, 0xFF01 }, { 0x0001, 0xFFFF } },       /* les plans 0 et 1 */
	{ { 0xFFFF, 0x0000 }, { 0x00FF, 0xFF00 }, { 0x0001, 0xFFFE } }        /* le plan 2 */
};

/* Un plan (une des deux formes : large ou non), une couche (0 : devant, avec la priorité 1 ; 1 : derrière), sur les lignes y0 à y1 visibles */
static void dessiner_plan(m92_video *v, const m92_carte *carte, int plan, int large, int couche, int priorite, int y0, int y1)
{
	const uint16_t maitre = carte->pf_maitre[plan];
	if (carte->pf_maitre_ecrit[plan])
	{
		/* master_control_w : une seule des deux formes est active, selon le bit 2, et le bit 4 désactive le plan */
		if (((maitre & 4) != 0) != large)
			return;
		if ((maitre >> 4) & 1)
			return;
	}
	/* sinon, les deux tilemaps du plan sont encore à leur état de création : activées (le jeu ne les a pas réglées) */
	const uint32_t base = (uint32_t)(maitre & 3) * 0x2000u;
	const int largeur = large ? 1024 : 512;
	const int colonnes = large ? 128 : 64;
	const int dx = large ? 2 * plan - 256 : 2 * plan, dy = -128;
	const int defile_lignes = (maitre & 0x40) != 0;
	const uint16_t *controle = carte->pf_controle[plan];
	const int eff_y = ((dy - (int)controle[0]) % 512 + 512) % 512;
	for (int y = y0; y <= y1; y++)
	{
		const int ry = y + M92_VIDEO_Y0;
		const int ty = ((ry - eff_y) % 512 + 512) % 512;
		const int valeur = defile_lignes ? mot_vram(carte, (0xF400u + 0x400u * (uint32_t)plan) / 2u + (uint32_t)ty) : controle[2];
		const int eff_x = (((dx - valeur) % largeur) + largeur) % largeur;
		/* tuile par tuile : ce qui ne dépend que de la tuile (mots, couleur, masque, rang de stylos) est calculé une fois pour ses points
		 * visibles (au plus 8), au lieu d'une fois par point : le même dessin, quatre fois moins de temps */
		uint16_t *const ligne = v->image[v->courant][y];
		uint8_t *const prio = v->priorite[y];
		const uint32_t rang = base + 2u * (uint32_t)((ty >> 3) * colonnes);
		const unsigned haut_couleur = (unsigned)((carte->videocontrol >> 7) & 0x180u);
		int tx = ((M92_VIDEO_X0 - eff_x) % largeur + largeur) % largeur;
		for (int x = 0; x < M92_VIDEO_LARGEUR;)
		{
			const int debut = tx & 7;
			const int n = 8 - debut < M92_VIDEO_LARGEUR - x ? 8 - debut : M92_VIDEO_LARGEUR - x;
			const uint32_t mot = rang + 2u * (uint32_t)(tx >> 3);
			const uint16_t attribut = mot_vram(carte, mot + 1);
			const uint32_t code = (uint32_t)(mot_vram(carte, mot) + ((attribut & 0x8000u) << 1)) & 0xFFFFu;
			const int groupe = (attribut & 0x100u) ? 2 : (attribut & 0x80u) ? 1 : 0;
			const uint16_t masque = MASQUES[plan == 2][groupe][couche == 0 ? 0 : 1];
			if (masque != 0xFFFFu)
			{
				const unsigned couleur = ((unsigned)(attribut & 0x7Fu) | haut_couleur) * 16u;
				const int py = ((attribut >> 10) & 1u) ? 7 - (ty & 7) : ty & 7;
				const uint8_t *const stylos = v->tuiles + code * 64u + (uint32_t)(py * 8);
				const int retourne = (attribut >> 9) & 1 ? 7 : 0;
				for (int k = 0; k < n; k++)
				{
					const unsigned stylo = stylos[(debut + k) ^ retourne];
					if ((masque >> stylo) & 1u)
						continue;                                  /* transparent dans cette couche */
					ligne[x + k] = (uint16_t)(couleur + stylo);
					prio[x + k] |= (uint8_t)priorite;
				}
			}
			x += n;
			tx += n;
			if (tx >= largeur)
				tx -= largeur;
		}
	}
}

static void dessiner_tuiles(m92_video *v, const m92_carte *carte, int y0, int y1)
{
	for (int plan = 2; plan >= 0; plan--)
	{
		if (plan == 2 && ((carte->pf_maitre[2] >> 4) & 1))
			continue;                                      /* (m92_draw_tiles : le plan 3 se teste sur le registre, écrit ou non) */
		dessiner_plan(v, carte, plan, 1, 1, 0, y0, y1);
		dessiner_plan(v, carte, plan, 0, 1, 0, y0, y1);
		dessiner_plan(v, carte, plan, 1, 0, 1, y0, y1);
		dessiner_plan(v, carte, plan, 0, 0, 1, y0, y1);
	}
}

/* ---- les sprites : draw_sprites, un gfx prio_transpen par tuile, deux fois (le tour de l'écran en x) ---- */

static void tuile_sprite(m92_video *v, uint32_t code, unsigned couleur, int flipx, int flipy, int dx, int dy, unsigned masque_priorite,
	int y0, int y1)
{
	const uint8_t *tuile = v->sprites + (size_t)(code & 0x7FFFu) * 256u;
	for (int py = 0; py < 16; py++)
	{
		const int y = dy + py - M92_VIDEO_Y0;
		if (y < y0 || y > y1)
			continue;
		const int sy = flipy ? 15 - py : py;
		for (int px = 0; px < 16; px++)
		{
			const int x = dx + px - M92_VIDEO_X0;
			if (x < 0 || x >= M92_VIDEO_LARGEUR)
				continue;
			const unsigned stylo = tuile[sy * 16 + (flipx ? 15 - px : px)];
			if (stylo == 0)
				continue;
			uint8_t *p = &v->priorite[y][x];
			if (((1u << (*p & 0x1Fu)) & (masque_priorite | 0x80000000u)) == 0)
				v->image[v->courant][y][x] = (uint16_t)((couleur & 0x1FFu) * 16u + stylo);
			*p = (uint8_t)((*p & 0x7Fu) | 31u);
		}
	}
}

static void dessiner_sprites(m92_video *v, const m92_carte *carte, int y0, int y1)
{
	const uint16_t *source = carte->spriteram_tampon;
	const int pri_active = (carte->videocontrol >> 13) & 1;
	const unsigned cmask = pri_active ? 0x7Fu : 0xFFu;
	const unsigned chaut = ((carte->videocontrol >> 15) & 1u) ? 0x100u : 0u;
	for (int offs = 0; offs < 0x400;)
	{
		int x = source[offs + 3] & 0x1FF;
		int y = source[offs + 0] & 0x1FF;
		const int code = source[offs + 1];
		const unsigned couleur = (source[offs + 2] & cmask) | chaut;
		const unsigned pri = pri_active ? (unsigned)((~source[offs + 2] >> 6) & 2) : 2u;
		const int flipx = (source[offs + 2] >> 8) & 1, flipy = (source[offs + 2] >> 9) & 1;
		const int colonnes = 1 << ((source[offs + 0] >> 11) & 3);
		const int lignes = 1 << ((source[offs + 0] >> 9) & 3);
		offs += 4 * colonnes;
		x = (x - 16) & 0x1FF;
		y = 384 - 16 - y;
		if (flipx)
			x += 16 * (colonnes - 1);
		for (int col = 0; col < colonnes; col++)
		{
			int s_ptr = 8 * col;
			if (!flipy)
				s_ptr += lignes - 1;
			for (int ligne = 0; ligne < lignes; ligne++)
			{
				tuile_sprite(v, (uint32_t)(code + s_ptr), couleur, flipx, flipy, x, y - ligne * 16, pri, y0, y1);
				tuile_sprite(v, (uint32_t)(code + s_ptr), couleur, flipx, flipy, x - 512, y - ligne * 16, pri, y0, y1);
				s_ptr += flipy ? 1 : -1;
			}
			x += flipx ? -16 : 16;
		}
	}
}

/* ---- une mise à jour de MAME : les lignes y0 à y1 visibles ---- */

static void mettre_a_jour(m92_video *v, const m92_carte *carte, int y0, int y1)
{
	if (y0 > y1)
		return;
	for (int y = y0; y <= y1; y++)
	{
		memset(v->image[v->courant][y], 0, sizeof(v->image[0][0]));
		memset(v->priorite[y], 0, sizeof(v->priorite[0]));
	}
	dessiner_tuiles(v, carte, y0, y1);
	if (!(carte->videocontrol & 0x80))
		dessiner_sprites(v, carte, y0, y1);
	v->mises_a_jour++;
}

void m92_video_ligne(m92_video *v, const m92_carte *carte, int ligne)
{
	if (ligne == 0)
		v->derniere = 0;                                  /* (le minuteur de l'écran repart de la ligne 0) */
	if (ligne != carte->ligne_raster)
		return;
	const int y = ligne - M92_VIDEO_Y0;                    /* update_partial(ligne) : jusqu'à elle comprise, dans l'image visible */
	if (y < v->derniere)
		return;
	const int fin = y > M92_VIDEO_HAUTEUR - 1 ? M92_VIDEO_HAUTEUR - 1 : y;
	mettre_a_jour(v, carte, v->derniere, fin);
	if (fin + 1 > v->derniere)
		v->derniere = fin + 1;
}

void m92_video_vblank(m92_video *v, const m92_carte *carte)
{
	mettre_a_jour(v, carte, v->derniere, M92_VIDEO_HAUTEUR - 1);
	v->derniere = M92_VIDEO_HAUTEUR;
	v->courant ^= 1;
	v->derniere = 0;
}

static uint32_t pal5(uint32_t c) { return (c << 3) | (c >> 2); }

void m92_video_image(const m92_video *v, const m92_carte *carte, uint32_t *sortie)
{
	const int presentee = v->courant;                  /* après l'échange de m92_video_vblank : celle de l'image précédente */
	for (int y = 0; y < M92_VIDEO_HAUTEUR; y++)
		for (int x = 0; x < M92_VIDEO_LARGEUR; x++)
		{
			const unsigned stylo = v->image[presentee][y][x] & 0x1FFFu;
			if (!carte->palette_ecrite[stylo])
			{
				/* le périphérique de palette de MAME donne au départ à chaque stylo un arc-en-ciel de 8 couleurs : rouge = bit 0 du numéro,
				 * vert = bit 1, bleu = bit 2 */
				sortie[y * M92_VIDEO_LARGEUR + x] = 0xFF000000u | ((stylo & 1u) ? 0xFF0000u : 0u) | ((stylo & 2u) ? 0xFF00u : 0u)
					| ((stylo & 4u) ? 0xFFu : 0u);
				continue;
			}
			const uint16_t mot = carte->palette_tampon[stylo];
			sortie[y * M92_VIDEO_LARGEUR + x] = 0xFF000000u | pal5(mot & 0x1Fu) << 16 | pal5((mot >> 5) & 0x1Fu) << 8
				| pal5((mot >> 10) & 0x1Fu);
		}
}
