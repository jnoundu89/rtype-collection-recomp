/*
 * frontal : la fenêtre et la mise à l'échelle (voir ecran.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/ecran.h"

#include "frontal/cadence.h"

#include "frontal/police.h"
#include "frontal/police_lisse.h"
#include "frontal/presentation.h"
#include "frontal/textes.h"

#include <stdlib.h>
#include <string.h>

static SDL_Window *fenetre;
static SDL_Renderer *rendu;
static SDL_Texture *texture, *grande;
static int largeur_texture, hauteur_texture, facteur_grande;
static int echelle_courante, lissage, plein;
static double cadence_jeu;               /* les images par seconde du jeu ouvert (ecran_choisir_mode) */
static int mode_propre;                  /* le plein écran a son propre mode d'écran, pas celui du bureau */
static SDL_Rect dernier;
static int largeur_image = 1, hauteur_image = 1;
static const uint32_t *derniers_pixels;  /* la dernière image dessinée (pour les panneaux) */
static int presentee;                    /* 1 : la dernière image est passée par la présentation (lot F4) */

int ecran_ouvrir(const frontal_reglages *r, const char *titre, int affichage)
{
	Uint32 drapeaux = SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI;
	echelle_courante = r->echelle;
	lissage = r->lissage;
	plein = r->plein_ecran;
	if (plein)
		drapeaux |= SDL_WINDOW_FULLSCREEN_DESKTOP;
	const int position = affichage >= 0 ? (int)SDL_WINDOWPOS_CENTERED_DISPLAY(affichage) : (int)SDL_WINDOWPOS_CENTERED;
	fenetre = SDL_CreateWindow(titre, position, position, r->fenetre_largeur, r->fenetre_hauteur, drapeaux);
	if (!fenetre)
	{
		SDL_Log(TX("fenêtre : %s", "window: %s"), SDL_GetError());
		return 1;
	}
	rendu = SDL_CreateRenderer(fenetre, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_TARGETTEXTURE
		| (r->synchro_ecran ? SDL_RENDERER_PRESENTVSYNC : 0));
	if (!rendu)
		rendu = SDL_CreateRenderer(fenetre, -1, r->synchro_ecran ? SDL_RENDERER_PRESENTVSYNC : 0);
	if (!rendu)
	{
		SDL_Log(TX("rendu : %s", "renderer: %s"), SDL_GetError());
		return 1;
	}
	SDL_RendererInfo info;
	if (SDL_GetRendererInfo(rendu, &info) == 0)
		SDL_Log("rendu SDL : %s%s ; écran à %d Hz", info.name, (info.flags & SDL_RENDERER_PRESENTVSYNC)
			? ", synchro écran" : "", ecran_frequence());
	SDL_ShowCursor(plein ? SDL_DISABLE : SDL_ENABLE);
	return 0;
}

static SDL_Rect rectangle(int sortie_l, int sortie_h, int largeur, int hauteur, int aspect_l, int aspect_h)
{
	SDL_Rect d = { 0, 0, sortie_l, sortie_h };
	if (echelle_courante == ECHELLE_FIDELE)
	{
		if ((int64_t)sortie_l * aspect_h > (int64_t)sortie_h * aspect_l)
			d.w = (int)((int64_t)sortie_h * aspect_l / aspect_h), d.h = sortie_h;
		else
			d.w = sortie_l, d.h = (int)((int64_t)sortie_l * aspect_h / aspect_l);
	}
	else if (echelle_courante == ECHELLE_ENTIERE)
	{
		const int k = sortie_l / largeur < sortie_h / hauteur ? sortie_l / largeur : sortie_h / hauteur;
		if (k >= 1)
			d.w = largeur * k, d.h = hauteur * k;
		else if ((int64_t)sortie_l * hauteur > (int64_t)sortie_h * largeur)
			d.w = sortie_h * largeur / hauteur, d.h = sortie_h;
		else
			d.w = sortie_l, d.h = sortie_l * hauteur / largeur;
	}
	d.x = (sortie_l - d.w) / 2;
	d.y = (sortie_h - d.h) / 2;
	return d;
}

static void preparer_textures(int largeur, int hauteur, int facteur)
{
	if (!texture || largeur != largeur_texture || hauteur != hauteur_texture)
	{
		if (texture)
			SDL_DestroyTexture(texture);
		texture = SDL_CreateTexture(rendu, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, largeur, hauteur);
		SDL_SetTextureScaleMode(texture, SDL_ScaleModeNearest);
		largeur_texture = largeur;
		hauteur_texture = hauteur;
		facteur_grande = 0;
	}
	if (facteur > 1 && (!grande || facteur != facteur_grande))
	{
		if (grande)
			SDL_DestroyTexture(grande);
		grande = SDL_CreateTexture(rendu, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_TARGET, largeur * facteur,
			hauteur * facteur);
		if (grande)
			SDL_SetTextureScaleMode(grande, SDL_ScaleModeLinear);
		facteur_grande = facteur;
	}
}

void ecran_dessiner(const uint32_t *pixels, int largeur, int hauteur, int aspect_l, int aspect_h)
{
	int sortie_l = 0, sortie_h = 0;
	SDL_GetRendererOutputSize(rendu, &sortie_l, &sortie_h);
	largeur_image = largeur;
	hauteur_image = hauteur;
	derniers_pixels = pixels;
	presentee = presentation_active();
	if (presentee)
	{
		/* (lot F4) la présentation : le rectangle sur les dimensions montrées, tournées s'il le faut */
		int l = largeur, h = hauteur, al = aspect_l, ah = aspect_h;
		presentation_dimensions(largeur, hauteur, aspect_l, aspect_h, &l, &h, &al, &ah);
		dernier = rectangle(sortie_l, sortie_h, l, h, al, ah);
		SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
		SDL_RenderClear(rendu);
		presentation_dessiner(rendu, pixels, largeur, hauteur, dernier);
		return;
	}
	const SDL_Rect d = rectangle(sortie_l, sortie_h, largeur, hauteur, aspect_l, aspect_h);
	dernier = d;
	int facteur = 0;
	if (lissage && (d.w % largeur || d.h % hauteur))
	{
		const int fx = (d.w + largeur - 1) / largeur, fy = (d.h + hauteur - 1) / hauteur;
		facteur = fx > fy ? fx : fy;
		if (facteur > 8)
			facteur = 8;
	}
	preparer_textures(largeur, hauteur, facteur);
	SDL_UpdateTexture(texture, NULL, pixels, largeur * 4);
	if (facteur > 1 && grande)
	{
		SDL_SetRenderTarget(rendu, grande);
		SDL_RenderCopy(rendu, texture, NULL, NULL);
		SDL_SetRenderTarget(rendu, NULL);
		SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
		SDL_RenderClear(rendu);
		SDL_RenderCopy(rendu, grande, NULL, &d);
	}
	else
	{
		SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
		SDL_RenderClear(rendu);
		SDL_RenderCopy(rendu, texture, NULL, &d);
	}
}

SDL_Rect ecran_rectangle_pour(int largeur, int hauteur, int aspect_l, int aspect_h)
{
	int sortie_l = 0, sortie_h = 0;
	SDL_GetRendererOutputSize(rendu, &sortie_l, &sortie_h);
	return rectangle(sortie_l, sortie_h, largeur, hauteur, aspect_l, aspect_h);
}

SDL_Rect ecran_rectangle_image(void)
{
	return dernier;
}

void ecran_cotes(const panneaux_reglages *r, const panneaux_infos *infos)
{
	if (derniers_pixels && panneaux_actifs(r))
		panneaux_dessiner(rendu, r, dernier, derniers_pixels, largeur_image, hauteur_image, infos);
}

/* ---- dessin à la résolution de la fenêtre ---- */

#define MAX_POINTS 16384
static SDL_Rect points[MAX_POINTS];

static int points_texte(const char *texte, int x, int y, int k, int *n)
{
	int colonne = 0;
	while (*texte)
	{
		const uint8_t *g = police_glyphe(police_suivant(&texte));
		for (int ligne = 0; g && ligne < POLICE_HAUTEUR; ligne++)
			for (int b = 0; b < POLICE_LARGEUR; b++)
				if ((g[ligne] >> (POLICE_LARGEUR - 1 - b)) & 1u)
				{
					if (*n >= MAX_POINTS)
						return colonne * k;
					SDL_Rect *p = &points[(*n)++];
					p->x = x + (colonne + b) * k;
					p->y = y + ligne * k;
					p->w = k;
					p->h = k;
				}
		colonne += POLICE_AVANCE;
	}
	return colonne * k;
}

int ecran_texte_largeur(const char *texte, int k)
{
	int n = 0;
	while (*texte)
	{
		police_suivant(&texte);
		n++;
	}
	return n * POLICE_AVANCE * k;
}

int ecran_texte(int x, int y, int k, uint32_t rgb, const char *texte)
{
	int n = 0;
	const int largeur = points_texte(texte, x, y, k, &n);
	SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor(rendu, (Uint8)(rgb >> 16), (Uint8)(rgb >> 8), (Uint8)rgb, 255);
	SDL_RenderFillRects(rendu, points, n);
	return largeur;
}

void ecran_panneau(SDL_Rect r, uint32_t argb)
{
	SDL_SetRenderDrawBlendMode(rendu, (argb >> 24) == 0xFF ? SDL_BLENDMODE_NONE : SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(rendu, (Uint8)(argb >> 16), (Uint8)(argb >> 8), (Uint8)argb, (Uint8)(argb >> 24));
	SDL_RenderFillRect(rendu, &r);
	SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
}

void ecran_cadre(SDL_Rect r, uint32_t rgb, int epaisseur)
{
	SDL_SetRenderDrawColor(rendu, (Uint8)(rgb >> 16), (Uint8)(rgb >> 8), (Uint8)rgb, 255);
	for (int e = 0; e < epaisseur; e++)
	{
		const SDL_Rect c = { r.x + e, r.y + e, r.w - 2 * e, r.h - 2 * e };
		if (c.w > 0 && c.h > 0)
			SDL_RenderDrawRect(rendu, &c);
	}
}

/* ---- la police lisse (Atkinson Hyperlegible, rendue en images à la construction) ---- */

#define MAX_PLANCHES 32
static SDL_Texture *planches[MAX_PLANCHES];

/* La planche de la graisse voulue dont la taille est la plus grande sans dépasser 'taille' (ou la plus petite) */
static int choisir_police(int taille, int gras)
{
	int choix = -1;
	for (int i = 0; i < FRONTAL_N_POLICES_LISSES && i < MAX_PLANCHES; i++)
	{
		const frontal_police_lisse *p = &FRONTAL_POLICES_LISSES[i];
		if (p->gras != gras)
			continue;
		if (choix < 0 || (p->taille <= taille && p->taille > FRONTAL_POLICES_LISSES[choix].taille)
			|| (FRONTAL_POLICES_LISSES[choix].taille > taille && p->taille < FRONTAL_POLICES_LISSES[choix].taille))
			choix = i;
	}
	return choix;
}

static SDL_Texture *planche(int i)
{
	if (planches[i])
		return planches[i];
	const frontal_police_lisse *p = &FRONTAL_POLICES_LISSES[i];
	SDL_Surface *s = SDL_CreateRGBSurfaceWithFormat(0, p->largeur, p->hauteur, 32, SDL_PIXELFORMAT_RGBA32);
	if (!s)
		return NULL;
	for (int y = 0; y < p->hauteur; y++)
	{
		uint8_t *ligne = (uint8_t *)s->pixels + y * s->pitch;
		for (int x = 0; x < p->largeur; x++)
		{
			ligne[4 * x] = ligne[4 * x + 1] = ligne[4 * x + 2] = 255;
			ligne[4 * x + 3] = p->alpha[y * p->largeur + x];
		}
	}
	planches[i] = SDL_CreateTextureFromSurface(rendu, s);
	SDL_FreeSurface(s);
	if (planches[i])
	{
		SDL_SetTextureBlendMode(planches[i], SDL_BLENDMODE_BLEND);
		SDL_SetTextureScaleMode(planches[i], SDL_ScaleModeNearest);
	}
	return planches[i];
}

static const frontal_glyphe_lisse *glyphe_lisse(const frontal_police_lisse *p, uint32_t code)
{
	/* les signes sont rangés dans l'ordre de police_atlas.py : l'ASCII de 32 à 126, puis les autres */
	if (code >= 32 && code < 127)
		return &p->glyphes[code - 32];
	for (int i = 95; i < p->n; i++)
		if (p->glyphes[i].code == code)
			return &p->glyphes[i];
	return &p->glyphes['?' - 32];
}

int ecran_texte_lisse_largeur(const char *texte, int taille, int gras)
{
	const int i = choisir_police(taille, gras);
	int l = 0;
	if (i < 0)
		return ecran_texte_largeur(texte, taille / 8 > 0 ? taille / 8 : 1);
	while (*texte)
		l += glyphe_lisse(&FRONTAL_POLICES_LISSES[i], police_suivant(&texte))->avance;
	return l;
}

int ecran_lisse_interligne(int taille)
{
	const int i = choisir_police(taille, 0);
	if (i < 0)
		return taille;
	return FRONTAL_POLICES_LISSES[i].ascendante + FRONTAL_POLICES_LISSES[i].descendante;
}

int ecran_texte_lisse(int x, int y, int taille, int gras, uint32_t rgb, const char *texte)
{
	const int i = choisir_police(taille, gras);
	if (i < 0)
		return ecran_texte(x, y, taille / 8 > 0 ? taille / 8 : 1, rgb, texte);
	const frontal_police_lisse *p = &FRONTAL_POLICES_LISSES[i];
	SDL_Texture *t = planche(i);
	if (!t)
		return 0;
	SDL_SetTextureColorMod(t, (Uint8)(rgb >> 16), (Uint8)(rgb >> 8), (Uint8)rgb);
	int cx = x;
	while (*texte)
	{
		const frontal_glyphe_lisse *g = glyphe_lisse(p, police_suivant(&texte));
		if (g->largeur > 0 && g->hauteur > 0)
		{
			const SDL_Rect source = { g->x, g->y, g->largeur, g->hauteur };
			const SDL_Rect cible = { cx + g->decalage_x, y + g->decalage_y, g->largeur, g->hauteur };
			SDL_RenderCopy(rendu, t, &source, &cible);
		}
		cx += g->avance;
	}
	return cx - x;
}

/* Un point de l'image de la borne, dans la fenêtre : par la présentation quand elle a dessiné (rotation et courbure
 * comprises), sinon par la seule échelle */
static void vers(int x, int y, int *fx, int *fy)
{
	if (presentee)
	{
		presentation_point(x, y, fx, fy);
		return;
	}
	*fx = dernier.x + (int)((int64_t)x * dernier.w / largeur_image);
	*fy = dernier.y + (int)((int64_t)y * dernier.h / hauteur_image);
}

void ecran_surcouche(const frontal_surcouche *s)
{
	const int k = dernier.h >= 720 ? dernier.h / 360 : 1;
	const int epaisseur = k > 1 ? k / 2 : 1;
	for (int i = 0; i < s->n_boites; i++)
	{
		const frontal_boite *b = &s->boites[i];
		/* (une boîte tournée reste un rectangle : ses deux coins, rangés) */
		int ax, ay, bx, by;
		vers(b->x1, b->y1, &ax, &ay);
		vers(b->x2, b->y2, &bx, &by);
		const SDL_Rect r = { ax < bx ? ax : bx, ay < by ? ay : by, (ax < bx ? bx - ax : ax - bx) + 1,
			(ay < by ? by - ay : ay - by) + 1 };
		if (b->pleine)
			ecran_panneau(r, 0xFF000000u | b->couleur);
		else
			ecran_cadre(r, b->couleur, epaisseur);
	}
	for (int i = 0; i < s->n_points; i++)
	{
		int x, y;
		vers(s->points[i].x, s->points[i].y, &x, &y);
		ecran_panneau((SDL_Rect){ x, y, 2 * k, 2 * k }, 0xC0000000u | s->points[i].couleur);
	}
	int ligne_tableau = 0;
	for (int i = 0; i < s->n_textes; i++)
	{
		const frontal_texte *t = &s->textes[i];
		int x, y;
		if (t->tableau == 1)
		{
			x = dernier.x + 2 * k;
			y = dernier.y + 2 * k + ligne_tableau * POLICE_INTERLIGNE * k;
			ligne_tableau++;
			const SDL_Rect fond = { x - k, y - k, ecran_texte_largeur(t->texte, k) + 2 * k, POLICE_INTERLIGNE * k };
			ecran_panneau(fond, 0xA0000000u);
		}
		else
			vers(t->x, t->y, &x, &y);
		if (t->tableau == 2)
			ecran_panneau((SDL_Rect){ x - 2 * k, y - k, ecran_texte_largeur(t->texte, k) + 4 * k, POLICE_INTERLIGNE * k }, 0xB0000000u);
		ecran_texte(x, y, k, t->couleur, t->texte);
	}
}

/* ---- fenêtre ---- */

void ecran_presenter(void)
{
	SDL_RenderPresent(rendu);
}

void ecran_plein_ecran(int oui)
{
	plein = oui;
	SDL_SetWindowFullscreen(fenetre, oui ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
	mode_propre = 0;
	SDL_ShowCursor(oui ? SDL_DISABLE : SDL_ENABLE);
	ecran_choisir_mode(cadence_jeu);
}

/* Le bureau laisse-t-il un jeu changer le mode de l'écran ? Windows, et une session X11. Sous Wayland, XWayland ne fait que
 * semblant (l'image est mise à l'échelle, la fréquence ne change pas) ; sous gamescope, c'est cadence.c qui demande. */
static int modes_reels(void)
{
#ifdef _WIN32
	return 1;
#else
	const char *pilote = SDL_GetCurrentVideoDriver(), *session = getenv("XDG_SESSION_TYPE");
	const char *wayland = getenv("WAYLAND_DISPLAY"), *gamescope = getenv("GAMESCOPE_WAYLAND_DISPLAY");
	return pilote && !strcmp(pilote, "x11") && !(session && !strcmp(session, "wayland")) && !(wayland && wayland[0])
		&& !(gamescope && gamescope[0]);
#endif
}

void ecran_choisir_mode(double jeu)
{
	SDL_DisplayMode bureau, m, choisi;
	int frequences[128], n = 0;
	cadence_jeu = jeu;
	if (!fenetre || !plein || jeu <= 0 || !modes_reels())
		return;
	int ecran = SDL_GetWindowDisplayIndex(fenetre);
	if (ecran < 0)
		ecran = 0;
	if (SDL_GetDesktopDisplayMode(ecran, &bureau) != 0)
		return;
	/* le mode du bureau, s'il convient : rien à changer (l'écran ne passe pas par le noir) */
	int voulue = 0;
	if (!cadence_balayages(bureau.refresh_rate, jeu))
	{
		const int modes = SDL_GetNumDisplayModes(ecran);
		for (int i = 0; i < modes && n < 128; i++)
			if (SDL_GetDisplayMode(ecran, i, &m) == 0 && m.w == bureau.w && m.h == bureau.h)
				frequences[n++] = m.refresh_rate;
		voulue = cadence_meilleure(frequences, n, jeu);
	}
	if (!voulue)
	{
		if (mode_propre)
			SDL_SetWindowFullscreen(fenetre, SDL_WINDOW_FULLSCREEN_DESKTOP);
		mode_propre = 0;
		return;
	}
	m = bureau;
	m.refresh_rate = voulue;
	if (!SDL_GetClosestDisplayMode(ecran, &m, &choisi) || choisi.w != bureau.w || choisi.h != bureau.h
		|| !cadence_balayages(choisi.refresh_rate, jeu) || SDL_SetWindowDisplayMode(fenetre, &choisi) != 0
		|| SDL_SetWindowFullscreen(fenetre, SDL_WINDOW_FULLSCREEN) != 0)
	{
		SDL_Log("écran : mode à %d Hz refusé (%s), celui du bureau reste", voulue, SDL_GetError());
		SDL_SetWindowFullscreen(fenetre, SDL_WINDOW_FULLSCREEN_DESKTOP);
		mode_propre = 0;
		return;
	}
	mode_propre = 1;
	SDL_Log("écran : %d x %d à %d Hz pour un jeu à %.2f images par seconde (bureau : %d Hz)", choisi.w, choisi.h,
		choisi.refresh_rate, jeu, bureau.refresh_rate);
}

int ecran_est_plein(void)
{
	return plein;
}

void ecran_echelle(int echelle)
{
	echelle_courante = echelle;
}

void ecran_lissage(int oui)
{
	lissage = oui;
}

void ecran_synchro(int oui)
{
	SDL_RenderSetVSync(rendu, oui);
}

int ecran_frequence(void)
{
	SDL_DisplayMode mode;
	const int indice = fenetre ? SDL_GetWindowDisplayIndex(fenetre) : 0;
	if (SDL_GetCurrentDisplayMode(indice < 0 ? 0 : indice, &mode) != 0)
		return 0;
	return mode.refresh_rate;
}

void ecran_taille(int *largeur, int *hauteur)
{
	SDL_GetRendererOutputSize(rendu, largeur, hauteur);
}

int ecran_capture(const char *chemin)
{
	int l = 0, h = 0;
	SDL_GetRendererOutputSize(rendu, &l, &h);
	SDL_Surface *s = SDL_CreateRGBSurfaceWithFormat(0, l, h, 32, SDL_PIXELFORMAT_RGB888);
	if (!s)
		return 1;
	int r = SDL_RenderReadPixels(rendu, NULL, SDL_PIXELFORMAT_RGB888, s->pixels, s->pitch);
	if (r == 0)
		r = SDL_SaveBMP(s, chemin);
	SDL_FreeSurface(s);
	return r != 0;
}

static void liberer_refonte(void);

void ecran_fermer(void)
{
	liberer_refonte();
	presentation_liberer();
	panneaux_liberer();
	for (int i = 0; i < MAX_PLANCHES; i++)
		if (planches[i])
		{
			SDL_DestroyTexture(planches[i]);
			planches[i] = NULL;
		}
	if (grande)
		SDL_DestroyTexture(grande);
	if (texture)
		SDL_DestroyTexture(texture);
	if (rendu)
		SDL_DestroyRenderer(rendu);
	if (fenetre)
		SDL_DestroyWindow(fenetre);
	grande = texture = NULL;
	rendu = NULL;
	fenetre = NULL;
}

/* ---- (refonte du menu) des images, la police de la borne, des dégradés ---- */

#define FENTES 32
static SDL_Texture *fentes[FENTES];
static int fentes_l[FENTES], fentes_h[FENTES];

void ecran_charger(int fente, const uint32_t *pixels, int l, int h, int lisse)
{
	if (fente < 0 || fente >= FENTES || !pixels || l <= 0 || h <= 0)
		return;
	if (!fentes[fente] || fentes_l[fente] != l || fentes_h[fente] != h)
	{
		if (fentes[fente])
			SDL_DestroyTexture(fentes[fente]);
		fentes[fente] = SDL_CreateTexture(rendu, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, l, h);
		fentes_l[fente] = l;
		fentes_h[fente] = h;
		if (!fentes[fente])
			return;
		SDL_SetTextureBlendMode(fentes[fente], SDL_BLENDMODE_BLEND);
	}
	SDL_UpdateTexture(fentes[fente], NULL, pixels, l * 4);
	SDL_SetTextureScaleMode(fentes[fente], lisse ? SDL_ScaleModeLinear : SDL_ScaleModeNearest);
	SDL_SetTextureColorMod(fentes[fente], 255, 255, 255);
}

void ecran_image(int fente, SDL_Rect d, const SDL_Rect *source, const uint32_t *pixels, int l, int h, int lisse,
	int lum)
{
	ecran_charger(fente, pixels, l, h, lisse);
	if (fente < 0 || fente >= FENTES || !fentes[fente] || !pixels)
		return;
	lum = lum < 0 ? 0 : lum > 255 ? 255 : lum;
	SDL_SetTextureColorMod(fentes[fente], (Uint8)lum, (Uint8)lum, (Uint8)lum);
	SDL_RenderCopy(rendu, fentes[fente], source, &d);
}

/* L'atlas de la police de la borne : deux rangées de glyphes blancs, le trait puis l'ombre */
static SDL_Texture *atlas_borne;
static const frontal_police *police_atlas;

/* (la collection) Une autre borne : sa police est à la même adresse (la machine commune de la famille), avec d'autres
 * dessins */
void ecran_oublier_police(void)
{
	if (atlas_borne)
		SDL_DestroyTexture(atlas_borne);
	atlas_borne = NULL;
	police_atlas = NULL;
}

static int preparer_atlas(const frontal_police *p)
{
	if (atlas_borne && police_atlas == p)
		return 0;
	if (atlas_borne)
		SDL_DestroyTexture(atlas_borne);
	atlas_borne = NULL;
	police_atlas = p;
	const int l = p->nombre * p->largeur, h = 2 * p->hauteur;
	SDL_Surface *s = SDL_CreateRGBSurfaceWithFormat(0, l, h, 32, SDL_PIXELFORMAT_RGBA32);
	if (!s)
		return -1;
	/* le trait et l'ombre : par la couleur des stylos que la machine donne (clair : le trait, sombre : l'ombre ; R-Type
	 * a son trait au stylo 2 et son ombre au 3, R-Type II au 1 et au 4) ; un stylo sans couleur suit la règle
	 * d'avant (trait 2 et au-delà de 3, ombre 3) */
	int lum[16], lum_max = 0;
	for (int c = 0; c < 16; c++)
	{
		const uint32_t k = p->couleurs[c];
		lum[c] = (int)((k >> 16 & 255) * 3 + (k >> 8 & 255) * 6 + (k & 255)) / 10;
		if (c && k && lum[c] > lum_max)
			lum_max = lum[c];
	}
	for (int g = 0; g < p->nombre; g++)
		for (int j = 0; j < p->hauteur; j++)
			for (int i = 0; i < p->largeur; i++)
			{
				const uint8_t v = p->points[(size_t)g * (size_t)(p->largeur * p->hauteur) + (size_t)(j * p->largeur + i)];
				const int colore = v && v < 16 && p->couleurs[v];
				const int trait = colore ? 2 * lum[v] >= lum_max : (v == 2 || v > 3);
				const int ombre = colore ? !trait : v == 3;
				for (int rang = 0; rang < 2; rang++)
				{
					uint8_t *q = (uint8_t *)s->pixels + (rang * p->hauteur + j) * s->pitch + (g * p->largeur + i) * 4;
					const int allume = rang == 0 ? trait : ombre;
					q[0] = q[1] = q[2] = 255;
					q[3] = allume ? 255 : 0;
				}
			}
	atlas_borne = SDL_CreateTextureFromSurface(rendu, s);
	SDL_FreeSurface(s);
	if (!atlas_borne)
		return -1;
	SDL_SetTextureBlendMode(atlas_borne, SDL_BLENDMODE_BLEND);
	SDL_SetTextureScaleMode(atlas_borne, SDL_ScaleModeNearest);
	return 0;
}

/* Un caractère pour la police de la borne : sans accents, en capitales si elle n'a qu'elles */
static uint32_t replier_borne(uint32_t c, int majuscules)
{
	switch (c)
	{
	case 0xE0: case 0xE2: case 0xE4: c = 'a'; break;
	case 0xC0: case 0xC2: case 0xC4: c = 'A'; break;
	case 0xE9: case 0xE8: case 0xEA: case 0xEB: c = 'e'; break;
	case 0xC9: case 0xC8: case 0xCA: case 0xCB: c = 'E'; break;
	case 0xEE: case 0xEF: c = 'i'; break;
	case 0xCE: case 0xCF: c = 'I'; break;
	case 0xF4: case 0xF6: c = 'o'; break;
	case 0xD4: case 0xD6: c = 'O'; break;
	case 0xF9: case 0xFB: case 0xFC: c = 'u'; break;
	case 0xD9: case 0xDB: case 0xDC: c = 'U'; break;
	case 0xE7: c = 'c'; break;
	case 0xC7: c = 'C'; break;
	case 0x2019: c = '\''; break;
	case 0x2026: c = '.'; break;
	case 0x2039: c = '<'; break;
	case 0x203A: c = '>'; break;
	default: break;
	}
	if (majuscules && c >= 'a' && c <= 'z')
		c -= 32;
	return c;
}

/* Les accents, dessinés par nous au-dessus des lettres de la borne (elle n'en a pas) : des points de la grille des lettres,
 * (colonne, rangée) ; une rangée négative est au-dessus */
static void accent(uint32_t c, int x, int y, int k, uint32_t rgb)
{
	static const signed char AIGU[] = { 4, -3, 5, -3, 3, -2, 4, -2, 127 }, GRAVE[] = { 1, -3, 2, -3, 2, -2, 3, -2, 127 },
		CIRCONFLEXE[] = { 3, -3, 2, -2, 4, -2, 127 }, TREMA[] = { 1, -2, 2, -2, 4, -2, 5, -2, 127 },
		CEDILLE[] = { 3, 8, 4, 8, 4, 9, 3, 9, 127 };
	const signed char *p = NULL;
	switch (c)
	{
	case 0xE9: case 0xC9: p = AIGU; break;
	case 0xE8: case 0xC8: case 0xE0: case 0xC0: case 0xF9: case 0xD9: p = GRAVE; break;
	case 0xEA: case 0xCA: case 0xE2: case 0xC2: case 0xEE: case 0xCE: case 0xF4: case 0xD4: case 0xFB: case 0xDB:
		p = CIRCONFLEXE; break;
	case 0xEB: case 0xCB: case 0xE4: case 0xC4: case 0xEF: case 0xCF: case 0xF6: case 0xD6: case 0xFC: case 0xDC:
		p = TREMA; break;
	case 0xE7: case 0xC7: p = CEDILLE; break;
	default: return;
	}
	SDL_SetRenderDrawColor(rendu, (Uint8)(rgb >> 16), (Uint8)(rgb >> 8), (Uint8)rgb, 255);
	for (; *p != 127; p += 2)
	{
		const SDL_Rect q = { x + p[0] * k, y + p[1] * k, k, k };
		SDL_RenderFillRect(rendu, &q);
	}
}

int ecran_texte_borne(int x, int y, int k, uint32_t trait, uint32_t ombre, const frontal_police *p, const char *texte)
{
	if (!p || preparer_atlas(p) != 0)
		return ecran_texte(x, y, k, trait, texte);
	int cx = x;
	while (*texte)
	{
		const uint32_t lu = police_suivant(&texte), c = replier_borne(lu, p->majuscules_seulement);
		/* (une borne sans deux-points : deux points, l'un au-dessus de l'autre) */
		const int deux = c == ':' && p->glyphe[':'] < 0 && p->glyphe['.'] >= 0, g = deux ? p->glyphe['.'] : c < 128 ? p->glyphe[c] : -1;
		if (g >= 0 && g < p->nombre)
		{
			for (int rang = 2 * deux + 1; rang >= 0; rang--)
			{
				const uint32_t t = rang & 1 ? ombre : trait;
				const SDL_Rect s = { g * p->largeur, (rang & 1) * p->hauteur, p->largeur, p->hauteur };
				const SDL_Rect d = { cx, y - (rang > 1 ? p->hauteur / 2 * k : 0), p->largeur * k, p->hauteur * k };
				SDL_SetTextureColorMod(atlas_borne, (Uint8)(t >> 16), (Uint8)(t >> 8), (Uint8)t);
				SDL_RenderCopy(rendu, atlas_borne, &s, &d);
			}
			if (lu >= 0x80)
				accent(lu, cx, y, k, trait);
		}
		else if (c != ' ')
		{
			char un[8] = { 0 };
			const uint32_t u = c;
			/* (la petite police, centrée dans la case, avec l'ombre) */
			if (u < 0x80)
				un[0] = (char)u;
			else
				un[0] = '?';
			const int ox = (p->largeur - POLICE_LARGEUR) / 2 * k, oy = (p->hauteur - POLICE_HAUTEUR) / 2 * k;
			ecran_texte(cx + ox + k, y + oy + k, k, ombre, un);
			ecran_texte(cx + ox, y + oy, k, trait, un);
		}
		cx += p->largeur * k;
	}
	return cx - x;
}

void ecran_triangles(int fente, const ecran_sommet *s, int n)
{
	static SDL_Vertex v[ECRAN_SOMMETS];
	SDL_Texture *texture = fente >= 0 && fente < FENTES ? fentes[fente] : NULL;
	n = n < ECRAN_SOMMETS ? n : ECRAN_SOMMETS;
	for (int i = 0; i < n; i++)
	{
		v[i].position.x = s[i].x;
		v[i].position.y = s[i].y;
		v[i].tex_coord.x = s[i].u;
		v[i].tex_coord.y = s[i].v;
		v[i].color.r = (Uint8)(s[i].argb >> 16);
		v[i].color.g = (Uint8)(s[i].argb >> 8);
		v[i].color.b = (Uint8)s[i].argb;
		v[i].color.a = (Uint8)(s[i].argb >> 24);
	}
	SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
	SDL_RenderGeometry(rendu, texture, v, n, NULL, 0);
	SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
}

void ecran_degrade(SDL_Rect r, uint32_t debut, uint32_t fin, int vertical)
{
	SDL_Vertex v[4];
	const float x0 = (float)r.x, y0 = (float)r.y, x1 = (float)(r.x + r.w), y1 = (float)(r.y + r.h);
	const float px[4] = { x0, x1, x0, x1 }, py[4] = { y0, y0, y1, y1 };
	for (int i = 0; i < 4; i++)
	{
		const uint32_t c = vertical ? (i < 2 ? debut : fin) : (i % 2 ? fin : debut);
		v[i].position.x = px[i];
		v[i].position.y = py[i];
		v[i].color.r = (Uint8)(c >> 16);
		v[i].color.g = (Uint8)(c >> 8);
		v[i].color.b = (Uint8)c;
		v[i].color.a = (Uint8)(c >> 24);
		v[i].tex_coord.x = v[i].tex_coord.y = 0;
	}
	static const int ind[6] = { 0, 1, 2, 2, 1, 3 };
	SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
	SDL_RenderGeometry(rendu, NULL, v, 4, ind, 6);
	SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
}

static void liberer_refonte(void)
{
	for (int i = 0; i < FENTES; i++)
	{
		if (fentes[i])
			SDL_DestroyTexture(fentes[i]);
		fentes[i] = NULL;
		fentes_l[i] = fentes_h[i] = 0;
	}
	if (atlas_borne)
		SDL_DestroyTexture(atlas_borne);
	atlas_borne = NULL;
	police_atlas = NULL;
}
