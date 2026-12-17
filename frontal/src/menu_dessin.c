/*
 * frontal : le dessin du menu (voir menu_dessin.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les mesures sont celles d'une fenêtre de 1280 × 800 ; M() les met à l'échelle, les lettres à l'entier le plus proche
 * pour rester nettes.
 */
#include "frontal/menu_dessin.h"

#include "frontal/ecran.h"
#include "frontal/menu_images.h"
#include "frontal/police.h"
#include "frontal/textes_menu.h"
#include "frontal/vitrine.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define FOND 0x070A14u
#define CLAIR 0xFFFFFFu
#define TEXTE 0xC2CCE0u
#define GRIS 0x7D879Eu
#define MARGE 44
#define HAUT 150                        /* la liste commence là */
#define BAS 676                         /* et s'arrête là */

enum { F_LOGO, F_CARTE };                /* les textures (ecran_image) */

static double K;
static int SL, SH;                      /* la fenêtre */
static Uint32 avant;                    /* l'image d'avant : le temps des animations */
static int page_avant = -1;
static double barre, glisse;            /* la barre du choix (pixels), la page qui entre (1 : au bord, 0 : en place) */

static int M(double v)
{
	return (int)floor(v * K + 0.5);
}

static int lettre(int k)
{
	const int n = (int)(k * K + 0.45);
	return n < 1 ? 1 : n;
}

uint32_t menu_meler(uint32_t a, uint32_t b, int part)
{
	uint32_t o = 0;
	for (int i = 0; i < 24; i += 8)
		o |= (uint32_t)(((int)(a >> i & 255) * (255 - part) + (int)(b >> i & 255) * part) / 255) << i;
	return o;
}

int menu_texte_largeur(const menu_dessin *d, int k, const char *texte)
{
	int n = 0;
	for (const char *p = texte; *p; n++)
		police_suivant(&p);
	return n * k * (d->police ? d->police->largeur : POLICE_AVANCE);
}

int menu_texte(const menu_dessin *d, int x, int y, int k, uint32_t rgb, const char *texte)
{
	return ecran_texte_borne(x, y, k, rgb, menu_meler(0x000000u, rgb, 90), d->police, texte);
}

static int hauteur_lettre(const menu_dessin *d, int k)
{
	return k * (d->police ? d->police->hauteur : POLICE_HAUTEUR);
}

/* Un texte replié sur les mots dans 'l' pixels ; rend le nombre de lignes (lignes : 1 pour dessiner, 0 pour compter) */
int menu_paragraphe(const menu_dessin *d, int x, int y, int l, int k, int pas, uint32_t rgb, const char *texte, int lignes)
{
	char ligne[MENU_AIDE];
	int n = 0;
	while (*texte)
	{
		const char *fin = texte, *p = texte;
		for (;;)
		{
			while (*p && *p != ' ')
				p++;
			const size_t t = (size_t)(p - texte) < sizeof(ligne) - 1 ? (size_t)(p - texte) : sizeof(ligne) - 1;
			memcpy(ligne, texte, t);
			ligne[t] = 0;
			if (fin != texte && menu_texte_largeur(d, k, ligne) > l)
				break;
			fin = p;
			if (!*p)
				break;
			while (*p == ' ')
				p++;
		}
		ligne[fin - texte] = 0;
		if (lignes)
			menu_texte(d, x, y + n * pas, k, rgb, ligne);
		n++;
		texte = fin;
		while (*texte == ' ')
			texte++;
	}
	return n;
}

static void fleche(int x, int y, int t, int bas, uint32_t rgb)
{
	const float s = (float)t, o = bas ? s : -s;
	const ecran_sommet v[3] = { { (float)x - s, (float)y, 0, 0, 0xFF000000u | rgb }, { (float)x + s, (float)y, 0, 0, 0xFF000000u | rgb },
		{ (float)x, (float)y + o, 0, 0, 0xFF000000u | rgb } };
	ecran_triangles(-1, v, 3);
}

void menu_boutons(const menu_vue *v, const menu_dessin *d, int x, int y, double echelle)
{
	const int k = (int)(2 * echelle + 0.45) < 1 ? 1 : (int)(2 * echelle + 0.45), h = hauteur_lettre(d, k);
	const int bord = (int)(7 * echelle);
	for (int i = v->n_boutons - 1; i >= 0; i--)
	{
		const menu_bouton *b = &v->boutons[i];
		x -= menu_texte_largeur(d, k, b->mot);
		menu_texte(d, x, y, k, CLAIR, b->mot);
		const int lb = menu_texte_largeur(d, k, b->bouton);
		x -= lb + 3 * bord;
		ecran_panneau((SDL_Rect){ x, y - bord, lb + 2 * bord, h + 2 * bord }, 0xFF000000u | d->accent);
		ecran_texte_borne(x + bord, y, k, FOND, d->accent, d->police, b->bouton);
		x -= (int)(20 * echelle);
	}
}

/* ---- la liste ---- */

typedef struct place {
	int x, l;                           /* la colonne (pixels) */
	int k, pas;                         /* les lettres et le pas des lignes */
} place;

static const char *valeur_de(const menu_element *e)
{
	return e->genre == ME_CHOIX || e->genre == ME_ACTION ? e->valeur : "";
}

/* La place de la jauge, à gauche de la valeur */
static int jauge(const menu_element *e)
{
	return e->force ? M(104) : 0;
}

/* Une ligne assez haute pour son libellé et sa valeur : côte à côte, sinon la valeur dessous */
static int deux_lignes(const menu_dessin *d, const place *p, const menu_element *e)
{
	const char *v = valeur_de(e);
	const int fleches = e->genre == ME_CHOIX ? 4 * 8 * p->k : 0;
	return v[0] && menu_texte_largeur(d, p->k, e->libelle) + menu_texte_largeur(d, p->k, v) + jauge(e) + fleches > p->l;
}

static int hauteur_ligne(const menu_dessin *d, const place *p, const menu_element *e)
{
	if (e->genre == ME_SECTION)
		return p->pas + M(10);
	return p->pas + (deux_lignes(d, p, e) ? M(24) : 0);
}

static void ligne_lien(const menu_vue *v, const menu_dessin *d, const place *p, int i, int y, int hl, menu_zones *z)
{
	const menu_element *e = &v->e[i];
	const int choisi = i == v->choisi, lc = M(216), k = p->k;
	menu_texte(d, p->x, y, k, choisi ? CLAIR : TEXTE, e->libelle);
	for (int j = 0; j < 2; j++)
	{
		const SDL_Rect r = { p->x + p->l - (2 - j) * lc + M(6), y - (p->pas - hl) / 2 + M(3), lc - M(6), p->pas - M(6) };
		const int sur = choisi && j == d->colonne, capture = sur && v->capture == i;
		char s[40];
		snprintf(s, sizeof(s), "%s", capture ? "..." : e->liens[j][0] ? e->liens[j] : "-");
		int kk = k;
		while (kk > 1 && menu_texte_largeur(d, kk, s) > r.w - M(8))
			kk--;
		ecran_panneau(r, sur ? 0xFF000000u | d->accent : 0x30FFFFFFu);
		const int tx = r.x + (r.w - menu_texte_largeur(d, kk, s)) / 2, ty = r.y + (r.h - hauteur_lettre(d, kk)) / 2;
		if (sur)
			ecran_texte_borne(tx, ty, kk, FOND, d->accent, d->police, s);
		else
			menu_texte(d, tx, ty, kk, e->liens[j][0] ? TEXTE : GRIS, s);
		z->liens[i][j] = r;
	}
}

static void ligne(const menu_vue *v, const menu_dessin *d, const place *p, int i, int y, menu_zones *z)
{
	const menu_element *e = &v->e[i];
	const int choisi = i == v->choisi, k = p->k, hl = hauteur_lettre(d, k);
	const uint32_t pale = menu_meler(d->accent, CLAIR, 110);
	if (e->genre == ME_SECTION)
	{
		const int l = menu_texte_largeur(d, k, e->libelle);
		menu_texte(d, p->x, y + M(10), k, GRIS, e->libelle);
		ecran_panneau((SDL_Rect){ p->x + l + M(12), y + M(10) + hl / 2, p->l - l - M(12), M(2) > 0 ? M(2) : 1 }, 0x40FFFFFFu);
		return;
	}
	if (e->genre == ME_LIEN)
	{
		ligne_lien(v, d, p, i, y, hl, z);
		return;
	}
	if (e->genre == ME_EMPLACEMENT)
	{
		const uint32_t c = choisi ? CLAIR : e->vide ? GRIS : TEXTE;
		menu_texte(d, p->x, y, k, c, e->libelle);
		menu_texte(d, p->x + (e->cible > 9 ? 7 : 2) * 8 * k, y, k, c, e->valeur);
		return;
	}
	/* (un libellé plus large que la colonne : plus petit) */
	int kl = k;
	while (kl > 1 && menu_texte_largeur(d, kl, e->libelle) > p->l)
		kl--;
	menu_texte(d, p->x, y + (hl - hauteur_lettre(d, kl)) / 2, kl, choisi ? CLAIR : e->genre == ME_INFO ? GRIS : TEXTE, e->libelle);
	const char *val = valeur_de(e);
	const int droite = p->x + p->l;
	if (!val[0])
	{
		if (e->genre == ME_ACTION && e->id == MID_PAGE && v->page != MP_ACCUEIL)
			menu_texte(d, droite - 8 * k, y, k, choisi ? d->accent : GRIS, "\xe2\x80\xba");
		return;
	}
	const int fleches = choisi && e->genre == ME_CHOIX && v->page != MP_SUCCES && v->page != MP_STATISTIQUES && v->page != MP_BILAN;
	const int lv = menu_texte_largeur(d, k, val), yv = y + (deux_lignes(d, p, e) ? M(24) : 0);
	int x = droite - lv - (fleches ? 2 * 8 * k : 0);
	if (fleches)
	{
		menu_texte(d, droite - 8 * k, yv, k, d->accent, "\xe2\x80\xba");
		menu_texte(d, x - 2 * 8 * k, yv, k, d->accent, "\xe2\x80\xb9");
	}
	menu_texte(d, x, yv, k, e->change ? d->accent : pale, val);
	if (e->force)
	{
		const int l = M(84), h = M(6) > 1 ? M(6) : 2;
		x -= (fleches ? 2 * 8 * k + M(8) : M(14)) + l;
		ecran_panneau((SDL_Rect){ x, yv + (hl - h) / 2, l, h }, 0x40FFFFFFu);
		ecran_panneau((SDL_Rect){ x, yv + (hl - h) / 2, l * (e->force - 1) / 100, h }, 0xFF000000u | d->accent);
	}
}

static void liste(menu_vue *v, const menu_dessin *d, const place *p, int y0, int y1, double dt, menu_zones *z)
{
	/* le premier élément visible : celui d'avant, sauf s'il cache l'élément choisi ; une section se voit avec sa ligne */
	int total = 0, h = 0;
	for (int i = 0; i < v->n; i++)
		total += hauteur_ligne(d, p, &v->e[i]);
	if (total <= y1 - y0)
		v->haut = 0;
	if (v->haut > v->choisi)
		v->haut = v->choisi;
	if (v->haut > 0 && v->haut == v->choisi && v->e[v->haut - 1].genre == ME_SECTION)
		v->haut--;
	for (int i = v->haut; i <= v->choisi && i < v->n; i++)
		h += hauteur_ligne(d, p, &v->e[i]);
	while (h > y1 - y0 && v->haut < v->choisi)
		h -= hauteur_ligne(d, p, &v->e[v->haut++]);
	/* (la fin de la page : pas de vide dessous) */
	for (h = 0; v->haut > 0; v->haut--)
	{
		h = hauteur_ligne(d, p, &v->e[v->haut - 1]);
		for (int i = v->haut; i < v->n; i++)
			h += hauteur_ligne(d, p, &v->e[i]);
		if (h > y1 - y0)
			break;
	}
	const int hl = hauteur_lettre(d, p->k);
	int y = y0, i = v->haut;
	for (int pos = y0, j = v->haut; j < v->n; pos += hauteur_ligne(d, p, &v->e[j++]))
		if (j == v->choisi)
		{
			/* la barre glisse jusqu'à l'élément choisi */
			const int hb = hauteur_ligne(d, p, &v->e[j]);
			barre = barre < 0 ? pos : barre + (pos - barre) * (1 - exp(-dt * 26));
			const int yb = (int)(barre + 0.5);
			ecran_degrade((SDL_Rect){ p->x - M(18), yb, p->l + M(30), hb }, 0x80000000u | d->accent, 0x10000000u | d->accent, 0);
			ecran_panneau((SDL_Rect){ p->x - M(18), yb, M(5), hb }, 0xFF000000u | d->accent);
		}
	for (; i < v->n; i++)
	{
		const int hi = hauteur_ligne(d, p, &v->e[i]);
		if (y + hi > y1)
			break;
		ligne(v, d, p, i, y + (p->pas - hl) / 2, z);
		z->elements[i] = (SDL_Rect){ p->x - M(18), y, p->l + M(30), hi };
		y += hi;
	}
	if (v->haut > 0)
		fleche(p->x + p->l / 2, y0 - M(6), M(9), 0, d->accent);
	if (i < v->n)
		fleche(p->x + p->l / 2, y1 + M(4), M(9), 1, d->accent);
}

/* ---- la page ---- */

/* L'image que demande la page : une sauvegarde, le départ choisi, à droite de la colonne */
static void carte(const menu_vue *v, const menu_dessin *d, int x0)
{
	int l = 0, h = 0;
	const uint32_t *p = v->image == MI_SAUVEGARDE ? menu_images_sauvegarde(v->image_n, d->theme, &l, &h)
		: v->image == MI_DEPART ? menu_images_depart(v->image_n, d->theme, &l, &h) : NULL;
	if (!p)
		return;
	const int place_l = SL - x0 - M(70), place_h = SH - M(200);
	double f = (double)place_l / l < (double)place_h / h ? (double)place_l / l : (double)place_h / h;
	const SDL_Rect r = { x0 + (SL - x0 - (int)(l * f)) / 2, (SH - (int)(h * f)) / 2, (int)(l * f), (int)(h * f) };
	const int b = M(3) > 0 ? M(3) : 1;
	ecran_panneau((SDL_Rect){ r.x - M(14), r.y - M(14), r.w + M(28), r.h + M(28) }, 0xB0000000u);
	ecran_image(F_CARTE, r, NULL, p, l, h, f != floor(f), 255);
	ecran_cadre((SDL_Rect){ r.x - b, r.y - b, r.w + 2 * b, r.h + 2 * b }, d->accent, b);
}

static void entete(const menu_vue *v, const menu_dessin *d, int x, int l)
{
	int ll = 0, lh = 0;
	const uint32_t *logo = v->page == MP_ACCUEIL || v->page == MP_CONTINUER ? vitrine_logo(d->rang, &ll, &lh) : NULL;
	if (logo)
	{
		double f = (double)l / ll < M(96) / (double)lh ? (double)l / ll : M(96) / (double)lh;
		ecran_image(F_LOGO, (SDL_Rect){ x, M(34) + (M(96) - (int)(lh * f)) / 2, (int)(ll * f), (int)(lh * f) }, NULL, logo, ll, lh,
			f != floor(f), 255);
		return;
	}
	int k = lettre(4);
	while (k > 1 && menu_texte_largeur(d, k, v->titre) > l)
		k--;
	menu_texte(d, x, M(64), k, d->accent, v->titre);
}

void menu_dessiner_page(menu_vue *v, const menu_dessin *d, menu_zones *z)
{
	const Uint32 t = SDL_GetTicks();
	double dt = (t - avant) / 1000.0;
	ecran_taille(&SL, &SH);
	K = SH / 800.0 < SL / 1280.0 ? SH / 800.0 : SL / 1280.0;
	if (K <= 0)
		K = 1;
	if (dt > 0.25 || page_avant != v->page)
	{
		barre = -1;
		glisse = 1;
		dt = dt > 0.25 ? 1 : dt;
	}
	avant = t;
	page_avant = v->page;
	glisse *= exp(-dt * 16);
	const int large = v->page == MP_COMMANDES ? 730 : v->page == MP_JUKEBOX || v->n_niveaux ? 520 : 464, dx = (int)(-M(30) * glisse);
	int l = M(large), onglets = M(MARGE) + M(10);
	for (int i = 0; i < v->n_onglets; i++)
		onglets += menu_texte_largeur(d, lettre(2), v->onglets[i]) + M(16);
	if (v->n_onglets && l < onglets)
		l = onglets;                      /* (les lettres ne rétrécissent que par pas entiers : le panneau suit ses onglets) */
	/* le jeu derrière : assombri, sauf quand un réglage de l'image le change sous les yeux */
	const int id = v->choisi >= 0 && v->choisi < v->n ? v->e[v->choisi].id : 0;
	if (!(id >= MID_ECHELLE && id <= MID_COTE_DROIT))
		ecran_panneau((SDL_Rect){ 0, 0, SL, SH }, v->page == MP_JUKEBOX || v->n_niveaux ? 0xB8000000u : 0x78000000u);
	const uint32_t fond = menu_meler(FOND, d->accent, 14);
	ecran_panneau((SDL_Rect){ 0, 0, l, SH }, 0xF0000000u | fond);
	ecran_degrade((SDL_Rect){ l, 0, M(40), SH }, 0x90000000u | fond, fond, 0);
	ecran_degrade((SDL_Rect){ l - M(2), 0, M(2) > 0 ? M(2) : 1, SH }, 0xFF000000u | d->accent, 0x20000000u | d->accent, 1);
	const place p = { M(MARGE) + dx, l - M(MARGE) - M(34), lettre(v->page == MP_ACCUEIL || MP_QUESTION(v->page) || v->page == MP_QUITTER ? 3 : 2),
		M(v->page == MP_ACCUEIL || MP_QUESTION(v->page) || v->page == MP_QUITTER ? 64 : 38) };
	int y0 = M(HAUT);
	if (MP_QUESTION(v->page) && v->page != MP_CONTINUER)
		y0 += menu_paragraphe(d, p.x, M(64), p.l, lettre(3), M(36), d->accent, v->titre, 1) * M(36) - M(36);
	else
		entete(v, d, p.x, p.l);
	if (v->page == MP_CONTINUER)
	{
		y0 += menu_paragraphe(d, p.x, M(HAUT + 8), p.l, lettre(2), M(26), CLAIR, v->titre, 1) * M(26) + M(16);
		if (v->lieu[0])
			y0 += menu_paragraphe(d, p.x, y0, p.l, lettre(2), M(26), d->accent, v->lieu, 1) * M(26) + M(16);
	}
	else if (v->page == MP_ACCUEIL)
		y0 += M(14);
	if (v->n_onglets)
	{
		/* les onglets, sous le titre */
		const int k = lettre(2);
		for (int i = 0, x = p.x; i < v->n_onglets; i++)
		{
			const int lo = menu_texte(d, x, M(118), k, i == v->onglet ? d->accent : GRIS, v->onglets[i]);
			if (i == v->onglet)
				ecran_panneau((SDL_Rect){ x, M(142), lo, M(3) > 0 ? M(3) : 1 }, 0xFF000000u | d->accent);
			z->onglets[i] = (SDL_Rect){ x - M(6), M(106), lo + M(12), M(42) };
			x += lo + M(16);
		}
		y0 += M(14);
	}
	carte(v, d, l + M(40));
	if (v->lecteur)
		menu_dessiner_lecteur(v, d, l + M(66), SL, K);
	if (v->n_niveaux)
		(v->page == MP_GALERIE ? menu_dessiner_galerie : menu_dessiner_defis)(v, d, l + M(66), SL, K, z->niveaux);
	if (v->n_boutons_lecteur)
	{
		/* les boutons du panneau de droite */
		static menu_vue pied;
		pied.n_boutons = v->n_boutons_lecteur;
		memcpy(pied.boutons, v->boutons_lecteur, sizeof(pied.boutons));
		menu_boutons(&pied, d, SL - M(50), M(764), K);
	}
	liste(v, d, &p, y0, M(BAS), dt, z);
	/* la partie en cours, sous les lignes de l'accueil */
	if (v->page == MP_ACCUEIL && v->lieu[0])
	{
		char s[96];
		if (v->score >= 0)
			snprintf(s, sizeof(s), "%s   %ld", v->lieu, v->score);
		else
			snprintf(s, sizeof(s), "%s", v->lieu);
		menu_texte(d, p.x, M(636), lettre(2), menu_meler(d->accent, CLAIR, 110), s);
	}
	/* l'aide et les boutons */
	if (v->aide[0])
	{
		/* (deux lignes ; une aide plus longue monte) */
		const int trop = menu_paragraphe(d, p.x, 0, p.l, lettre(2), M(24), GRIS, v->aide, 0) - 2;
		menu_paragraphe(d, p.x, M(698 - 24 * (trop > 0 ? trop : 0)), p.l, lettre(2), M(24), GRIS, v->aide, 1);
	}
	menu_boutons(v, d, l - M(30), M(764), K);
}
