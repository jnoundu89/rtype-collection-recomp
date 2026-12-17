/*
 * frontal : la présentation de l'image de la borne (voir presentation.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Repères. L'image de la borne fait largeur × hauteur points, « dans le sens de la borne ». Le rectangle d de la
 * fenêtre est celui de l'image montrée (dimensions échangées par une rotation de 90 ou 270). Dans le sens de la borne,
 * la sortie fait W × H points (W = d.w, H = d.h sans rotation ou à 180 ; échangés à 90 et 270) : c'est la taille de la
 * texture où l'image et ses motifs sont composés, puis posée dans d, tournée (et bombée si la courbure est mise).
 */
#include "frontal/presentation.h"

#include "frontal/couleurs.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static presentation_reglages regl;      /* tout à 0 : neutre (rotation 0, rien, thème d'origine, pixels nets) */
static SDL_Renderer *rendu_textures;    /* le rendu qui possède les textures ci-dessous */
static SDL_Texture *source, *grande, *cible, *motif_balayage, *motif_masque;
static int source_l, source_h, grande_l, grande_h, cible_l, cible_h;
static int balayage_h, balayage_lignes, balayage_force, masque_l, masque_force;
static float balayage_moyenne = 1.0f, masque_moyenne = 1.0f;
static uint32_t *copie;
static size_t copie_n;
static SDL_Rect dernier = { 0, 0, 1, 1 };
static int dernier_largeur = 1, dernier_hauteur = 1, dernier_rotation;
static double duree_ms;

void presentation_regler(const presentation_reglages *r)
{
	regl = *r;
	regl.rotation = ((regl.rotation % 360) + 360) % 360;
	if (regl.rotation % 90)
		regl.rotation = 0;
}

const presentation_reglages *presentation_reglages_courants(void)
{
	return &regl;
}

int presentation_active(void)
{
	return regl.rotation || regl.balayage > 0 || regl.masque > 0 || regl.courbure > 0
		|| (regl.theme > THEME_ORIGINE && regl.theme < THEME_NOMBRE);
}

static int tournee(void)
{
	return regl.rotation == 90 || regl.rotation == 270;
}

void presentation_dimensions(int largeur, int hauteur, int aspect_l, int aspect_h, int *l, int *h, int *al, int *ah)
{
	const int t = tournee();
	*l = t ? hauteur : largeur;
	*h = t ? largeur : hauteur;
	*al = t ? aspect_h : aspect_l;
	*ah = t ? aspect_l : aspect_h;
}

/* ---- textures ---- */

static void detruire(SDL_Texture **t)
{
	if (*t)
		SDL_DestroyTexture(*t);
	*t = NULL;
}

void presentation_liberer(void)
{
	detruire(&source);
	detruire(&grande);
	detruire(&cible);
	detruire(&motif_balayage);
	detruire(&motif_masque);
	source_l = source_h = grande_l = grande_h = cible_l = cible_h = 0;
	balayage_h = masque_l = 0;
	free(copie);
	copie = NULL;
	copie_n = 0;
	rendu_textures = NULL;
}

/* Une texture de cette taille, refaite si besoin : rend 0 si elle était là, 1 si elle vient d'être faite (son contenu
 * est à remplir), -1 si elle n'a pas pu l'être */
static int texture(SDL_Renderer *rendu, SDL_Texture **t, int *tl, int *th, int l, int h, int acces, SDL_ScaleMode mode)
{
	int neuve = 0;
	if (!*t || *tl != l || *th != h)
	{
		detruire(t);
		*t = SDL_CreateTexture(rendu, SDL_PIXELFORMAT_RGB888, acces, l, h);
		*tl = l;
		*th = h;
		if (!*t)
			return -1;
		neuve = 1;
	}
	SDL_SetTextureScaleMode(*t, mode);
	return neuve;
}

/* Les lignes de balayage pour H lignes de sortie et 'lignes' lignes de la borne : chaque ligne de sortie est
 * assombrie selon sa place dans la ligne de la borne qu'elle montre (rien au milieu, le plus au bord) */
static void preparer_balayage(SDL_Renderer *rendu, int H, int lignes)
{
	int l = 1;
	const int etat = texture(rendu, &motif_balayage, &l, &balayage_h, 1, H, SDL_TEXTUREACCESS_STATIC,
		SDL_ScaleModeNearest);
	if (etat < 0)
		return;
	if (etat == 1 || balayage_lignes != lignes || balayage_force != regl.balayage)
	{
		uint32_t *motif = malloc((size_t)H * sizeof(uint32_t));
		if (!motif)
			return;
		const double force = 0.8 * regl.balayage / 100.0;
		double somme = 0.0;
		for (int y = 0; y < H; y++)
		{
			const double position = (y + 0.5) * lignes / H;
			const double bord = fabs((position - floor(position)) - 0.5) * 2.0;   /* 0 au milieu, 1 au bord */
			const double clarte = 1.0 - force * bord * bord;
			const uint32_t g = (uint32_t)(clarte * 255.0 + 0.5);
			motif[y] = (g << 16) | (g << 8) | g;
			somme += clarte;
		}
		SDL_UpdateTexture(motif_balayage, NULL, motif, 4);
		free(motif);
		balayage_moyenne = (float)(somme / H);
		balayage_lignes = lignes;
		balayage_force = regl.balayage;
	}
	SDL_SetTextureBlendMode(motif_balayage, SDL_BLENDMODE_MOD);
}

/* Le masque RGB, une grille d'ouverture : des colonnes rouge, verte et bleue, d'un point de la fenêtre chacune */
static void preparer_masque(SDL_Renderer *rendu, int W)
{
	int h = 1;
	const int etat = texture(rendu, &motif_masque, &masque_l, &h, W, 1, SDL_TEXTUREACCESS_STATIC, SDL_ScaleModeNearest);
	if (etat < 0)
		return;
	if (etat == 1 || masque_force != regl.masque)
	{
		uint32_t *motif = malloc((size_t)W * sizeof(uint32_t));
		if (!motif)
			return;
		const uint32_t a = (uint32_t)(255.0 * (1.0 - 0.6 * regl.masque / 100.0) + 0.5);
		for (int x = 0; x < W; x++)
			motif[x] = x % 3 == 0 ? (0xFFu << 16) | (a << 8) | a : x % 3 == 1 ? (a << 16) | (0xFFu << 8) | a
				: (a << 16) | (a << 8) | 0xFFu;
		SDL_UpdateTexture(motif_masque, NULL, motif, W * 4);
		free(motif);
		masque_moyenne = (float)((255.0 + 2.0 * a) / (3.0 * 255.0));
		masque_force = regl.masque;
	}
	SDL_SetTextureBlendMode(motif_masque, SDL_BLENDMODE_MOD);
}

/* L'image posée dans le rectangle dst (dans le sens de la borne : W × H), tournée de 'angle' autour de son centre.
 * Avec le lissage et une échelle non entière : agrandie net d'un facteur entier, puis lissée. */
static void poser(SDL_Renderer *rendu, const SDL_Rect *dst, int W, int H, double angle, SDL_BlendMode mode, Uint8 alpha)
{
	SDL_Texture *t = source;
	if (regl.lissage && (W % source_l || H % source_h))
	{
		const int fx = (W + source_l - 1) / source_l, fy = (H + source_h - 1) / source_h;
		int f = fx > fy ? fx : fy;
		if (f > 8)
			f = 8;
		if (f > 1 && texture(rendu, &grande, &grande_l, &grande_h, source_l * f, source_h * f, SDL_TEXTUREACCESS_TARGET,
			SDL_ScaleModeLinear) >= 0)
		{
			SDL_Texture *avant = SDL_GetRenderTarget(rendu);
			SDL_SetRenderTarget(rendu, grande);
			SDL_SetTextureBlendMode(source, SDL_BLENDMODE_NONE);
			SDL_RenderCopy(rendu, source, NULL, NULL);
			SDL_SetRenderTarget(rendu, avant);
			t = grande;
		}
	}
	SDL_SetTextureBlendMode(t, mode);
	SDL_SetTextureAlphaMod(t, alpha);
	SDL_RenderCopyEx(rendu, t, NULL, dst, angle, NULL, SDL_FLIP_NONE);
	SDL_SetTextureAlphaMod(t, 255);
	SDL_SetTextureBlendMode(t, SDL_BLENDMODE_NONE);
}

/* ---- courbure ---- */

#define CASES_X 32
#define CASES_Y 24

static double bombement(void)
{
	return 0.12 * regl.courbure / 100.0;
}

/* Un point montré (s, t), de 0 à 1 dans d, une fois bombé : les milieux des bords restent en place, les coins
 * rentrent */
static void bomber(double s, double t, double *bs, double *bt)
{
	const double k = bombement(), u = 2.0 * s - 1.0, v = 2.0 * t - 1.0;
	const double f = (1.0 + k) / (1.0 + k * (u * u + v * v));
	*bs = (u * f + 1.0) * 0.5;
	*bt = (v * f + 1.0) * 0.5;
}

/* Le point montré (s, t) vient de ce point de l'image de la borne (x, y), de 0 à 1 */
static void montre_vers_borne(int rotation, double s, double t, double *x, double *y)
{
	switch (rotation)
	{
	case 90: *x = t; *y = 1.0 - s; break;
	case 180: *x = 1.0 - s; *y = 1.0 - t; break;
	case 270: *x = 1.0 - t; *y = s; break;
	default: *x = s; *y = t; break;
	}
}

static void borne_vers_montre(int rotation, double x, double y, double *s, double *t)
{
	switch (rotation)
	{
	case 90: *s = 1.0 - y; *t = x; break;
	case 180: *s = 1.0 - x; *t = 1.0 - y; break;
	case 270: *s = y; *t = 1.0 - x; break;
	default: *s = x; *t = y; break;
	}
}

static void poser_bombe(SDL_Renderer *rendu, SDL_Texture *t, SDL_Rect d)
{
	static SDL_Vertex sommets[(CASES_X + 1) * (CASES_Y + 1)];
	static int indices[CASES_X * CASES_Y * 6];
	int n = 0;
	for (int j = 0; j <= CASES_Y; j++)
		for (int i = 0; i <= CASES_X; i++)
		{
			const double s = (double)i / CASES_X, tt = (double)j / CASES_Y;
			double bs, bt, x, y;
			bomber(s, tt, &bs, &bt);
			montre_vers_borne(regl.rotation, s, tt, &x, &y);
			SDL_Vertex *v = &sommets[n++];
			v->position.x = (float)(d.x + bs * d.w);
			v->position.y = (float)(d.y + bt * d.h);
			v->color.r = v->color.g = v->color.b = v->color.a = 255;
			v->tex_coord.x = (float)x;
			v->tex_coord.y = (float)y;
		}
	n = 0;
	for (int j = 0; j < CASES_Y; j++)
		for (int i = 0; i < CASES_X; i++)
		{
			const int a = j * (CASES_X + 1) + i, b = a + 1, c = a + CASES_X + 1, e = c + 1;
			indices[n++] = a;
			indices[n++] = b;
			indices[n++] = c;
			indices[n++] = b;
			indices[n++] = e;
			indices[n++] = c;
		}
	SDL_SetTextureBlendMode(t, SDL_BLENDMODE_NONE);
	SDL_SetTextureScaleMode(t, SDL_ScaleModeLinear);
	/* le rectangle d est d'abord noirci : les coins rentrés y laissent du noir, comme le verre d'un moniteur */
	SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
	SDL_RenderFillRect(rendu, &d);
	SDL_RenderGeometry(rendu, t, sommets, (CASES_X + 1) * (CASES_Y + 1), indices, CASES_X * CASES_Y * 6);
	SDL_SetTextureScaleMode(t, SDL_ScaleModeNearest);
}

/* ---- le dessin ---- */

void presentation_dessiner(SDL_Renderer *rendu, const uint32_t *pixels, int largeur, int hauteur, SDL_Rect d)
{
	const Uint64 debut = SDL_GetPerformanceCounter();
	if (rendu != rendu_textures)
	{
		presentation_liberer();
		rendu_textures = rendu;
	}
	dernier = d;
	dernier_largeur = largeur;
	dernier_hauteur = hauteur;
	dernier_rotation = regl.rotation;
	if (d.w <= 0 || d.h <= 0)
		return;

	/* l'image, au thème, dans une copie */
	const size_t n = (size_t)largeur * (size_t)hauteur;
	if (regl.theme > THEME_ORIGINE && regl.theme < THEME_NOMBRE)
	{
		if (copie_n != n)
		{
			free(copie);
			copie = malloc(n * sizeof(uint32_t));
			copie_n = copie ? n : 0;
		}
		if (copie)
		{
			couleurs_appliquer(regl.theme, pixels, copie, n);
			pixels = copie;
		}
	}
	if (texture(rendu, &source, &source_l, &source_h, largeur, hauteur, SDL_TEXTUREACCESS_STREAMING,
		SDL_ScaleModeNearest) < 0)
		return;
	SDL_UpdateTexture(source, NULL, pixels, largeur * 4);

	/* la sortie dans le sens de la borne, et son rectangle avant rotation (même centre que d) */
	const int W = tournee() ? d.h : d.w, H = tournee() ? d.w : d.h;
	const SDL_Rect droit = { d.x + (d.w - W) / 2, d.y + (d.h - H) / 2, W, H };
	const int effets = regl.balayage > 0 || regl.masque > 0 || regl.courbure > 0;

	if (!effets)
		poser(rendu, &droit, W, H, regl.rotation, SDL_BLENDMODE_NONE, 255);
	else if (texture(rendu, &cible, &cible_l, &cible_h, W, H, SDL_TEXTUREACCESS_TARGET, SDL_ScaleModeNearest) >= 0)
	{
		SDL_Texture *avant = SDL_GetRenderTarget(rendu);
		const SDL_Rect tout = { 0, 0, W, H };
		SDL_SetRenderTarget(rendu, cible);
		poser(rendu, &tout, W, H, 0.0, SDL_BLENDMODE_NONE, 255);
		if (regl.balayage > 0)
			preparer_balayage(rendu, H, hauteur);
		if (regl.masque > 0)
			preparer_masque(rendu, W);
		/* la lumière que les motifs retirent, rendue par une passe additive de l'image (au plus le double) */
		const float moyenne = (regl.balayage > 0 ? balayage_moyenne : 1.0f) * (regl.masque > 0 ? masque_moyenne : 1.0f);
		if (moyenne < 0.999f)
		{
			float alpha = 1.0f / moyenne - 1.0f;
			if (alpha > 1.0f)
				alpha = 1.0f;
			poser(rendu, &tout, W, H, 0.0, SDL_BLENDMODE_ADD, (Uint8)(alpha * 255.0f + 0.5f));
		}
		if (regl.balayage > 0 && motif_balayage)
			SDL_RenderCopy(rendu, motif_balayage, NULL, &tout);
		if (regl.masque > 0 && motif_masque)
			SDL_RenderCopy(rendu, motif_masque, NULL, &tout);
		SDL_SetRenderTarget(rendu, avant);
		if (regl.courbure > 0)
			poser_bombe(rendu, cible, d);
		else
		{
			SDL_SetTextureBlendMode(cible, SDL_BLENDMODE_NONE);
			SDL_RenderCopyEx(rendu, cible, NULL, &droit, regl.rotation, NULL, SDL_FLIP_NONE);
		}
	}
	duree_ms = (double)(SDL_GetPerformanceCounter() - debut) * 1000.0 / (double)SDL_GetPerformanceFrequency();
}

void presentation_point(double x, double y, int *fx, int *fy)
{
	double s, t;
	borne_vers_montre(dernier_rotation, x / dernier_largeur, y / dernier_hauteur, &s, &t);
	if (regl.courbure > 0)
		bomber(s, t, &s, &t);
	*fx = dernier.x + (int)floor(s * dernier.w + 0.5);
	*fy = dernier.y + (int)floor(t * dernier.h + 0.5);
}

