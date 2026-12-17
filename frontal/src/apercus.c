/*
 * frontal : les aperçus des départs (voir apercus.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Un fichier d'image : « ARCA », la version, la largeur et la hauteur (16 bits), le format (0 : RGB565), puis les points ;
 * petit-boutiste.
 */
#define _POSIX_C_SOURCE 200809L        /* rename, stat */

#include "frontal/apercus.h"

#include "frontal/boss.h"
#include "frontal/galerie.h"

#include "frontal/coeur.h"
#include "frontal/image.h"
#include "frontal/processus.h"
#include "frontal/recettes.h"
#include "frontal/reglages.h"

#include <SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define VERSION 2                         /* 2 : les images dans le sens de l'écran (la rotation de la machine) */
#define DEPARTS_MAX 64
#define TROP_LONG 3000                  /* trames : un départ qui n'entre pas en jeu dans ce délai est laissé */

/* ---- les fichiers ---- */

static void poser16(uint8_t *p, unsigned v)
{
	p[0] = (uint8_t)v;
	p[1] = (uint8_t)(v >> 8);
}

static uint16_t en_565(uint32_t c)
{
	return (uint16_t)((c >> 8 & 0xF800u) | (c >> 5 & 0x07E0u) | (c >> 3 & 0x001Fu));
}

static unsigned lire16(const uint8_t *p)
{
	return (unsigned)p[0] | (unsigned)p[1] << 8;
}

/* Écrit à côté puis renomme : un fichier n'est jamais lu à moitié écrit */
static int ecrire_image(const char *chemin, const uint32_t *points, int l, int h)
{
	char provisoire[1200];
	snprintf(provisoire, sizeof(provisoire), "%s.%lu.tmp", chemin, (unsigned long)SDL_GetTicks());
	FILE *f = fopen(provisoire, "wb");
	if (!f)
		return -1;
	uint8_t e[12] = { 'A', 'R', 'C', 'A', VERSION, 0 };
	poser16(e + 6, (unsigned)l);
	poser16(e + 8, (unsigned)h);
	int ok = fwrite(e, 1, 12, f) == 12;
	for (size_t i = 0; ok && i < (size_t)l * (size_t)h; i++)
	{
		uint8_t b[2];
		poser16(b, en_565(points[i]));
		ok = fwrite(b, 1, 2, f) == 2;
	}
	if (fclose(f) != 0)
		ok = 0;
	if (!ok || rename(provisoire, chemin) != 0)
	{
		remove(provisoire);
		return -1;
	}
	return 0;
}

static uint16_t *lire_image(const char *chemin, int *l, int *h)
{
	FILE *f = fopen(chemin, "rb");
	if (!f)
		return NULL;
	uint8_t e[12];
	uint16_t *points = NULL;
	if (fread(e, 1, 12, f) == 12 && !memcmp(e, "ARCA", 4) && e[4] == VERSION && !lire16(e + 10))
	{
		*l = (int)lire16(e + 6);
		*h = (int)lire16(e + 8);
		const size_t n = (size_t)*l * (size_t)*h;
		uint8_t *brut = n && n <= 1024 * 1024 ? malloc(n * 2) : NULL;
		if (brut && fread(brut, 1, n * 2, f) == n * 2 && (points = malloc(n * 2)) != NULL)
			for (size_t i = 0; i < n; i++)
				points[i] = (uint16_t)lire16(brut + 2 * i);
		free(brut);
	}
	fclose(f);
	return points;
}

static void chemin_depart(const char *dossier, int k, char *chemin, size_t taille)
{
	snprintf(chemin, taille, "%s/apercus/depart_%02d.img", dossier, k);
}

/* ---- la fiche ---- */

int apercus_lire_fiche(const char *texte, apercus_fiche *a)
{
	memset(a, 0, sizeof(*a));
	int dans = 0;
	while (texte && *texte)
	{
		char ligne[256];
		const char *fin = strchr(texte, '\n');
		const size_t n = fin ? (size_t)(fin - texte) : strlen(texte);
		snprintf(ligne, sizeof(ligne), "%.*s", (int)(n < sizeof(ligne) ? n : sizeof(ligne) - 1), texte);
		texte = fin ? fin + 1 : texte + n;
		char *p = ligne;
		while (*p == ' ' || *p == '\t')
			p++;
		if (*p == '[')
		{
			dans = !strncmp(p, "[apercus]", 9);
			continue;
		}
		if (!dans || *p == '#' || !*p)
			continue;
		unsigned v[1] = { 0 };
		if (sscanf(p, "piece = %u", &v[0]) == 1)
			a->piece = v[0];
		else if (sscanf(p, "depart = %u", &v[0]) == 1)
			a->depart = v[0];
		else if (sscanf(p, "apres = %u", &v[0]) == 1)
			a->apres = v[0];
	}
	a->present = a->depart > a->piece && a->piece > 0;
	return a->present;
}

/* ---- côté enfant ---- */

static const frontal_machine *borne;

static void vider_son(void)
{
	float poubelle[4096];
	while (borne->son(borne->contexte, poubelle, 4096) > 0)
		;
}

/* Une trame : les entrées posées pour la suivante, la recette, le son vidé ; rend le numéro du VBLANK (0 : arrêt) */
static uint32_t trame(uint32_t boutons, const frontal_recettes_choix *choix)
{
	int code = 0;
	const uint32_t numero = frontal_coeur_trame(&code);
	if (!numero)
		return 0;
	vider_son();
	recettes_trame(choix, numero);
	const uint32_t joueurs[FRONTAL_JOUEURS] = { boutons, 0 };
	borne->entrees(borne->contexte, joueurs, 0);
	return numero;
}

/* Une valeur de la mémoire du jeu (taille 1 à 4 octets, petit-boutiste) */
static uint32_t lire_memoire(uint32_t adresse, uint32_t taille)
{
	return fiche_lire_memoire(borne, adresse, taille);
}

/* 1 si le moment de la fiche est atteint (sa valeur, et sa condition) */
static int moment(const frontal_moment *m)
{
	return m->present && lire_memoire(m->adresse, m->taille) == m->valeur && fiche_condition(borne, &m->si, 1);
}

int apercus_calculer(const frontal_machine *m, const frontal_fiche *f, const apercus_fiche *a, const char *dossier)
{
	char chemin[1100];
	borne = m;
	if (!a->present)
		return 1;
	snprintf(chemin, sizeof(chemin), "%s/apercus/x", dossier);
	if (creer_dossiers(chemin) != 0)
		return 1;
	frontal_recettes_choix choix;
	recettes_defaut(&choix);
	if (frontal_coeur_ouvrir(m, m->dsw_repos) != 0)
		return 1;
	/* (la table des départs se lit dans la ROM du programme : après la mise sous tension) */
	/* sans table des départs (R-Type II), les valeurs du choix qui en tient lieu */
	const int cd = recettes_choix_departs();
	const int nd = cd >= 0 ? f->entrainement.choix[cd].n_valeurs : recettes_n_departs();
	const int n = nd < DEPARTS_MAX ? nd : DEPARTS_MAX;
	recettes_mise_sous_tension();
	/* l'état gardé juste avant Départ, si le coeur sait le prendre (pas sous Windows : la coroutine y est en
	 * assembleur) ; sinon, chaque départ repart de la mise sous tension */
	const size_t taille = frontal_coeur_etat_taille();
	uint8_t *etat = taille ? malloc(taille) : NULL;
	uint32_t *image = malloc((size_t)m->largeur * (size_t)m->hauteur * 4);
	if (!image)
		return 1;
	/* jusqu'à la veille de Départ, la pièce mise */
	uint32_t numero = trame(0, &choix);
	while (numero && numero + 1 < a->depart && processus_parent_vivant())
		numero = trame(numero + 1 >= a->piece && numero + 1 < a->piece + 6 ? FRONTAL_PIECE : 0, &choix);
	if (!numero)
	{
		frontal_coeur_fermer();
		return 1;
	}
	const int garde = etat && frontal_coeur_etat_sauver(etat, taille) == 0;
	const uint32_t avant = numero;
	int premier = 1;
	for (int k = 0; k < n && processus_parent_vivant(); k++)
	{
		chemin_depart(dossier, k, chemin, sizeof(chemin));
		struct stat s;
		if (stat(chemin, &s) == 0)
			continue;                   /* (déjà là, d'un lancement précédent) */
		if (garde)
		{
			if (frontal_coeur_etat_restaurer(etat, taille) != 0)
				break;
		}
		else if (!premier)
		{
			/* sans état : de nouveau la mise sous tension, la pièce, jusqu'à la veille de Départ */
			frontal_coeur_fermer();
			if (frontal_coeur_ouvrir(m, m->dsw_repos) != 0)
				break;
			recettes_mise_sous_tension();
			choix.depart = -1;
			numero = 0;
			while ((numero = trame(numero + 1 >= a->piece && numero + 1 < a->piece + 6 ? FRONTAL_PIECE : 0, &choix))
				&& numero + 1 < a->depart && processus_parent_vivant())
				;
			if (!numero)
				break;
		}
		premier = 0;
		recettes_mise_sous_tension();
		if (cd >= 0)
			choix.choix[cd] = k;
		else
			choix.depart = k;
		uint32_t entree = 0;
		int avant_en_jeu = 1;
		numero = avant;
		while (numero && numero < avant + TROP_LONG)
		{
			numero = trame(numero + 1 < a->depart + 6 ? FRONTAL_DEPART : 0, &choix);
			/* l'entrée en jeu : le moment « en_jeu » de la fiche, quand il passe */
			const int en_jeu = moment(&f->entrainement.en_jeu);
			if (!entree && en_jeu && !avant_en_jeu)
				entree = numero;
			avant_en_jeu = en_jeu;
			if (entree && numero >= entree + a->apres)
				break;
		}
		if (!entree || !numero)
			continue;
		int l = 0, h = 0;
		image_tourner(m->image(m->contexte), m->largeur, m->hauteur, m->rotation, image, &l, &h);
		ecrire_image(chemin, image, l, h);
	}
	frontal_coeur_fermer();
	free(etat);
	free(image);
	return 0;
}

/* ---- côté jeu ---- */

static char dossier_donnees[1024], cle[256];
static apercus_fiche fiche_apercus;
static int departs;
static uint16_t *images[DEPARTS_MAX];
static int images_l[DEPARTS_MAX], images_h[DEPARTS_MAX];
static Uint32 essai[DEPARTS_MAX];
static char roms_cle[1024];
static char jeu_enfant[64];                /* (la collection) la clé du jeu, donnée à l'enfant par « --jeu » */

void apercus_jeu(const char *cle_jeu)
{
	snprintf(jeu_enfant, sizeof(jeu_enfant), "%s", cle_jeu ? cle_jeu : "");
}

void apercus_brancher(const char *dossier, const char *roms, const apercus_fiche *a)
{
	snprintf(dossier_donnees, sizeof(dossier_donnees), "%s", dossier);
	snprintf(roms_cle, sizeof(roms_cle), "%s", roms);
	fiche_apercus = *a;
	departs = -1;                       /* (connu au lancement de l'enfant : la borne doit tourner pour le lire) */
}

/* La clé : le format, les ROM (taille et date), la fiche, le nombre de départs ; une autre clé refait tout */
static void faire_cle(void)
{
	const char *roms = roms_cle;
	const apercus_fiche *a = &fiche_apercus;
	if (departs < 0)
		departs = recettes_n_apercus() < DEPARTS_MAX ? recettes_n_apercus() : DEPARTS_MAX;
	/* la clé : le format, les ROM (taille et date), la fiche ; une autre clé refait tout */
	struct stat s;
	long long octets = 0, date = 0;
	if (stat(roms, &s) == 0)
	{
		octets = (long long)s.st_size;
		date = (long long)s.st_mtime;
	}
	snprintf(cle, sizeof(cle), "%d %lld %lld %u %u %u %d", VERSION, octets, date, a->piece, a->depart, a->apres, departs);
}

/* 1 si tout est là pour cette clé, départs du boss rush compris */
static int complet(void)
{
	char chemin[1100], lu[256] = "";
	snprintf(chemin, sizeof(chemin), "%s/apercus/cle.txt", dossier_donnees);
	FILE *f = fopen(chemin, "r");
	if (!f)
		return 0;
	const int ok = fgets(lu, sizeof(lu), f) != NULL;
	fclose(f);
	lu[strcspn(lu, "\r\n")] = 0;
	if (!ok || strcmp(lu, cle))
		return 0;
	for (int k = 0; k < departs; k++)
	{
		struct stat s;
		chemin_depart(dossier_donnees, k, chemin, sizeof(chemin));
		if (stat(chemin, &s) != 0)
			return 0;
	}
	return boss_prets() == boss_nombre();
}

void apercus_lancer(const char *roms)
{
	if (!fiche_apercus.present)
		return;
	faire_cle();
	if (((departs <= 0 && !boss_nombre()) || complet()) && !galerie_manque())
		return;
	/* une autre clé : les anciens aperçus ne valent plus rien */
	char chemin[1100];
	snprintf(chemin, sizeof(chemin), "%s/apercus/cle.txt", dossier_donnees);
	FILE *f = fopen(chemin, "r");
	char lu[256] = "";
	if (f)
	{
		if (!fgets(lu, sizeof(lu), f))
			lu[0] = 0;
		fclose(f);
		lu[strcspn(lu, "\r\n")] = 0;
		if (strcmp(lu, cle))
			for (int k = 0; k < DEPARTS_MAX; k++)
			{
				chemin_depart(dossier_donnees, k, chemin, sizeof(chemin));
				remove(chemin);
			}
	}
	snprintf(chemin, sizeof(chemin), "%s/apercus/x", dossier_donnees);
	if (creer_dossiers(chemin) != 0)
		return;
	snprintf(chemin, sizeof(chemin), "%s/apercus/cle.txt", dossier_donnees);
	f = fopen(chemin, "w");
	if (f)
	{
		fprintf(f, "%s\n", cle);
		fclose(f);
	}
	/* (la collection) l'enfant est le même exécutable : il doit savoir de quel jeu calculer les aperçus */
	const char *args_seul[] = { "", "--apercus", dossier_donnees, "--roms", roms, NULL };
	const char *args_collection[] = { "", "--jeu", jeu_enfant, "--apercus", dossier_donnees, "--roms", roms, NULL };
	if (processus_lancer(jeu_enfant[0] ? args_collection : args_seul) != 0)
		fprintf(stderr, "aperçus : le calcul n'a pas pu être lancé\n");
}

void apercus_arreter(void)
{
	processus_arreter();
}

/* (la collection) Une autre borne : le calcul de celle-ci arrêté, ses images oubliées */
void apercus_oublier(void)
{
	processus_arreter();
	for (int k = 0; k < DEPARTS_MAX; k++)
	{
		free(images[k]);
		images[k] = NULL;
		images_l[k] = images_h[k] = 0;
		essai[k] = 0;
	}
	dossier_donnees[0] = 0;
}

const uint16_t *apercus_depart(int k, int *l, int *h)
{
	if (k < 0 || k >= departs)
		return NULL;
	if (!images[k] && SDL_GetTicks() - essai[k] > 1000)
	{
		char chemin[1100];
		essai[k] = SDL_GetTicks();
		chemin_depart(dossier_donnees, k, chemin, sizeof(chemin));
		images[k] = lire_image(chemin, &images_l[k], &images_h[k]);
	}
	*l = images_l[k];
	*h = images_h[k];
	return images[k];
}
