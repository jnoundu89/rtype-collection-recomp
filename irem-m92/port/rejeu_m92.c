/*
 * irem-m92/port : le rejeu sans fenêtre d'un scénario (--scenario), et le main commun d'un jeu de la famille M92. Même rôle
 * que irem-m72/port/rejeu_m72.c, pour la comparaison avec l'oracle de MAME : à chaque interruption de trame, l'empreinte de la
 * carte (au format de oracle_m92.lua et de m92ref : hashes.txt, details.txt) ; à chaque VBLANK, l'empreinte de l'image
 * (images.txt) ; le flot natif du son en WAV (--wav-natif). Le jeu qui tourne est le jeu du frontal : la même machine, le
 * même coeur, rien que la fenêtre en moins.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "jeu_m92.h"

#include "image_m92.h"
#include "machine_m92.h"
#include "son_m92.h"

#include "frontal/coeur.h"
#include "frontal/fiche.h"
#include "frontal/frontal.h"
#include "frontal/infos.h"
#include "frontal/recettes.h"
#include "frontal/reglages.h"
#include "frontal/rembobinage.h"
#include "frontal/scores.h"
#include "frontal/succes.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#endif

/* le V35 renommé (voir machine_m92.c) */
extern v30_etat v35;
uint16_t v35_psw(void);

#define FNV_BASE 0xcbf29ce484222325ull
#define FNV_PREMIER 0x100000001b3ull

static const jeu_m92 *jeu;
static const frontal_machine *machine;

/* ---- l'empreinte, au format de oracle_m92.lua ---- */

static uint64_t fnv(const void *donnees, size_t taille, uint64_t h)
{
	const uint8_t *p = (const uint8_t *)donnees;
	size_t i = 0;
	for (; i + 64 <= taille; i += 64)
		for (int k = 0; k < 8; k++)
		{
			uint64_t mot = 0;
			for (int b = 7; b >= 0; b--)
				mot = (mot << 8) | p[i + 8 * k + b];
			h = (h ^ mot) * FNV_PREMIER;
		}
	for (; i < taille; i++)
		h = (h ^ p[i]) * FNV_PREMIER;
	return h;
}

static const uint32_t CONTROLES[9] = { 0xF9000, 0xF9002, 0xF9004, 0xF9006, 0xF9008, 0xF900A, 0xF900C, 0xF900E, 0xF9800 };

static struct
{
	int port_ecrit[256];
	uint16_t port_valeur[256];
	char commandes[4096];
	uint64_t ym_h, ga_h, rep_h;
	uint32_t irq[3];
	uint32_t interruptions;
	int controle_ecrit[9];
	uint16_t controle_valeur[9];
} e;

static FILE *hashes, *details;

/* La trace d'un essai d'état : ce que chaque passe a vu (empreintes de la carte, images, son), à comparer entre deux passes */
typedef struct pas { uint32_t quoi, a; uint64_t b; } pas;
static pas *trace;
static size_t n_trace, capacite_trace;
static int tracer;

static void tracer_pas(uint32_t quoi, uint32_t a, uint64_t b)
{
	if (!tracer)
		return;
	if (n_trace == capacite_trace)
	{
		capacite_trace = capacite_trace ? capacite_trace * 2 : 4096;
		trace = (pas *)realloc(trace, capacite_trace * sizeof(pas));
		if (!trace)
			abort();
	}
	trace[n_trace].quoi = quoi;
	trace[n_trace].a = a;
	trace[n_trace++].b = b;
}

static void effacer_empreinte(void)
{
	memset(&e, 0, sizeof(e));
	e.ym_h = e.ga_h = e.rep_h = FNV_BASE;
}

static void hex64(char *t, uint64_t h)
{
	snprintf(t, 20, "%016llx", (unsigned long long)h);
}

static void prendre_empreinte(m92_carte *c)
{
	static uint8_t tampon[0x10000];
	char zones[8][20];
	size_t nz = 0, n;
	uint64_t total = FNV_BASE;
	e.interruptions++;
#define AJOUTER(taille) do { const uint64_t h_ = fnv(tampon, (taille), FNV_BASE); hex64(zones[nz++], h_); \
	total = (total ^ h_) * FNV_PREMIER; } while (0)
#define ZONE_BUS(debut, fin) do { n = 0; for (uint32_t a_ = (debut); a_ <= (fin); a_++) tampon[n++] = m92_regarder8(c, a_); } while (0)
#define MOTS(m, nombre) do { n = 0; for (size_t i_ = 0; i_ < (nombre); i_++) { tampon[n++] = (uint8_t)(m)[i_]; \
	tampon[n++] = (uint8_t)((m)[i_] >> 8); } } while (0)
	ZONE_BUS(0xE0000, 0xEFFFF); AJOUTER(n);                                   /* ram */
	ZONE_BUS(0xD0000, 0xDFFFF); AJOUTER(n);                                   /* vram */
	ZONE_BUS(0xF8000, 0xF87FF); AJOUTER(n);                                   /* sprites */
	ZONE_BUS(0xF8800, 0xF8FFF); AJOUTER(n);                                   /* palette */
	MOTS(c->spriteram_tampon, 0x400); AJOUTER(n);                             /* sprites_tampon */
	/* (les deux suivantes dépassent 0x10000 octets de tampon : 0x800 et 0x1000 mots = 0x1000 et 0x2000 octets, rien d'excessif) */
	MOTS(c->spriteram, 0x800); AJOUTER(n);                                    /* sprites_brut */
	MOTS(c->paletteram, 0x1000); AJOUTER(n);                                  /* palette_brute */
	n = 0;
	for (uint32_t a = 0xA0000; a <= 0xA3FFF; a++)
		tampon[n++] = m92_son_regarder8(c, a);
	AJOUTER(n);                                                               /* ram_son */
#undef AJOUTER
#undef ZONE_BUS
#undef MOTS

	char regs[160], regs_son[160], ports[4096], t[40];
	snprintf(regs, sizeof(regs), "%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x", v30.aw, v30.bw, v30.cw,
		v30.dw, v30.sp, v30.bp, v30.ix, v30.iy, v30.ps, v30.ss, v30.ds0, v30.ds1, v30.ip, (unsigned)v30_psw());
	snprintf(regs_son, sizeof(regs_son), "%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x,%04x", v35.aw, v35.bw,
		v35.cw, v35.dw, v35.sp, v35.bp, v35.ix, v35.iy, v35.ps, v35.ss, v35.ds0, v35.ds1, v35.ip, (unsigned)v35_psw());
	ports[0] = 0;
	size_t np = 0;
	for (int p = 0; p < 256; p++)
		if (e.port_ecrit[p])
		{
			snprintf(t, sizeof(t), "%02x=%04x", p, e.port_valeur[p]);
			np += (size_t)snprintf(ports + np, sizeof(ports) - np, "%s%s", np ? "," : "", t);
		}
	for (int i = 0; i < 9; i++)
		if (e.controle_ecrit[i])
		{
			snprintf(t, sizeof(t), "%05x=%04x", (unsigned)CONTROLES[i], e.controle_valeur[i]);
			np += (size_t)snprintf(ports + np, sizeof(ports) - np, "%s%s", np ? "," : "", t);
		}
	np += (size_t)snprintf(ports + np, sizeof(ports) - np, ";irq=%u,%u,%u", e.irq[0], e.irq[1], e.irq[2]);
	const uint64_t hr = fnv(regs, strlen(regs), FNV_BASE), hp = fnv(ports, strlen(ports), FNV_BASE);
	const uint64_t hs = (((fnv(e.commandes, strlen(e.commandes), FNV_BASE) ^ e.ym_h) * FNV_PREMIER) ^ e.rep_h) * FNV_PREMIER;
	const uint64_t hrs = fnv(regs_son, strlen(regs_son), FNV_BASE);
	const uint64_t t1 = ((total ^ hr) * FNV_PREMIER) ^ hp;
	const uint64_t t2 = (t1 * FNV_PREMIER) ^ hs;
	const uint64_t t3 = (t2 * FNV_PREMIER) ^ e.ga_h;
	const uint64_t t4 = (t3 * FNV_PREMIER) ^ hrs;
	total = t4 * FNV_PREMIER;

	char h_total[20], h_hr[20], h_hp[20], h_hs[20], h_ga[20], h_hrs[20];
	hex64(h_total, total); hex64(h_hr, hr); hex64(h_hp, hp); hex64(h_hs, hs); hex64(h_ga, e.ga_h); hex64(h_hrs, hrs);
	tracer_pas(1, c->vblanks, total);
	fprintf(hashes, "%u %s\n", c->vblanks, h_total);
	fprintf(details, "%u %u %s | ", c->vblanks, e.interruptions, h_total);
	for (size_t i = 0; i < nz; i++)
		fprintf(details, "%s ", zones[i]);
	fprintf(details, "%s %s %s %s %s | %s | \n", h_hr, h_hp, h_hs, h_ga, h_hrs, e.commandes);
	/* d'une interruption à l'autre : ce qui s'accumule dans la trame ; les ports et registres écrits gardent leur dernière valeur */
	e.commandes[0] = 0;
	e.ym_h = e.ga_h = e.rep_h = FNV_BASE;
	e.irq[0] = e.irq[1] = e.irq[2] = 0;
}

static FILE *journal_commandes, *journal_son;   /* --journal-commandes, --journal-son */

static void sur_lecture(m92_carte *c, uint32_t mot)
{
	if (mot == 0x20) prendre_empreinte(c);
	else if (mot == 0x24) e.irq[0]++;
	else if (mot == 0x28) e.irq[1]++;
	else if (mot == 0x2C) e.irq[2]++;
}

static void sur_port(m92_carte *c, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	if (mot == 0)
	{
		char t[8];
		if (journal_commandes)
			fprintf(journal_commandes, "%u %02X\n", c->vblanks, donnee & 0xffu);
		snprintf(t, sizeof(t), "%02x", donnee & 0xff);
		if (e.commandes[0] && strlen(e.commandes) + 4 < sizeof(e.commandes))
			strcat(e.commandes, ",");
		if (strlen(e.commandes) + 3 < sizeof(e.commandes))
			strcat(e.commandes, t);
	}
	else if (mot < 256)
	{
		e.port_ecrit[mot] = 1;
		e.port_valeur[mot] = (uint16_t)(donnee & masque);
	}
}

static void sur_registre(m92_carte *c, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	(void)c;
	for (int i = 0; i < 9; i++)
		if (CONTROLES[i] == mot)
		{
			e.controle_ecrit[i] = 1;
			e.controle_valeur[i] = (uint16_t)(donnee & masque);
		}
}

static void sur_son(m92_carte *c, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	const int bas = (masque & 0xff) != 0;
	const uint32_t d = bas ? donnee & 0xffu : (donnee >> 8) & 0xffu, h = bas ? 0u : 1u;
	if (journal_son)
	{
		static uint32_t registre_ym;
		if (mot == 0xA8040)
			registre_ym = d;
		else if (mot == 0xA8042)
			fprintf(journal_son, "%u Y %02X %02X\n", c->vblanks, (unsigned)registre_ym, (unsigned)d);
		else if (mot < 0xA8040)
			fprintf(journal_son, "%u G %02X %02X\n", c->vblanks, (unsigned)((mot & 0x3Fu) >> 1), (unsigned)d);
	}
	if (mot >= 0xA8040 && mot <= 0xA8043)
		e.ym_h = (e.ym_h ^ ((((mot & 0xff) + h) * 256) + d)) * FNV_PREMIER;
	else if (mot < 0xA8040)
		e.ga_h = (e.ga_h ^ ((((mot & 0xff) + h) * 256) + d)) * FNV_PREMIER;
	else if (mot == 0xA8046)
		e.rep_h = (e.rep_h ^ (h * 256 + d)) * FNV_PREMIER;
}

/* ---- le scénario (le format de oracle_m92.lua) ---- */

typedef struct evenement
{
	uint32_t trame;
	char action[16], entree[12];
	uint32_t duree;
	int bloc, commutateur, on;
	uint32_t adresse, valeur;
} evenement;

static evenement *evenements;
static size_t n_evenements;
static uint32_t fin_scenario = 1000000;

typedef struct entree_nom { const char *nom; int mot; uint16_t masque; } entree_nom;
static const entree_nom ENTREES[] = {
	{ "right1", 0, 0x01 }, { "left1", 0, 0x02 }, { "down1", 0, 0x04 }, { "up1", 0, 0x08 }, { "force1", 0, 0x40 }, { "fire1", 0, 0x80 },
	{ "right2", 0, 0x100 }, { "left2", 0, 0x200 }, { "down2", 0, 0x400 }, { "up2", 0, 0x800 }, { "force2", 0, 0x4000 }, { "fire2", 0, 0x8000 },
	{ "start1", 1, 0x01 }, { "start2", 1, 0x02 }, { "coin1", 1, 0x04 }, { "coin2", 1, 0x08 }, { "service1", 1, 0x10 }, { "service", 1, 0x20 },
};
#define N_ENTREES ((int)(sizeof(ENTREES) / sizeof(ENTREES[0])))

static const entree_nom *chercher_entree(const char *nom)
{
	for (int i = 0; i < N_ENTREES; i++)
		if (!strcmp(ENTREES[i].nom, nom))
			return &ENTREES[i];
	return NULL;
}

static int lire_scenario(const char *chemin)
{
	FILE *f = fopen(chemin, "r");
	char ligne[512];
	uint32_t derniere = 0;
	size_t capacite = 0;
	if (!f)
	{
		fprintf(stderr, "scénario introuvable : %s\n", chemin);
		return -1;
	}
	while (fgets(ligne, sizeof(ligne), f))
	{
		char *diese = strchr(ligne, '#');
		if (diese)
			*diese = 0;
		char premier[32], action[16];
		int lus = 0;
		if (sscanf(ligne, "%31s %15s%n", premier, action, &lus) < 2)
			continue;
		const char *reste = ligne + lus;
		evenement ev;
		memset(&ev, 0, sizeof(ev));
		ev.trame = premier[0] == '+' ? derniere + (uint32_t)strtoul(premier + 1, NULL, 10) : (uint32_t)strtoul(premier, NULL, 10);
		derniere = ev.trame;
		snprintf(ev.action, sizeof(ev.action), "%s", action);
		ev.duree = 4;
		if (!strcmp(action, "press"))
		{
			unsigned d = 4;
			if (sscanf(reste, "%11s %u", ev.entree, &d) < 1) { fprintf(stderr, "scénario : press sans entrée\n"); return -1; }
			ev.duree = d;
		}
		else if (!strcmp(action, "hold") || !strcmp(action, "release"))
			sscanf(reste, "%11s", ev.entree);
		else if (!strcmp(action, "dip"))
		{
			char etat[8] = "";
			sscanf(reste, "%d %d %7s", &ev.bloc, &ev.commutateur, etat);
			ev.on = !strcmp(etat, "on");
		}
		else if (!strcmp(action, "poke") || !strcmp(action, "poke16") || !strcmp(action, "tenir") || !strcmp(action, "tenir16"))
		{
			char a[24], v[24];
			if (sscanf(reste, "%23s %23s", a, v) < 2) { fprintf(stderr, "scénario : %s sans valeur\n", action); return -1; }
			ev.adresse = (uint32_t)strtoul(a, NULL, 16);
			ev.valeur = (uint32_t)strtoul(v, NULL, 16);
		}
		else if (!strcmp(action, "son"))
		{
			char v[24];
			sscanf(reste, "%23s", v);
			ev.valeur = (uint32_t)strtoul(v, NULL, 16);
		}
		else if (!strcmp(action, "lacher"))
		{
			char a[24];
			sscanf(reste, "%23s", a);
			ev.adresse = (uint32_t)strtoul(a, NULL, 16);
		}
		else if (!strcmp(action, "capture"))
			continue;
		else if (!strcmp(action, "end"))
		{
			fin_scenario = ev.trame;
			continue;
		}
		else
		{
			fprintf(stderr, "action inconnue : %s\n", action);
			return -1;
		}
		if (ev.entree[0] && !chercher_entree(ev.entree))
		{
			fprintf(stderr, "entrée inconnue : %s\n", ev.entree);
			return -1;
		}
		if (n_evenements == capacite)
		{
			capacite = capacite ? capacite * 2 : 256;
			evenements = (evenement *)realloc(evenements, capacite * sizeof(evenement));
			if (!evenements)
				abort();
		}
		evenements[n_evenements++] = ev;
	}
	fclose(f);
	return 0;
}

/* ---- l'état du scénario pendant le rejeu ---- */

static int actives[N_ENTREES];
typedef struct relachement { uint32_t trame; int entree; } relachement;
static relachement *relachements;
static size_t n_relachements, capacite_relachements;
typedef struct tenu { uint32_t adresse, valeur; int mot; } tenu;
static tenu tenus[64];
static size_t n_tenus;

static int indice_entree(const char *nom)
{
	for (int i = 0; i < N_ENTREES; i++)
		if (!strcmp(ENTREES[i].nom, nom))
			return i;
	return -1;
}

/* Ce que fait le notifieur de trame de oracle_m92.lua et de m92ref au début du VBLANK 'numero' : les relâchements dus, les
 * évènements de la trame, les valeurs tenues, les entrées posées (lues par le jeu à partir du VBLANK suivant) */
static void appliquer_scenario(m92_carte *c, uint32_t numero)
{
	for (size_t i = 0; i < n_relachements;)
		if (relachements[i].trame == numero)
		{
			actives[relachements[i].entree] = 0;
			relachements[i] = relachements[--n_relachements];
		}
		else
			i++;
	for (size_t k = 0; k < n_evenements; k++)
	{
		const evenement *ev = &evenements[k];
		if (ev->trame != numero)
			continue;
		if (!strcmp(ev->action, "press") || !strcmp(ev->action, "hold") || !strcmp(ev->action, "release"))
		{
			const int i = indice_entree(ev->entree);
			if (ev->action[0] == 'r')
				actives[i] = 0;
			else
			{
				actives[i] = 1;
				if (ev->action[0] == 'p')
				{
					if (n_relachements == capacite_relachements)
					{
						capacite_relachements = capacite_relachements ? capacite_relachements * 2 : 64;
						relachements = (relachement *)realloc(relachements, capacite_relachements * sizeof(relachement));
						if (!relachements)
							abort();
					}
					relachements[n_relachements].trame = numero + ev->duree;
					relachements[n_relachements++].entree = i;
				}
			}
		}
		else if (!strcmp(ev->action, "dip"))
		{
			const uint16_t bit = (uint16_t)(1u << ((ev->bloc - 1) * 8 + (ev->commutateur - 1)));
			c->posees[2] = ev->on ? (uint16_t)(c->posees[2] & ~bit) : (uint16_t)(c->posees[2] | bit);   /* « on » met le bit à 0 */
		}
		else if (!strcmp(ev->action, "poke"))
			m92_ecrire8(c, ev->adresse, (uint8_t)ev->valeur);
		else if (!strcmp(ev->action, "poke16"))
			m92_ecrire16(c, ev->adresse, (uint16_t)ev->valeur);
		else if (!strcmp(ev->action, "son"))
			m92_port_ecrire16(c, 0, (uint16_t)ev->valeur);
		else if (!strcmp(ev->action, "tenir") || !strcmp(ev->action, "tenir16"))
		{
			const int mot = ev->action[5] == '1';
			size_t i = 0;
			for (; i < n_tenus; i++)
				if (tenus[i].adresse == ev->adresse)
					break;
			if (i == n_tenus && n_tenus < sizeof(tenus) / sizeof(tenus[0]))
				n_tenus++;
			if (i < n_tenus)
				tenus[i] = (tenu){ ev->adresse, ev->valeur, mot };
		}
		else if (!strcmp(ev->action, "lacher"))
			for (size_t i = 0; i < n_tenus; i++)
				if (tenus[i].adresse == ev->adresse)
				{
					tenus[i] = tenus[--n_tenus];
					break;
				}
	}
	for (size_t i = 0; i < n_tenus; i++)
		if (tenus[i].mot)
			m92_ecrire16(c, tenus[i].adresse, (uint16_t)tenus[i].valeur);
		else
			m92_ecrire8(c, tenus[i].adresse, (uint8_t)tenus[i].valeur);
	uint16_t p1p2 = 0xFFFF, coins = 0xFFFF;
	for (int i = 0; i < N_ENTREES; i++)
		if (actives[i])
		{
			if (ENTREES[i].mot == 0)
				p1p2 = (uint16_t)(p1p2 & ~ENTREES[i].masque);
			else
				coins = (uint16_t)(coins & ~ENTREES[i].masque);
		}
	c->posees[0] = p1p2;
	c->posees[1] = coins;
}

/* ---- l'état du banc : ce que le rejeu tient en plus de la machine (scénario en cours, accumulateurs de l'empreinte) ---- */

typedef struct etat_banc
{
	int actives[N_ENTREES];
	relachement *relachements;
	size_t n_relachements;
	tenu tenus[64];
	size_t n_tenus;
	char *empreinte;                     /* une copie de 'e' */
	void *coeur;
	size_t taille_coeur;
	uint32_t numero;
} etat_banc;

static void banc_sauver(etat_banc *b)
{
	memcpy(b->actives, actives, sizeof(actives));
	b->n_relachements = n_relachements;
	b->relachements = (relachement *)malloc(n_relachements * sizeof(relachement) + 1);
	memcpy(b->relachements, relachements, n_relachements * sizeof(relachement));
	memcpy(b->tenus, tenus, sizeof(tenus));
	b->n_tenus = n_tenus;
	b->empreinte = (char *)malloc(sizeof(e));
	memcpy(b->empreinte, &e, sizeof(e));
}

static void banc_restaurer(const etat_banc *b)
{
	memcpy(actives, b->actives, sizeof(actives));
	n_relachements = b->n_relachements;
	if (n_relachements > capacite_relachements)
	{
		capacite_relachements = n_relachements;
		relachements = (relachement *)realloc(relachements, capacite_relachements * sizeof(relachement));
	}
	memcpy(relachements, b->relachements, n_relachements * sizeof(relachement));
	memcpy(tenus, b->tenus, sizeof(tenus));
	n_tenus = b->n_tenus;
	memcpy(&e, b->empreinte, sizeof(e));
}

/* Le banc dans les sections d'un état sur disque (--sauver-reprise, --reprendre) */
static void banc_sections_ecrire(frontal_sections *s)
{
	sections_ajouter(s, "banc.act", actives, sizeof(actives));
	sections_ajouter(s, "banc.rel", relachements, n_relachements * sizeof(relachement));
	sections_ajouter(s, "banc.ten", tenus, sizeof(tenus));
	const uint32_t n = (uint32_t)n_tenus;
	sections_ajouter(s, "banc.nt", &n, sizeof(n));
	sections_ajouter(s, "banc.emp", &e, sizeof(e));
}

static int banc_sections_lire(const uint8_t *bloc, size_t taille)
{
	char erreur[200];
	size_t n = 0;
	uint32_t nt = 0;
	if (sections_lire(bloc, taille, "banc.act", actives, sizeof(actives), erreur, sizeof(erreur)) != 0
		|| sections_lire(bloc, taille, "banc.ten", tenus, sizeof(tenus), erreur, sizeof(erreur)) != 0
		|| sections_lire(bloc, taille, "banc.nt", &nt, sizeof(nt), erreur, sizeof(erreur)) != 0
		|| sections_lire(bloc, taille, "banc.emp", &e, sizeof(e), erreur, sizeof(erreur)) != 0)
	{
		fprintf(stderr, "reprendre : %s\n", erreur);
		return -1;
	}
	const relachement *r = (const relachement *)sections_trouver(bloc, taille, "banc.rel", &n);
	n_tenus = nt;
	n_relachements = n / sizeof(relachement);
	if (n_relachements > capacite_relachements)
	{
		capacite_relachements = n_relachements;
		relachements = (relachement *)realloc(relachements, capacite_relachements * sizeof(relachement));
	}
	if (n_relachements)
		memcpy(relachements, r, n_relachements * sizeof(relachement));
	return 0;
}

/* L'état au point de reprise : les sections de la machine et celles du banc, dans un vrai fichier d'état */
static void ecrire_reprise(const char *chemin)
{
	char erreur[300];
	frontal_sections s;
	frontal_etat_entete t;
	size_t taille = 0;
	sections_ouvrir(&s);
	machine->disque_ecrire(NULL, &s);
	banc_sections_ecrire(&s);
	uint8_t *bloc = sections_prendre(&s, &taille);
	memset(&t, 0, sizeof(t));
	snprintf(t.jeu, sizeof(t.jeu), "%s", machine->cle);
	t.version_machine = machine->version_disque;
	t.date = (int64_t)time(NULL);
	t.trame = frontal_coeur_numero();
	if (!bloc || etat_fichier_ecrire(chemin, &t, image_m92_pixels(), IMAGE_M92_LARGEUR, IMAGE_M92_HAUTEUR, bloc, taille, erreur,
		sizeof(erreur)) != 0)
	{
		fprintf(stderr, "sauver-reprise : %s\n", bloc ? erreur : "plus de mémoire");
		exit(1);
	}
	free(bloc);
	fprintf(stderr, "sauver-reprise : état pris au point de reprise après le VBLANK %u, %llu échantillons de son mêlés -> %s\n",
		frontal_coeur_numero(), (unsigned long long)son_m92_produits(), chemin);
}

/* Une trame jouée par le rembobinage (pour refaire l'image de la trame où il recule) */
static int rejouer_trame(void)
{
	int code = 0;
	frontal_coeur_trame(&code);
	return code;
}

static uint64_t fnv_flottants(const float *f, size_t n)
{
	uint64_t h = FNV_BASE;
	for (size_t i = 0; i < n; i++)
	{
		uint32_t v;
		memcpy(&v, &f[i], sizeof(v));
		h = (h ^ v) * FNV_PREMIER;
	}
	return h;
}

/* ---- le rejeu ---- */

typedef struct options_rejeu
{
	const char *scenario, *sortie, *roms, *reglages, *wav_natif, *brutes;
	const char *essai_etat, *sauver_reprise, *reprendre;
	int rembobinage;                     /* --essai-rembobinage : l'essai d'état se fait par l'historique du rembobinage */
	int images;
	/* les mesures de la fiche et ses épreuves (mêmes noms et mêmes formats que le rejeu de la M72) */
	const char *memoire;                 /* --memoire ADRESSE:TAILLE,... : ces octets, à chaque changement, dans memoire.txt */
	const char *vidages;                 /* --vidages DEBUT-FIN/PAS : la RAM (0xE0000-0xEFFFF) à ces VBLANK, bout à bout, dans
	                                      * vidages.bin (64 Ko chacun ; hors de git : ce n'est pas de la ROM, mais des données du jeu) */
	const char *ecritures;               /* --ecritures DEBUT-FIN[@V-W] (hexadécimal ; VBLANK V à W) : chaque écriture du V33 dans cette
	                                      * plage, avec PS:IP, dans ecritures.txt (qui écrit quoi : pour lire le programme) */
	const char *interpretees;            /* --interpretees F : chaque prise de main de l'interpréteur de secours (VBLANK, adresse,
	                                      * V33 ou V35) : ce sont les racines qui manquent à la traduction */
	const char *ppm;                     /* --ppm N,N,... : ces images en PPM */
	const char *recettes;                /* --recettes niveau=3,... : l'entraînement du frontal, posé par son moteur */
	const char *journal_succes;          /* --journal-succes F : les évènements et succès de la fiche, avec leur VBLANK */
	const char *son_commandes;           /* --son-commandes V:C,... : la commande C au verrou du son, comme le jukebox */
	const char *journal_commandes;       /* --journal-commandes F : chaque commande du jeu au verrou du son */
	const char *journal_son;             /* --journal-son F : les écritures au YM2151 (Y registre valeur) et au GA20 (G) */
	const char *scores;                  /* --scores F : le tableau des scores gardé, remis par le frontal */
	int processeur;                      /* --processeur N[@V] : l'horloge du V33 multipliée par N, à partir du VBLANK V */
	uint32_t processeur_vblank;
} options_rejeu;

static FILE *ouvrir(const char *chemin, const char *mode)
{
	FILE *f = fopen(chemin, mode);
	if (!f)
	{
		fprintf(stderr, "%s : impossible d'écrire\n", chemin);
		exit(1);
	}
	return f;
}

/* « 42FCD:1,42F38:2 » : une ligne « trame adresse=valeur... » quand une des valeurs change */
static void memoire_relever(FILE *f, const char *spec, uint32_t numero)
{
	static char avant[1024];
	char ligne[1024];
	size_t n = 0;
	ligne[0] = 0;
	for (const char *p = spec; *p && n < sizeof(ligne) - 32;)
	{
		char *fin;
		const unsigned long adresse = strtoul(p, &fin, 16);
		unsigned long taille = 1;
		if (*fin == ':')
			taille = strtoul(fin + 1, &fin, 10);
		uint32_t v = 0;
		for (unsigned long k = 0; k < taille && k < 4; k++)
			v |= (uint32_t)machine->lire(NULL, (uint32_t)(adresse + k)) << (8 * k);
		n += (size_t)snprintf(ligne + n, sizeof(ligne) - n, " %05lX=%0*X", adresse, (int)(2 * taille), (unsigned)v);
		if (*fin != ',')
			break;
		p = fin + 1;
	}
	if (strcmp(ligne, avant))
	{
		fprintf(f, "%u%s\n", numero, ligne);
		snprintf(avant, sizeof(avant), "%s", ligne);
	}
}

static void ecrire_ppm(const char *dossier, uint32_t numero)
{
	char chemin[4096];
	snprintf(chemin, sizeof(chemin), "%s/image_%u.ppm", dossier, numero);
	FILE *f = ouvrir(chemin, "wb");
	const uint32_t *px = image_m92_pixels();
	fprintf(f, "P6\n%d %d\n255\n", IMAGE_M92_LARGEUR, IMAGE_M92_HAUTEUR);
	for (int i = 0; i < IMAGE_M92_LARGEUR * IMAGE_M92_HAUTEUR; i++)
	{
		const uint8_t rvb[3] = { (uint8_t)(px[i] >> 16), (uint8_t)(px[i] >> 8), (uint8_t)px[i] };
		fwrite(rvb, 1, 3, f);
	}
	fclose(f);
}

static FILE *journal_interpretees;
static void sur_interpretation33(void *c, uint32_t a) { (void)c; fprintf(journal_interpretees, "%u %05X V33\n", jeu_m92_carte()->vblanks, (unsigned)a); }
static void sur_interpretation35(void *c, uint32_t a) { (void)c; fprintf(journal_interpretees, "%u %05X V35\n", jeu_m92_carte()->vblanks, (unsigned)a); }

/* --ecritures : le bus du V33 doublé d'une écoute des écritures (la mesure seulement : la carte n'en sait rien) */
static FILE *journal_ecritures;
static nec_bus bus_ecoute;
static const nec_bus *bus_vrai;
static uint32_t ecr_debut, ecr_fin, ecr_v = 0, ecr_w = 0xFFFFFFFFu;

static void noter_ecriture(m92_carte *c, uint32_t a, unsigned v, int octets)
{
	if (a >= ecr_debut && a <= ecr_fin && c->vblanks >= ecr_v && c->vblanks <= ecr_w)
		fprintf(journal_ecritures, "%u %04X:%04X %05X=%0*X\n", c->vblanks, v30.ps, v30.ip, (unsigned)a, 2 * octets, v);
}
static void ecouter8(m92_carte *c, uint32_t a, uint8_t v) { noter_ecriture(c, a, v, 1); bus_vrai->ecrire8(c, a, v); }
static void ecouter16(m92_carte *c, uint32_t a, uint16_t v) { noter_ecriture(c, a, v, 2); bus_vrai->ecrire16(c, a, v); }

static void ecouter_ecritures(void)
{
	if (!journal_ecritures || v30.bus == &bus_ecoute)
		return;
	bus_vrai = v30.bus;
	bus_ecoute = *bus_vrai;
	bus_ecoute.ecrire8 = ecouter8;
	bus_ecoute.ecrire16 = ecouter16;
	v30.bus = &bus_ecoute;
}

/* Les commandes du jukebox, posées comme les entrées : à la fin du VBLANK */
static void poser_commandes(const char *spec, uint32_t numero)
{
	for (const char *p = spec; *p;)
	{
		char *fin;
		const unsigned long v = strtoul(p, &fin, 0);
		if (*fin != ':')
			break;
		const unsigned long c = strtoul(fin + 1, &fin, 0);
		if (v == numero)
			machine->son_commande(NULL, (uint8_t)c);
		if (*fin != ',')
			break;
		p = fin + 1;
	}
}

static int creer_dossier(const char *chemin)
{
#ifdef _WIN32
	const int r = _mkdir(chemin);
#else
	const int r = mkdir(chemin, 0777);
#endif
	return r != 0 && errno != EEXIST ? -1 : 0;
}

static int est_brute(const char *liste, uint32_t n)
{
	if (!liste)
		return 0;
	for (const char *p = liste; *p;)
	{
		char *fin;
		const unsigned long v = strtoul(p, &fin, 10);
		if (fin == p)
			break;
		if (v == n)
			return 1;
		p = *fin ? fin + 1 : fin;
	}
	return 0;
}

static int rejouer(const options_rejeu *o, const char *roms)
{
	char chemin[4096], erreur[1024];
	m92_carte *carte = jeu_m92_carte();
	FILE *images = NULL;
	if (machine->charger(NULL, roms, erreur, sizeof(erreur)) != 0)
	{
		fprintf(stderr, "ROM : %s\n", erreur);
		return 1;
	}
	if (creer_dossier(o->sortie) != 0)
	{
		fprintf(stderr, "%s : impossible de créer le dossier\n", o->sortie);
		return 1;
	}
	if (lire_scenario(o->scenario) != 0)
		return 1;
	snprintf(chemin, sizeof(chemin), "%s/hashes.txt", o->sortie);
	hashes = fopen(chemin, "w");
	snprintf(chemin, sizeof(chemin), "%s/details.txt", o->sortie);
	details = fopen(chemin, "w");
	if (!hashes || !details)
	{
		fprintf(stderr, "%s : impossible d'écrire\n", o->sortie);
		return 1;
	}
	fputs("# vblank int total | ram vram sprites palette sprites_tampon sprites_brut palette_brute ram_son registres ports son ga20 regs_son | "
		"commandes | temoins()\n", details);
	if (o->images)
	{
		snprintf(chemin, sizeof(chemin), "%s/images.txt", o->sortie);
		images = fopen(chemin, "w");
		if (!images)
			return 1;
	}
	if (o->wav_natif)
	{
		FILE *w = fopen(o->wav_natif, "wb");
		if (!w)
		{
			fprintf(stderr, "%s : impossible d'écrire\n", o->wav_natif);
			return 1;
		}
		son_m92_wav(w);
	}
	FILE *memoire = NULL, *vidages = NULL, *succes = NULL;
	uint32_t vidage_debut = 0, vidage_fin = 0, vidage_pas = 1;
	if (o->memoire)
	{
		snprintf(chemin, sizeof(chemin), "%s/memoire.txt", o->sortie);
		memoire = ouvrir(chemin, "wb");
	}
	if (o->vidages)
	{
		if (sscanf(o->vidages, "%u-%u/%u", &vidage_debut, &vidage_fin, &vidage_pas) < 2 || !vidage_pas)
		{
			fprintf(stderr, "--vidages DEBUT-FIN/PAS\n");
			return 2;
		}
		snprintf(chemin, sizeof(chemin), "%s/vidages.bin", o->sortie);
		vidages = ouvrir(chemin, "wb");
	}
	if (o->ecritures)
	{
		if (sscanf(o->ecritures, "%x-%x@%u-%u", &ecr_debut, &ecr_fin, &ecr_v, &ecr_w) < 2)
			return 2;
		snprintf(chemin, sizeof(chemin), "%s/ecritures.txt", o->sortie);
		journal_ecritures = ouvrir(chemin, "wb");
	}
	if (o->interpretees)
		journal_interpretees = ouvrir(o->interpretees, "wb");
	if (o->journal_commandes)
		journal_commandes = ouvrir(o->journal_commandes, "wb");
	if (o->journal_son)
		journal_son = ouvrir(o->journal_son, "wb");
	static frontal_fiche fiche;
	if (fiche_lire(&fiche, jeu->fiche, erreur, sizeof(erreur)) != 0)
	{
		fprintf(stderr, "%s\n", erreur);
		return 1;
	}
	if (o->scores && scores_rejeu(machine, &fiche, o->scores) != 0)
	{
		fprintf(stderr, "%s : tableau des scores illisible\n", o->scores);
		return 1;
	}
	/* l'entraînement du frontal : les mêmes réglages que dans le fichier (« entrainement.QUOI = VALEUR ») */
	static frontal_reglages regl;
	recettes_defaut(&regl.entrainement);
	if (o->recettes || o->journal_succes)
	{
		frontal_contexte_reglages cr = { machine, &fiche, NULL };
		reglages_brancher(&cr);
		recettes_brancher(machine, &fiche);
		char liste[512];
		snprintf(liste, sizeof(liste), "%s", o->recettes ? o->recettes : "");
		for (char *p = strtok(liste, ","); p; p = strtok(NULL, ","))
		{
			char *egal = strchr(p, '=');
			if (!egal || (*egal = 0, reglages_lire_entrainement(&regl, p, egal + 1) != 0))
			{
				fprintf(stderr, "--recettes : « %s » refusé\n", p);
				return 1;
			}
		}
	}
	if (o->journal_succes)
	{
		infos_brancher(machine, &fiche);
		if (succes_brancher(machine, jeu->fiche, o->sortie, erreur, sizeof(erreur)) != 0)
		{
			fprintf(stderr, "--journal-succes : %s\n", erreur);
			return 1;
		}
		succes = ouvrir(o->journal_succes, "wb");
		succes_journal(succes);
		succes_mise_sous_tension();
	}
	uint32_t recettes_ecrites = 0;
	if (o->processeur && !o->processeur_vblank)
		machine->accelerer(NULL, o->processeur);
	effacer_empreinte();
	const machine_m92_ecoutes ecoutes = { sur_lecture, sur_port, sur_son, sur_registre };
	machine_m92_rejeu(&ecoutes);
	uint32_t trame_reprise = 0, essai_v = 0, essai_d = 0;
	char fichier_reprise[1100] = "reprise.etat";
	if (o->sauver_reprise)
	{
		trame_reprise = (uint32_t)strtoul(o->sauver_reprise, NULL, 10);
		const char *deux = strchr(o->sauver_reprise, ':');
		if (deux)
			snprintf(fichier_reprise, sizeof(fichier_reprise), "%s", deux + 1);
	}
	if (o->essai_etat)
	{
		essai_v = (uint32_t)strtoul(o->essai_etat, NULL, 10);
		essai_d = strchr(o->essai_etat, ':') ? (uint32_t)strtoul(strchr(o->essai_etat, ':') + 1, NULL, 10) : 200;
		tracer = 1;
	}
	if (o->reprendre)
	{
		/* l'état relu d'un fichier, à son point de reprise */
		frontal_etat_entete t;
		size_t taille = 0;
		uint8_t *bloc = etat_fichier_lire(o->reprendre, machine->cle, &t, &taille, erreur, sizeof(erreur));
		if (!bloc || frontal_coeur_ouvrir_reprise(machine, jeu->dsw_repos, bloc, taille, erreur, sizeof(erreur)) != 0
			|| banc_sections_lire(bloc, taille) != 0)
		{
			fprintf(stderr, "reprendre : %s\n", erreur);
			return 1;
		}
		fprintf(stderr, "reprendre : %s, pris après le VBLANK %u ; %llu échantillons de son déjà mêlés\n", o->reprendre, t.trame,
			(unsigned long long)son_m92_produits());
		free(bloc);
	}
	/* jeu->dsw_repos au départ, comme MAME et le banc : le scénario règle les interrupteurs lui-même */
	else if (frontal_coeur_ouvrir(machine, jeu->dsw_repos) != 0)
		return 1;
	etat_banc banc;
	memset(&banc, 0, sizeof(banc));
	if (o->rembobinage && rembobinage_ouvrir(machine, 4096, (size_t)1 << 30) != 0)
	{
		fprintf(stderr, "essai-rembobinage : rembobinage indisponible\n");
		return 1;
	}
	int phase = 0, code = 0, egal_essai = -1;
	size_t debut_trace = 0, fin_passe = 0;
	for (;;)
	{
		const uint32_t numero = frontal_coeur_trame(&code);
		if (!numero)
			break;
		if (frontal_coeur_au_point_de_reprise())
		{
			/* en pleine trame, au point de reprise demandé : l'état sur disque, puis la trame continue */
			ecrire_reprise(fichier_reprise);
			continue;
		}
		/* l'image N - 1, vue au VBLANK N */
		if ((images || tracer) && numero >= 2)
		{
			const uint64_t h = image_m92_empreinte();
			tracer_pas(2, numero - 1, h);
			if (images)
				fprintf(images, "%u %016llx\n", numero - 1, (unsigned long long)h);
			if (images && est_brute(o->brutes, numero - 1))
			{
				snprintf(chemin, sizeof(chemin), "%s/%u.bin", o->sortie, numero - 1);
				FILE *f = fopen(chemin, "wb");
				if (f)
				{
					fwrite(image_m92_pixels(), 4, (size_t)IMAGE_M92_LARGEUR * IMAGE_M92_HAUTEUR, f);
					fclose(f);
				}
			}
		}
		if (tracer)
		{
			/* le son que la trame a mêlé : le frontal le prend à chaque trame */
			static float flot[8192];
			size_t n;
			uint64_t h = FNV_BASE;
			while ((n = machine->son(NULL, flot, sizeof(flot) / sizeof(flot[0]))) > 0)
				h = (h ^ fnv_flottants(flot, n)) * FNV_PREMIER;
			tracer_pas(3, numero, h);
		}
		ecouter_ecritures();
		if (journal_interpretees)
		{
			v30.ecoute_interpretation = sur_interpretation33;
			v35.ecoute_interpretation = sur_interpretation35;
		}
		if (memoire)
			memoire_relever(memoire, o->memoire, numero);
		if (vidages && numero >= vidage_debut && numero <= vidage_fin && (numero - vidage_debut) % vidage_pas == 0)
		{
			static uint8_t ram[0x10000];
			for (uint32_t a = 0; a < sizeof(ram); a++)
				ram[a] = (uint8_t)machine->lire(NULL, 0xE0000u + a);
			fwrite(ram, 1, sizeof(ram), vidages);
		}
		if (est_brute(o->ppm, numero))
			ecrire_ppm(o->sortie, numero);
		if (o->scores)
			scores_trame(numero);
		if (o->processeur && o->processeur_vblank && numero == o->processeur_vblank)
			machine->accelerer(NULL, o->processeur);
		if (numero >= fin_scenario)
			break;
		if (phase == 1 && numero == essai_v + essai_d)
		{
			/* la fin de la première passe : l'état d'il y a D trames est remis, et la partie refait ses D trames */
			fin_passe = n_trace;
			if (o->rembobinage)
			{
				/* la trame V + D est la dernière de l'historique : posée comme les autres, puis retenue */
				appliquer_scenario(carte, numero);
				rembobinage_retenir();
				/* recule d'autant de trames que l'aller : chaque trame reculée est rejouée pour son image, comme en jeu */
				const int trace_avant = tracer;
				tracer = 0;
				while (frontal_coeur_numero() > essai_v)
					if (rembobinage_reculer(rejouer_trame) != 0)
					{
						fprintf(stderr, "essai-rembobinage : historique épuisé au VBLANK %u (parti du %u, visé %u)\n",
							frontal_coeur_numero(), numero, essai_v);
						return 1;
					}
				tracer = trace_avant;
			}
			else if (frontal_coeur_etat_restaurer(banc.coeur, banc.taille_coeur) != 0)
			{
				fprintf(stderr, "essai-etat : restauration refusée\n");
				return 1;
			}
			banc_restaurer(&banc);
			phase = 2;
			continue;
		}
		if (phase == 2 && numero == essai_v + essai_d)
		{
			const size_t attendu = fin_passe - debut_trace, obtenu = n_trace - fin_passe;
			size_t egales = 0;
			for (size_t k = 0; k < attendu && k < obtenu; k++)
				if (trace[debut_trace + k].quoi == trace[fin_passe + k].quoi && trace[debut_trace + k].a == trace[fin_passe + k].a
					&& trace[debut_trace + k].b == trace[fin_passe + k].b)
					egales++;
			egal_essai = egales == attendu && attendu == obtenu;
			fprintf(stderr, "%s : état pris au VBLANK %u, remis au VBLANK %u : %zu pas égaux sur %zu (%zu refaits) : %s\n", o->rembobinage ? "essai-rembobinage" : "essai-etat", essai_v,
				numero, egales, attendu, obtenu, egal_essai ? "ÉGAL" : "DIFFÉRENT");
			break;
		}
		appliquer_scenario(carte, numero);
		if (o->son_commandes)
			poser_commandes(o->son_commandes, numero);
		if ((o->recettes || succes) && recettes_trame(&regl.entrainement, numero))
			recettes_ecrites++;
		if (succes)
			succes_trame(numero, recettes_partie_commence(), machine->dsw_repos);
		if (o->rembobinage && phase >= 1)
			rembobinage_retenir();
		if (essai_v && phase == 0 && numero >= essai_v)
		{
			/* l'état de la borne, pris ici à l'arrêt du VBLANK : la machine, la pile de sa coroutine, et le banc */
			banc.taille_coeur = frontal_coeur_etat_taille();
			banc.coeur = malloc(banc.taille_coeur);
			if (o->rembobinage)
				rembobinage_retenir();       /* (la trame V est la première de l'historique) */
			else if (!banc.coeur || frontal_coeur_etat_sauver(banc.coeur, banc.taille_coeur) != 0)
			{
				fprintf(stderr, "essai-etat : état indisponible\n");
				return 1;
			}
			banc_sauver(&banc);
			essai_v = numero;
			debut_trace = n_trace;
			phase = 1;
		}
		if (trame_reprise && numero == trame_reprise && !frontal_coeur_demander_reprise())
		{
			fprintf(stderr, "sauver-reprise : cette borne ne sait pas s'arrêter à un point de reprise\n");
			return 1;
		}
	}
	if (o->essai_etat && egal_essai < 0)
		fprintf(stderr, "essai-etat : le scénario s'arrête avant la fin de l'essai\n");
	const uint32_t derniere = carte->vblanks;
	frontal_coeur_fermer();
	if (o->wav_natif)
	{
		son_m92_vider();
		son_m92_fermer_wav();
	}
	if (o->recettes)
		fprintf(stderr, "recettes : l'entraînement a écrit à %u trames\n", recettes_ecrites);
	FILE *const a_fermer[] = { images, memoire, vidages, succes, journal_commandes, journal_son, journal_ecritures, journal_interpretees };
	for (size_t i = 0; i < sizeof(a_fermer) / sizeof(a_fermer[0]); i++)
		if (a_fermer[i])
			fclose(a_fermer[i]);
	fclose(hashes);
	fclose(details);
	snprintf(chemin, sizeof(chemin), "%s/fin.txt", o->sortie);
	FILE *f = fopen(chemin, "w");
	if (f)
	{
		fprintf(f, "vblank=%u interruptions=%u\n", derniere, e.interruptions);
		fprintf(f, "rep_coupes=%llu retours_ailleurs=%llu appels_calcules=%llu interpretees=%llu\n", (unsigned long long)v30.rep_coupes,
			(unsigned long long)v30.retours_ailleurs, (unsigned long long)v30.appels_calcules, (unsigned long long)v30.interpretees);
		fprintf(f, "v35 : interruptions=%llu rep_coupes=%llu retours_ailleurs=%llu appels_calcules=%llu interpretees=%llu\n",
			(unsigned long long)v35.interruptions, (unsigned long long)v35.rep_coupes, (unsigned long long)v35.retours_ailleurs,
			(unsigned long long)v35.appels_calcules, (unsigned long long)v35.interpretees);
		fclose(f);
	}
	return code ? code : (o->essai_etat && egal_essai != 1) ? 4 : 0;
}

static void usage(void)
{
	fprintf(stderr, "Usage : %s --scenario F --sortie DOSSIER [--roms DOSSIER|ZIP] [--reglages D] [--wav-natif F.wav] [--images] "
		"[--brutes N,M,...] [--essai-etat V:D] [--essai-rembobinage V:D] [--sauver-reprise V:FICHIER] [--reprendre FICHIER]\n"
		"    [--memoire ADRESSE:TAILLE,...] [--vidages DEBUT-FIN/PAS] [--ecritures DEBUT-FIN[@V-W]] [--interpretees F] [--ppm N,...] [--recettes CLE=V,...] [--scores F]\n"
		"    [--journal-succes F] [--son-commandes V:C,...] [--journal-commandes F] [--journal-son F] [--processeur N[@V]]\n",
		jeu->cle);
	exit(2);
}

int jeu_m92_lancer(const jeu_m92 *j, int argc, char *argv[])
{
	options_rejeu o;
	memset(&o, 0, sizeof(o));
	machine_m92_preparer(j);
	jeu = j;
	machine = jeu_m92_machine();
	/* le rejeu a ses options ; tout le reste va au frontal */
	for (int i = 1; i < argc; i++)
		if (!strcmp(argv[i], "--scenario"))
		{
			for (int k = 1; k < argc; k++)
			{
				const char *a = argv[k];
#define SUIVANT() (k + 1 < argc ? argv[++k] : (usage(), (char *)NULL))
				if (!strcmp(a, "--scenario")) o.scenario = SUIVANT();
				else if (!strcmp(a, "--sortie")) o.sortie = SUIVANT();
				else if (!strcmp(a, "--roms")) o.roms = SUIVANT();
				else if (!strcmp(a, "--reglages")) o.reglages = SUIVANT();
				else if (!strcmp(a, "--wav-natif")) o.wav_natif = SUIVANT();
				else if (!strcmp(a, "--images")) o.images = 1;
				else if (!strcmp(a, "--essai-etat")) o.essai_etat = SUIVANT();
				else if (!strcmp(a, "--essai-rembobinage")) { o.essai_etat = SUIVANT(); o.rembobinage = 1; }
				else if (!strcmp(a, "--sauver-reprise")) o.sauver_reprise = SUIVANT();
				else if (!strcmp(a, "--reprendre")) o.reprendre = SUIVANT();
				else if (!strcmp(a, "--memoire")) o.memoire = SUIVANT();
				else if (!strcmp(a, "--vidages")) o.vidages = SUIVANT();
				else if (!strcmp(a, "--ecritures")) o.ecritures = SUIVANT();
				else if (!strcmp(a, "--interpretees")) o.interpretees = SUIVANT();
				else if (!strcmp(a, "--ppm")) o.ppm = SUIVANT();
				else if (!strcmp(a, "--recettes")) o.recettes = SUIVANT();
				else if (!strcmp(a, "--journal-succes")) o.journal_succes = SUIVANT();
				else if (!strcmp(a, "--son-commandes")) o.son_commandes = SUIVANT();
				else if (!strcmp(a, "--journal-commandes")) o.journal_commandes = SUIVANT();
				else if (!strcmp(a, "--journal-son")) o.journal_son = SUIVANT();
				else if (!strcmp(a, "--scores")) o.scores = SUIVANT();
				else if (!strcmp(a, "--processeur"))
				{
					const char *v = SUIVANT();
					o.processeur = atoi(v);
					if (o.processeur < 1 || o.processeur > 8)
						usage();
					if (strchr(v, '@'))
						o.processeur_vblank = (uint32_t)strtoul(strchr(v, '@') + 1, NULL, 10);
				}
				else if (!strcmp(a, "--brutes")) { o.brutes = SUIVANT(); o.images = 1; }
				else usage();
#undef SUIVANT
			}
			if (!o.sortie)
				usage();
			char chemin[1024];
			if (!o.roms)
				frontal_chemin_roms(machine, o.reglages, chemin, sizeof(chemin));
			return rejouer(&o, o.roms ? o.roms : chemin);
		}
	const frontal_jeu fj = { machine, jeu->fiche, jeu->greffon, NULL };
	return frontal_lancer(&fj, argc, argv);
}

/* ---- la collection (frontal_lancer_jeux) ---- */

static void collection_preparer(const void *description)
{
	jeu = (const jeu_m92 *)description;
	machine_m92_preparer(jeu);
	machine = jeu_m92_machine();
}

static int collection_lancer(const void *description, int argc, char **argv)
{
	return jeu_m92_lancer((const jeu_m92 *)description, argc, argv);
}

frontal_collection_jeu jeu_m92_collection(const jeu_m92 *j)
{
	const frontal_collection_jeu c = { j->cle, { jeu_m92_machine(), j->fiche, j->greffon, NULL }, j, collection_preparer, collection_lancer };
	return c;
}
