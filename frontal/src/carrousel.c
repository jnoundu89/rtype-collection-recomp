/*
 * frontal : le choix du jeu en carrousel (voir carrousel.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les bornes sont des images en pixel art (borne.h), agrandies d'un facteur entier quand rien ne bouge : celle de devant de face,
 * les voisines de trois quarts. La démonstration et le logo sont tendus derrière elles, dans leurs trous.
 */
#include "frontal/carrousel.h"

#include "frontal/ecran.h"
#include "frontal/menu_audio.h"
#include "frontal/menu_images.h"
#include "frontal/textes.h"
#include "frontal/vitrine.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265358979
#define NOIR 0x04060Cu
#define OUVERTURE 0.38                  /* secondes : l'écran s'ouvre */
#define TENUE 2.0                       /* puis la démonstration reste, */
#define NOIRCIT 0.18                    /* et s'éteint : le jeu part */
#define REPRISE 0.5                     /* en venant d'un jeu, l'image de la partie laisse la place à la démonstration */
#define HAUTEUR 256                     /* d'une borne de face, en points */
#define PART_COTE 0.74                  /* l'avant d'une borne de trois quarts, par rapport à celui de face */

/* Les textures (ecran_charger) : le fond et celui d'avant ; l'écran, le fronton et les deux vues de chaque jeu ; la partie en pause */
enum { JEUX = 6, F_FOND = 2, F_FOND_AVANT, F_ECRAN, F_FRONTON = F_ECRAN + JEUX, F_FACE = F_FRONTON + JEUX, F_COTE = F_FACE + JEUX,
	F_PAUSE = F_COTE + JEUX };

/* (un jeu sans borne : son écran et son logo seuls) */
static const borne SANS_BORNE = {
	{ 192, 256, 5, 187, NULL, NULL, 0, { { 36, 158 }, { 156, 158 }, { 36, 70 }, { 156, 70 } }, { { 22, 45 }, { 170, 45 }, { 22, 14 }, { 170, 14 } } },
	{ 192, 256, 26, 166, NULL, NULL, 0, { { 56, 136 }, { 136, 136 }, { 56, 76 }, { 136, 76 } }, { { 46, 58 }, { 146, 58 }, { 46, 37 }, { 146, 37 } } }
};

/* Une vue posée dans la fenêtre : le point (u, v) de l'image va en (x + u sx, y + v sy) */
typedef struct pose {
	const borne_vue *vue;
	double x, y, sx, sy;                /* (sx négatif : retournée) */
} pose;

typedef struct point { float x, y; } point;

static double pos, cible_pos;           /* la caméra, en bornes (la rangée est sans fin) */
static int choisi_avant = -1, neuf = 1;
static Uint32 avant, debut_zoom, refermee;
static int zoom_sens;                   /* 1 : l'écran s'ouvre, -1 : il se referme, 0 : rien */
static int tenir;                       /* la démonstration reste avant le départ du jeu */
static Uint32 debut_fond;
static int jeu_fond = -1;
static int bornes_chargees;             /* un bit par jeu */
static const uint32_t *logo_charge[JEUX];
static double zoom_ox, zoom_oy, zoom_x, zoom_y, zoom_l, zoom_h;   /* le point (ox, oy) va en (x, y), tout grandit de l × h autour */

/* ---- le dessin d'un quadrilatère ---- */

static point coin(const pose *p, const float c[2])
{
	return (point){ (float)(zoom_x + (p->x + c[0] * p->sx - zoom_ox) * zoom_l), (float)(zoom_y + (p->y + c[1] * p->sy - zoom_oy) * zoom_h) };
}

/* Le quadrilatère q (bas gauche, bas droit, haut gauche, haut droit), sa part s0 à s1 en travers et t0 à t1 vers le haut ; 'bas'
 * et 'haut' : ses couleurs (ARGB, multipliées par la texture) ; n × n morceaux pour que la texture suive la forme */
static void tendre(int texture, const point q[4], float s0, float s1, float t0, float t1, uint32_t bas, uint32_t haut, int n)
{
	ecran_sommet v[6 * 64];
	int k = 0;
	for (int j = 0; j < n; j++)
		for (int i = 0; i < n; i++)
			for (int c = 0; c < 6; c++)
			{
				static const int ORDRE[6] = { 0, 1, 2, 2, 1, 3 };
				const float u = (float)(i + (ORDRE[c] & 1)) / (float)n, w = (float)(j + (ORDRE[c] >> 1)) / (float)n;
				const float s = s0 + (s1 - s0) * u, t = t0 + (t1 - t0) * w;
				v[k].x = (q[0].x * (1 - s) + q[1].x * s) * (1 - t) + (q[2].x * (1 - s) + q[3].x * s) * t;
				v[k].y = (q[0].y * (1 - s) + q[1].y * s) * (1 - t) + (q[2].y * (1 - s) + q[3].y * s) * t;
				v[k].u = u;
				v[k].v = 1 - w;
				v[k++].argb = ORDRE[c] >> 1 ? haut : bas;
			}
	ecran_triangles(texture, v, k);
}

/* Une couleur à la lumière 'l' et à l'opacité 'a' (0 à 1) */
static uint32_t teinte(uint32_t rgb, double l, double a)
{
	return (uint32_t)(255 * (a < 0 ? 0 : a > 1 ? 1 : a)) << 24 | menu_meler(0x000000u, rgb, (int)(255 * (l < 0 ? 0 : l > 1 ? 1 : l)));
}

/* ---- les bornes ---- */

static const borne *borne_de(int jeu)
{
	const borne *b = vitrine_borne(jeu);
	return b ? b : &SANS_BORNE;
}

static void charger_vue(int fente, const borne_vue *v)
{
	const size_t n = (size_t)v->l * (size_t)v->h;
	uint32_t *image = v->points ? malloc(n * sizeof(uint32_t)) : NULL;
	size_t k = 0;
	for (size_t i = 0; image && i + 1 < v->taille; i += 2)
		for (int c = v->points[i]; c > 0 && k < n; c--)
			image[k++] = v->couleurs[v->points[i + 1]];
	if (image && k == n)
		ecran_charger(fente, image, v->l, v->h, 0);
	free(image);
}

static void charger(int jeu)
{
	if (!(bornes_chargees & 1 << jeu))
	{
		charger_vue(F_FACE + jeu, &borne_de(jeu)->face);
		charger_vue(F_COTE + jeu, &borne_de(jeu)->cote);
		bornes_chargees |= 1 << jeu;
	}
	int l, h;
	const uint32_t *logo = vitrine_logo(jeu, &l, &h);
	if (logo && logo != logo_charge[jeu])
		ecran_charger(F_FRONTON + jeu, logo, l, h, 1);
	logo_charge[jeu] = logo;
}

/* Où se pose la borne à 'ecart' rangs de la caméra : de face jusqu'à la moitié du chemin, puis de trois quarts ; s : la taille d'un
 * point quand rien ne bouge, (cx, cy) : le milieu de l'écran de la borne de devant */
static pose placer(int jeu, double ecart, double s, double cx, double cy, double pas)
{
	const borne *b = borne_de(jeu);
	const double loin = fabs(ecart);
	const int face = loin < 0.5;
	pose p = { face ? &b->face : &b->cote, 0, 0, 0, 0 };
	const float (*e)[2] = p.vue->ecran;
	const double mu = (e[0][0] + e[1][0] + e[2][0] + e[3][0]) / 4, mv = (e[0][1] + e[1][1] + e[2][1] + e[3][1]) / 4;
	/* (elle recule en s'éloignant ; à mi-chemin les deux vues ont le même avant) */
	const double mi = 0.87, recul = face ? 1 - 2 * (1 - mi) * loin : loin < 1 ? 1 + 2 * (mi / PART_COTE - 1) * (1 - loin) : 1 - 0.15 * (loin - 1);
	p.sy = s * recul;
	p.sx = p.sy * (face ? 1 - 0.3 * loin : 1) * (!face && ecart < 0 ? -1 : 1);
	/* (au point près quand rien ne bouge) */
	p.x = floor(cx + ecart * pas - mu * p.sx + 0.5);
	p.y = floor(cy - mv * p.sy + 0.5);
	return p;
}

/* 'image' : sa démonstration est prête ; 'pause' : l'opacité de l'image de la partie par-dessus */
static void dessiner_borne(int jeu, const pose *p, double lumiere, int image, double pause)
{
	const borne_vue *v = p->vue;
	const uint32_t a = vitrine_accent(jeu), blanc = teinte(0xFFFFFFu, lumiere, 1);
	point ecran[4], fronton[4], tout[4];
	/* (une vue retournée : la gauche de l'image est à droite dans la fenêtre) */
	const int r = p->sx < 0;
	const float bords[4][2] = { { 0, (float)v->h }, { (float)v->l, (float)v->h }, { 0, 0 }, { (float)v->l, 0 } };
	for (int i = 0; i < 4; i++)
	{
		ecran[i] = coin(p, v->ecran[i ^ r]);
		fronton[i] = coin(p, v->fronton[i ^ r]);
		tout[i] = coin(p, bords[i]);
	}
	tendre(image ? F_ECRAN + jeu : -1, ecran, 0, 1, 0, 1, image ? blanc : teinte(0x05070Cu, 1, 1), image ? blanc : teinte(0x05070Cu, 1, 1), 8);
	if (pause > 0)
		tendre(F_PAUSE, ecran, 0, 1, 0, 1, teinte(0xFFFFFFu, lumiere, pause), teinte(0xFFFFFFu, lumiere, pause), 8);
	/* le fronton, éclairé par en dessous, et le logo */
	tendre(-1, fronton, 0, 1, 0, 1, teinte(menu_meler(0x020308u, a, 96), lumiere, 1), teinte(menu_meler(0x020308u, a, 16), lumiere, 1), 1);
	int l, h;
	if (logo_charge[jeu] && vitrine_logo(jeu, &l, &h))
	{
		const double fl = hypot(v->fronton[1][0] - v->fronton[0][0], v->fronton[1][1] - v->fronton[0][1]), fh = v->fronton[0][1] - v->fronton[2][1];
		const double f = 0.95 * fl / l < 0.9 * fh / h ? 0.95 * fl / l : 0.9 * fh / h;
		const float s = (float)(l * f / fl / 2), t = (float)(h * f / fh / 2);
		tendre(F_FRONTON + jeu, fronton, 0.5f - s, 0.5f + s, 0.5f - t, 0.5f + t, blanc, blanc, 4);
	}
	if (v->points)
		tendre((v == &borne_de(jeu)->face ? F_FACE : F_COTE) + jeu, tout, 0, 1, 0, 1, blanc, blanc, 1);
}

/* Une lueur de la couleur du jeu derrière la borne de devant */
static void lueur(double x, double y, double rx, double ry, uint32_t rgb, double force)
{
	ecran_sommet v[3 * 40];
	for (int i = 0; i < 40; i++)
		for (int k = 0; k < 3; k++)
		{
			const double a = 2 * PI * (i + (k == 2)) / 40;
			v[3 * i + k] = (ecran_sommet){ (float)(x + (k ? rx * cos(a) : 0)), (float)(y + (k ? ry * sin(a) : 0)), 0, 0,
				teinte(rgb, 1, k ? 0 : force) };
		}
	ecran_triangles(-1, v, 3 * 40);
}

/* ---- l'état ---- */

void carrousel_entrer(int choisi, int depuis_jeu)
{
	pos = cible_pos = choisi;
	choisi_avant = choisi;
	neuf = 1;
	zoom_sens = depuis_jeu ? -1 : 0;
	debut_zoom = SDL_GetTicks();
	refermee = debut_zoom - 10000;
	jeu_fond = -1;
	bornes_chargees = 0;
	memset(logo_charge, 0, sizeof(logo_charge));
	vitrines_rembobiner();
}

void carrousel_ouvrir(int demonstration)
{
	zoom_sens = 1;
	tenir = demonstration;
	debut_zoom = SDL_GetTicks();
}

void carrousel_refermer(void)
{
	/* (d'où l'ouverture en est) */
	const Uint32 duree = (Uint32)(OUVERTURE * 1000), t = SDL_GetTicks() - debut_zoom;
	debut_zoom = SDL_GetTicks() - (t < duree ? duree - t : 0);
	zoom_sens = -1;
}

int carrousel_ouverture(void)
{
	if (zoom_sens != 1)
		return 0;
	return SDL_GetTicks() - debut_zoom >= (Uint32)((OUVERTURE + (tenir ? TENUE + NOIRCIT : 0)) * 1000) ? 2 : 1;
}

/* ---- le dessin ---- */

static int modulo(int a, int n)
{
	return (a % n + n) % n;
}

/* Le fond : la scène du jeu choisi, floue et sombre ; celle d'avant s'efface en fondu */
static void fond(int jeu, const uint32_t *image, int l, int h, int L, int H)
{
	int fl = 0, fh = 0;
	static int rang = F_FOND;
	const uint32_t *flou = image ? menu_images_flou(image, l, h, &fl, &fh) : NULL;
	ecran_panneau((SDL_Rect){ 0, 0, L, H }, 0xFF000000u | NOIR);
	if (jeu != jeu_fond)
	{
		rang = rang == F_FOND ? F_FOND_AVANT : F_FOND;
		debut_fond = jeu_fond < 0 ? SDL_GetTicks() - 1000 : SDL_GetTicks();
		jeu_fond = jeu;
	}
	double t = (SDL_GetTicks() - debut_fond) / 450.0;
	t = t > 1 ? 1 : t;
	if (flou)
		ecran_charger(rang, flou, fl, fh, 1);
	const float y0 = -(float)H * 0.06f, y1 = (float)H * 1.06f;
	const point plein[4] = { { 0, y1 }, { (float)L, y1 }, { 0, y0 }, { (float)L, y0 } };
	for (int passe = 0; passe < 2; passe++)
	{
		const uint32_t c = teinte(0xA4AAC0u, 1, passe ? t : 1 - t);
		if (c >> 24 && (!passe || flou))
			tendre(passe ? rang : rang == F_FOND ? F_FOND_AVANT : F_FOND, plein, 0, 1, 0, 1, c, c, 1);
	}
	ecran_degrade((SDL_Rect){ 0, 0, L, H / 3 }, 0xA0000000u | NOIR, NOIR, 1);
}

void carrousel_dessiner(const menu_vue *v, const menu_dessin *d, int jeu_ouvert, menu_zones *z)
{
	int L = 0, H = 0;
	const int n = v->n < JEUX ? v->n : JEUX;
	const Uint32 t = SDL_GetTicks();
	double dt = (t - avant) / 1000.0;
	avant = t;
	ecran_taille(&L, &H);
	if (n < 1 || H < 1)
		return;
	const double K = H / 800.0 < L / 1280.0 ? H / 800.0 : L / 1280.0;
	if (neuf || dt > 0.25)
		dt = neuf ? 0 : 0.25;
	neuf = 0;
	vitrines_avancer(dt * 1000);
	/* la caméra : vers la borne choisie, par le plus court */
	if (v->choisi != choisi_avant)
	{
		int pas = v->choisi - modulo((int)floor(cible_pos + 0.5), n);
		pas = pas > n / 2 ? pas - n : pas < -(n / 2) ? pas + n : pas;
		cible_pos += pas;
		choisi_avant = v->choisi;
	}
	pos += (cible_pos - pos) * (1 - exp(-dt * 9));
	if (fabs(cible_pos - pos) < 0.0015)
		pos = cible_pos;
	const double temps = (t - debut_zoom) / 1000.0;
	double ouvert = zoom_sens && temps < OUVERTURE ? temps / OUVERTURE : zoom_sens ? 1 : 0;
	ouvert = ouvert * ouvert * (3 - 2 * ouvert);
	if (zoom_sens < 0)
	{
		ouvert = 1 - ouvert;
		if (temps >= OUVERTURE)
		{
			zoom_sens = 0;
			refermee = t;
		}
	}
	const int jeu = v->choisi >= 0 && v->choisi < n ? v->choisi : 0;
	int il[JEUX] = { 0 }, ih[JEUX] = { 0 };
	const uint32_t *image[JEUX] = { NULL };
	for (int i = 0; i < n; i++)
		image[i] = vitrine_demo(i, &il[i], &ih[i]);
	/* le jeu ouvert : l'image de sa partie pendant que son écran se referme ou s'ouvre, sa démonstration entre les deux */
	const uint32_t *const partie = jeu_ouvert >= 0 && jeu_ouvert < n && d->image ? menu_images_jeu(d->image, d->image_l, d->image_h, 0) : NULL;
	const int revient = partie && jeu == jeu_ouvert;
	double pause = !partie ? 0 : !image[jeu_ouvert] || zoom_sens < 0 ? 1 : 1 - (t - refermee) / (REPRISE * 1000);
	if (revient && zoom_sens > 0)
		pause = pause > temps / (OUVERTURE / 2) ? pause : temps / (OUVERTURE / 2);
	if (partie && !image[jeu_ouvert])
	{
		il[jeu_ouvert] = d->image_l;
		ih[jeu_ouvert] = d->image_h;
	}
	const int al = il[jeu] < ih[jeu] ? 3 : 4, ah = 7 - al;
	if (!image[jeu])
		tenir = 0;
	/* le son de la borne choisie : en fond, puis au niveau du jeu quand l'écran s'ouvre ; revenir à sa partie l'éteint */
	const double fin = zoom_sens > 0 && tenir && temps > OUVERTURE + TENUE ? (temps - OUVERTURE - TENUE) / NOIRCIT : 0;
	menu_audio_scene(jeu, vitrine_demo_temps(jeu), revient ? 0 : ouvert, revient ? 1 - ouvert : fin < 1 ? 1 - fin : 0);
	if (zoom_sens > 0 && ouvert >= 1 && (image[jeu] || revient))
	{
		/* l'écran est ouvert : la démonstration, montrée comme le sera le jeu */
		ecran_dessiner(revient ? partie : image[jeu], revient ? d->image_l : il[jeu], revient ? d->image_h : ih[jeu], al, ah);
		if (fin > 0)
			ecran_panneau((SDL_Rect){ 0, 0, L, H }, teinte(0, 0, fin));
		return;
	}
	for (int i = 0; i < n; i++)
	{
		charger(i);
		if (image[i])
			ecran_charger(F_ECRAN + i, image[i], il[i], ih[i], 1);
	}
	if (pause > 0)
		ecran_charger(F_PAUSE, partie, d->image_l, d->image_h, 1);
	/* la taille d'un point : entière ; la borne de devant dépasse au plus un peu en bas */
	const double s = floor((double)H / HAUTEUR + 0.4) < 1 ? 1 : floor((double)H / HAUTEUR + 0.4);
	const double haut = H - HAUTEUR * s > 40 * K - 4 * s ? H - HAUTEUR * s : 40 * K - 4 * s;
	double pas = L / 2.0 - 84 * s - 10;
	pas = pas < 152 * s ? 152 * s : pas > 185 * s ? 185 * s : pas;
	const double cx = L / 2.0, cy = haut + 114 * s;
	/* l'ouverture de l'écran (ou sa fermeture) : toute la scène grandit jusqu'à ce qu'il prenne la place du jeu */
	zoom_ox = zoom_x = cx;
	zoom_oy = zoom_y = cy;
	zoom_l = zoom_h = 1;
	const pose devant = placer(jeu, 0, s, cx, cy, pas);
	point q[4];
	const SDL_Rect but = ecran_rectangle_pour(il[jeu] ? il[jeu] : 4, ih[jeu] ? ih[jeu] : 3, al, ah);
	if (ouvert > 0)
	{
		const point bg = coin(&devant, devant.vue->ecran[0]), hd = coin(&devant, devant.vue->ecran[3]);
		zoom_ox = (bg.x + hd.x) / 2;
		zoom_oy = (bg.y + hd.y) / 2;
		zoom_x = zoom_ox + (but.x + but.w / 2.0 - zoom_ox) * ouvert;
		zoom_y = zoom_oy + (but.y + but.h / 2.0 - zoom_oy) * ouvert;
		zoom_l = pow(but.w / (double)(hd.x - bg.x), ouvert);
		zoom_h = pow(but.h / (double)(bg.y - hd.y), ouvert);
	}
	fond(jeu, image[jeu] ? image[jeu] : revient ? partie : NULL, il[jeu], ih[jeu], L, H);
	/* les bornes, de la plus lointaine à celle de devant */
	const int centre = (int)floor(pos + 0.5);
	for (int r = 3; r >= 0; r--)
		for (int cote = r ? -1 : 1; cote <= 1; cote += 2)
		{
			const int rang = centre + r * cote, i = modulo(rang, n);
			const double ecart = rang - pos, loin = fabs(ecart);
			if (loin > 2.9)
				continue;
			const pose p = placer(i, ecart, s, cx, cy, pas);
			if (r == 0)
			{
				/* (sa lueur, et son ombre sur les voisines) */
				const double force = loin < 0.5 ? 1 - 2 * loin : 0;
				lueur(cx, cy, 190 * s, 150 * s, vitrine_accent(i), 0.30 * force * (1 - ouvert));
				for (int o = 1; o <= 10 && p.vue->points; o++)
				{
					const double e = 1.5 * o * s;
					const pose ombre = { p.vue, p.x - e, p.y - e / 2, p.sx + 2 * e / p.vue->l, p.sy + e / p.vue->h };
					point q4[4];
					const float bords[4][2] = { { 0, (float)p.vue->h }, { (float)p.vue->l, (float)p.vue->h }, { 0, 0 }, { (float)p.vue->l, 0 } };
					for (int k = 0; k < 4; k++)
						q4[k] = coin(&ombre, bords[k]);
					tendre(F_FACE + i, q4, 0, 1, 0, 1, teinte(0, 1, 0.12 * force), teinte(0, 1, 0.12 * force), 1);
				}
			}
			dessiner_borne(i, &p, loin < 1 ? 1 - 0.5 * loin : 0.5 - 0.2 * (loin - 1), image[i] != NULL, i == jeu_ouvert ? pause : 0);
			if (v->choisi == i && loin < 1.6)
				z->elements[i] = (SDL_Rect){ (int)(p.sx > 0 ? p.x + p.vue->gauche * p.sx : p.x + p.vue->droite * p.sx), (int)p.y,
					(int)((p.vue->droite - p.vue->gauche) * fabs(p.sx)), (int)(p.vue->h * p.sy) };
			else if (r == 1 && n > 2)
				z->elements[i] = (SDL_Rect){ ecart < 0 ? 0 : (int)(cx + 91 * s), (int)p.y, (int)(L / 2.0 - 91 * s), (int)(p.vue->h * p.sy) };
		}
	if (ouvert > 0)
	{
		/* la fin du mouvement : la borne s'efface, il reste l'image du jeu dans le noir */
		const double f = ouvert < 0.5 ? 0 : (ouvert - 0.5) * 2;
		for (int i = 0; i < 4; i++)
			q[i] = coin(&devant, devant.vue->ecran[i]);
		ecran_panneau((SDL_Rect){ 0, 0, L, H }, teinte(0, 0, f));
		if (image[jeu] || revient)
			tendre(revient ? F_PAUSE : F_ECRAN + jeu, q, 0, 1, 0, 1, teinte(0xFFFFFFu, 1, f), teinte(0xFFFFFFu, 1, f), 1);
		return;
	}
	/* le titre en haut ; l'aide, les points et les boutons en bas, sur un voile */
	ecran_degrade((SDL_Rect){ 0, H - (int)(120 * K), L, (int)(120 * K) }, NOIR, 0xF0000000u | NOIR, 1);
	const int k2 = (int)(2 * K + 0.45) < 1 ? 1 : (int)(2 * K + 0.45);
	menu_texte(d, (L - menu_texte_largeur(d, k2, v->titre)) / 2, (int)(16 * K), k2, 0xAAB4CCu, v->titre);
	menu_texte(d, (int)(44 * K), H - (int)(36 * K), k2, 0x98A2B8u, v->aide);
	for (int i = 0; i < n; i++)
	{
		const int c = (int)(10 * K), x = (int)((44 + 24 * i) * K);
		ecran_panneau((SDL_Rect){ x, H - (int)(66 * K), c, c }, i == jeu ? 0xFF000000u | vitrine_accent(i) : 0x60FFFFFFu);
	}
	menu_dessin b = *d;
	b.accent = vitrine_accent(jeu);
	menu_boutons(v, &b, L - (int)(44 * K), H - (int)(36 * K), K);
}
