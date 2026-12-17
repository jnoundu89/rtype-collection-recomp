/*
 * irem-m72 : l'image de la carte M72 (phase P7a d'ArcRecomp) : graphismes, plans, sprites, palettes, balayage.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Ce que fait MAME 0.289 pour R-Type (irem/m72_v.cpp, emu/tilemap.cpp, emu/drawgfx.cpp, emu/screen.cpp, lus et
 * décrits ; aucune ligne n'en est reprise, le code de MAME n'entre pas dans le jeu) :
 *
 * Graphismes (gfx_m72 de m72.cpp). Chaque région est coupée en quatre quarts, un par plan de bits : le dernier quart
 * donne le bit 3 du stylo, le premier le bit 0. Dans un octet, le point de gauche est le bit 7.
 * - Tuiles 8 × 8 : 8 octets par tuile et par plan, un par ligne.
 * - Sprites 16 × 16 : 32 octets par sprite et par plan ; la ligne y lit l'octet y (points 0-7) et l'octet 16 + y
 *   (points 8-15).
 * Un numéro plus grand que le nombre d'éléments est pris modulo ce nombre, comme MAME.
 *
 * Plans (m72_m81_get_tile_info, rangées de 64 tuiles). Une tuile prend 4 octets : mot 0 = numéro (bits 0-13), miroir
 * horizontal (bit 14), miroir vertical (bit 15) ; mot 1 = palette (bits 0-3), groupe de priorité (bits 6-7). Le
 * stylo s'écrit 256 + 16 × palette + stylo. Plan A : ROM A (tiles0), défilement des ports 0x80/0x82 ; plan B : ROM B
 * (tiles1), ports 0x84/0x86. Le plan fait 512 × 512 points et se répète. Le point (x, y) de l'écran (x de 64 à 447
 * dans la ligne de 512, y de 0 à 255) montre le point ((x + défilement X) mod 512, (y + 128 + défilement Y) mod 512)
 * du plan ; l'écran retourné montre ((511 - x + X) mod 512, (383 - y + Y) mod 512), chaque tuile retournée.
 *
 * Priorités (video_start de m72 et screen_update). Chaque groupe de tuiles range ses stylos en deux couches : la
 * couche 0 (devant) et la couche 1 (derrière), par deux masques de stylos transparents (set_transmask) :
 *
 *   groupe       plan A : couche 0, couche 1      plan B : couche 0, couche 1
 *   0            aucun, stylos 1-15                aucun, tous
 *   1            stylos 8-15, stylos 1-7           stylos 8-15, stylos 0-7
 *   2            stylos 1-15, aucun                stylos 1-15, stylo 0   (pendant les passes 3 à 6 : aucun, tous)
 *   3            stylos 1-15, aucun                stylos 1-15, stylo 0
 *
 * L'image se dessine en passes, dans cet ordre, chacune point par point :
 *   1. plan B, couche 0, priorité 1 ;  2. plan A, couche 0, priorité 1 ;
 *   (le groupe 2 du plan B change de masques)
 *   3. plan B, couche 1 ;  4. plan A, couche 1 ;  5. plan B, couche 0 ;  6. plan A, couche 0 ;
 *   7. les sprites.
 * Les passes 1 et 2 ne laissent que la priorité : le plan B couvre tout en passe 3 ou 5. Un point de priorité 1 est
 * un point devant les sprites.
 *
 * Sprites (draw_sprites). La liste copiée par le DMA a des entrées de 4 mots : Y (bits 0-8), numéro, attributs
 * (palette bits 0-3, miroir vertical bit 10, horizontal bit 11, hauteur 1 << bits 12-13, largeur 1 << bits 14-15),
 * X (bits 0-9). Une entrée de largeur w occupe w entrées : la suivante est 4 × w mots plus loin. L'entrée se dessine
 * à x = X - 256, y = 384 - Y - 16 × hauteur, en w × h pièces de 16 × 16 : la pièce (i, j) prend le numéro
 * numéro + 8 × i + j (i et j comptés depuis l'autre bord quand l'entrée est en miroir). Écran retourné :
 * x = 512 - 16 × w - x, y = 284 - 16 × h - y et les deux miroirs inversés. Les entrées se dessinent de la dernière
 * à la première ; chaque point non transparent (stylo non nul) d'une pièce ne s'écrit que si la priorité du point
 * vaut 0, et met toujours la priorité à 31 : la première pièce dessinée garde le point, et un point de tuile de
 * priorité 1 cache le sprite et ceux qui viennent après lui.
 *
 * Couleurs (palette_w). Stylos 0-255 : palette des sprites (0xC8000), 256-511 : palette des tuiles (0xCC000). Le stylo
 * s de la palette n prend le rouge au mot s, le vert au mot 0x200 + s, le bleu au mot 0x400 + s, chacun sur ses
 * 5 bits bas étendus à 8 bits ((v << 3) | (v >> 2)). MAME ne recalcule la couleur d'un stylo qu'à une écriture dans
 * un de ses trois mots : avant la première, elle reste celle que allocate_palette donne à toute palette, un
 * arc-en-ciel (rouge = bit 0 du numéro, vert = bit 1, bleu = bit 2). Le stylo 512 est noir.
 *
 * Image coupée (port 0x02, bit 3) : les lignes dessinées pendant ce temps sont noires, sans plans ni sprites.
 *
 * La M84 de R-Type II (rtype2 dans m72.cpp, video_start rtype2 et rtype2_get_tile_info dans m72_v.cpp, phase R2c) :
 * - une seule région de tuiles (tiles0) pour les deux plans ; plan B en 0xD4000, palette des tuiles en 0xD8000 (la
 *   carte les range aux mêmes places que sur la M72) ;
 * - une tuile : mot 0 = numéro sur 16 bits ; mot 1 = palette (bits 0-3), miroir horizontal (bit 5), vertical
 *   (bit 6), groupe de priorité (bits 7-8). Les masques des groupes et les passes sont ceux de la M72 ;
 * - les deux plans décalés : set_scrolldx(4, 0) et set_scrolldy(-128, 16), au lieu de (0, 0) et (-128, -128). Le point
 *   x de l'écran montre le point x - 4 + X du plan ; retourné, la ligne y montre 239 - y + Y au lieu de 383 - y + Y ;
 * - les sprites, les couleurs, l'image coupée et les moments du dessin sont ceux de la M72.
 */
#include "irem/video.h"

#include <stdlib.h>
#include <string.h>

/* ---- masques des stylos transparents de chaque couche, par groupe (set_transmask) ---- */
static const uint16_t A_COUCHE0[4] = { 0xFFFFu, 0x00FFu, 0x0001u, 0x0001u };
static const uint16_t A_COUCHE1[4] = { 0x0001u, 0xFF01u, 0xFFFFu, 0xFFFFu };
static const uint16_t B_COUCHE0[4] = { 0xFFFFu, 0x00FFu, 0x0001u, 0x0001u };
/* les passes 3 à 6 : le groupe 2 du plan B passe tout entier en couche 1 */
static const uint16_t B_COUCHE0_MILIEU[4] = { 0xFFFFu, 0x00FFu, 0xFFFFu, 0x0001u };
static const uint16_t B_COUCHE1_MILIEU[4] = { 0x0000u, 0xFF00u, 0x0000u, 0xFFFEu };

void m72_video_initialiser(m72_video *video)
{
	memset(video, 0, sizeof(*video));
}

void m72_video_liberer(m72_video *video)
{
	free(video->sprites);
	if (video->tuiles[1] != video->tuiles[0])
		free(video->tuiles[1]);
	free(video->tuiles[0]);
	video->sprites = video->tuiles[0] = video->tuiles[1] = NULL;
	video->n_sprites = video->n_tuiles[0] = video->n_tuiles[1] = 0;
}

/* Le bit d'un plan : 'bit' compté depuis le bit 7 de l'octet 0 (readbit de MAME) */
static int lire_bit(const uint8_t *plan, uint32_t bit)
{
	return (plan[bit >> 3] >> (7 - (bit & 7))) & 1;
}

/* Décode une région en éléments de 'cote' × 'cote' points : 'octets' octets par élément et par plan ; le point
 * (x, y) est au bit y × 8 + x (x < 8) ou (16 + y) × 8 + x - 8 (sprites) de l'élément. */
static uint8_t *decoder(const uint8_t *region, size_t taille, int cote, uint32_t octets, uint32_t *nombre)
{
	const size_t quart = taille / 4;
	const uint32_t n = (uint32_t)(quart / octets);
	uint8_t *sortie = malloc((size_t)n * (size_t)(cote * cote));
	if (!sortie)
		return NULL;
	for (uint32_t e = 0; e < n; e++)
		for (int y = 0; y < cote; y++)
			for (int x = 0; x < cote; x++)
			{
				const uint32_t bit = e * octets * 8 + (x < 8 ? (uint32_t)(y * 8 + x) : (uint32_t)((16 + y) * 8 + x - 8));
				uint8_t stylo = 0;
				for (int p = 0; p < 4; p++)   /* le quart p donne le bit p */
					stylo |= (uint8_t)(lire_bit(region + (size_t)p * quart, bit) << p);
				sortie[(size_t)e * (size_t)(cote * cote) + (size_t)(y * cote + x)] = stylo;
			}
	*nombre = n;
	return sortie;
}

int m72_video_charger(m72_video *video, const uint8_t *sprites, size_t taille_sprites, const uint8_t *tuiles_a,
	size_t taille_a, const uint8_t *tuiles_b, size_t taille_b)
{
	m72_video_liberer(video);
	/* une seule région de tuiles pour les deux plans (M84 : gfx_rtype2) */
	const int partagees = tuiles_b == NULL || (tuiles_b == tuiles_a && taille_b == taille_a);
	if (taille_sprites == 0 || taille_sprites % (4 * 32) || taille_a == 0 || taille_a % (4 * 8)
		|| (!partagees && (taille_b == 0 || taille_b % (4 * 8))))
		return -1;
	video->sprites = decoder(sprites, taille_sprites, 16, 32, &video->n_sprites);
	video->tuiles[0] = decoder(tuiles_a, taille_a, 8, 8, &video->n_tuiles[0]);
	if (partagees)
	{
		video->tuiles[1] = video->tuiles[0];
		video->n_tuiles[1] = video->n_tuiles[0];
	}
	else
		video->tuiles[1] = decoder(tuiles_b, taille_b, 8, 8, &video->n_tuiles[1]);
	if (!video->sprites || !video->tuiles[0] || !video->tuiles[1])
	{
		m72_video_liberer(video);
		return -1;
	}
	return 0;
}

const uint32_t *m72_video_image(const m72_video *video)
{
	return video->image;
}

/* ---- dessin ---- */

/* Les couches d'un point de tuile, selon son groupe et son stylo : bit 0 couche 0 (passes 1 et 2), bit 1 couche 1
 * (passes 3 et 4), bit 2 couche 0 des passes 5 et 6 */
enum { COUCHE0 = 1, COUCHE1 = 2, COUCHE0_MILIEU = 4 };

static void tables_couches(uint8_t a[4][16], uint8_t b[4][16])
{
	for (int g = 0; g < 4; g++)
		for (int s = 0; s < 16; s++)
		{
			const int a0 = !((A_COUCHE0[g] >> s) & 1u), a1 = !((A_COUCHE1[g] >> s) & 1u);
			const int b0 = !((B_COUCHE0[g] >> s) & 1u), b0m = !((B_COUCHE0_MILIEU[g] >> s) & 1u);
			const int b1m = !((B_COUCHE1_MILIEU[g] >> s) & 1u);
			a[g][s] = (uint8_t)((a0 ? COUCHE0 | COUCHE0_MILIEU : 0) | (a1 ? COUCHE1 : 0));
			b[g][s] = (uint8_t)((b0 ? COUCHE0 : 0) | (b1m ? COUCHE1 : 0) | (b0m ? COUCHE0_MILIEU : 0));
		}
}

/* Une ligne d'un plan : l'indice de couleur et les couches de ses 384 points visibles. Le point visible i (x = 64 + i
 * dans la ligne de 512) montre le point ((x - dx + X) mod 512, (y - dy + Y) mod 512) du plan, ou, sur un écran
 * retourné, ((511 - x + X - dxr) mod 512, (255 - y + Y - dyr) mod 512) (chaque tuile y est aussi retournée : le point du
 * plan est le symétrique). dx, dxr, dy, dyr : set_scrolldx et set_scrolldy du video_start (M72 : 0, 0, -128, -128 ;
 * M84 : 4, 0, -128, 16). On avance tuile par tuile. */
static void ligne_plan(const m72_video *video, const m72_video_etat *etat, int n, int y, uint8_t couches[4][16],
	uint16_t *couleur, uint8_t *drapeaux)
{
	const int retourne = etat->ecran_retourne != 0;
	const int m84 = etat->modele == M72_MODELE_M84;
	const uint32_t dx = m84 ? 4u : 0u, dxr = 0u, dy = (uint32_t)-128, dyr = m84 ? 16u : (uint32_t)-128;
	const uint32_t py = ((retourne ? 255u - (uint32_t)y - dyr : (uint32_t)y - dy) + etat->defilement_y[n]) & 511u;
	const uint8_t *rangee = etat->plan[n] + (py >> 3) * 64u * 4u;
	const uint32_t ly = py & 7u;
	const uint32_t pas = retourne ? 511u : 1u;   /* -1 ou +1, modulo 512 */
	uint32_t px = ((retourne ? 511u - M72_IMAGE_X0 - dxr : (uint32_t)M72_IMAGE_X0 - dx) + etat->defilement_x[n]) & 511u;
	int i = 0;
	while (i < M72_IMAGE_LARGEUR)
	{
		const uint32_t colonne = px >> 3;
		const uint8_t *entree = rangee + colonne * 4u;
		const uint32_t numero = (uint32_t)(entree[0] | (entree[1] << 8));
		const uint32_t attributs = (uint32_t)(entree[2] | (entree[3] << 8));
		uint32_t code, miroir_y, groupe, miroir;
		if (m84)
		{
			/* rtype2_get_tile_info : numéro sur 16 bits ; miroirs aux bits 5 (X) et 6 (Y), groupe aux bits 7-8 */
			code = numero % video->n_tuiles[n];
			miroir = (attributs & 0x20u) ? 7u : 0u;
			miroir_y = attributs & 0x40u;
			groupe = (attributs >> 7) & 3u;
		}
		else
		{
			/* m72_m81_get_tile_info : numéro sur 14 bits, miroirs aux bits 14 (X) et 15 (Y) ; groupe aux bits 6-7 */
			code = (numero & 0x3FFFu) % video->n_tuiles[n];
			miroir = (numero & 0x4000u) ? 7u : 0u;
			miroir_y = numero & 0x8000u;
			groupe = (attributs >> 6) & 3u;
		}
		const uint8_t *points = video->tuiles[n] + code * 64u + (miroir_y ? 7u - ly : ly) * 8u;
		const uint16_t base = (uint16_t)(256u + (attributs & 0xFu) * 16u);
		const uint8_t *table = couches[groupe];
		do
		{
			const uint8_t stylo = points[(px & 7u) ^ miroir];
			couleur[i] = (uint16_t)(base + stylo);
			drapeaux[i] = table[stylo];
			i++;
			px = (px + pas) & 511u;
		} while (i < M72_IMAGE_LARGEUR && (px >> 3) == colonne);
	}
}

/* Les plans sur les lignes y0 à y1 : stylos et priorités (0 ou 1), les passes 1 à 6 point par point */
static void dessiner_plans(m72_video *video, const m72_video_etat *etat, int y0, int y1)
{
	uint8_t couches_a[4][16], couches_b[4][16];
	uint16_t ca[M72_IMAGE_LARGEUR], cb[M72_IMAGE_LARGEUR];
	uint8_t fa[M72_IMAGE_LARGEUR], fb[M72_IMAGE_LARGEUR];
	tables_couches(couches_a, couches_b);
	for (int y = y0; y <= y1; y++)
	{
		uint16_t *ligne = video->stylos[y];
		uint8_t *pri = video->priorite[y];
		ligne_plan(video, etat, 0, y, couches_a, ca, fa);
		ligne_plan(video, etat, 1, y, couches_b, cb, fb);
		if (video->sans & 1u)
			memset(fa, 0, sizeof(fa));
		if (video->sans & 2u)
		{
			memset(fb, 0, sizeof(fb));
			for (int i = 0; i < M72_IMAGE_LARGEUR; i++)
				cb[i] = M72_STYLO_NOIR;
		}
		for (int i = 0; i < M72_IMAGE_LARGEUR; i++)
		{
			uint16_t c = cb[i];                                   /* passe 3 ou 5 : le plan B couvre tout */
			if (fa[i] & COUCHE1)
				c = ca[i];                                        /* passe 4 */
			if (fb[i] & COUCHE0_MILIEU)
				c = cb[i];                                        /* passe 5 */
			if (fa[i] & COUCHE0_MILIEU)
				c = ca[i];                                        /* passe 6 */
			ligne[i] = c;
			pri[i] = (uint8_t)(((fa[i] | fb[i]) & COUCHE0) != 0);  /* passes 1 et 2 */
		}
	}
}

static void dessiner_sprites(m72_video *video, const m72_video_etat *etat, int y0, int y1)
{
	int liste[0x200 / 4];
	const uint16_t *s = etat->sprites;
	int n = 0;
	for (int i = 0, w = 0; i < 0x200; i += w * 4)
	{
		liste[n++] = i;
		w = 1 << ((s[i + 2] & 0xC000u) >> 14);
	}
	/* de la dernière entrée à la première */
	for (int k = n - 1; k >= 0; k--)
	{
		const int o = liste[k];
		const uint32_t code = s[o + 1];
		const uint16_t base = (uint16_t)((s[o + 2] & 0x0Fu) * 16u);
		int sx = -256 + (s[o + 3] & 0x3FF);
		int sy = 384 - (s[o + 0] & 0x1FF);
		int mx = (s[o + 2] & 0x0800u) != 0;
		int my = (s[o + 2] & 0x0400u) != 0;
		const int w = 1 << ((s[o + 2] & 0xC000u) >> 14);
		const int h = 1 << ((s[o + 2] & 0x3000u) >> 12);
		sy -= 16 * h;
		if (etat->ecran_retourne)
		{
			sx = 512 - 16 * w - sx;
			sy = 284 - 16 * h - sy;
			mx = !mx;
			my = !my;
		}
		for (int px = 0; px < w; px++)
			for (int py = 0; py < h; py++)
			{
				const int haut = sy + 16 * py;
				if (haut > y1 || haut + 15 < y0)
					continue;
				const int gauche = sx + 16 * px;
				if (gauche > M72_IMAGE_X0 + M72_IMAGE_LARGEUR - 1 || gauche + 15 < M72_IMAGE_X0)
					continue;
				uint32_t c = code + (uint32_t)(mx ? 8 * (w - 1 - px) : 8 * px) + (uint32_t)(my ? h - 1 - py : py);
				c %= video->n_sprites;
				const uint8_t *gfx = video->sprites + (size_t)c * 256u;
				for (int ly = 0; ly < 16; ly++)
				{
					const int y = haut + ly;
					if (y < y0 || y > y1)
						continue;
					const uint8_t *src = gfx + (my ? 15 - ly : ly) * 16;
					uint16_t *dst = video->stylos[y];
					uint8_t *pri = video->priorite[y];
					for (int lx = 0; lx < 16; lx++)
					{
						const int x = gauche + lx;
						if (x < M72_IMAGE_X0 || x > M72_IMAGE_X0 + M72_IMAGE_LARGEUR - 1)
							continue;
						const uint8_t stylo = src[mx ? 15 - lx : lx];
						if (stylo == 0)
							continue;
						const int i = x - M72_IMAGE_X0;
						if (pri[i] == 0)
							dst[i] = (uint16_t)(base + stylo);
						pri[i] = 31;
					}
				}
			}
	}
}

void m72_video_debut_image(m72_video *video)
{
	video->prochaine_ligne = 0;
}

void m72_video_dessiner(m72_video *video, const m72_video_etat *etat, int ligne)
{
	if (ligne < video->prochaine_ligne)
		return;
	const int y0 = video->prochaine_ligne;
	const int y1 = ligne < M72_IMAGE_HAUTEUR - 1 ? ligne : M72_IMAGE_HAUTEUR - 1;
	if (y0 > y1)
		return;                       /* hors de l'image : MAME ne note rien */
	video->prochaine_ligne = ligne + 1;
	video->mises_a_jour++;
	video->lignes_dessinees += (uint64_t)(y1 - y0 + 1);
	if (etat->video_coupee)
	{
		for (int y = y0; y <= y1; y++)
			for (int i = 0; i < M72_IMAGE_LARGEUR; i++)
				video->stylos[y][i] = M72_STYLO_NOIR;
		return;
	}
	dessiner_plans(video, etat, y0, y1);
	if (!(video->sans & 4u))
		dessiner_sprites(video, etat, y0, y1);
}

static uint32_t cinq_bits(uint16_t mot)
{
	const uint32_t v = mot & 0x1Fu;
	return (v << 3) | (v >> 2);
}

uint32_t m72_video_couleur(const m72_video_etat *etat, int stylo)
{
	if (stylo < 0 || stylo >= 512)
		return 0xFF000000u;
	if (!etat->stylo_ecrit[stylo])   /* allocate_palette de MAME : rgbexpand<1,1,1>(stylo, 0, 1, 2) */
		return 0xFF000000u | ((stylo & 1) ? 0xFF0000u : 0) | ((stylo & 2) ? 0x00FF00u : 0) | ((stylo & 4) ? 0xFFu : 0);
	const uint16_t *p = etat->palette[stylo >> 8];
	const int s = stylo & 0xFF;
	return 0xFF000000u | (cinq_bits(p[s]) << 16) | (cinq_bits(p[s + 0x200]) << 8) | cinq_bits(p[s + 0x400]);
}

void m72_video_finir(m72_video *video, const m72_video_etat *etat, uint32_t numero)
{
	uint32_t couleurs[513];
	m72_video_dessiner(video, etat, M72_IMAGE_HAUTEUR - 1);
	for (int s = 0; s <= 512; s++)
		couleurs[s] = m72_video_couleur(etat, s);
	uint32_t *d = video->image;
	for (int y = 0; y < M72_IMAGE_HAUTEUR; y++)
		for (int i = 0; i < M72_IMAGE_LARGEUR; i++)
			*d++ = couleurs[video->stylos[y][i]];
	video->numero = numero;
	if (video->image_prete)
		video->image_prete(video->contexte, video->image, numero);
}

/* ---- branchement sur la carte ---- */

void m72_video_etat_carte(const m72_carte *carte, m72_video_etat *etat)
{
	etat->plan[0] = carte->plan[0];
	etat->plan[1] = carte->plan[1];
	etat->sprites = carte->sprites_copie;
	etat->defilement_x[0] = carte->defilement_x[0];
	etat->defilement_x[1] = carte->defilement_x[1];
	etat->defilement_y[0] = carte->defilement_y[0];
	etat->defilement_y[1] = carte->defilement_y[1];
	etat->video_coupee = carte->video_coupee;
	etat->ecran_retourne = carte->ecran_retourne;
	etat->palette = (const uint16_t (*)[M72_TAILLE_PALETTE / 2])carte->palette;
	etat->stylo_ecrit = carte->stylo_ecrit;
	etat->modele = carte->modele;
}

static void crochet_debut(void *contexte, m72_carte *carte)
{
	(void)carte;
	m72_video_debut_image((m72_video *)contexte);
}

static void crochet_raster(void *contexte, m72_carte *carte, int ligne)
{
	m72_video_etat etat;
	m72_video_etat_carte(carte, &etat);
	m72_video_dessiner((m72_video *)contexte, &etat, ligne);
}

static void crochet_fin(void *contexte, m72_carte *carte, uint32_t numero)
{
	m72_video_etat etat;
	m72_video_etat_carte(carte, &etat);
	m72_video_finir((m72_video *)contexte, &etat, numero);
}

void m72_video_brancher(m72_video *video, m72_carte *carte)
{
	m72_ecran ecran;
	ecran.contexte = video;
	ecran.debut_image = crochet_debut;
	ecran.ligne_raster = crochet_raster;
	ecran.fin_image = crochet_fin;
	m72_brancher_ecran(carte, &ecran);
}
