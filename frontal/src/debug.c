/*
 * frontal : la barre de debug (voir debug.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/debug.h"

#include "frontal/ecran.h"
#include "frontal/entrees.h"
#include "frontal/menu_dessin.h"
#include "frontal/textes.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OUTILS 48
#define MESURES 240                     /* les trames des graphiques */
#define CHANGEMENTS 14                  /* les lignes de « Ce qui change » */
#define CLAIR 0xE8EEF8u
#define GRIS 0x98A2B8u
#define FOND 0x05070Cu
#define ROUGE 0xFF5040u

static const frontal_machine *machine;
static const frontal_greffon *greffon;
static debug_destinations destinations;
static const frontal_outil *outils[OUTILS];
static int n_outils;

static int ouvert, court, groupe, choisi, demandes;
static int ralenti, changements, aller, invulnerable, rythme, lenteurs, voix, calques;

static debug_mesures mesures[MESURES];
static uint32_t n_mesures;
static uint8_t *memoire;
static int memoire_prise;
static char lignes[CHANGEMENTS][64];
static int n_lignes, n_changes;

/* ---- les outils de tous les jeux ---- */

static const char *texte_ralenti(int i, int langue)
{
	static const char *const T[3][FRONTAL_LANGUES] = { { "non", "off" }, { "50 %", "50%" }, { "25 %", "25%" } };
	return T[i][langue];
}

static const char *texte_destination(int i, int langue)
{
	const char *n = destinations.nom(i, langue);
	return n ? n : langue ? "(not ready)" : "(pas prêt)";
}

/* tous, sans chacun, puis chacun seul */
static const char *texte_calques(int i, int langue)
{
	static char t[48];
	const int n = machine->n_calques;
	if (!i)
		return langue ? "all" : "tous";
	snprintf(t, sizeof(t), i <= n ? langue ? "no %s" : "sans %s" : langue ? "%s only" : "%s seul", machine->calques[(i - 1) % n]);
	return t;
}

static int agir_image(int v) { (void)v; demandes |= DEBUG_IMAGE; return 0; }
static int agir_reculer(int v) { (void)v; demandes |= DEBUG_RECULER; return 0; }
static int agir_ralenti(int v) { (void)v; demandes |= DEBUG_VITESSE; return 0; }
static int agir_aller(int v) { demandes |= destinations.nom(v, 0) ? DEBUG_ALLER : 0; return 0; }
static int agir_invulnerable(int v) { (void)v; demandes |= DEBUG_INVULNERABLE | DEBUG_CHANGE; return 0; }
static int agir_calques(int v)
{
	const int n = machine->n_calques;
	machine->sans_calques(machine->contexte, !v ? 0 : v <= n ? 1u << (v - 1) : ((1u << n) - 1) & ~(1u << (v - 1 - n)));
	/* (figé : l'image se refait en avançant d'une trame) */
	demandes |= court ? 0 : DEBUG_IMAGE;
	return 0;
}

static frontal_outil COMMUNS[] = {
	{ DEBUG_PAS, OUTIL_ACTION, { "Image suivante", "Next frame" }, { "Une image de plus. Gâchette droite : pareil, et tenue, en continu.", "One more frame. Right trigger does it too; hold it to keep going." },
		NULL, 0, NULL, agir_image },
	{ DEBUG_PAS, OUTIL_ACTION, { "Image d'avant", "Previous frame" }, { "Une image en arrière. Gâchette gauche : pareil, et tenue, en continu.", "One frame back. Left trigger does it too; hold it to keep going." },
		NULL, 0, NULL, agir_reculer },
	{ DEBUG_PAS, OUTIL_REGLAGE, { "Ralenti", "Slow motion" }, { "La vitesse du jeu, son compris.", "The game's speed, sound included." },
		&ralenti, 3, texte_ralenti, agir_ralenti },
	{ DEBUG_PAS, OUTIL_BASCULE, { "Ce qui change", "What changes" }, { "Les valeurs de la mémoire du jeu que la dernière image a changées.",
		"The values the last frame changed in the game's memory." }, &changements, 0, NULL, NULL },
	{ DEBUG_AGIR, OUTIL_CHOIX, { "Aller à", "Go to" }, { "Repartir de là. La partie en cours s'arrête.", "Start from there. The current game ends." },
		&aller, 0, texte_destination, agir_aller },
	{ DEBUG_AGIR, OUTIL_BASCULE, { "Invulnérable", "Invincible" }, { "L'interrupteur de la borne.", "The arcade board's own switch." },
		&invulnerable, 0, NULL, agir_invulnerable },
	{ DEBUG_VERIFIER, OUTIL_BASCULE, { "Rythme", "Timing" }, { "Le temps de chaque image : la borne, le dessin, le son en avance.",
		"Time per frame: the board, drawing, sound ahead." }, &rythme, 0, NULL, NULL },
	{ DEBUG_VERIFIER, OUTIL_BASCULE, { "Ralentissements", "Slowdowns" }, { "Les images où la borne d'origine ralentit.", "The frames where the arcade board slows down." },
		&lenteurs, 0, NULL, NULL },
	{ DEBUG_VERIFIER, OUTIL_BASCULE, { "Voix du son", "Sound voices" }, { "La note et le niveau de chaque voix.", "Each voice's note and level." },
		&voix, 0, NULL, NULL },
	{ DEBUG_VERIFIER, OUTIL_REGLAGE, { "Calques", "Layers" }, { "Les plans et les sprites, un par un.", "Background layers and sprites, one by one." },
		&calques, 0, texte_calques, agir_calques },
};

/* (un groupe sans outil pour ce jeu ne se montre pas) */
static int present(int g)
{
	for (int i = 0; i < n_outils; i++)
		if (outils[i]->groupe == g)
			return 1;
	return 0;
}

void debug_brancher(const frontal_machine *m, const frontal_greffon *g, debug_destinations d, int a_invulnerable)
{
	machine = m;
	greffon = g;
	destinations = d;
	n_outils = 0;
	ralenti = invulnerable = 0;
	aller = aller < d.n ? aller : 0;
	if (calques && m->sans_calques)
		m->sans_calques(m->contexte, 0);
	calques = 0;
	for (int gr = 0; gr < DEBUG_GROUPES; gr++)
	{
		for (size_t i = 0; i < sizeof(COMMUNS) / sizeof(COMMUNS[0]); i++)
		{
			frontal_outil *o = &COMMUNS[i];
			if (o->valeur == &aller)
				o->n = d.n;
			if (o->valeur == &calques)
				o->n = m->sans_calques ? 1 + 2 * m->n_calques : 0;
			if (o->groupe != gr || ((o->genre == OUTIL_CHOIX || o->genre == OUTIL_REGLAGE) && !o->n) || (o->valeur == &invulnerable && !a_invulnerable)
				|| (o->valeur == &voix && !m->voix) || (o->valeur == &changements && !(g && g->memoire_taille)))
				continue;
			if (n_outils < OUTILS)
				outils[n_outils++] = o;
		}
		for (int i = 0; g && i < g->n_outils && n_outils < OUTILS; i++)
			if (g->outils[i].groupe == gr)
				outils[n_outils++] = &g->outils[i];
	}
	free(memoire);
	memoire = g && g->memoire_taille ? malloc(g->memoire_taille) : NULL;
	memoire_prise = n_lignes = n_changes = 0;
	n_mesures = 0;
	groupe = present(groupe) ? groupe : DEBUG_PAS;
}

/* ---- l'état ---- */

void debug_ouvrir(void)
{
	ouvert = 1;
	court = 0;
	demandes = 0;
	entrees_navigation_vider();
	entrees_retenir(1);
}

void debug_fermer(void)
{
	ouvert = court = 0;
	entrees_retenir(0);
}

int debug_ouvert(void) { return ouvert; }
int debug_court(void) { return court; }
int debug_vitesse(void) { return ralenti == 1 ? 50 : ralenti == 2 ? 25 : 0; }
int debug_destination(void) { return aller; }
int debug_invulnerable(void) { return invulnerable; }

int debug_montre(void)
{
	for (int i = 0; i < n_outils; i++)
		if (outils[i]->groupe == DEBUG_COMPRENDRE && outils[i]->valeur && *outils[i]->valeur)
			return 1;
	return 0;
}

/* Le rang dans 'outils' de l'outil k du groupe ; *n : combien il en a */
static int du_groupe(int k, int *n)
{
	int rang = -1;
	*n = 0;
	for (int i = 0; i < n_outils; i++)
		if (outils[i]->groupe == groupe && (*n)++ == k)
			rang = i;
	return rang;
}

static void activer(const frontal_outil *o)
{
	if (o->genre == OUTIL_BASCULE)
		*o->valeur = !*o->valeur;
	else if (o->genre == OUTIL_REGLAGE)
		*o->valeur = 0;
	if (o->agir && o->agir(o->valeur ? *o->valeur : 0))
		demandes |= DEBUG_CHANGE;
}

int debug_traiter(void)
{
	static Uint32 depuis, repetee;
	static int tenue;
	int nav;
	demandes = 0;
	while (ouvert && (nav = entrees_navigation()) != NAV_RIEN)
	{
		int n;
		const int rang = du_groupe(choisi, &n);
		const frontal_outil *o = rang >= 0 ? outils[rang] : NULL;
		switch (nav)
		{
		case NAV_GAUCHE: choisi = n ? (choisi + n - 1) % n : 0; break;
		case NAV_DROITE: choisi = n ? (choisi + 1) % n : 0; break;
		case NAV_ONGLET_GAUCHE:
		case NAV_ONGLET_DROIT:
			do
				groupe = (groupe + (nav == NAV_ONGLET_DROIT ? 1 : DEBUG_GROUPES - 1)) % DEBUG_GROUPES;
			while (n_outils && du_groupe(0, &n) < 0);
			choisi = 0;
			break;
		case NAV_HAUT:
		case NAV_BAS:
			if (o && o->n && (o->genre == OUTIL_CHOIX || o->genre == OUTIL_REGLAGE))
			{
				*o->valeur = (*o->valeur + (nav == NAV_HAUT ? 1 : o->n - 1)) % o->n;
				if (o->genre == OUTIL_REGLAGE && o->agir && o->agir(*o->valeur))
					demandes |= DEBUG_CHANGE;
			}
			break;
		case NAV_VALIDER:
			if (o)
				activer(o);
			break;
		case NAV_EFFACER: court = !court; demandes |= DEBUG_COURIR; break;
		case NAV_SUIVANTE: demandes |= court ? 0 : DEBUG_IMAGE; break;
		case NAV_PRECEDENTE: demandes |= court ? 0 : DEBUG_RECULER; break;
		case NAV_RETOUR: demandes |= DEBUG_FERMER; break;
		default: break;
		}
	}
	/* une gâchette tenue : les images défilent */
	const int g = ouvert && !court ? entrees_gachettes() : 0;
	const Uint32 t = SDL_GetTicks();
	if (g != tenue)
		depuis = t;
	tenue = g;
	if (g && t - depuis > 320 && t - repetee > 45)
	{
		repetee = t;
		demandes |= g > 0 ? DEBUG_IMAGE : DEBUG_RECULER;
	}
	return demandes;
}

/* ---- les mesures et la mémoire ---- */

int debug_avant(void)
{
	const int ecrit = greffon && greffon->tenir ? greffon->tenir(greffon->contexte) : 0;
	memoire_prise = changements && memoire;
	for (uint32_t i = 0; memoire_prise && i < greffon->memoire_taille; i++)
		memoire[i] = (uint8_t)machine->lire(machine->contexte, greffon->memoire + i);
	return ecrit;
}

static void comparer(void)
{
	n_lignes = n_changes = 0;
	/* d'abord ce qui a un nom, puis le reste */
	for (int passe = 0; passe < 2; passe++)
		for (uint32_t i = 0; i < greffon->memoire_taille; i++)
		{
			const uint32_t a = greffon->memoire + i;
			const int v = machine->lire(machine->contexte, a);
			const int mot = !(i & 1) && i + 1 < greffon->memoire_taille;
			const int haut = mot ? machine->lire(machine->contexte, a + 1) : 0;
			if (v == memoire[i] && (!mot || haut == memoire[i + 1]))
			{
				i += (uint32_t)mot;
				continue;
			}
			char nom[40] = "";
			const char *n = greffon->nom ? greffon->nom(a) : NULL;
			snprintf(nom, sizeof(nom), "%s", n ? n : "");
			const int en_mot = mot && !(greffon->nom && greffon->nom(a + 1));
			n_changes += !passe;
			if ((nom[0] != 0) == !passe && n_lignes < CHANGEMENTS)
			{
				if (en_mot)
					snprintf(lignes[n_lignes++], sizeof(lignes[0]), "%05X %-17.17s %04X > %04X", (unsigned)a, nom,
						(unsigned)(memoire[i] | memoire[i + 1] << 8), (unsigned)(v | haut << 8));
				else
					snprintf(lignes[n_lignes++], sizeof(lignes[0]), "%05X %-17.17s %02X > %02X", (unsigned)a, nom, (unsigned)memoire[i], (unsigned)v);
			}
			i += (uint32_t)en_mot;
		}
}

void debug_apres(const debug_mesures *m)
{
	mesures[n_mesures++ % MESURES] = *m;
	if (memoire_prise)
		comparer();
	memoire_prise = 0;
}

/* ---- le dessin ---- */

static double K;
#define M(v) ((int)((v) * K + 0.5))

typedef struct panneau { int x, y, l, k, pas; } panneau;

/* Un panneau de plus, sous les précédents : son titre ; *y descend */
static panneau ouvrir_panneau(int *y, int L, int hauteur, const char *titre, uint32_t accent)
{
	const int k = M(2) > 0 ? M(2) : 1;
	const panneau p = { L - M(462), *y, M(450), k, M(18) };
	ecran_panneau((SDL_Rect){ p.x, p.y, p.l, hauteur + M(34) }, 0xD8000000u | FOND);
	ecran_panneau((SDL_Rect){ p.x, p.y, M(3) > 0 ? M(3) : 1, hauteur + M(34) }, 0xFF000000u | accent);
	ecran_texte(p.x + M(12), p.y + M(8), k, accent, titre);
	*y += hauteur + M(42);
	return p;
}

static const debug_mesures *mesure(int avant)
{
	return avant < (int)n_mesures && avant < MESURES ? &mesures[(n_mesures - 1 - (uint32_t)avant) % MESURES] : NULL;
}

static void panneau_rythme(int *y, int L, int langue, uint32_t accent)
{
	char t[96];
	const panneau p = ouvrir_panneau(y, L, M(106), langue ? "Timing" : "Rythme", accent);
	const debug_mesures *m = mesure(0);
	float pire = 0, somme = 0;
	int n = 0, sautees = 0;
	for (const debug_mesures *q; n < MESURES && (q = mesure(n)) != NULL; n++)
	{
		const float s = q->emulation + q->dessin;
		pire = s > pire ? s : pire;
		somme += s;
		sautees += q->sautee;
	}
	if (!m)
		return;
	snprintf(t, sizeof(t), langue ? "board %.1f ms  drawing %.1f ms" : "borne %.1f ms  dessin %.1f ms", (double)m->emulation, (double)m->dessin);
	ecran_texte(p.x + M(12), p.y + M(28), p.k, CLAIR, t);
	snprintf(t, sizeof(t), langue ? "average %.1f  worst %.1f of %.1f ms" : "moyenne %.1f  pire %.1f sur %.1f ms", (double)(somme / (float)n), (double)pire,
		(double)m->budget);
	ecran_texte(p.x + M(12), p.y + M(46), p.k, GRIS, t);
	snprintf(t, sizeof(t), langue ? "sound ahead %.0f ms  skipped %d" : "son en avance %.0f ms  sautées %d", (double)m->file, sautees);
	ecran_texte(p.x + M(12), p.y + M(64), p.k, GRIS, t);
	/* chaque image, sur la hauteur d'une trame du jeu */
	const int bas = p.y + M(132), h = M(46), l = p.l - M(24);
	ecran_panneau((SDL_Rect){ p.x + M(12), bas - h, l, 1 }, 0x60FFFFFFu);
	for (int i = 0; i < n; i++)
	{
		const debug_mesures *q = mesure(i);
		const float s = (q->emulation + q->dessin) / q->budget;
		const int b = (int)((s > 1 ? 1 : s) * (float)h);
		const int x1 = p.x + M(12) + l * (MESURES - 1 - i) / MESURES, x2 = p.x + M(12) + l * (MESURES - i) / MESURES;
		ecran_panneau((SDL_Rect){ x1, bas - b, x2 - x1 > 0 ? x2 - x1 : 1, b > 0 ? b : 1 }, 0xFF000000u | (s > 1 || q->sautee ? ROUGE : accent));
	}
}

static void panneau_lenteurs(int *y, int L, int langue, uint32_t accent)
{
	char t[96];
	const panneau p = ouvrir_panneau(y, L, M(52), langue ? "Slowdowns" : "Ralentissements", accent);
	int n = 0, lentes = 0, connue = 0;
	for (const debug_mesures *q; n < MESURES && (q = mesure(n)) != NULL; n++)
	{
		lentes += q->ralentie > 0;
		connue |= q->ralentie >= 0;
	}
	if (!connue)
		snprintf(t, sizeof(t), "%s", langue ? "only during a game" : "seulement en partie");
	else
		snprintf(t, sizeof(t), langue ? "%d frames of the last %d" : "%d images sur les %d dernières", lentes, n);
	ecran_texte(p.x + M(12), p.y + M(28), p.k, CLAIR, t);
	const int l = p.l - M(24), h = M(20), haut = p.y + M(54);
	ecran_panneau((SDL_Rect){ p.x + M(12), haut, l, h }, 0x20FFFFFFu);
	for (int i = 0; i < n; i++)
		if (mesure(i)->ralentie > 0)
		{
			const int x1 = p.x + M(12) + l * (MESURES - 1 - i) / MESURES, x2 = p.x + M(12) + l * (MESURES - i) / MESURES;
			ecran_panneau((SDL_Rect){ x1, haut, x2 - x1 > 0 ? x2 - x1 : 1, h }, 0xFF000000u | ROUGE);
		}
}

static void panneau_voix(int *y, int L, int langue, uint32_t accent)
{
	static const char *const NOTES[12][FRONTAL_LANGUES] = { { "do", "C" }, { "do#", "C#" }, { "ré", "D" }, { "ré#", "D#" }, { "mi", "E" }, { "fa", "F" },
		{ "fa#", "F#" }, { "sol", "G" }, { "sol#", "G#" }, { "la", "A" }, { "la#", "A#" }, { "si", "B" } };
	frontal_voix v[24];
	static float niveaux[24];
	const int n = machine->voix(machine->contexte, v, 24);
	const panneau p = ouvrir_panneau(y, L, n * M(18) + M(4), langue ? "Sound voices" : "Voix du son", accent);
	for (int i = 0; i < n; i++)
	{
		const int yl = p.y + M(28) + i * p.pas, x = p.x + M(150), l = p.l - M(162);
		char t[24] = "";
		/* (le niveau retombe en douceur une fois la touche relâchée) */
		niveaux[i] = v[i].jouee ? (float)v[i].niveau : niveaux[i] * 0.88f;
		if (v[i].note >= 0)
			snprintf(t, sizeof(t), "%s%d", NOTES[v[i].note % 12][langue], v[i].note / 12 - 1);
		ecran_texte(p.x + M(12), yl, p.k, v[i].jouee ? CLAIR : GRIS, v[i].nom);
		ecran_texte(p.x + M(84), yl, p.k, v[i].jouee ? accent : GRIS, t);
		ecran_panneau((SDL_Rect){ x, yl + M(2), l, M(10) }, 0x20FFFFFFu);
		ecran_panneau((SDL_Rect){ x, yl + M(2), (int)((float)l * niveaux[i] / 100), M(10) }, 0xFF000000u | (v[i].jouee ? accent : menu_meler(FOND, accent, 120)));
	}
}

/* (au-dessus de 'bas') */
static void panneau_changements(int *y, int L, int bas, int langue, uint32_t accent)
{
	char t[64];
	snprintf(t, sizeof(t), langue ? "What changes (%d)" : "Ce qui change (%d)", n_changes);
	const int place = (bas - *y - M(46)) / M(18), n = n_lignes < place ? n_lignes : place > 1 ? place : 1;
	const panneau p = ouvrir_panneau(y, L, (n ? n : 1) * M(18) + M(4), t, accent);
	for (int i = 0; i < n; i++)
		ecran_texte(p.x + M(12), p.y + M(28) + i * p.pas, p.k, CLAIR, lignes[i]);
	if (!n_lignes)
		ecran_texte(p.x + M(12), p.y + M(28), p.k, GRIS, langue ? "nothing yet" : "rien encore");
}

void debug_dessiner(const frontal_police *police, uint32_t accent, SDL_Rect image)
{
	static const char *const GROUPES[DEBUG_GROUPES][FRONTAL_LANGUES] = { { "Pas à pas", "Step by step" }, { "Comprendre", "Understand" },
		{ "Agir", "Act" }, { "Vérifier", "Check" } };
	int L = 0, H = 0;
	const int langue = textes_langue_courante();
	(void)image;
	ecran_taille(&L, &H);
	K = H / 800.0 < L / 1280.0 ? H / 800.0 : L / 1280.0;
	int y = M(12);
	if (rythme)
		panneau_rythme(&y, L, langue, accent);
	if (lenteurs)
		panneau_lenteurs(&y, L, langue, accent);
	if (voix && machine->voix)
		panneau_voix(&y, L, langue, accent);
	if (changements && greffon && greffon->memoire_taille)
		panneau_changements(&y, L, H - (ouvert ? M(132) : 0), langue, accent);
	if (!ouvert)
		return;
	/* la barre, en bas : les groupes, les outils du groupe, l'aide */
	const menu_dessin d = { police, 0, accent, 0, 0, NULL, 0, 0 };
	const int k = M(2) > 0 ? M(2) : 1, h = M(132), haut = H - h, marge = M(24);
	ecran_panneau((SDL_Rect){ 0, haut, L, h }, 0xF0000000u | menu_meler(FOND, accent, 14));
	ecran_panneau((SDL_Rect){ 0, haut, L, M(2) > 0 ? M(2) : 1 }, 0xFF000000u | accent);
	int x = marge;
	for (int i = 0; i < DEBUG_GROUPES; i++)
	{
		if (!present(i))
			continue;
		const int l = menu_texte(&d, x, haut + M(14), k, i == groupe ? accent : GRIS, GROUPES[i][langue]);
		if (i == groupe)
			ecran_panneau((SDL_Rect){ x, haut + M(36), l, M(3) > 0 ? M(3) : 1 }, 0xFF000000u | accent);
		x += l + M(28);
	}
	const char *etat = court ? langue ? "Running" : "Le jeu tourne" : langue ? "Frozen" : "Jeu figé";
	menu_texte(&d, L - marge - menu_texte_largeur(&d, k, etat), haut + M(14), k, court ? CLAIR : accent, etat);
	/* les outils : le choisi reste visible */
	int n, debut = 0, total = 0;
	for (int i = 0, r; (r = du_groupe(i, &n)) >= 0; i++)
	{
		const frontal_outil *o = outils[r];
		const char *v = (o->genre == OUTIL_CHOIX || o->genre == OUTIL_REGLAGE) && o->texte ? o->texte(*o->valeur, langue) : NULL;
		char t[96];
		snprintf(t, sizeof(t), v ? "%s : %s" : "%s", o->nom[langue], v);
		const int l = menu_texte_largeur(&d, k, t) + M(24);
		if (i == choisi && total + l - debut > L - 2 * marge)
			debut = total + l - (L - 2 * marge);
		total += l + M(10);
	}
	x = marge - debut;
	const frontal_outil *actuel = NULL;
	for (int i = 0, r; (r = du_groupe(i, &n)) >= 0; i++)
	{
		const frontal_outil *o = outils[r];
		const int valeur = o->genre == OUTIL_CHOIX || o->genre == OUTIL_REGLAGE;
		const char *v = valeur && o->texte ? o->texte(*o->valeur, langue) : NULL;
		const int allume = (o->genre == OUTIL_BASCULE || o->genre == OUTIL_REGLAGE) && *o->valeur;
		char t[96];
		snprintf(t, sizeof(t), v ? "%s : %s" : "%s", o->nom[langue], v);
		const int l = menu_texte_largeur(&d, k, t) + M(24), yo = haut + M(50);
		if (i == choisi)
			actuel = o;
		ecran_panneau((SDL_Rect){ x, yo, l, M(38) }, i == choisi ? 0xFF000000u | accent : allume ? 0x50000000u | accent : 0x1CFFFFFFu);
		ecran_texte_borne(x + M(12), yo + M(11), k, i == choisi ? FOND : allume ? accent : CLAIR, i == choisi ? accent : menu_meler(FOND, accent, 60), police, t);
		if (allume)
			ecran_panneau((SDL_Rect){ x, yo + M(34), l, M(4) > 0 ? M(4) : 1 }, 0xFF000000u | CLAIR);
		x += l + M(10);
	}
	if (actuel)
		ecran_texte(marge, haut + M(102), k, GRIS, actuel->aide[langue]);
	/* les boutons */
	static menu_vue pied;
	pied.n_boutons = 0;
	if (actuel && (actuel->genre == OUTIL_CHOIX || actuel->genre == OUTIL_REGLAGE))
		pied.boutons[pied.n_boutons++] = (menu_bouton){ langue ? "Up Down" : "Haut Bas", langue ? "Value" : "Valeur" };
	pied.boutons[pied.n_boutons++] = (menu_bouton){ "Y", court ? langue ? "Freeze" : "Figer" : langue ? "Run" : "Laisser tourner" };
	pied.boutons[pied.n_boutons++] = (menu_bouton){ "B", langue ? "Close" : "Fermer" };
	menu_boutons(&pied, &d, L - marge, haut + M(102), K);
}
