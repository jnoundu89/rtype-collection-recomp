/*
 * frontal : l'écran large et ses panneaux (voir panneaux.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/panneaux.h"

#include "frontal/ecran.h"
#include "frontal/presentation.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *const CLES[PANNEAU_NOMBRE] = { "aucun", "reflet", "cadre", "infos", "oscilloscope" };

const char *panneaux_cle(int contenu)
{
	return contenu >= 0 && contenu < PANNEAU_NOMBRE ? CLES[contenu] : NULL;
}

int panneaux_contenu(const char *cle)
{
	for (int i = 0; i < PANNEAU_NOMBRE; i++)
		if (!strcmp(cle, CLES[i]))
			return i;
	return -1;
}

int panneaux_actifs(const panneaux_reglages *r)
{
	return (r->gauche > PANNEAU_AUCUN && r->gauche < PANNEAU_NOMBRE)
		|| (r->droite > PANNEAU_AUCUN && r->droite < PANNEAU_NOMBRE);
}

/* ---- le son de l'oscilloscope ---- */

#define MEMOIRE_SON 8192                 /* une puissance de deux : 146 ms au rythme de la M72 */
static float son[MEMOIRE_SON];
static size_t son_ecrit;                 /* échantillons reçus depuis le départ */

void panneaux_son(const float *echantillons, size_t n)
{
	for (size_t i = 0; i < n; i++)
		son[(son_ecrit + i) & (MEMOIRE_SON - 1)] = echantillons[i];
	son_ecrit += n;
}

/* ---- le reflet : l'image réduite (blocs de 8 × 8), dans le sens où elle est montrée ---- */

#define BLOC 8
static SDL_Renderer *rendu_reflet;
static SDL_Texture *reflet;
static int reflet_l, reflet_h;
static uint32_t *petite, *petite_tournee;
static size_t petite_n;

void panneaux_liberer(void)
{
	if (reflet)
		SDL_DestroyTexture(reflet);
	reflet = NULL;
	reflet_l = reflet_h = 0;
	rendu_reflet = NULL;
	free(petite);
	free(petite_tournee);
	petite = petite_tournee = NULL;
	petite_n = 0;
}

static int preparer_reflet(SDL_Renderer *rendu, const uint32_t *pixels, int largeur, int hauteur)
{
	const int pl = largeur / BLOC, ph = hauteur / BLOC;
	const int rotation = presentation_reglages_courants()->rotation;
	const int tournee = rotation == 90 || rotation == 270;
	const int ml = tournee ? ph : pl, mh = tournee ? pl : ph;
	if (pl <= 0 || ph <= 0)
		return 1;
	if (rendu != rendu_reflet)
	{
		panneaux_liberer();
		rendu_reflet = rendu;
	}
	if (petite_n != (size_t)pl * (size_t)ph)
	{
		free(petite);
		free(petite_tournee);
		petite_n = (size_t)pl * (size_t)ph;
		petite = malloc(petite_n * sizeof(uint32_t));
		petite_tournee = malloc(petite_n * sizeof(uint32_t));
		if (!petite || !petite_tournee)
		{
			petite_n = 0;
			return 1;
		}
	}
	/* la moyenne de chaque bloc */
	for (int by = 0; by < ph; by++)
		for (int bx = 0; bx < pl; bx++)
		{
			uint32_t r = 0, v = 0, b = 0;
			for (int y = 0; y < BLOC; y++)
			{
				const uint32_t *p = pixels + (size_t)(by * BLOC + y) * (size_t)largeur + (size_t)(bx * BLOC);
				for (int x = 0; x < BLOC; x++)
				{
					r += (p[x] >> 16) & 0xFFu;
					v += (p[x] >> 8) & 0xFFu;
					b += p[x] & 0xFFu;
				}
			}
			petite[by * pl + bx] = ((r / (BLOC * BLOC)) << 16) | ((v / (BLOC * BLOC)) << 8) | (b / (BLOC * BLOC));
		}
	/* tournée comme l'image montrée (sens des aiguilles d'une montre) */
	for (int y = 0; y < mh; y++)
		for (int x = 0; x < ml; x++)
		{
			int sx = x, sy = y;
			if (rotation == 90)
				sx = y, sy = ph - 1 - x;
			else if (rotation == 180)
				sx = pl - 1 - x, sy = ph - 1 - y;
			else if (rotation == 270)
				sx = pl - 1 - y, sy = x;
			petite_tournee[y * ml + x] = petite[sy * pl + sx];
		}
	if (!reflet || reflet_l != ml || reflet_h != mh)
	{
		if (reflet)
			SDL_DestroyTexture(reflet);
		reflet = SDL_CreateTexture(rendu, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, ml, mh);
		reflet_l = ml;
		reflet_h = mh;
		if (!reflet)
			return 1;
		SDL_SetTextureScaleMode(reflet, SDL_ScaleModeLinear);
	}
	SDL_UpdateTexture(reflet, NULL, petite_tournee, ml * 4);
	return 0;
}

/* Le bord de l'image prolongé en miroir dans le panneau p, flou (agrandi et lissé) et assombri */
static void dessiner_reflet(SDL_Renderer *rendu, SDL_Rect p, SDL_Rect image, int a_gauche)
{
	if (!reflet)
		return;
	/* la largeur de l'image réduite qui couvre la largeur du panneau, à la même échelle que l'image */
	int colonnes = (int)((int64_t)p.w * reflet_l / (image.w > 0 ? image.w : 1)) + 1;
	if (colonnes > reflet_l)
		colonnes = reflet_l;
	const SDL_Rect source = { a_gauche ? 0 : reflet_l - colonnes, 0, colonnes, reflet_h };
	SDL_SetTextureBlendMode(reflet, SDL_BLENDMODE_NONE);
	SDL_SetTextureColorMod(reflet, 72, 72, 72);
	SDL_RenderCopyEx(rendu, reflet, &source, &p, 0.0, NULL, SDL_FLIP_HORIZONTAL);
	SDL_SetTextureColorMod(reflet, 255, 255, 255);
}

/* ---- le cadre ---- */

static void dessiner_cadre(SDL_Renderer *rendu, SDL_Rect p, int a_gauche)
{
	SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor(rendu, 16, 16, 18, 255);
	SDL_RenderFillRect(rendu, &p);
	/* un biseau le long de l'image : du plus clair contre elle au fond, sur le dixième du panneau */
	const int biseau = p.w / 10 > 2 ? p.w / 10 : 2;
	for (int i = 0; i < biseau; i++)
	{
		const int c = 16 + (biseau - i) * 64 / biseau;
		SDL_SetRenderDrawColor(rendu, (Uint8)c, (Uint8)c, (Uint8)(c + 4), 255);
		const int x = a_gauche ? p.x + p.w - 1 - i : p.x + i;
		SDL_RenderDrawLine(rendu, x, p.y, x, p.y + p.h - 1);
	}
	/* un filet au bord extérieur */
	SDL_SetRenderDrawColor(rendu, 48, 48, 54, 255);
	const int x = a_gauche ? p.x + 2 : p.x + p.w - 3;
	SDL_RenderDrawLine(rendu, x, p.y + 2, x, p.y + p.h - 3);
}

/* ---- les infos ---- */

static const char *const ETIQUETTES[4][2] = {
	{ "Partie", "Game" }, { "Score", "Score" }, { "Vies", "Lives" }, { "Ralenti", "Slowdown" },
};

static void dessiner_infos(SDL_Renderer *rendu, SDL_Rect p, const panneaux_infos *in)
{
	SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor(rendu, 10, 10, 14, 255);
	SDL_RenderFillRect(rendu, &p);
	if (!in)
		return;
	const int langue = in->langue ? 1 : 0;
	char valeurs[4][64];
	int montrees[4] = { 0, 0, 0, 0 };
	if (in->lieu && in->lieu[0])
	{
		snprintf(valeurs[0], sizeof(valeurs[0]), "%s", in->lieu);
		montrees[0] = 1;
	}
	if (in->score >= 0)
	{
		snprintf(valeurs[1], sizeof(valeurs[1]), "%ld", in->score);
		montrees[1] = 1;
	}
	if (in->vies >= 0)
	{
		snprintf(valeurs[2], sizeof(valeurs[2]), "%d", in->vies);
		montrees[2] = 1;
	}
	if (in->ralentissement >= 0)
	{
		snprintf(valeurs[3], sizeof(valeurs[3]), "%s", in->ralentissement ? (langue ? "yes" : "oui")
			: (langue ? "no" : "non"));
		montrees[3] = 1;
	}
	/* la police lisse du menu moderne, à la plus grande taille où chaque ligne tient dans le panneau */
	static const int TAILLES[] = { 32, 28, 24, 20, 18, 16, 14, 12 };
	int taille = 12;
	for (size_t t = 0; t < sizeof(TAILLES) / sizeof(TAILLES[0]); t++)
	{
		int tient = TAILLES[t] * 6 <= p.w * 2;           /* pas plus grand qu'un tiers du panneau */
		for (int i = 0; i < 4 && tient; i++)
			if (montrees[i] && (ecran_texte_lisse_largeur(valeurs[i], TAILLES[t], 1) > p.w - p.w / 6
				|| ecran_texte_lisse_largeur(ETIQUETTES[i][langue], TAILLES[t], 0) > p.w - p.w / 6))
				tient = 0;
		if (tient)
		{
			taille = TAILLES[t];
			break;
		}
	}
	const int interligne = ecran_lisse_interligne(taille);
	const int marge = p.w / 12;
	int y = p.y + p.h / 8;
	for (int i = 0; i < 4; i++)
		if (montrees[i])
		{
			ecran_texte_lisse(p.x + marge, y, taille, 0, 0x8090A0u, ETIQUETTES[i][langue]);
			y += interligne;
			ecran_texte_lisse(p.x + marge, y, taille, 1, i == 3 && in->ralentissement > 0 ? 0xFF6040u : 0xFFE040u,
				valeurs[i]);
			y += interligne * 3 / 2;
		}
}

/* ---- l'oscilloscope : le temps descend, l'amplitude va de gauche à droite ---- */

static void dessiner_oscilloscope(SDL_Renderer *rendu, SDL_Rect p)
{
	static SDL_Point trace[4096];
	SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor(rendu, 4, 10, 6, 255);
	SDL_RenderFillRect(rendu, &p);
	SDL_SetRenderDrawColor(rendu, 20, 50, 28, 255);
	SDL_RenderDrawLine(rendu, p.x + p.w / 2, p.y, p.x + p.w / 2, p.y + p.h - 1);
	const int n = p.h < MEMOIRE_SON / 4 ? p.h : MEMOIRE_SON / 4;   /* lignes ; le calage remonte de n au plus */
	if (n < 2 || son_ecrit < (size_t)(4 * n))
		return;
	/* deux échantillons par ligne du panneau, moyennés (la trace en est plus lisible) ; le départ calé sur un passage
	 * par zéro en montant, pour une trace stable */
	size_t debut = son_ecrit - (size_t)(2 * n);
	for (size_t recul = 0; recul < (size_t)n && debut > 1; recul++, debut--)
		if (son[(debut - 1) & (MEMOIRE_SON - 1)] < 0.0f && son[debut & (MEMOIRE_SON - 1)] >= 0.0f)
			break;
	/* un gain automatique : la crête de la fenêtre montrée occupe les neuf dixièmes de la demi-largeur (au plus × 8) */
	static float gain = 0.0f;
	float crete = 0.0f;
	for (int i = 0; i < 2 * n; i++)
	{
		const float x = son[(debut + (size_t)i) & (MEMOIRE_SON - 1)];
		if (x > crete)
			crete = x;
		else if (-x > crete)
			crete = -x;
	}
	const float voulu = crete > 0.9f / 8.0f ? 0.9f / crete : 8.0f;
	if (gain <= 0.0f)
		gain = voulu;
	gain += (voulu - gain) * (voulu < gain ? 0.5f : 0.05f);      /* baisse vite, remonte doucement */
	const float demi = (float)(p.w / 2 - 2);
	for (int i = 0; i < n; i++)
	{
		float a = (son[(debut + 2 * (size_t)i) & (MEMOIRE_SON - 1)] + son[(debut + 2 * (size_t)i + 1) & (MEMOIRE_SON - 1)])
			* 0.5f * gain;
		if (a > 1.0f)
			a = 1.0f;
		else if (a < -1.0f)
			a = -1.0f;
		trace[i].x = p.x + p.w / 2 + (int)(a * demi);
		trace[i].y = p.y + i;
	}
	SDL_SetRenderDrawColor(rendu, 64, 255, 112, 255);
	SDL_RenderDrawLines(rendu, trace, n);
}

/* ---- le tout ---- */

static void dessiner_cote(SDL_Renderer *rendu, int contenu, SDL_Rect p, SDL_Rect image, int a_gauche,
	const panneaux_infos *infos)
{
	if (p.w <= 0 || p.h <= 0)
		return;
	switch (contenu)
	{
	case PANNEAU_REFLET: dessiner_reflet(rendu, p, image, a_gauche); break;
	case PANNEAU_CADRE: dessiner_cadre(rendu, p, a_gauche); break;
	case PANNEAU_INFOS: dessiner_infos(rendu, p, infos); break;
	case PANNEAU_OSCILLOSCOPE: dessiner_oscilloscope(rendu, p); break;
	default: break;
	}
}

void panneaux_dessiner(SDL_Renderer *rendu, const panneaux_reglages *r, SDL_Rect image, const uint32_t *pixels,
	int largeur, int hauteur, const panneaux_infos *infos)
{
	if (!panneaux_actifs(r))
		return;
	int sortie_l = 0, sortie_h = 0;
	SDL_GetRendererOutputSize(rendu, &sortie_l, &sortie_h);
	if ((r->gauche == PANNEAU_REFLET || r->droite == PANNEAU_REFLET) && pixels)
		preparer_reflet(rendu, pixels, largeur, hauteur);
	const SDL_Rect gauche = { 0, 0, image.x, sortie_h };
	const SDL_Rect droite = { image.x + image.w, 0, sortie_l - image.x - image.w, sortie_h };
	dessiner_cote(rendu, r->gauche, gauche, image, 1, infos);
	dessiner_cote(rendu, r->droite, droite, image, 0, infos);
}
