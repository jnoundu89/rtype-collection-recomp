/*
 * frontal : la galerie à l'écran, à droite de la liste : la carte des niveaux, puis l'ennemi choisi (son sprite, ou sa scène) et sa
 * fiche (voir galerie.h). Les défis (defis.h) ont la même carte, avec leurs médailles.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/menu_dessin.h"

#include "frontal/boss.h"
#include "frontal/couleurs.h"
#include "frontal/defis.h"
#include "frontal/ecran.h"
#include "frontal/galerie.h"
#include "frontal/menu_audio.h"
#include "frontal/menu_images.h"
#include "frontal/menu_pages.h"
#include "frontal/textes.h"
#include "frontal/textes_menu.h"

#include <SDL.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define CLAIR 0xE8EEF8u
#define GRIS 0x98A2B8u
#define NOIR 0x05070Cu
#define ZOOM 7                          /* un petit ennemi ne remplit pas la fiche */
#define F_NIVEAUX 8                     /* les textures de la carte, une par niveau (le carrousel s'en sert aussi, jamais en même temps) */
#define F_ENNEMI 2

static double K;
#define M(v) ((int)((v) * K + 0.5))

static int lettre(int k)
{
	const int n = (int)(k * K + 0.45);
	return n < 1 ? 1 : n;
}

static int trait(int v)
{
	return M(v) > 0 ? M(v) : 1;
}

/* Une case de la carte : son image est-elle là, et sa barre */
typedef struct case_niveau {
	int montree, part;
	uint32_t couleur;
} case_niveau;

/* La carte : l'image du départ de chaque niveau, et une barre */
static void carte(const menu_vue *v, const menu_dessin *d, const case_niveau *cases, int x0, int y, int l, int neuve, SDL_Rect *zones)
{
	static const void *chargee[MENU_NIVEAUX];
	const int n = v->n_niveaux < MENU_NIVEAUX ? v->n_niveaux : MENU_NIVEAUX, e = M(10), w = (l - (n - 1) * e) / n, h = w * 2 / 3;
	for (int i = 0; i < n; i++)
	{
		const SDL_Rect r = { x0 + i * (w + e), y, w, h };
		const int ici = i == v->niveau - 1;
		int il = 0, ih = 0;
		const uint32_t *p = !cases[i].montree ? NULL : neuve || !chargee[i] ? menu_images_depart(boss_niveau(i), d->theme, &il, &ih) : NULL;
		if (p)
		{
			ecran_charger(F_NIVEAUX + i, p, il, ih, 1);
			chargee[i] = p;
		}
		else if (neuve || !cases[i].montree)
			chargee[i] = NULL;
		ecran_panneau(r, 0xFF000000u | menu_meler(NOIR, d->accent, 20));
		if (chargee[i])
		{
			const uint32_t c = ici ? 0xFFFFFFFFu : 0xFF707070u;
			const float a = (float)r.x, b = (float)r.y, f = (float)(r.x + r.w), g = (float)(r.y + r.h);
			const ecran_sommet s[6] = { { a, b, 0, 0, c }, { f, b, 1, 0, c }, { f, g, 1, 1, c }, { a, b, 0, 0, c }, { f, g, 1, 1, c }, { a, g, 0, 1, c } };
			ecran_triangles(F_NIVEAUX + i, s, 6);
		}
		char t[8];
		snprintf(t, sizeof(t), "%d", i + 1);
		menu_texte(d, r.x + M(6), r.y + M(6), lettre(2), ici ? d->accent : GRIS, t);
		if (ici)
			ecran_cadre((SDL_Rect){ r.x - trait(2), r.y - trait(2), r.w + 2 * trait(2), r.h + 2 * trait(2) }, d->accent, trait(2));
		ecran_panneau((SDL_Rect){ r.x, r.y + h + M(7), w, trait(5) }, 0x30FFFFFFu);
		ecran_panneau((SDL_Rect){ r.x, r.y + h + M(7), w * cases[i].part / 100, trait(5) }, 0xFF000000u | cases[i].couleur);
		zones[i] = (SDL_Rect){ r.x, r.y, r.w, r.h + M(12) };
	}
}

/* Une image de 'l' par 'h' au milieu de la place 'r', au plus grand nombre entier de fois, ou réduite */
static void image(int fente, SDL_Rect r, const uint32_t *p, int l, int h, int plus)
{
	double f = fmin((double)r.w / l, (double)r.h / h);
	f = plus && f > 1 ? fmin(floor(f), plus) : f;
	const int w = (int)(l * f), t = (int)(h * f);
	ecran_image(fente, (SDL_Rect){ r.x + (r.w - w) / 2, r.y + (r.h - t) / 2, w, t }, NULL, p, l, h, f != floor(f), 255);
}

static void chiffre(const menu_dessin *d, int x, int y, int mot, uint32_t n)
{
	char t[16];
	snprintf(t, sizeof(t), "%u", (unsigned)n);
	menu_texte(d, x, y, lettre(3), CLAIR, t);
	menu_texte(d, x, y + M(32), lettre(2), GRIS, TM(mot));
}

void menu_dessiner_galerie(const menu_vue *v, const menu_dessin *d, int x0, int largeur, double echelle, SDL_Rect *zones)
{
	static uint32_t pixels[384 * 256];
	static int avant = -1, avant_scene;
	static Uint32 depuis, derniere;
	const galerie_entree *e = galerie_lire(v->ennemi);
	const int langue = textes_langue_courante() ? 1 : 0;
	const Uint32 t = SDL_GetTicks();
	K = echelle;
	if (!e)
		return;
	const int neuve = t - derniere > 300;
	if (v->ennemi != avant || v->scene != avant_scene || neuve)
		depuis = t;
	avant = v->ennemi;
	avant_scene = v->scene;
	derniere = t;
	const int l = largeur - x0 - M(50), k = lettre(2);
	int y = M(102), il = 0, ih = 0;
	char s[64];
	ecran_panneau((SDL_Rect){ x0 - M(26), M(84), l + M(52), M(656) }, 0xEC000000u | menu_meler(NOIR, d->accent, 8));
	case_niveau cases[MENU_NIVEAUX];
	for (int i = 0; i < MENU_NIVEAUX; i++)
	{
		/* (noire tant que rien n'y a été rencontré) */
		const int faits = i < v->n_niveaux ? galerie_avancement(i + 1) : 0;
		cases[i] = (case_niveau){ faits > 0, faits, faits == 100 ? CLAIR : d->accent };
	}
	carte(v, d, cases, x0, y, l, neuve, zones);
	y = M(184);
	/* où on le trouve, où il en est, son nom */
	int n = snprintf(s, sizeof(s), "%s", TM(e->boss ? TM_BOSS_DU_NIVEAU : TM_NIVEAUX));
	for (int i = 1; i < 32 && n < (int)sizeof(s) - 4; i++)
		if (e->niveaux >> i & 1u)
			n += snprintf(s + n, sizeof(s) - (size_t)n, " %d", i);
	menu_texte(d, x0, y, k, GRIS, s);
	const char *etat = TM(e->vaincus ? TM_VAINCU : e->vus ? TM_VU : TM_INCONNU);
	menu_texte(d, x0 + l - menu_texte_largeur(d, k, etat), y, k, e->vaincus ? d->accent : GRIS, etat);
	const char *nom = e->vus ? e->nom[langue] : "???";
	int kn = lettre(4);
	while (kn > 1 && menu_texte_largeur(d, kn, nom) > l)
		kn--;
	menu_texte(d, x0, y + M(26), kn, e->vus ? d->accent : GRIS, nom);
	y = M(256);
	if (v->scene)
	{
		const SDL_Rect r = { x0, y, l, M(470) };
		const uint32_t *p = galerie_scene(v->ennemi, t - depuis, &il, &ih);
		if (p && il * ih <= (int)(sizeof(pixels) / 4))
		{
			size_t ns = 0;
			int f = 0;
			double duree = 0;
			couleurs_appliquer(d->theme, p, pixels, (size_t)(il * ih));
			image(F_ENNEMI, r, pixels, il, ih, 0);
			const int16_t *son = galerie_son(v->ennemi, &ns, &f, &duree);
			menu_audio_film(son, ns, f, duree > 0 ? fmod((t - depuis) / 1000.0, duree) : 0);
		}
		return;
	}
	/* son sprite : une ombre tant qu'il n'a pas été rencontré */
	const SDL_Rect r = { x0, y, l, M(228) };
	ecran_degrade(r, 0x00000000u | d->accent, 0x28000000u | d->accent, 1);
	ecran_panneau((SDL_Rect){ r.x, r.y + r.h, r.w, trait(2) }, 0x80000000u | d->accent);
	const uint32_t *p = galerie_sprite(v->ennemi, t - depuis, &il, &ih);
	if (p && il * ih <= (int)(sizeof(pixels) / 4) && (e->vus || e->rayon != GALERIE_SCENE))
	{
		const uint32_t ombre = 0xFF000000u | menu_meler(NOIR, d->accent, 120);
		couleurs_appliquer(d->theme, p, pixels, (size_t)(il * ih));
		for (int i = 0; i < il * ih; i++)
			pixels[i] = !(p[i] >> 24) ? 0 : e->vus ? pixels[i] | 0xFF000000u : ombre;
		image(F_ENNEMI, (SDL_Rect){ r.x, r.y + M(8), r.w, r.h - M(12) }, pixels, il, ih, ZOOM);
	}
	if (!e->vus && (!p || e->rayon == GALERIE_SCENE))
		menu_texte(d, r.x + (r.w - 8 * lettre(8)) / 2, r.y + (r.h - 8 * lettre(8)) / 2, lettre(8), CLAIR, "?");
	else if (e->vus && !p)
		menu_texte(d, r.x + (r.w - menu_texte_largeur(d, k, TM(TM_IMAGES_A_VENIR))) / 2, r.y + r.h / 2, k, GRIS, TM(TM_IMAGES_A_VENIR));
	y += r.h + M(18);
	/* ses chiffres et sa fiche */
	chiffre(d, x0, y, TM_RENCONTRES, e->vus);
	chiffre(d, x0 + l * 38 / 100, y, TM_VICTOIRES, e->vaincus);
	chiffre(d, x0 + l * 76 / 100, y, TM_MORTS, e->morts);
	y += M(66);
	const char *texte = e->vaincus ? e->texte[langue] : TM(e->vus ? TM_PAS_VAINCU : TM_PAS_VU);
	menu_paragraphe(d, x0, y, l, k, M(25), e->vaincus ? CLAIR : GRIS, texte, 1);
}

/* ---- les défis ---- */

#define MEDAILLE 20                     /* le côté d'une médaille, en points */

static const uint32_t METAUX[4] = { 0x3A4254u, 0xC8783Cu, 0xC4CEDCu, 0xFFC832u };

/* Une médaille : son ruban, puis son disque et son reflet ; éteinte tant qu'elle n'est pas gagnée */
static void medaille(uint32_t *p, int pas, int rang, uint32_t accent)
{
	const uint32_t m = METAUX[rang], ruban = rang ? menu_meler(NOIR, accent, 190) : METAUX[0];
	for (int y = 0; y < MEDAILLE; y++)
		for (int x = 0; x < MEDAILLE; x++)
		{
			const double dx = x - 9.5, dy = y - 12.5, r = sqrt(dx * dx + dy * dy);
			uint32_t c = 0;
			if (y < 7 && fabs(fabs(dx) - (6 - y) * 0.7) < 2)
				c = 0xFF000000u | ruban;
			if (r < 7)
				c = 0xFF000000u | menu_meler(NOIR, m, r > 6 ? 110 : r > 4.6 && dx + dy > 0 ? 170 : r < 4.6 && r > 3.6 ? 190 : 255);
			if (rang && r < 5.6 && r > 4.2 && dx + dy < -5)
				c = 0xFFFFFFFFu;
			p[y * pas + x] = c;
		}
}

void menu_dessiner_defis(const menu_vue *v, const menu_dessin *d, int x0, int largeur, double echelle, SDL_Rect *zones)
{
	static Uint32 derniere;
	static uint32_t pixels[MEDAILLE * MEDAILLE * 3];
	const defi *e = defis_lire(v->ennemi);
	const int langue = textes_langue_courante() ? 1 : 0;
	const Uint32 t = SDL_GetTicks();
	const int neuve = t - derniere > 300;
	derniere = t;
	K = echelle;
	if (!e)
		return;
	const int l = largeur - x0 - M(50), k = lettre(2), gagnee = e->gagnee[v->niveau];
	case_niveau cases[MENU_NIVEAUX];
	ecran_panneau((SDL_Rect){ x0 - M(26), M(84), l + M(52), M(656) }, 0xEC000000u | menu_meler(NOIR, d->accent, 8));
	for (int i = 0; i < MENU_NIVEAUX; i++)
	{
		const int m = e->gagnee[i + 1 < DEFI_NIVEAUX ? i + 1 : 0];
		cases[i] = (case_niveau){ !e->niveaux || e->niveaux >> (i + 1) & 1u, e->niveaux && m ? 100 : 0, METAUX[e->niveaux ? m : 0] };
	}
	carte(v, d, cases, x0, M(102), l, neuve, zones);
	/* où, son nom, sa règle */
	char s[96];
	if (v->niveau)
		snprintf(s, sizeof(s), TM(TM_NIVEAU_N), v->niveau);
	else
		snprintf(s, sizeof(s), "%s", TM(TM_DEFI_SANS_NIVEAU));
	menu_texte(d, x0, M(196), k, GRIS, s);
	int kn = lettre(4);
	while (kn > 1 && menu_texte_largeur(d, kn, e->nom[langue]) > l)
		kn--;
	menu_texte(d, x0, M(224), kn, d->accent, e->nom[langue]);
	menu_paragraphe(d, x0, M(284), l, k, M(26), CLAIR, e->texte[langue], 1);
	/* ses trois médailles, et ce que chacune demande */
	static const int NOMS[3] = { TM_BRONZE, TM_ARGENT, TM_OR }, VAISSEAUX[3] = { TM_DEFI_DEUX_PERDUS, TM_DEFI_UN_PERDU, TM_DEFI_AUCUN_PERDU };
	const int cote = MEDAILLE * lettre(6), w = l / 3, y = M(470);
	ecran_degrade((SDL_Rect){ x0, y - M(24), l, M(236) }, 0x00000000u | d->accent, 0x28000000u | d->accent, 1);
	ecran_panneau((SDL_Rect){ x0, y + M(212), l, trait(2) }, 0x80000000u | d->accent);
	for (int i = 0; i < 3; i++)
		medaille(pixels + i * MEDAILLE, 3 * MEDAILLE, gagnee > i ? i + 1 : 0, d->accent);
	for (int i = 0; i < 3; i++)
	{
		const SDL_Rect source = { i * MEDAILLE, 0, MEDAILLE, MEDAILLE };
		const int x = x0 + i * w + w / 2;
		ecran_image(F_ENNEMI, (SDL_Rect){ x - cote / 2, y, cote, cote }, &source, pixels, 3 * MEDAILLE, MEDAILLE, 0, 255);
		const char *nom = TM(NOMS[i]);
		menu_texte(d, x - menu_texte_largeur(d, k, nom) / 2, y + cote + M(14), k, gagnee > i ? METAUX[i + 1] : GRIS, nom);
		if (e->medaille == DEFI_PAR_VAISSEAUX)
			snprintf(s, sizeof(s), "%s", TM(VAISSEAUX[i]));
		else if (e->medaille == DEFI_PAR_PART)
			snprintf(s, sizeof(s), "%d %%", defis_palier(e, i));
		else if (e->medaille == DEFI_PAR_NIVEAU)
			snprintf(s, sizeof(s), TM(TM_NIVEAU_N), defis_palier(e, i));
		else
			snprintf(s, sizeof(s), "%d boss", defis_palier(e, i));
		menu_texte(d, x - menu_texte_largeur(d, k, s) / 2, y + cote + M(42), k, GRIS, s);
	}
}
