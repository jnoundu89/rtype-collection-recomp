/*
 * rtype/ports/sdl : ce que le frontal sait du programme de R-Type : l'affichage d'entraînement et les outils de la barre de debug
 * (voir entrainement.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Repris de entrainement/modele.lua (rtype-decompile, commit 4314951) et de ENTRAINEMENT.md :
 * - repère : colonne = X - 0x140, ligne = 0x17F - Y (vérifié dans MAME), image non retournée ;
 * - boîte d'un objet du joueur : +2 x1, +4 x2, +6 y1, +8 y2 ; vaisseau 4000:0056 (blanc si 4000:0057, protégé),
 *   Force 4000:0076 si 4000:003E > 0, Bits 4000:0136 et 0156 selon 4000:0033, tirs dans les emplacements 00A0 à
 *   0440 par pas de 0x20 (sauf 0100, 0120 et 0140), boîte en +0x16, active si +0x17 et si la routine n'est pas nulle ;
 * - boîte d'un ennemi : [x + t0, x + t2] × [y + t4, y + t6], t0 à t6 lus dans la table de la ROM que collision_boites
 *   lit pour lui pendant la trame (mots signés) ;
 * - objets : liste chaînée de tête 4000:0540, suivant en +0x1C ; nom d'après la routine [objet+0] ; dégâts +0x1F,
 *   résistance +0x2F ;
 * - tableau et minuteurs des boss : les adresses de ENTRAINEMENT.md, section 5 et 6 ;
 * - à venir : le script des niveaux (script_niveau_avancer, 0x01FA7) : des entrées de deux mots, la distance et CX, dont les six bits
 *   du haut sont le type d'évènement (table des routines en 1000:B92D) ; l'entrée courante est en 4000:2EFE ;
 * - décor figé : les vitesses de défilement des deux plans (4000:2EEC, 2EF4) tenues à zéro ; la distance n'avance plus, donc le
 *   script non plus ;
 * - tout détruire : des boîtes de tir grandes comme l'écran dans les emplacements de tir libres (4000:0160 à 045F, boîte en +0x16),
 *   pendant quelques trames : chaque ennemi se croit touché et fait le reste lui-même. La routine d'un emplacement libre éteint sa
 *   boîte : elle laisse la place à routine_vide (0x0040:1BA6) pendant ce temps.
 * Le code de collision_boites lit sa table aux instructions 0F994 (+2), 0F99F (+0), 0F9AA (+6) et 0F9B6 (+4) ; dans le
 * programme traduit, v30.ip y vaut l'IP qui suit chaque instruction (0xF598, 0xF5A2, 0xF5AE, 0xF5BA, en CS = 0x0040),
 * comme le cœur de MAME le tient pendant l'accès. La table commence en ES:BX (DS1:BW), l'objet est BP.
 */
#include "entrainement.h"

#include "image_m72.h"
#include "jeu_m72.h"

#include "frontal/textes.h"
#include "irem/v30.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Un texte dans la langue du menu */
#define L(fr, en) (textes_langue_courante() ? (en) : (fr))

#define IPS (8000000.0 / (512.0 * 284.0))   /* images par seconde de la borne */

#define VERT 0x40FF40u
#define CYAN 0x40E0FFu
#define JAUNE 0xFFFF40u
#define ROUGE 0xFF4040u
#define ORANGE 0xFFA040u
#define BLANC 0xFFFFFFu

static m72_carte *carte_e;
static int voir_boites, voir_noms, voir_resistance, voir_trajets, voir_avenir, voir_tableau;
static int decor_fige, equipement, destruction;   /* 'destruction' : les trames qui restent */
static int don = -1;                    /* l'équipement demandé, posé dès que le vaisseau a la main */
static unsigned vitesse_a, vitesse_b;   /* celles du décor figé */
static frontal_surcouche surcouche;

/* le dernier ennemi dont la boîte touchait le vaisseau, et depuis combien de trames */
static const char *coupable, *tueur;
static int coupable_age, en_vie;

/* les boîtes des ennemis relevées pendant la trame : objet (BP) et début de sa table */
#define MAX_RELEVES 128
typedef struct releve { uint16_t bp; uint32_t table; } releve;
static releve releves[MAX_RELEVES], touchables[MAX_RELEVES];   /* ceux de la trame en cours, et de la dernière finie */
static int n_touchables;
static unsigned objets[100];            /* la liste chaînée, à la dernière trame */
static int n_objets;
static int n_releves;

/* suivi d'une trame à l'autre (modele.lua) */
static uint32_t trame;
static int niveau_prec = -1;
static uint32_t debut_niveau;
static int32_t compteur_prec = -1;
static uint32_t ralentis;
static uint8_t historique[550];
/* les trajets : les dernières positions de chaque objet dynamique */
#define TRAJET 64
#define OBJETS 94
#define ROUTINE_VIDE 0x1BA6u
static struct { uint16_t routine; int n; int16_t x[TRAJET], y[TRAJET]; } trajets[OBJETS];
/* boss sans compteur lisible : la trame de leur arrivée */
static uint32_t boss6_depuis;
static int boss6_vu;

/* qui a posé chaque sprite de la liste : l'objet (BP) que le jeu traitait */
static uint16_t poseurs[128];

static void sprite_ecrit(uint32_t adresse)
{
	poseurs[adresse >> 3 & 127u] = v30.bp;
}

void entrainement_brancher(m72_carte *carte)
{
	carte_e = carte;
	m72_sprite_ecrit = sprite_ecrit;
	coupable = tueur = NULL;
	en_vie = 0;
	n_releves = 0;
	trame = 0;
	niveau_prec = -1;
	debut_niveau = 0;
	compteur_prec = -1;
	ralentis = 0;
	memset(historique, 0, sizeof(historique));
	boss6_vu = 0;
	decor_fige = destruction = 0;
	don = -1;
	memset(trajets, 0, sizeof(trajets));
	memset(&surcouche, 0, sizeof(surcouche));
}

/* ---- l'écoute ---- */

void entrainement_lecture(uint32_t mot)
{
	(void)mot;
	if (v30.ps != 0x0040u)
		return;
	if (v30.ip != 0xF598u && v30.ip != 0xF5A2u && v30.ip != 0xF5AEu && v30.ip != 0xF5BAu)
		return;
	const uint32_t table = (((uint32_t)v30.ds1 << 4) + v30.bw) & 0xFFFFFu;
	for (int i = 0; i < n_releves; i++)
		if (releves[i].bp == v30.bp)
		{
			releves[i].table = table;
			return;
		}
	if (n_releves < MAX_RELEVES)
	{
		releves[n_releves].bp = v30.bp;
		releves[n_releves].table = table;
		n_releves++;
	}
}

void entrainement_ecoute_lecture(void *contexte, m72_carte *carte, uint32_t mot)
{
	(void)contexte;
	(void)carte;
	entrainement_lecture(mot);
}

/* ---- lectures sans effet ---- */

static unsigned u8(uint32_t a) { return carte_e->ram[a & 0x3FFFu]; }
static unsigned u16(uint32_t a) { return u8(a) | (u8(a + 1) << 8); }
static int s16_rom(uint32_t a)
{
	const unsigned v = a + 1 < M72_TAILLE_ROM ? (unsigned)(carte_e->rom[a] | (carte_e->rom[a + 1] << 8)) : 0u;
	return v >= 0x8000u ? (int)v - 0x10000 : (int)v;
}

static int ex(int x) { return x - 0x140; }
static int ey(int y) { return 0x17F - y; }

static const entrainement_nom *routine(unsigned r)
{
	unsigned bas = 0, haut = ENTRAINEMENT_N_NOMS;
	while (bas < haut)
	{
		const unsigned milieu = (bas + haut) / 2;
		if (ENTRAINEMENT_NOMS[milieu].routine < r)
			bas = milieu + 1;
		else
			haut = milieu;
	}
	return bas < ENTRAINEMENT_N_NOMS && ENTRAINEMENT_NOMS[bas].routine == r ? &ENTRAINEMENT_NOMS[bas] : NULL;
}

/* Une balle ne dit pas qui l'a tirée : à sa naissance, c'est l'ennemi le plus proche (par emplacement d'objet) */
static struct { uint16_t routine; const char *tireur; } balles[0x2000 / 0x20];

static int est_balle(const entrainement_nom *r)
{
	return r && strstr(r->nom, "balle") != NULL;
}

static void suivre_balles(void)
{
	for (int i = 0; i < n_objets; i++)
	{
		const unsigned b = objets[i], k = b / 0x20 % (0x2000 / 0x20);
		const uint16_t avant = balles[k].routine;
		balles[k].routine = (uint16_t)u16(b);
		if (avant == balles[k].routine || !est_balle(routine(u16(b))))
			continue;
		int proche = 64;
		balles[k].tireur = NULL;
		for (int j = 0; j < n_objets; j++)
		{
			const entrainement_nom *r = routine(u16(objets[j]));
			const int d = abs((int)u16(objets[j] + 4) - (int)u16(b + 4)) + abs((int)u16(objets[j] + 8) - (int)u16(b + 8));
			if (d < proche && r && !est_balle(r) && !strstr(r->nom, "particule") && !strstr(r->nom, "explosion"))
			{
				proche = d;
				balles[k].tireur = r->nom;
			}
		}
	}
}

/* ---- la surcouche ---- */

static void cadre(int x1, int x2, int y1, int y2, uint32_t couleur)
{
	const int a = ex(x1 < x2 ? x1 : x2), b = ex(x1 < x2 ? x2 : x1);
	const int c = ey(y1 > y2 ? y1 : y2), d = ey(y1 > y2 ? y2 : y1);
	if (b < 0 || a > 384 || d < 0 || c > 256 || surcouche.n_boites >= FRONTAL_MAX_BOITES)
		return;
	frontal_boite *e = &surcouche.boites[surcouche.n_boites++];
	e->x1 = a < 0 ? 0 : a;
	e->y1 = c < 0 ? 0 : c;
	e->x2 = b > 384 ? 384 : b;
	e->y2 = d > 256 ? 256 : d;
	e->couleur = couleur;
	e->pleine = 0;
}

static void boite(uint32_t b, uint32_t couleur)
{
	cadre((int)u16(b + 2), (int)u16(b + 4), (int)u16(b + 6), (int)u16(b + 8), couleur);
}

static frontal_texte *texte(int x, int y, uint32_t couleur, int tableau)
{
	if (surcouche.n_textes >= FRONTAL_MAX_TEXTES)
		return NULL;
	frontal_texte *t = &surcouche.textes[surcouche.n_textes++];
	t->x = x;
	t->y = y;
	t->couleur = couleur;
	t->tableau = tableau;
	t->texte[0] = 0;
	return t;
}

static void pleine(int x, int y, int l, int h, uint32_t couleur)
{
	if (surcouche.n_boites >= FRONTAL_MAX_BOITES || l <= 0)
		return;
	surcouche.boites[surcouche.n_boites++] = (frontal_boite){ x, y, x + l - 1, y + h - 1, couleur, 1 };
}

/* Ce qu'un ennemi peut encore encaisser : une jauge au-dessus de lui */
static void jauge(unsigned o)
{
	const int total = (int)u8(o + 0x2F), recus = (int)u8(o + 0x1F), x = ex((int)u16(o + 4)), y = ey((int)u16(o + 8)) - 20;
	const entrainement_nom *r = routine(u16(o));
	if (total < 2 || recus > total || (r && r->famille) || x < 0 || x > 384 || y < 0 || y > 250)
		return;
	const int l = total > 40 ? 40 : total < 12 ? 12 : total, reste = (total - recus) * l / total;
	pleine(x - l / 2 - 1, y - 1, l + 2, 5, 0x000000u);
	pleine(x - l / 2, y, reste, 3, reste * 2 > l ? VERT : reste * 4 > l ? JAUNE : ROUGE);
	frontal_texte *t = texte(x - l / 2, y - 9, BLANC, 0);
	if (t)
		snprintf(t->texte, sizeof(t->texte), "%d", total - recus);
}

/* Les dernières positions de chaque objet, en points qui s'effacent */
static void suivre_trajets(void)
{
	static uint8_t vus[OBJETS];
	memset(vus, 0, sizeof(vus));
	for (int i = 0; i < n_objets; i++)
	{
		const unsigned k = (objets[i] - 0x05C0u) / 0x40u;
		if (k >= OBJETS)
			continue;
		const int x = ex((int)u16(objets[i] + 4)), y = ey((int)u16(objets[i] + 8)), avant = (trajets[k].n + TRAJET - 1) % TRAJET;
		/* (un bond : un autre objet a pris la place) */
		if (trajets[k].n && (abs(x - trajets[k].x[avant]) > 24 || abs(y - trajets[k].y[avant]) > 24))
			trajets[k].n = 0;
		trajets[k].routine = (uint16_t)u16(objets[i]);
		trajets[k].x[trajets[k].n % TRAJET] = (int16_t)x;
		trajets[k].y[trajets[k].n++ % TRAJET] = (int16_t)y;
		vus[k] = 1;
	}
	for (int k = 0; k < OBJETS; k++)
		if (!vus[k])
			trajets[k].n = 0;
}

static void dessiner_trajets(void)
{
	for (int k = 0; k < OBJETS; k++)
	{
		const entrainement_nom *r = routine(trajets[k].routine);
		if (!trajets[k].n || !r || r->famille == 1)
			continue;
		const uint32_t c = r->famille == 2 ? ROUGE : CYAN;
		for (int a = 2; a < TRAJET && a < trajets[k].n && surcouche.n_points < FRONTAL_MAX_POINTS; a += 2)
		{
			const int p = (trajets[k].n - 1 - a) % TRAJET, f = 256 - a * 200 / TRAJET, x = trajets[k].x[p], y = trajets[k].y[p];
			if (x >= 0 && x < 384 && y >= 0 && y < 240)
				surcouche.points[surcouche.n_points++] = (frontal_point){ (int16_t)x, (int16_t)y,
					((c >> 16 & 255) * (uint32_t)f >> 8) << 16 | ((c >> 8 & 255) * (uint32_t)f >> 8) << 8 | (c & 255) * (uint32_t)f >> 8 };
		}
	}
}

/* Les prochains évènements du script du niveau, et dans combien de temps */
static void a_venir(void)
{
	const unsigned distance = u16(0x2F4B), vitesse = decor_fige ? vitesse_a : u16(0x2EEC);
	uint32_t e = 0x10000u + u16(0x2EFE);
	int y = 44;
	if (!u16(0x2EFE) || u8(0x2FCD) == 0)
		return;
	for (int vus = 0, lus = 0; vus < 8 && lus < 60; lus++, e += 4)
	{
		const unsigned d = (unsigned)s16_rom(e) & 0xFFFFu, cx = (unsigned)s16_rom(e + 2) & 0xFFFFu, type = cx >> 10;
		if (d == 0xFFFFu || d < distance)
			break;
		/* (le décor : sections, début du niveau, fondus, clignotements, étoiles) */
		if (type == 0 || type == 1 || type == 24 || type == 26 || type == 32 || type == 33)
			continue;
		const entrainement_nom *r = routine((unsigned)s16_rom(0x1B92Du + 2 * type) & 0xFFFFu);
		frontal_texte *t = texte(232, y, vus ? BLANC : JAUNE, 2);
		if (!t)
			return;
		if (vitesse && vitesse < 0x8000u)
			snprintf(t->texte, sizeof(t->texte), "%4.1f s  %s", (d - distance) * 256.0 / vitesse / IPS, r ? r->nom : "?");
		else
			snprintf(t->texte, sizeof(t->texte), "  ...   %s", r ? r->nom : "?");
		y += 10;
		vus++;
	}
}

static void secondes(char *s, size_t taille, long n)
{
	snprintf(s, taille, "%.1f s", (double)n / IPS);
}

/* Une ligne du tableau pour un boss dont on lit le minuteur ; 0 si le type n'en est pas un */
static int ligne_boss(const char *type, unsigned o, char *l, size_t taille)
{
	char s[32];
	if (!strcmp(type, "BossNiveau1Combat"))
	{
		const long v = (long)u16(o + 0x3E);
		secondes(s, sizeof(s), v);
		snprintf(l, taille, L("Boss 1 : fin au délai dans %ld (%s)", "Boss 1: leaves in %ld (%s)"), v, s);
	}
	else if (!strcmp(type, "BossNiveau2Attente"))
	{
		const long v = 0x1740 - (long)u16(o + 0x10);
		secondes(s, sizeof(s), v);
		snprintf(l, taille, L("Boss 2 : fin au délai dans %ld (%s)", "Boss 2: leaves in %ld (%s)"), v, s);
	}
	else if (!strcmp(type, "CuirasseGeantChef"))
		snprintf(l, taille, L("Cuirassé : compteur du combat %X (fondu à 1180)", "Battleship: fight counter %X (fade at 1180)"), u16(o + 0x32));
	else if (!strcmp(type, "BossNiveau5Noyau"))
	{
		const long v = (long)u16(o + 0x26);
		secondes(s, sizeof(s), v);
		snprintf(l, taille, L("Boss 5 : départ du noyau dans %ld (%s), dégâts %u/%u", "Boss 5: core leaves in %ld (%s), damage %u/%u"), v, s, u8(o + 0x1F), u8(o + 0x2F));
	}
	else if (!strcmp(type, "BossNiveau7Chef"))
	{
		const long v = 0x1120 - (long)u16(o + 0x10);
		secondes(s, sizeof(s), v);
		snprintf(l, taille, L("Boss 7 : fin au délai dans %ld (%s)", "Boss 7: ends in %ld (%s)"), v, s);
	}
	else if (!strcmp(type, "BossNiveau7Corps"))
	{
		const unsigned t = u16(o + 0x30);
		char inv[48] = "";
		if (t < 0x500)
			snprintf(inv, sizeof(inv), L(", invulnérable encore %u", ", cannot be hurt for %u"), 0x500 - t);
		snprintf(l, taille, L("Boss 7 : corps %u/%u dégâts%s", "Boss 7: body %u/%u damage%s"), u8(o + 0x1F), u8(o + 0x2F), inv);
	}
	else if (!strcmp(type, "Boss8Chronogramme"))
	{
		const long t = (long)u16(o + 0x30);
		const unsigned c = u16(o + 0x38);
		char quand[64];
		if (t < 0xBC0)
			snprintf(quand, sizeof(quand), L("cœur actif dans %ld", "heart active in %ld"), 0xBC0 - t);
		else
		{
			secondes(s, sizeof(s), 0x2000 - t);
			snprintf(quand, sizeof(quand), L("mort au délai dans %ld (%s)", "dies by itself in %ld (%s)"), 0x2000 - t, s);
		}
		snprintf(l, taille, L("Boss 8 : %s ; contact Force %u/%u", "Boss 8: %s; Force contact %u/%u"), quand, c, 0x500u);
	}
	else
		return 0;
	return 1;
}

/* Les outils allumés, un bit chacun : ce que montre la dernière surcouche construite */
static unsigned montres;

static unsigned allumes(void)
{
	return (unsigned)(voir_boites | voir_noms << 1 | voir_resistance << 2 | voir_trajets << 3 | voir_avenir << 4 | voir_tableau << 5);
}

/* Ce que les outils allumés montrent de la dernière trame */
static void construire(void)
{
	montres = allumes();
	surcouche.n_boites = surcouche.n_textes = surcouche.n_points = 0;
	if (voir_boites)
	{
		boite(0x56, u8(0x57) ? BLANC : VERT);
		if (u8(0x3E) > 0)
			boite(0x76, CYAN);
		if (u8(0x33) >= 1)
			boite(0x136, CYAN);
		if (u8(0x33) >= 2)
			boite(0x156, CYAN);
		for (unsigned e = 0xA0; e <= 0x440; e += 0x20)
			if (e != 0x100 && e != 0x120 && e != 0x140 && u8(e + 0x17) && u16(e) && !destruction)
				boite(e + 0x16, JAUNE);
		for (int i = 0; i < n_touchables; i++)
		{
			const int x = (int)u16(touchables[i].bp + 4u), y = (int)u16(touchables[i].bp + 8u);
			const uint32_t t = touchables[i].table;
			cadre(x + s16_rom(t), x + s16_rom(t + 2), y + s16_rom(t + 4), y + s16_rom(t + 6), ROUGE);
		}
	}
	/* (les objets testés pendant la trame : les autres se servent du même champ pour autre chose) */
	for (int i = 0; voir_resistance && i < n_touchables; i++)
		jauge(touchables[i].bp);
	if (voir_noms)
		for (int i = 0; i < n_objets; i++)
		{
			const entrainement_nom *r = routine(u16(objets[i]));
			if (!r || r->famille == 1)
				continue;
			const int sx = ex((int)u16(objets[i] + 4)), sy = ey((int)u16(objets[i] + 8));
			if (sx > -8 && sx < 376 && sy > 0 && sy < 250)
			{
				frontal_texte *t = texte(sx, sy, ORANGE, 0);
				if (!t)
					break;
				snprintf(t->texte, sizeof(t->texte), "%s", r->nom);
			}
		}
	if (voir_trajets)
		dessiner_trajets();
	if (voir_avenir)
		a_venir();

	if (voir_tableau)
	{
		const double t = (double)(trame - debut_niveau) / IPS;
		unsigned recents = 0;
		for (int i = 0; i < 550; i++)
			recents += historique[i];
		frontal_texte *l = texte(2, 2, BLANC, 1);
		if (l)
			snprintf(l->texte, sizeof(l->texte), L("Niveau %d%s  %d:%05.2f  distance %04X  rang %u", "Stage %d%s  %d:%05.2f  distance %04X  rank %u"), niveau_prec,
				u8(0x2F2D) ? L(" (2e tour)", " (loop 2)") : "", (int)(t / 60.0), t - 60.0 * (int)(t / 60.0), u16(0x2F4B), u8(0x2F2E));
		l = texte(2, 11, BLANC, 1);
		if (l)
			snprintf(l->texte, sizeof(l->texte), L("Objets %d/94  ralentissement %u images (%u %% sur 10 s)  aléa %02X%02X%02X",
				"Objects %d/94  slowdown %u frames (%u %% over 10 s)  RNG %02X%02X%02X"), n_objets, ralentis, recents * 100u / 550u, u8(0x2F28), u8(0x2F29), u8(0x2F2A));
		l = texte(2, 20, BLANC, 1);
		if (l)
			snprintf(l->texte, sizeof(l->texte), L("Force niv. %u %s  Bits %u  missiles %u  vitesse %u", "Force lv. %u %s  Bits %u  missiles %u  speed %u"), u8(0x3E),
				u8(0x3F) ? L("accrochée", "attached") : L("libre", "free"), u8(0x33), u8(0x35), u8(0x36));
		int y = 29, boss6 = 0;
		const char *deja[16];
		int n_deja = 0;
		for (int i = 0; i < n_objets && n_deja < 16; i++)
		{
			const entrainement_nom *r = routine(u16(objets[i]));
			char ligne[112];
			int vu = 0;
			if (!r || !r->type)
				continue;
			for (int k = 0; k < n_deja; k++)
				vu |= !strcmp(deja[k], r->type);
			if (vu)
				continue;
			if (!strcmp(r->type, "BossNiveau6Vagues"))
			{
				/* sans compteur lisible : 0x800 trames depuis son arrivée */
				char s[32];
				if (!boss6_vu)
				{
					boss6_vu = 1;
					boss6_depuis = trame;
				}
				boss6 = 1;
				const long reste = 0x800 - (long)(trame - boss6_depuis);
				secondes(s, sizeof(s), reste);
				snprintf(ligne, sizeof(ligne), L("Boss 6 : fin au délai dans %ld (%s)", "Boss 6: ends in %ld (%s)"), reste, s);
			}
			else if (!ligne_boss(r->type, objets[i], ligne, sizeof(ligne)))
				continue;
			deja[n_deja++] = r->type;
			l = texte(2, y, BLANC, 1);
			if (l)
				snprintf(l->texte, sizeof(l->texte), "%s", ligne);
			y += 9;
		}
		if (!boss6)
			boss6_vu = 0;
	}}

static void g_trame(void *c, uint32_t numero)
{
	(void)c;
	(void)numero;
	if (!carte_e)
		return;
	trame++;
	const int niveau = (int)u8(0x2FCD);
	if (niveau != niveau_prec)
	{
		niveau_prec = niveau;
		debut_niveau = trame;
		ralentis = 0;
	}
	const int32_t compteur = (int32_t)u16(0x2EB6);          /* compteur_jeu : +1 par trame traitée */
	const int lente = compteur == compteur_prec && niveau >= 1 && niveau <= 16;
	compteur_prec = compteur;
	if (lente)
		ralentis++;
	historique[trame % 550] = (uint8_t)lente;

	n_objets = 0;
	for (unsigned o = u16(0x0540 + 0x1C); o != 0 && o != 0x0540 && n_objets < 100; o = u16(o + 0x1C))
		objets[n_objets++] = o;
	suivre_balles();
	/* (la galerie) qui touche le vaisseau : il explosera la trame d'après */
	coupable_age++;
	for (int i = 0; i < n_releves; i++)
	{
		const int x = (int)u16(releves[i].bp + 4u), y = (int)u16(releves[i].bp + 8u);
		const uint32_t t = releves[i].table;
		if (x + s16_rom(t) <= (int)u16(0x5A) && x + s16_rom(t + 2) >= (int)u16(0x58) && y + s16_rom(t + 4) <= (int)u16(0x5E)
			&& y + s16_rom(t + 6) >= (int)u16(0x5C))
		{
			const entrainement_nom *r = routine(u16(releves[i].bp));
			coupable = est_balle(r) ? balles[releves[i].bp / 0x20u % (0x2000 / 0x20)].tireur : r ? r->nom : NULL;
			coupable_age = 0;
		}
	}
	/* le vaisseau vient d'exploser (0x2027 : sa routine en jeu) : contre lui, ou contre autre chose */
	if (en_vie && u16(0x20) != 0x2027u)
		tueur = coupable_age < 4 ? coupable : NULL;
	en_vie = u16(0x20) == 0x2027u;
	suivre_trajets();
	memcpy(touchables, releves, sizeof(*releves) * (size_t)n_releves);
	n_touchables = n_releves;
	n_releves = 0;
	construire();
}

/* ---- le greffon ---- */

static void g_brancher(void *c)
{
	(void)c;
	entrainement_brancher(jeu_m72_carte());
}

static const frontal_surcouche *g_surcouche(void *c)
{
	(void)c;
	/* (jeu figé : un outil qu'on allume se voit tout de suite) */
	if (carte_e && allumes() != montres)
		construire();
	return &surcouche;
}

/* ---- les outils de la barre de debug ---- */

static void e8(uint32_t a, unsigned v) { carte_e->ram[a & 0x3FFFu] = (uint8_t)v; }
static void e16(uint32_t a, unsigned v) { e8(a, v); e8(a + 1, v >> 8); }
/* Le vaisseau a la main (la routine vaisseau, 0x02427) */
static int en_jeu(void) { return carte_e && u16(0x20) == 0x2027u; }

static const char *const EQUIPEMENTS[][FRONTAL_LANGUES] = { { "tout", "everything" }, { "Force +1", "Force +1" }, { "laser bleu", "blue laser" },
	{ "laser jaune", "yellow laser" }, { "laser rouge", "red laser" }, { "Bit +1", "Bit +1" }, { "missiles", "missiles" },
	{ "vitesse +1", "speed +1" }, { "vitesse -1", "speed -1" }, { "vie +1", "life +1" } };
static const char *texte_equipement(int i, int langue) { return EQUIPEMENTS[i][langue]; }

static void donner(int i)
{
	if (i == 0)
	{
		e8(0x37, 3);                      /* (des cristaux : la Force monte d'autant, trois au plus) */
		e8(0x33, 2);
		e8(0x35, 1);
		if (u8(0x36) < 2)
			e8(0x36, 2);
	}
	else if (i == 1)
		e8(0x37, 1);
	else if (i <= 4)
		e8(0x3C, i == 2 ? 0 : i == 3 ? 2 : 6);
	else if (i == 5)
		e8(0x33, u8(0x33) < 2 ? u8(0x33) + 1 : 2);
	else if (i == 6)
		e8(0x35, 1);
	else if (i == 7)
		e8(0x36, u8(0x36) < 4 ? u8(0x36) + 1 : 4);
	else if (i == 8)
		e8(0x36, u8(0x36) ? u8(0x36) - 1 : 0);
	else
		e16(u8(0x2F20) ? 0x2F3A : 0x2F32, u16(u8(0x2F20) ? 0x2F3A : 0x2F32) + 1);
}

static int agir_equipement(int i)
{
	don = i;
	return 1;
}

static int agir_detruire(int v)
{
	(void)v;
	destruction = en_jeu() ? 30 : 0;
	return en_jeu();
}

static int agir_decor(int v)
{
	if (!v)
	{
		/* (le décor repart à sa vitesse) */
		e16(0x2EEC, vitesse_a);
		e16(0x2EF4, vitesse_b);
	}
	vitesse_a = vitesse_b = 0;
	return 1;
}

static int g_tenir(void *c)
{
	(void)c;
	if (!carte_e)
		return 0;
	if (decor_fige)
	{
		/* (une nouvelle vitesse demandée par le jeu attend, elle aussi) */
		vitesse_a = u16(0x2EEC) ? u16(0x2EEC) : vitesse_a;
		vitesse_b = u16(0x2EF4) ? u16(0x2EF4) : vitesse_b;
		e16(0x2EEC, 0);
		e16(0x2EF4, 0);
	}
	int ecrit = decor_fige || destruction;
	if (don >= 0 && en_jeu())
	{
		donner(don);
		don = -1;
		ecrit = 1;
	}
	static uint16_t miennes[24];          /* la routine des emplacements pris, à leur rendre */
	for (unsigned k = 0; k < 24; k++)
	{
		const unsigned b = 0x176 + k * 0x20;
		if (destruction > 1 && (miennes[k] || !u8(b + 1)))
		{
			if (!miennes[k])
				miennes[k] = (uint16_t)u16(b - 0x16);
			e16(b - 0x16, ROUTINE_VIDE);
			e8(b + 1, 1);
			e16(b + 2, 0x140);
			e16(b + 4, 0x2C0);
			e16(b + 6, 0x80);
			e16(b + 8, 0x180);
		}
		else if (miennes[k])
		{
			e16(b - 0x16, miennes[k]);
			miennes[k] = 0;
			e8(b + 1, 0);
			e16(b + 2, 0);
			e16(b + 4, 0);
		}
	}
	destruction -= destruction > 0;
	return ecrit;
}

/* Le nom d'une adresse : une variable, ou un champ d'un objet (rien pour l'octet de poids fort d'un mot) */
static const char *g_nom(uint32_t adresse)
{
	static char t[48];
	const uint32_t a = adresse & 0x3FFFu;
	unsigned bas = 0, haut = ENTRAINEMENT_N_VARIABLES;
	while (bas < haut)
	{
		const unsigned m = (bas + haut) / 2;
		if (ENTRAINEMENT_VARIABLES[m].adresse < a)
			bas = m + 1;
		else
			haut = m;
	}
	if (bas < ENTRAINEMENT_N_VARIABLES && ENTRAINEMENT_VARIABLES[bas].adresse == a)
		return ENTRAINEMENT_VARIABLES[bas].nom;
	const int dynamique = a >= 0x05C0u && a < 0x05C0u + OBJETS * 0x40u, fixe = a >= 0x20u && a < 0x520u;
	if ((!dynamique && !fixe) || (a & 1u))
		return NULL;
	const unsigned o = dynamique ? 0x05C0u + (a - 0x05C0u) / 0x40u * 0x40u : a & ~0x1Fu, champ = a - o;
	const entrainement_nom *r = routine(u16(o));
	if (!r)
		return NULL;
	const char *c = champ == 0 ? "routine" : champ == 4 ? "x" : champ == 8 ? "y" : champ == 0x1E && dynamique ? "degats" : NULL;
	if (c)
		snprintf(t, sizeof(t), "%.15s.%s", r->nom, c);
	else
		snprintf(t, sizeof(t), "%.17s+%02X", r->nom, champ);
	return t;
}

/* ---- la galerie ---- */

static int g_objets(void *c, frontal_objet *o, int max)
{
	int n = 0, reste = 160;                      /* (pendant les tests de la mémoire, la liste peut tourner en rond) */
	(void)c;
	for (unsigned b = carte_e ? u16(0x0540 + 0x1C) : 0; b != 0 && b != 0x0540 && n < max && reste-- > 0; b = u16(b + 0x1C))
	{
		const entrainement_nom *r = routine(u16(b));
		if (b == 0xFFFFu)
			break;
		if (r)
			o[n++] = (frontal_objet){ (int)b, r->nom, ex((int)u16(b + 4)), ey((int)u16(b + 8)) };
	}
	return n;
}

static void g_dessiner(void *c, const int *emplacements, int n, int plans, uint32_t *argb, int l, int h, int x0, int y0)
{
	uint8_t choisis[128];
	(void)c;
	memset(choisis, 0, sizeof(choisis));
	for (int i = 0; i < 128; i++)
		for (int k = 0; k < n; k++)
			choisis[i] |= poseurs[i] == (uint16_t)emplacements[k];
	image_dessiner_sprites(carte_e, choisis, plans, argb, l, h, x0, y0);
}

static const char *g_coupable(void *c)
{
	(void)c;
	return tueur;
}

static const frontal_outil OUTILS[] = {
	{ DEBUG_COMPRENDRE, OUTIL_BASCULE, { "Collisions", "Hitboxes" }, { "Les boîtes que le jeu teste : vaisseau, Force, tirs, ennemis.",
		"The boxes the game tests: ship, Force, shots, enemies." }, &voir_boites, 0, NULL, NULL },
	{ DEBUG_COMPRENDRE, OUTIL_BASCULE, { "Noms", "Names" }, { "Le nom de chaque objet, pris dans la décompilation.", "Each object's name, from the decompilation (French)." },
		&voir_noms, 0, NULL, NULL },
	{ DEBUG_COMPRENDRE, OUTIL_BASCULE, { "Résistance", "Health" }, { "Ce que chaque ennemi peut encore encaisser.", "How much each enemy can still take." },
		&voir_resistance, 0, NULL, NULL },
	{ DEBUG_COMPRENDRE, OUTIL_BASCULE, { "Trajets", "Paths" }, { "Le chemin de chaque objet depuis une seconde.", "Each object's path over the last second." },
		&voir_trajets, 0, NULL, NULL },
	{ DEBUG_COMPRENDRE, OUTIL_BASCULE, { "À venir", "Coming up" }, { "Les prochains ennemis du niveau, et dans combien de temps.",
		"The next enemies in the stage, and when they come." }, &voir_avenir, 0, NULL, NULL },
	{ DEBUG_COMPRENDRE, OUTIL_BASCULE, { "Tableau", "Panel" }, { "Niveau, temps, rang, distance, aléa et boss.", "Stage, time, rank, distance, RNG and bosses." },
		&voir_tableau, 0, NULL, NULL },
	{ DEBUG_AGIR, OUTIL_CHOIX, { "Donner", "Give" }, { "Au vaisseau, tout de suite.", "To the ship, right now." },
		&equipement, (int)(sizeof(EQUIPEMENTS) / sizeof(EQUIPEMENTS[0])), texte_equipement, agir_equipement },
	{ DEBUG_AGIR, OUTIL_BASCULE, { "Figer le décor", "Freeze scrolling" }, { "Le niveau n'avance plus ; les ennemis présents vivent leur vie.",
		"The stage stops moving; the enemies on screen carry on." }, &decor_fige, 0, NULL, agir_decor },
	{ DEBUG_AGIR, OUTIL_ACTION, { "Tout détruire", "Destroy all" }, { "Chaque ennemi encaisse des tirs pendant une demi-seconde.",
		"Every enemy takes shots for half a second." }, NULL, 0, NULL, agir_detruire },
};

const frontal_greffon greffon_entrainement = {
	"entrainement", { "Debug de R-Type", "R-Type debug" }, NULL,
	g_brancher, g_trame, g_surcouche, OUTILS, (int)(sizeof(OUTILS) / sizeof(OUTILS[0])), g_tenir, 0x40000u, 0x3F00u, g_nom,   /* (sans la pile) */
	g_objets, g_dessiner, g_coupable,
};
