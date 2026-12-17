/*
 * frontal : le lecteur du jukebox à l'écran, à droite de la liste : le morceau, son spectre, son profil et où il en est.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/menu_dessin.h"

#include "frontal/ecran.h"
#include "frontal/lecteur.h"
#include "frontal/textes_menu.h"

#include <stdio.h>

#define CLAIR 0xE8EEF8u
#define GRIS 0x98A2B8u
#define CASES 17                        /* les cases d'une barre du spectre */

static double K;
#define M(v) ((int)((v) * K + 0.5))

static int lettre(int k)
{
	const int n = (int)(k * K + 0.45);
	return n < 1 ? 1 : n;
}

static void temps(char *t, size_t taille, double s)
{
	snprintf(t, taille, "%d:%02d", (int)s / 60, (int)s % 60);
}

void menu_dessiner_lecteur(const menu_vue *m, const menu_dessin *d, int x0, int largeur, double echelle)
{
	const lecteur_vue *v = m->lecteur;
	K = echelle;
	const int l = largeur - x0 - M(50), k = lettre(2);
	int y = M(118);
	ecran_panneau((SDL_Rect){ x0 - M(26), M(84), l + M(52), M(552) }, 0xEC000000u | menu_meler(0x05070Cu, d->accent, 8));
	/* le genre et le nom */
	menu_texte(d, x0, y, k, GRIS, m->joue_genre);
	if (v->pause)
		menu_texte(d, x0 + l - menu_texte_largeur(d, k, TM(TM_PAUSE)), y, k, d->accent, TM(TM_PAUSE));
	y += M(30);
	const char *nom = m->joue[0] ? m->joue : TM(TM_AUCUN_MORCEAU);
	int kn = lettre(4);
	while (kn > 1 && menu_texte_largeur(d, kn, nom) > l)
		kn--;
	menu_texte(d, x0, y + (lettre(4) - kn) * 4, kn, m->joue[0] ? d->accent : GRIS, nom);
	y += M(66);
	/* le spectre, en cases comme un vumètre */
	const int hc = M(12) > 2 ? M(12) : 2, ec = M(3) > 0 ? M(3) : 1;
	for (int b = 0; b < LECTEUR_BANDES; b++)
	{
		const int x = x0 + l * b / LECTEUR_BANDES, w = l * (b + 1) / LECTEUR_BANDES - l * b / LECTEUR_BANDES - ec;
		const int allumees = (int)(v->bandes[b] * CASES + 0.5);
		for (int c = 0; c < CASES; c++)
		{
			const uint32_t vif = c < CASES * 2 / 3 ? menu_meler(menu_meler(0x05070Cu, d->accent, 110), d->accent, 255 * c * 3 / (CASES * 2))
				: menu_meler(d->accent, 0xFFFFFFu, 255 * (c - CASES * 2 / 3) * 3 / CASES);
			ecran_panneau((SDL_Rect){ x, y + (CASES - 1 - c) * hc, w, hc - ec }, c < allumees ? 0xFF000000u | vif : 0x14FFFFFFu);
		}
	}
	y += CASES * hc + M(26);
	/* le profil du morceau : entendu, à venir, pas encore relevé ; là où la boucle commence */
	const int hp = M(84), n = LECTEUR_PROFIL;
	const double part = v->duree > 0 ? v->temps / v->duree : 0;
	float haut = 0.05f;
	for (int i = 0; i < n; i++)
		haut = v->profil[i] > haut ? v->profil[i] : haut;
	for (int i = 0; i < n; i++)
	{
		const int x = x0 + l * i / n, w = l * (i + 1) / n - l * i / n - 1;
		const int h = v->profil[i] < 0 || v->duree <= 0 ? M(2) : M(3) + (int)(v->profil[i] / haut * (float)(hp - M(3)));
		const uint32_t c = v->duree > 0 && i < part * n ? 0xFF000000u | d->accent : v->profil[i] < 0 ? 0x40FFFFFFu
			: 0xFF000000u | menu_meler(0x05070Cu, GRIS, 130);
		ecran_panneau((SDL_Rect){ x, y + (hp - h) / 2, w > 0 ? w : 1, h > 0 ? h : 1 }, c);
	}
	if (v->duree > 0)
		ecran_panneau((SDL_Rect){ x0 + (int)(l * (part < 1 ? part : 1)), y - M(6), M(3) > 0 ? M(3) : 1, hp + M(12) }, 0xFF000000u | CLAIR);
	y += hp + M(16);
	char t[32];
	if (v->duree > 0)
	{
		temps(t, sizeof(t), v->temps);
		menu_texte(d, x0, y, k, CLAIR, t);
		temps(t, sizeof(t), v->duree + 0.5);
		menu_texte(d, x0 + l - menu_texte_largeur(d, k, t), y, k, GRIS, t);
		if (v->boucle && v->entree > 1)
		{
			/* (l'entrée ne revient pas : un repère où la boucle commence) */
			const int x = x0 + (int)(l * v->entree / v->duree);
			ecran_panneau((SDL_Rect){ x, y - M(16) - hp, M(2) > 0 ? M(2) : 1, hp + M(10) }, 0x90000000u | CLAIR);
			menu_texte(d, x + M(6), y, k, GRIS, TM(TM_BOUCLE));
		}
		else if (v->tour > 1)
		{
			snprintf(t, sizeof(t), TM(TM_PASSAGE), v->tour);
			menu_texte(d, x0 + (l - menu_texte_largeur(d, k, t)) / 2, y, k, GRIS, t);
		}
	}
	y += M(40);
	/* les deux modes : la touche et ce qu'elle change, allumé quand il l'est */
	static const struct { const char *touche; int mot; } MODES[2] = { { "X", TM_REPETER }, { "Y", TM_HASARD } };
	for (int i = 0, x = x0; i < 2; i++)
	{
		const int oui = i ? v->hasard : v->repeter, b = M(7), lt = menu_texte_largeur(d, k, MODES[i].touche);
		ecran_panneau((SDL_Rect){ x, y - b, lt + 2 * b, 8 * k + 2 * b }, oui ? 0xFF000000u | d->accent : 0x50FFFFFFu);
		ecran_texte_borne(x + b, y, k, 0x05070Cu, oui ? d->accent : 0x50FFFFFFu, d->police, MODES[i].touche);
		x += lt + 3 * b;
		x += menu_texte(d, x, y, k, oui ? d->accent : GRIS, TM(MODES[i].mot)) + M(36);
	}
}
