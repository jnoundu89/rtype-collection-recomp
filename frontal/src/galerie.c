/*
 * frontal : la galerie (voir galerie.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/galerie.h"

#include "frontal/boss.h"
#include "frontal/coeur.h"
#include "frontal/etat.h"
#include "frontal/fiche_f4.h"
#include "frontal/film.h"
#include "frontal/menu_audio.h"
#include "frontal/processus.h"
#include "frontal/reglages.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define VERSION 1u
#define TRAMES 120                      /* un film : deux secondes environ */
#define ASSEZ 36                        /* le moins qu'on garde */
#define TL 384                          /* la fenêtre où l'ennemi est suivi */
#define TH 256
#define ECRAN -1                        /* rayon : tous les objets de l'ennemi, sans les suivre */
#define VIDE 0xFF00FEu                  /* le fond, dans le film du sprite */
#define OBJETS 128
#define SUIVIS 128
#define RESTE_BOSS 4000u                /* les trames filmées après l'arrivée d'un boss */

static const frontal_machine *machine;
static const frontal_greffon *greffon;
static char dossier_donnees[1024];
static galerie_entree entrees[GALERIE_ENTREES];
static int n_entrees, change;

/* ---- la fiche ---- */

static galerie_entree *chercher(const char *cle)
{
	for (int i = 0; i < n_entrees; i++)
		if (!strcmp(entrees[i].cle, cle))
			return &entrees[i];
	return NULL;
}

static int ligne(void *contexte, const char *cle, char *valeur)
{
	char *p[6];
	(void)contexte;
	const int boss = !strcmp(cle, "boss"), n = fiche_f4_morceaux(valeur, p, 6);
	if (boss || !strcmp(cle, "ennemi"))
	{
		static const struct { const char *nom; int rayon, plans; } IMAGES[] = { { "ecran", ECRAN, 0 }, { "plan a", ECRAN, 1 }, { "plan b", ECRAN, 2 },
			{ "plans", ECRAN, 3 }, { "scene", GALERIE_SCENE, 0 } };
		uint32_t rayon = 0, depuis = 0;
		char *quand = n == 6 ? strchr(p[5], '@') : NULL;
		int k = 5;
		if (quand)
			*quand++ = 0;
		if (n != 6 || n_entrees >= GALERIE_ENTREES || (quand && fiche_f4_nombre(fiche_f4_rogner(quand), &depuis) != 0))
			return 1;
		const char *image = fiche_f4_rogner(p[5]);
		while (--k >= 0 && strcmp(IMAGES[k].nom, image))
			continue;
		if (k < 0 && fiche_f4_nombre(image, &rayon) != 0)
			return 1;
		galerie_entree *e = &entrees[n_entrees++];
		memset(e, 0, sizeof(*e));
		snprintf(e->cle, sizeof(e->cle), "%s", p[0]);
		for (const char *c = p[1]; *c; c++)
			if (*c >= '1' && *c <= '9')
				e->niveaux |= 1u << (*c - '0');
		snprintf(e->objets, sizeof(e->objets), "%s", p[2]);
		snprintf(e->nom[0], sizeof(e->nom[0]), "%s", p[3]);
		snprintf(e->nom[1], sizeof(e->nom[1]), "%s", p[4]);
		e->boss = boss;
		e->rayon = k < 0 ? (int)rayon : IMAGES[k].rayon;
		e->plans = k < 0 ? 0 : IMAGES[k].plans;
		e->depuis = depuis;
		return 0;
	}
	galerie_entree *e = n >= 1 ? chercher(p[0]) : NULL;
	if (!e || n != 2)
		return 1;
	/* (les polices des bornes n'ont pas de « œ ») */
	for (char *o; (o = strstr(p[1], "\xC5\x93")) != NULL;)
		memcpy(o, "oe", 2);
	if (!strcmp(cle, "fr"))
		snprintf(e->texte[0], sizeof(e->texte[0]), "%s", p[1]);
	else if (!strcmp(cle, "en"))
		snprintf(e->texte[1], sizeof(e->texte[1]), "%s", p[1]);
	else if (!strcmp(cle, "mort"))
		snprintf(e->mort, sizeof(e->mort), "%s", p[1]);
	else
		return 1;
	return 0;
}

static void chemin_de(const char *nom, char *chemin, size_t taille)
{
	snprintf(chemin, taille, "%s/galerie/%s.dat", dossier_donnees, nom);
}

/* Les images dépendent de la machine et de ce que la fiche dit de l'ennemi */
static void cle_de(const galerie_entree *e, char *cle, size_t taille)
{
	snprintf(cle, taille, "%u %s %d %d %u %s", VERSION, machine->cle, e->rayon, e->plans, (unsigned)e->depuis, e->objets);
}

static int est_pret(const galerie_entree *e)
{
	char chemin[1100], cle[300], lu[300] = "";
	chemin_de(e->cle, chemin, sizeof(chemin));
	FILE *f = fopen(chemin, "rb");
	if (!f)
		return 0;
	cle_de(e, cle, sizeof(cle));
	/* (la première section est la clé : 8 octets de nom, 4 de taille) */
	const int ok = fseek(f, 12, SEEK_SET) == 0 && fread(lu, 1, sizeof(lu) - 1, f) > 0 && !strncmp(lu, cle, strlen(cle) + 1);
	fclose(f);
	return ok;
}

int galerie_brancher(const frontal_machine *m, const char *fiche, const frontal_greffon *g, const char *dossier, char *erreur, size_t taille)
{
	int present = 0;
	galerie_garder();
	galerie_liberer();
	machine = m;
	greffon = g;
	n_entrees = change = 0;
	snprintf(dossier_donnees, sizeof(dossier_donnees), "%s", dossier);
	galerie_oublier();
	if (!g || !g->objets || !g->dessiner)
		return 0;
	if (fiche_f4_section(fiche, "galerie", ligne, NULL, &present, erreur, taille) != 0)
	{
		n_entrees = 0;
		return 1;
	}
	char chemin[1100], l[160];
	snprintf(chemin, sizeof(chemin), "%s/galerie.txt", dossier_donnees);
	FILE *f = fopen(chemin, "r");
	while (f && fgets(l, sizeof(l), f))
	{
		char cle[32];
		unsigned vus, vaincus, morts;
		galerie_entree *e;
		if (sscanf(l, "%31s = %u %u %u", cle, &vus, &vaincus, &morts) == 4 && (e = chercher(cle)) != NULL)
		{
			e->vus = vus;
			e->vaincus = vaincus;
			e->morts = morts;
		}
	}
	if (f)
		fclose(f);
	for (int i = 0; i < n_entrees; i++)
		entrees[i].pret = est_pret(&entrees[i]);
	return 0;
}

int galerie_nombre(void) { return n_entrees; }

const galerie_entree *galerie_lire(int i)
{
	if (i < 0 || i >= n_entrees)
		return NULL;
	if (!entrees[i].pret)
		entrees[i].pret = est_pret(&entrees[i]);
	return &entrees[i];
}

void galerie_total(int *vus, int *vaincus)
{
	*vus = *vaincus = 0;
	for (int i = 0; i < n_entrees; i++)
	{
		*vus += entrees[i].vus > 0;
		*vaincus += entrees[i].vaincus > 0;
	}
}

int galerie_niveaux(void)
{
	uint32_t tous = 0;
	int n = 0;
	for (int i = 0; i < n_entrees; i++)
		tous |= entrees[i].niveaux;
	for (; tous >> n > 1; n++)
		continue;
	return n;
}

int galerie_avancement(int niveau)
{
	int n = 0, faits = 0;
	for (int i = 0; i < n_entrees; i++)
		if (entrees[i].niveaux >> niveau & 1u)
		{
			n += 2;
			faits += (entrees[i].vus > 0) + (entrees[i].vaincus > 0);
		}
	return n ? 100 * faits / n : 0;
}

void galerie_garder(void)
{
	char chemin[1100], provisoire[1200];
	if (!change || !n_entrees)
		return;
	snprintf(chemin, sizeof(chemin), "%s/galerie.txt", dossier_donnees);
	snprintf(provisoire, sizeof(provisoire), "%s.tmp", chemin);
	FILE *f = creer_dossiers(chemin) == 0 ? fopen(provisoire, "w") : NULL;
	if (!f)
		return;
	fprintf(f, "# La galerie : ennemi = rencontres, victoires sans aide, vaisseaux perdus contre lui\n");
	for (int i = 0; i < n_entrees; i++)
		if (entrees[i].vus || entrees[i].vaincus || entrees[i].morts)
			fprintf(f, "%s = %u %u %u\n", entrees[i].cle, (unsigned)entrees[i].vus, (unsigned)entrees[i].vaincus, (unsigned)entrees[i].morts);
	const int rate = ferror(f);
	if (fclose(f) != 0 || rate)
	{
		remove(provisoire);
		return;
	}
#ifdef _WIN32
	remove(chemin);
#endif
	if (rename(provisoire, chemin) == 0)
		change = 0;
}

/* ---- la partie ---- */

/* Le nom d'objet commence par un des débuts de la liste (« a, b, -c »), et par aucun de ceux qu'elle retire */
static int commence(const char *nom, const char *liste)
{
	int oui = 0;
	while (*liste)
	{
		const int sauf = *liste == '-';
		liste += sauf;
		const size_t n = strcspn(liste, ",");
		if (n && !strncmp(nom, liste, n))
		{
			if (sauf)
				return 0;
			oui = 1;
		}
		liste += n + (liste[n] == ',');
		while (*liste == ' ')
			liste++;
	}
	return oui;
}

/* L'entrée d'un nom d'objet (-1 : aucune) ; les noms sont des constantes du greffon, leur adresse suffit pour s'en souvenir */
static int entree_de(const char *nom)
{
	static struct { const char *nom; int entree; const void *pour; } memoire[512];
	const size_t c = ((uintptr_t)nom >> 2) * 2654435761u >> 7 & 511u;
	if (memoire[c].nom == nom && memoire[c].pour == (const void *)greffon)
		return memoire[c].entree < n_entrees ? memoire[c].entree : -1;
	int e = -1;
	for (int i = 0; i < n_entrees && e < 0; i++)
		if (commence(nom, entrees[i].objets))
			e = i;
	memoire[c].nom = nom;
	memoire[c].entree = e;
	memoire[c].pour = greffon;
	return e;
}

static uint32_t passage_vus[GALERIE_ENTREES], passage_vaincus[GALERIE_ENTREES];
static struct suivi { int emplacement, entree, x, y, trames, present, parti; } suivis[SUIVIS];
static int n_suivis, nouveau = -1;
static int64_t score_avant = -1;
static int mort_de = -1;                /* le boss qui meurt, et la dernière trame où on l'a vu mourir */
static uint32_t mort_quand;
static uint32_t presence[GALERIE_ENTREES];   /* un ennemi fait de plusieurs objets : la dernière trame de la rencontre en cours */

void galerie_oublier(void)
{
	n_suivis = 0;
	score_avant = -1;
	memset(presence, 0, sizeof(presence));
}

int galerie_nouveau(void)
{
	return nouveau;
}

void galerie_passage_neuf(void)
{
	memset(passage_vus, 0, sizeof(passage_vus));
	memset(passage_vaincus, 0, sizeof(passage_vaincus));
}

int galerie_passage_part(void)
{
	uint32_t vus = 0, vaincus = 0;
	for (int i = 0; i < n_entrees; i++)
	{
		vus += passage_vus[i];
		vaincus += passage_vaincus[i];
	}
	return vus ? (int)(100 * vaincus / vus) : 0;
}

int galerie_passage_boss(int niveau)
{
	for (int i = 0; i < n_entrees; i++)
		if (entrees[i].boss && entrees[i].niveaux >> niveau & 1u && passage_vus[i])
			return 1;
	return 0;
}

static int dans_l_image(int x, int y)
{
	return x >= 8 && x < machine->largeur - 8 && y >= 0 && y < machine->hauteur - 8;
}

static int vaincre(int e, int aidee)
{
	galerie_entree *g = &entrees[e];
	if (passage_vaincus[e] < passage_vus[e])
		passage_vaincus[e]++;
	else if (!g->rayon)
	{
		passage_vus[e]++;
		passage_vaincus[e]++;
	}
	if (aidee)
		return 0;
	/* (abattu dès son arrivée : c'est une rencontre aussi ; un ennemi en morceaux ne compte qu'une victoire par rencontre) */
	if (g->vaincus >= g->vus)
	{
		if (g->rayon)
			return 0;
		g->vus++;
	}
	change = 1;
	if (g->vaincus++)
		return 0;
	nouveau = e;
	return 1;
}

int galerie_trame(int64_t score, int mort, int aidee)
{
	frontal_objet o[OBJETS];
	int dit = 0;
	if (!n_entrees)
		return 0;
	const int n = greffon->objets(greffon->contexte, o, OBJETS), monte = score_avant >= 0 && score > score_avant;
	score_avant = score;
	for (int i = 0; i < n_suivis; i++)
		suivis[i].present = 0;
	for (int k = 0; k < n; k++)
	{
		const int e = entree_de(o[k].nom);
		/* un boss a un objet à sa mort : une victoire par combat */
		for (int i = 0; i < n_entrees; i++)
			if (entrees[i].mort[0] && entrees[i].vus && !strncmp(o[k].nom, entrees[i].mort, strlen(entrees[i].mort)))
			{
				const uint32_t t = frontal_coeur_numero();
				if (mort_de != i || t - mort_quand > 600 || t < mort_quand)
					dit |= vaincre(i, aidee);
				mort_de = i;
				mort_quand = t;
			}
		if (e < 0)
			continue;
		struct suivi *s = NULL;
		for (int i = 0; i < n_suivis && !s; i++)
			if (suivis[i].emplacement == o[k].emplacement && suivis[i].entree == e && !suivis[i].parti)
				s = &suivis[i];
		if (!s)
		{
			if (n_suivis >= SUIVIS)
				continue;
			s = &suivis[n_suivis++];
			memset(s, 0, sizeof(*s));
			s->emplacement = o[k].emplacement;
			s->entree = e;
		}
		s->present = 1;
		s->x = o[k].x;
		s->y = o[k].y;
		/* rencontré : il est resté un peu à l'écran (une fois par arrivée, quel que soit le nombre de ses morceaux) */
		if ((dans_l_image(s->x, s->y) || entrees[e].rayon == GALERIE_SCENE) && ++s->trames == 12)
		{
			const uint32_t t = frontal_coeur_numero(), p = presence[e];
			if (!entrees[e].rayon || !p || t < p || t - p > 300)
			{
				change = 1;
				entrees[e].vus++;
				passage_vus[e]++;
			}
		}
		if (s->trames >= 12)
			presence[e] = frontal_coeur_numero();
	}
	/* vaincu : disparu dans l'image, et le score monte dans les trames qui suivent */
	for (int i = 0; i < n_suivis; i++)
	{
		struct suivi *s = &suivis[i];
		const galerie_entree *e = &entrees[s->entree];
		if (!s->present)
			s->parti++;
		if (s->parti && monte && dans_l_image(s->x, s->y) && !e->mort[0])
		{
			dit |= vaincre(s->entree, aidee);
			s->parti = 99;
		}
		if (s->parti > 8)
			suivis[i--] = suivis[--n_suivis];
	}
	if (mort && greffon->coupable)
	{
		const char *qui = greffon->coupable(greffon->contexte);
		const int e = qui ? entree_de(qui) : -1;
		if (e >= 0)
		{
			entrees[e].morts++;
			change = 1;
		}
	}
	return dit;
}

/* ---- les images, côté jeu ---- */

typedef struct entete {
	uint32_t version, n, us, frequence;
	uint32_t sprite_l, sprite_h, scene_l, scene_h;
} entete;

typedef struct lecteur_film {
	const uint8_t *debut, *fin, *suivante;
	film_lecteur film;
	uint32_t *image;
	int numero;
} lecteur_film;

static struct {
	int entree;                         /* -1 : aucune */
	uint8_t *bloc;
	size_t taille;
	entete e;
	lecteur_film sprite, scene;
	const int16_t *son;
	size_t son_n;
} montree = { .entree = -1 };

void galerie_liberer(void)
{
	if (montree.bloc)
		menu_audio_oublier(montree.bloc, montree.bloc + montree.taille);
	film_fermer(&montree.sprite.film);
	film_fermer(&montree.scene.film);
	free(montree.sprite.image);
	free(montree.scene.image);
	free(montree.bloc);
	memset(&montree, 0, sizeof(montree));
	montree.entree = -1;
}

static int preparer(lecteur_film *f, const char *nom, uint32_t l, uint32_t h)
{
	size_t n = 0;
	const size_t points = (size_t)l * h;
	f->debut = sections_trouver(montree.bloc, montree.taille, nom, &n);
	if (!f->debut || !points || points > 1u << 20)
		return -1;
	f->fin = f->debut + n;
	f->suivante = f->debut;
	f->numero = -1;
	f->image = malloc(points * 4);
	return f->image && film_rembobiner(&f->film, points) == 0 ? 0 : -1;
}

static int montrer(int i)
{
	char chemin[1100];
	struct stat s;
	size_t n = 0;
	if (montree.entree == i)
		return montree.bloc != NULL;
	if (i < 0 || i >= n_entrees || !galerie_lire(i)->pret)
		return 0;
	galerie_liberer();
	montree.entree = i;
	chemin_de(entrees[i].cle, chemin, sizeof(chemin));
	if (stat(chemin, &s) != 0 || s.st_size <= 0 || s.st_size > (64 << 20))
		return 0;
	FILE *f = fopen(chemin, "rb");
	montree.taille = (size_t)s.st_size;
	montree.bloc = f ? malloc(montree.taille) : NULL;
	const int ok = montree.bloc && fread(montree.bloc, 1, montree.taille, f) == montree.taille;
	if (f)
		fclose(f);
	const void *e = ok ? sections_trouver(montree.bloc, montree.taille, "entete", &n) : NULL;
	if (e && n == sizeof(montree.e))
	{
		memcpy(&montree.e, e, sizeof(montree.e));
		montree.son = sections_trouver(montree.bloc, montree.taille, "son", &n);
		montree.son_n = montree.son ? n / sizeof(int16_t) : 0;
		if (montree.e.n && montree.e.us && preparer(&montree.sprite, "sprite", montree.e.sprite_l, montree.e.sprite_h) == 0
			&& preparer(&montree.scene, "scene", montree.e.scene_l, montree.e.scene_h) == 0)
			return 1;
	}
	galerie_liberer();
	montree.entree = i;
	return 0;
}

static const uint32_t *image_de(lecteur_film *f, uint32_t ms, int transparent)
{
	const int k = (int)((uint64_t)ms * 1000u / montree.e.us % montree.e.n);
	if (k == f->numero)
		return f->image;
	if (k < f->numero)
	{
		film_rembobiner(&f->film, f->film.points);
		f->suivante = f->debut;
		f->numero = -1;
	}
	for (; f->numero < k; f->numero++)
	{
		uint32_t t = 0;
		if (f->fin - f->suivante >= 4)
			memcpy(&t, f->suivante, 4);
		if (!t || (size_t)(f->fin - f->suivante) - 4 < t || film_lire(&f->film, f->suivante + 4, f->suivante + 4 + t) != 0)
			return NULL;
		f->suivante += 4 + (size_t)t;
	}
	film_image(&f->film, f->image);
	for (size_t i = 0; transparent && i < f->film.points; i++)
		if ((f->image[i] & 0xFFFFFFu) == VIDE)
			f->image[i] = 0;
	return f->image;
}

const uint32_t *galerie_sprite(int i, uint32_t ms, int *l, int *h)
{
	if (!montrer(i))
		return NULL;
	*l = (int)montree.e.sprite_l;
	*h = (int)montree.e.sprite_h;
	return image_de(&montree.sprite, ms, 1);
}

const uint32_t *galerie_scene(int i, uint32_t ms, int *l, int *h)
{
	if (!montrer(i))
		return NULL;
	*l = (int)montree.e.scene_l;
	*h = (int)montree.e.scene_h;
	return image_de(&montree.scene, ms, 0);
}

const int16_t *galerie_son(int i, size_t *n, int *frequence, double *duree)
{
	if (!montrer(i))
		return NULL;
	*n = montree.son_n;
	*frequence = (int)montree.e.frequence;
	*duree = montree.e.n * (montree.e.us / 1e6);
	return montree.son;
}

/* ---- côté enfant : filmer ---- */

typedef struct prise {
	int active, emplacement, trames;
	film_codeur *sprite, *scene;
	uint8_t *flux_sprite, *flux_scene;
	size_t taille_sprite, taille_scene, place_sprite, place_scene;
	int16_t *son;
	size_t son_n;
	int x1, y1, x2, y2;                 /* ce que le sprite occupe de la fenêtre */
} prise;

static prise prises[GALERIE_ENTREES];
static int gardees[GALERIE_ENTREES];    /* les trames du film déjà écrit (0 : aucun) */
static int16_t *son_trame;
static size_t son_trame_n;

static void arreter(prise *p)
{
	film_codeur_fermer(p->sprite);
	film_codeur_fermer(p->scene);
	free(p->flux_sprite);
	free(p->flux_scene);
	free(p->son);
	memset(p, 0, sizeof(*p));
}

static int ajouter_image(film_codeur *c, const uint32_t *image, size_t points, uint8_t **flux, size_t *taille, size_t *place)
{
	if (*taille + 4 + FILM_PLACE(points) > *place)
	{
		const size_t p = (*taille + 4 + FILM_PLACE(points)) * 2;
		uint8_t *q = realloc(*flux, p);
		if (!q)
			return -1;
		*flux = q;
		*place = p;
	}
	const uint32_t k = (uint32_t)film_coder(c, image, *flux + *taille + 4);
	memcpy(*flux + *taille, &k, 4);
	*taille += 4 + (size_t)k;
	return 0;
}

/* Le film du sprite, recadré sur ce qu'il occupe */
static uint8_t *recadrer(const prise *p, int l, int h, size_t *taille)
{
	film_lecteur lu;
	memset(&lu, 0, sizeof(lu));
	const size_t points = (size_t)l * (size_t)h;
	film_codeur *c = film_codeur_ouvrir(points);
	uint32_t *grand = malloc((size_t)TL * TH * 4), *petit = malloc(points * 4);
	uint8_t *flux = NULL;
	size_t place = 0;
	int ok = c && grand && petit && film_rembobiner(&lu, (size_t)TL * TH) == 0;
	const uint8_t *e = p->flux_sprite;
	*taille = 0;
	for (int i = 0; ok && i < p->trames; i++)
	{
		uint32_t t;
		memcpy(&t, e, 4);
		ok = film_lire(&lu, e + 4, e + 4 + t) == 0;
		e += 4 + (size_t)t;
		film_image(&lu, grand);
		for (int y = 0; y < h; y++)
			memcpy(petit + y * l, grand + (p->y1 + y) * TL + p->x1, (size_t)l * 4);
		ok = ok && ajouter_image(c, petit, points, &flux, taille, &place) == 0;
	}
	film_fermer(&lu);
	film_codeur_fermer(c);
	free(grand);
	free(petit);
	if (ok)
		return flux;
	free(flux);
	return NULL;
}

static int ecrire(int i)
{
	const prise *p = &prises[i];
	const galerie_entree *g = &entrees[i];
	char chemin[1100], provisoire[1200], cle[300];
	const int l = (p->x2 - p->x1 + 4) & ~3, h = p->y2 - p->y1 + 1;
	size_t taille = 0;
	if (p->x2 < p->x1)
		return -1;
	uint8_t *sprite = recadrer(p, l > TL - p->x1 ? TL - p->x1 : l, h, &taille);
	if (!sprite)
		return -1;
	frontal_sections s;
	const entete e = { VERSION, (uint32_t)p->trames, (uint32_t)(1000000.0 / machine->frequence_trames + 0.5), machine->frequence_son,
		(uint32_t)(l > TL - p->x1 ? TL - p->x1 : l), (uint32_t)h, (uint32_t)machine->largeur, (uint32_t)machine->hauteur };
	cle_de(g, cle, sizeof(cle));
	sections_ouvrir(&s);
	/* (la clé à une taille paire : le son qui suit reste aligné) */
	sections_ajouter(&s, "cle", cle, (strlen(cle) + 4) & ~(size_t)3);
	sections_ajouter(&s, "entete", &e, sizeof(e));
	/* la fin de la scène s'éteint */
	for (size_t k = 0; k < p->son_n && k < machine->frequence_son / 10; k++)
		p->son[p->son_n - 1 - k] = (int16_t)(p->son[p->son_n - 1 - k] * (double)k / (machine->frequence_son / 10.0));
	sections_ajouter(&s, "son", p->son, p->son_n * sizeof(int16_t));
	sections_ajouter(&s, "sprite", sprite, taille);
	sections_ajouter(&s, "scene", p->flux_scene, p->taille_scene);
	free(sprite);
	chemin_de(g->cle, chemin, sizeof(chemin));
	snprintf(provisoire, sizeof(provisoire), "%s.tmp", chemin);
	FILE *f = s.erreur || creer_dossiers(chemin) != 0 ? NULL : fopen(provisoire, "wb");
	int code = !f || fwrite(s.octets, 1, s.taille, f) != s.taille;
	if (f && fclose(f) != 0)
		code = 1;
	sections_liberer(&s);
#ifdef _WIN32
	if (!code)
		remove(chemin);
#endif
	if (code || rename(provisoire, chemin) != 0)
	{
		remove(provisoire);
		return -1;
	}
	return 0;
}

/* La prise i est finie : gardée si elle est plus longue que la précédente */
static void finir(int i)
{
	if (prises[i].trames >= ASSEZ && prises[i].trames > gardees[i] && ecrire(i) == 0)
	{
		gardees[i] = prises[i].trames;
		fprintf(stderr, "galerie : %s, %d images\n", entrees[i].cle, gardees[i]);
	}
	arreter(&prises[i]);
}

static void filmer(int i, const frontal_objet *o, int n, const frontal_objet *suivi)
{
	static uint32_t fenetre[TL * TH];
	prise *p = &prises[i];
	int choisis[OBJETS], k = 0;
	const int r = entrees[i].rayon, x0 = r < 0 ? 0 : suivi->x - TL / 2, y0 = r < 0 ? 0 : suivi->y - TH / 2;
	if (!p->active)
	{
		p->active = 1;
		p->emplacement = suivi->emplacement;
		p->x1 = TL;
		p->y1 = TH;
		p->x2 = p->y2 = -1;
		p->sprite = film_codeur_ouvrir((size_t)TL * TH);
		p->scene = film_codeur_ouvrir((size_t)machine->largeur * (size_t)machine->hauteur);
		p->son = malloc((size_t)(machine->frequence_son / machine->frequence_trames + 64) * (TRAMES + 2) * sizeof(int16_t));
		if (!p->sprite || !p->scene || !p->son)
		{
			arreter(p);
			return;
		}
	}
	for (int j = 0; j < n; j++)
		if (o[j].emplacement == suivi->emplacement || (r && entree_de(o[j].nom) == i && (r < 0 || (abs(o[j].x - suivi->x) <= r && abs(o[j].y - suivi->y) <= r))))
			choisis[k++] = o[j].emplacement;
	if (r == GALERIE_SCENE)
	{
		memset(fenetre, 0, sizeof(fenetre));
		const uint32_t *image = machine->image(machine->contexte);
		for (int y = 0; y < machine->hauteur && y < TH; y++)
			for (int x = 0; x < machine->largeur && x < TL; x++)
				fenetre[y * TL + x] = 0xFF000000u | image[y * machine->largeur + x];
	}
	else
		greffon->dessiner(greffon->contexte, choisis, k, entrees[i].plans, fenetre, TL, TH, x0, y0);
	for (int y = 0; y < TH; y++)
		for (int x = 0; x < TL; x++)
		{
			uint32_t *c = &fenetre[y * TL + x];
			if (!*c)
			{
				*c = 0xFF000000u | VIDE;
				continue;
			}
			p->x1 = x < p->x1 ? x : p->x1;
			p->x2 = x > p->x2 ? x : p->x2;
			p->y1 = y < p->y1 ? y : p->y1;
			p->y2 = y > p->y2 ? y : p->y2;
		}
	const size_t place = (size_t)(machine->frequence_son / machine->frequence_trames + 64) * (TRAMES + 2);
	if (ajouter_image(p->sprite, fenetre, (size_t)TL * TH, &p->flux_sprite, &p->taille_sprite, &p->place_sprite) != 0
		|| ajouter_image(p->scene, machine->image(machine->contexte), (size_t)machine->largeur * (size_t)machine->hauteur, &p->flux_scene, &p->taille_scene,
			&p->place_scene) != 0)
	{
		arreter(p);
		return;
	}
	if (p->son_n + son_trame_n <= place)
	{
		memcpy(p->son + p->son_n, son_trame, son_trame_n * sizeof(int16_t));
		p->son_n += son_trame_n;
	}
	p->trames++;
}

/* Une trame du niveau joué par l'enfant (boss_jouer_niveau) ; rend 0 pour passer au niveau suivant */
static int chaque_trame(void *contexte, int niveau)
{
	static int ages[GALERIE_ENTREES];
	frontal_objet o[OBJETS];
	float son[4096];
	size_t k;
	(void)contexte;
	if (!son_trame)
		son_trame = malloc(8192 * sizeof(int16_t));
	son_trame_n = 0;
	while ((k = machine->son(machine->contexte, son, 4096)) > 0)
		for (size_t i = 0; i < k && son_trame && son_trame_n < 8192; i++)
			son_trame[son_trame_n++] = (int16_t)(32767 * (son[i] > 1 ? 1 : son[i] < -1 ? -1 : son[i]));
	if (!son_trame)
		return 0;
	const int n = greffon->objets(greffon->contexte, o, OBJETS);
	int reste = 0;
	for (int i = 0; i < n_entrees; i++)
	{
		if (!(entrees[i].niveaux >> niveau & 1u) || gardees[i] >= TRAMES)
			continue;
		reste = 1;
		/* celui qu'on suit, sinon le premier qui est bien entré dans l'image */
		const frontal_objet *suivi = NULL;
		for (int j = 0; j < n && !suivi; j++)
			if (entree_de(o[j].nom) == i && (prises[i].active ? o[j].emplacement == prises[i].emplacement
				: frontal_coeur_numero() >= entrees[i].depuis && (entrees[i].rayon < 0 || entrees[i].depuis
					|| (dans_l_image(o[j].x, o[j].y) && (o[j].x < machine->largeur - 40 || o[j].y < 40)))))
				suivi = &o[j];
		if (!prises[i].active && suivi && ++ages[i] < 6)
			continue;
		ages[i] = 0;
		if (suivi && (entrees[i].rayon < 0 || entrees[i].depuis || dans_l_image(suivi->x, suivi->y)))
			filmer(i, o, n, suivi);
		else if (prises[i].active)
			finir(i);
		if (prises[i].active && prises[i].trames >= TRAMES)
			finir(i);
	}
	return reste;
}

int galerie_manque(void)
{
	for (int i = 0; i < n_entrees; i++)
		if (!galerie_lire(i)->pret)
			return 1;
	return 0;
}

int galerie_calculer(void)
{
	if (!n_entrees || !galerie_manque())
		return 0;
	int code = 0;
	for (int i = 0; i < n_entrees; i++)
		gardees[i] = entrees[i].pret ? TRAMES : 0;
	for (int b = 0; b < boss_nombre() && processus_parent_vivant(); b++)
	{
		int manque = 0;
		for (int i = 0; i < n_entrees; i++)
			manque |= (entrees[i].niveaux >> (b + 1) & 1u) && gardees[i] < TRAMES;
		if (manque)
			code |= boss_jouer_niveau(b, RESTE_BOSS, greffon, chaque_trame, NULL);
		for (int i = 0; i < n_entrees; i++)
			if (prises[i].active)
				finir(i);
	}
	boss_jouer_fin();
	free(son_trame);
	son_trame = NULL;
	return code;
}
