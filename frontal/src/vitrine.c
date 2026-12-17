/*
 * frontal : la vitrine de chaque jeu (voir vitrine.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Deux fichiers de sections nommées (etat.h) : vitrine.dat, gardé en mémoire (le logo, la police, les bruitages), et demo.dat, la
 * scène (film.h) et son son, lu quand le carrousel la montre et oublié ensuite.
 */
#include "frontal/vitrine.h"

#include <SDL.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <sys/stat.h>

#include "frontal/coeur.h"
#include "frontal/etat.h"
#include "frontal/fiche_f4.h"
#include "frontal/film.h"
#include "frontal/image.h"
#include "frontal/jukebox.h"
#include "frontal/menu_audio.h"
#include "frontal/processus.h"
#include "frontal/reglages.h"

#define VERSION 3u
#define BRUIT_MS 450u                   /* un bruitage : 450 ms au plus, */
#define PIECE_MS 900u                   /* la pièce : 900 */
#define FONDU_IMAGES 16u                /* la fin de la scène s'éteint */

typedef struct lecture {
	uint32_t accent, logo, rect[4], demo, trames, sons[VITRINE_SONS];
	uint32_t efface, efface_taille, efface_valeur, efface_trames;
} lecture;

typedef struct entete {
	uint32_t version;
	uint32_t logo_l, logo_h, demo_l, demo_h, demo_n, demo_us, frequence;
	float niveau;                       /* le niveau moyen du son de la scène (1 : le plus fort) */
} entete;

typedef struct vitrine {
	vitrine_jeu jeu;
	char dossier[1024], roms[1024];
	lecture f;
	char cle[64];
	uint8_t *bloc;                      /* le fichier en mémoire */
	size_t taille;
	entete e;
	/* la scène, tant que le carrousel la montre */
	uint8_t *scene;
	size_t scene_taille;
	const uint8_t *images, *images_fin, *suivante;   /* les images, chacune après sa taille ; la prochaine à lire */
	const int16_t *son;
	size_t son_n;
	film_lecteur film;
	uint32_t *image;                    /* la dernière image montrée, et son numéro */
	int numero;
	double ms;                          /* où elle en est */
	frontal_police police;
	int a_police, echec;
} vitrine;

static vitrine vitrines[VITRINES_MAX];
static int n_vitrines;
static Uint32 derniere, derniere_scene;
static int scenes_lues;
static int enfant = -1;

/* ---- la fiche ---- */

static int ligne(void *contexte, const char *cle, char *valeur)
{
	lecture *f = (lecture *)contexte;
	char *parts[2], *p;
	if (!strcmp(cle, "accent"))
		return fiche_f4_nombre(valeur, &f->accent);
	if (!strcmp(cle, "logo"))
	{
		if (fiche_f4_morceaux(valeur, parts, 2) != 2 || fiche_f4_nombre(parts[0], &f->logo) != 0)
			return 1;
		p = strtok(parts[1], ",");
		for (int i = 0; i < 4; i++, p = strtok(NULL, ","))
			if (!p || fiche_f4_nombre(fiche_f4_rogner(p), &f->rect[i]) != 0)
				return 1;
		return 0;
	}
	if (!strcmp(cle, "demo"))
	{
		p = strtok(valeur, ",");
		char *q = strtok(NULL, ",");
		return !p || !q || fiche_f4_nombre(fiche_f4_rogner(p), &f->demo) != 0
			|| fiche_f4_nombre(fiche_f4_rogner(q), &f->trames) != 0;
	}
	if (!strcmp(cle, "efface"))
	{
		/* ADRESSE:TAILLE = VALEUR[, TRAMES] */
		char *egal = strchr(valeur, '='), *virgule = strchr(valeur, ',');
		p = strchr(valeur, ':');
		if (!egal || !p || p > egal)
			return 1;
		if (virgule)
		{
			*virgule = 0;
			if (fiche_f4_nombre(fiche_f4_rogner(virgule + 1), &f->efface_trames) != 0)
				return 1;
		}
		*p = *egal = 0;
		return fiche_f4_nombre(fiche_f4_rogner(valeur), &f->efface) != 0 || fiche_f4_nombre(fiche_f4_rogner(p + 1), &f->efface_taille) != 0
			|| fiche_f4_nombre(fiche_f4_rogner(egal + 1), &f->efface_valeur) != 0 || f->efface_taille > 4;
	}
	if (!strcmp(cle, "sons"))
	{
		int n = 0;
		for (p = strtok(valeur, ","); p && n < VITRINE_PIECE; p = strtok(NULL, ","))
			if (fiche_f4_nombre(fiche_f4_rogner(p), &f->sons[n++]) != 0)
				return 1;
		return 0;
	}
	if (!strcmp(cle, "piece"))
		return fiche_f4_nombre(valeur, &f->sons[VITRINE_PIECE]);
	return 0;
}

static void lire_fiche(const char *fiche, lecture *f)
{
	char erreur[200];
	int present = 0;
	memset(f, 0, sizeof(*f));
	f->accent = 0xFFE040u;
	if (fiche_f4_section(fiche, "vitrine", ligne, f, &present, erreur, sizeof(erreur)) != 0)
		fprintf(stderr, "vitrine : %s\n", erreur);
}

/* La clé du fichier : le format et la fiche (les ROM sont vérifiées au chargement, toujours les mêmes) */
static void faire_cle(const lecture *f, char *cle, size_t taille)
{
	uint64_t h = 0xCBF29CE484222325u;
	const uint8_t *o = (const uint8_t *)f;
	for (size_t i = offsetof(lecture, logo); i < sizeof(*f); i++)
		h = (h ^ o[i]) * 0x100000001B3u;
	snprintf(cle, taille, "%u %08x%08x", VERSION, (unsigned)(h >> 32), (unsigned)h);
}

static void chemin_de(const char *dossier, const char *nom, char *chemin, size_t taille)
{
	snprintf(chemin, taille, "%s/apercus/%s.dat", dossier, nom);
}

/* ---- côté jeu ---- */

static void oublier_scene(vitrine *v)
{
	menu_audio_oublier(v->scene, v->scene + v->scene_taille);
	free(v->scene);
	free(v->image);
	film_fermer(&v->film);
	v->scene = NULL;
	v->image = NULL;
	v->son = NULL;
	v->numero = -1;
}

static void oublier(vitrine *v)
{
	oublier_scene(v);
	if (v->bloc)
		menu_audio_oublier(v->bloc, v->bloc + v->taille);
	free(v->bloc);
	v->bloc = NULL;
	v->a_police = 0;
}

void vitrines_brancher(int n, const vitrine_jeu *jeux)
{
	vitrines_fermer();
	n_vitrines = n < VITRINES_MAX ? n : VITRINES_MAX;
	for (int i = 0; i < n_vitrines; i++)
	{
		vitrine *v = &vitrines[i];
		memset(v, 0, sizeof(*v));
		v->numero = -1;
		v->jeu = jeux[i];
		snprintf(v->dossier, sizeof(v->dossier), "%s", jeux[i].dossier);
		lire_fiche(jeux[i].fiche, &v->f);
		snprintf(v->roms, sizeof(v->roms), "%s", jeux[i].roms ? jeux[i].roms : "");
		faire_cle(&v->f, v->cle, sizeof(v->cle));
	}
}

void vitrine_retenter(int rang, const char *roms)
{
	if (rang < 0 || rang >= n_vitrines || !vitrines[rang].echec)
		return;
	snprintf(vitrines[rang].roms, sizeof(vitrines[rang].roms), "%s", roms);
	vitrines[rang].echec = 0;
}

/* Un fichier entier, s'il a la clé de la fiche ; NULL sinon */
static uint8_t *lire_fichier(const vitrine *v, const char *nom, size_t *taille)
{
	char chemin[1100];
	struct stat s;
	size_t n = 0;
	chemin_de(v->dossier, nom, chemin, sizeof(chemin));
	if (stat(chemin, &s) != 0 || s.st_size <= 0 || s.st_size > (256 << 20))
		return NULL;
	FILE *f = fopen(chemin, "rb");
	uint8_t *b = f ? malloc((size_t)s.st_size) : NULL;
	const int ok = b && fread(b, 1, (size_t)s.st_size, f) == (size_t)s.st_size;
	if (f)
		fclose(f);
	const void *cle = ok ? sections_trouver(b, (size_t)s.st_size, "cle", &n) : NULL;
	if (!cle || n != sizeof(v->cle) || memcmp(cle, v->cle, strlen(v->cle) + 1))
	{
		free(b);
		return NULL;
	}
	*taille = (size_t)s.st_size;
	return b;
}

/* Lit le fichier de la vitrine s'il est prêt et à jour ; rend 1 s'il l'est */
static int lire(vitrine *v)
{
	size_t taille = 0, n = 0;
	uint8_t *b = lire_fichier(v, "vitrine", &taille);
	const void *e = b ? sections_trouver(b, taille, "entete", &n) : NULL;
	if (!e || n != sizeof(v->e))
	{
		free(b);
		return 0;
	}
	oublier(v);
	v->bloc = b;
	v->taille = taille;
	memcpy(&v->e, e, sizeof(v->e));
	/* la police : sa description, puis ses points */
	const uint8_t *p = sections_trouver(b, v->taille, "police", &n);
	if (p && n > sizeof(frontal_police))
	{
		memcpy(&v->police, p, sizeof(frontal_police));
		v->police.points = p + sizeof(frontal_police);
		v->a_police = v->police.nombre > 0 && n == sizeof(frontal_police)
			+ (size_t)v->police.nombre * (size_t)(v->police.largeur * v->police.hauteur);
	}
	return 1;
}

/* Lit la scène : quelques dizaines de Mo, quand le carrousel la montre */
static void lire_scene(vitrine *v)
{
	size_t n = 0;
	v->scene = lire_fichier(v, "demo", &v->scene_taille);
	v->images = v->scene ? sections_trouver(v->scene, v->scene_taille, "images", &n) : NULL;
	v->images_fin = v->images + (v->images ? n : 0);
	v->image = malloc((size_t)v->e.demo_l * v->e.demo_h * 4);
	if (!v->images || !v->image || !v->e.demo_n || !v->e.demo_us || film_rembobiner(&v->film, (size_t)v->e.demo_l * v->e.demo_h) != 0)
	{
		oublier_scene(v);
		v->e.demo_n = 0;
		return;
	}
	v->suivante = v->images;
	v->son = sections_trouver(v->scene, v->scene_taille, "son", &n);
	v->son_n = n / sizeof(int16_t);
}

int vitrines_suivre(void)
{
	/* (le carrousel est fermé : ses scènes n'occupent plus la mémoire) */
	if (scenes_lues && SDL_GetTicks() - derniere_scene > 1000)
	{
		for (int i = 0; i < n_vitrines; i++)
			oublier_scene(&vitrines[i]);
		scenes_lues = 0;
	}
	if (enfant >= 0 && !processus_en_cours())
	{
		/* (le calcul est fini : son fichier est là, ou il a échoué et ne sera pas retenté) */
		if (!lire(&vitrines[enfant]))
			vitrines[enfant].echec = 1;
		enfant = -1;
	}
	if (derniere && SDL_GetTicks() - derniere < 250)
		return enfant >= 0;
	derniere = SDL_GetTicks() | 1u;
	int reste = enfant >= 0;
	for (int i = 0; i < n_vitrines; i++)
	{
		vitrine *v = &vitrines[i];
		if (v->bloc || v->echec || i == enfant || lire(v))
			continue;
		reste = 1;
		if (processus_en_cours())
			return 1;
		/* (sans chemin, l'enfant cherche les ROM lui-même ; il échoue s'il n'y en a pas, et n'est pas relancé) */
		const char *args[8] = { "" };
		int k = 1;
		if (v->jeu.cle)
		{
			args[k++] = "--jeu";
			args[k++] = v->jeu.cle;
		}
		args[k++] = "--vitrine";
		args[k++] = v->dossier;
		if (v->roms[0])
		{
			args[k++] = "--roms";
			args[k++] = v->roms;
		}
		args[k] = NULL;
		if (processus_lancer(args) == 0)
			enfant = i;
		else
			v->echec = 1;
		return 1;
	}
	return reste;
}

static vitrine *prete(int rang)
{
	return rang >= 0 && rang < n_vitrines && vitrines[rang].bloc ? &vitrines[rang] : NULL;
}

uint32_t vitrine_accent(int rang)
{
	return rang >= 0 && rang < n_vitrines ? vitrines[rang].f.accent : 0xFFE040u;
}

const borne *vitrine_borne(int rang)
{
	return rang >= 0 && rang < n_vitrines ? vitrines[rang].jeu.borne : NULL;
}

const uint32_t *vitrine_logo(int rang, int *l, int *h)
{
	const vitrine *v = prete(rang);
	size_t n = 0;
	const void *p = v ? sections_trouver(v->bloc, v->taille, "logo", &n) : NULL;
	*l = *h = 0;
	if (!p || n != (size_t)v->e.logo_l * v->e.logo_h * 4)
		return NULL;
	*l = (int)v->e.logo_l;
	*h = (int)v->e.logo_h;
	return (const uint32_t *)p;
}

void vitrines_rembobiner(void)
{
	for (int i = 0; i < n_vitrines; i++)
		vitrines[i].ms = 0;
}

void vitrines_avancer(double ms)
{
	derniere_scene = SDL_GetTicks();
	scenes_lues = 1;
	for (int i = 0; i < n_vitrines; i++)
	{
		vitrine *v = &vitrines[i];
		const double duree = v->e.demo_n * (v->e.demo_us / 1000.0);
		v->ms = duree > 0 ? v->ms + ms : 0;
		while (duree > 0 && v->ms >= duree)
			v->ms -= duree;
	}
}

const uint32_t *vitrine_demo(int rang, int *l, int *h)
{
	vitrine *v = prete(rang);
	*l = *h = 0;
	if (!v || !v->e.demo_n)
		return NULL;
	if (!v->scene)
		lire_scene(v);
	if (!v->scene)
		return NULL;
	int k = (int)(v->ms * 1000 / v->e.demo_us);
	k = k < (int)v->e.demo_n ? k : (int)v->e.demo_n - 1;
	*l = (int)v->e.demo_l;
	*h = (int)v->e.demo_h;
	if (k == v->numero)
		return v->image;
	if (k < v->numero)
	{
		film_rembobiner(&v->film, v->film.points);
		v->suivante = v->images;
		v->numero = -1;
	}
	for (; v->numero < k; v->numero++)
	{
		uint32_t t = 0;
		if (v->images_fin - v->suivante >= 4)
			memcpy(&t, v->suivante, 4);
		if (!t || (size_t)(v->images_fin - v->suivante) - 4 < t || film_lire(&v->film, v->suivante + 4, v->suivante + 4 + t) != 0)
		{
			oublier_scene(v);
			v->e.demo_n = 0;
			*l = *h = 0;
			return NULL;
		}
		v->suivante += 4 + (size_t)t;
	}
	film_image(&v->film, v->image);
	return v->image;
}

double vitrine_demo_temps(int rang)
{
	return rang >= 0 && rang < n_vitrines ? vitrines[rang].ms / 1000 : 0;
}

const int16_t *vitrine_demo_son(int rang, size_t *n, int *frequence, double *niveau)
{
	const vitrine *v = prete(rang);
	if (!v || !v->son)
		return NULL;
	*n = v->son_n;
	*frequence = (int)v->e.frequence;
	*niveau = v->e.niveau;
	return v->son;
}

const frontal_police *vitrine_police(int rang)
{
	const vitrine *v = prete(rang);
	return v && v->a_police ? &v->police : NULL;
}

const int16_t *vitrine_son(int rang, int son, size_t *n, int *frequence)
{
	const vitrine *v = prete(rang);
	char nom[8];
	snprintf(nom, sizeof(nom), "son%d", son);
	const void *p = v ? sections_trouver(v->bloc, v->taille, nom, n) : NULL;
	if (!p)
		return NULL;
	*n /= sizeof(int16_t);
	*frequence = (int)v->e.frequence;
	return (const int16_t *)p;
}

void vitrines_fermer(void)
{
	if (enfant >= 0)
		processus_arreter();
	enfant = -1;
	for (int i = 0; i < n_vitrines; i++)
		oublier(&vitrines[i]);
	n_vitrines = 0;
	derniere = 0;
}

/* ---- côté enfant ---- */

static const frontal_machine *machine;

/* Le son d'une scène, au fil des trames */
typedef struct flot {
	int16_t *s;
	size_t n, place;
} flot;

/* Une trame de plus, sans rien appuyer ; le son va dans 'son' (NULL : jeté) */
static int trame(flot *son)
{
	const uint32_t rien[FRONTAL_JOUEURS] = { 0, 0 };
	float tampon[4096];
	int code = 0;
	size_t k;
	if (!frontal_coeur_trame(&code) || !processus_parent_vivant())
		return -1;
	while ((k = machine->son(machine->contexte, tampon, 4096)) > 0)
	{
		if (!son)
			continue;
		if (son->n + k > son->place)
		{
			son->place = (son->n + k) * 2;
			int16_t *s = realloc(son->s, son->place * sizeof(int16_t));
			if (!s)
				return -1;
			son->s = s;
		}
		for (size_t i = 0; i < k; i++)
			son->s[son->n++] = (int16_t)(32767 * (tampon[i] > 1 ? 1 : tampon[i] < -1 ? -1 : tampon[i]));
	}
	machine->entrees(machine->contexte, rien, 0);
	return 0;
}

static int avancer(uint32_t n)
{
	while (frontal_coeur_numero() < n)
		if (trame(NULL) != 0)
			return -1;
	return 0;
}

static int ajouter_logo(const lecture *f, frontal_sections *s, entete *e)
{
	const uint32_t L = (uint32_t)machine->largeur, H = (uint32_t)machine->hauteur, *r = f->rect;
	if (!f->logo || r[0] + r[2] > L || r[1] + r[3] > H || !r[2] || !r[3])
		return 0;
	if (avancer(f->logo) != 0)
		return -1;
	const uint32_t *p = machine->image(machine->contexte), fond = p[r[1] * L + r[0]] & 0xFFFFFFu;
	uint32_t *droit = malloc((size_t)r[2] * r[3] * 4), *d = sections_reserver(s, "logo", (size_t)r[2] * r[3] * 4);
	int l = 0, h = 0;
	if (!droit || !d)
	{
		free(droit);
		return -1;
	}
	/* le fond de l'écran titre est transparent ; les ombres du dessin, presque noires, restent */
	for (uint32_t y = 0; y < r[3]; y++)
		for (uint32_t x = 0; x < r[2]; x++)
		{
			const uint32_t c = p[(r[1] + y) * L + r[0] + x] & 0xFFFFFFu;
			droit[y * r[2] + x] = c == fond ? 0 : 0xFF000000u | c;
		}
	image_tourner(droit, (int)r[2], (int)r[3], machine->rotation, d, &l, &h);
	free(droit);
	e->logo_l = (uint32_t)l;
	e->logo_h = (uint32_t)h;
	return 0;
}

/* La scène : ses images et son son, dans demo.dat */
static int ajouter_demo(const lecture *f, frontal_sections *s, entete *e)
{
	const size_t n = (size_t)machine->largeur * (size_t)machine->hauteur;
	if (!f->demo || !f->trames)
		return 0;
	film_codeur *film = film_codeur_ouvrir(n);
	uint8_t *images = NULL;
	uint32_t *image = malloc(n * 4);
	flot son = { NULL, 0, 0 };
	size_t taille = 0, place = 0;
	int l = 0, h = 0, code = film && image ? avancer(f->demo > 1 ? f->demo - 1 : 0) : -1;
	for (uint32_t t = 0; code == 0 && t < f->trames; t++)
	{
		if (taille + 4 + FILM_PLACE(n) > place)
		{
			place = (taille + 4 + FILM_PLACE(n)) * 2;
			uint8_t *q = realloc(images, place);
			code = q ? 0 : -1;
			images = q ? q : images;
			if (code != 0)
				break;
		}
		for (uint32_t k = 0; k < f->efface_taille && (!f->efface_trames || t < f->efface_trames); k++)
			machine->ecrire(machine->contexte, f->efface + k, (uint8_t)(f->efface_valeur >> (8 * k)));
		code = trame(&son);
		if (code != 0)
			break;
		image_tourner(machine->image(machine->contexte), machine->largeur, machine->hauteur, machine->rotation, image, &l, &h);
		const uint32_t reste = f->trames - t;
		for (size_t i = 0; reste <= FONDU_IMAGES && i < n; i++)
		{
			const uint32_t c = image[i], m = reste - 1;
			image[i] = ((c >> 16 & 255) * m / FONDU_IMAGES) << 16 | ((c >> 8 & 255) * m / FONDU_IMAGES) << 8 | (c & 255) * m / FONDU_IMAGES;
		}
		const uint32_t k = (uint32_t)film_coder(film, image, images + taille + 4);
		memcpy(images + taille, &k, 4);
		taille += 4 + (size_t)k;
		e->demo_n++;
	}
	if (code == 0)
	{
		/* (la scène boucle : son son commence et finit sans clic) */
		const size_t montee = machine->frequence_son / 50, descente = machine->frequence_son * 3 / 10;
		double somme = 0;
		for (size_t i = 0; i < son.n; i++)
		{
			const size_t reste = son.n - i;
			const double g = (i < montee ? (double)i / (double)montee : 1) * (reste < descente ? (double)reste / (double)descente : 1);
			son.s[i] = (int16_t)(son.s[i] * g);
			somme += son.s[i] / 32768.0 * (son.s[i] / 32768.0);
		}
		e->niveau = son.n ? (float)sqrt(somme / (double)son.n) : 0;
		/* (le son d'abord : ses échantillons restent alignés) */
		if (e->niveau > 0.0005f)
			sections_ajouter(s, "son", son.s, son.n * sizeof(int16_t));
		sections_ajouter(s, "images", images, taille);
	}
	e->demo_l = (uint32_t)l;
	e->demo_h = (uint32_t)h;
	e->demo_us = (uint32_t)(1000000.0 / machine->frequence_trames + 0.5);
	film_codeur_fermer(film);
	free(images);
	free(image);
	free(son.s);
	return code;
}

/* Les bruitages : dans le lieu calme du jukebox, chaque commande seule, de son attaque à son silence */
static int ajouter_sons(const lecture *f, const char *fiche, frontal_sections *s)
{
	uint32_t demande = 0;
	for (int i = 0; i < VITRINE_SONS; i++)
		demande |= f->sons[i];
	static jukebox_liste j;
	char erreur[300];
	if (!demande || !machine->son_commande || jukebox_lire(&j, fiche, machine, erreur, sizeof(erreur)) != 0 || !j.present)
		return 0;
	const size_t place = (size_t)machine->frequence_son * PIECE_MS / 1000;
	float *son = malloc(place * sizeof(float));
	int16_t *pcm = malloc(place * sizeof(int16_t));
	frontal_coeur_fermer();
	if (!son || !pcm || frontal_coeur_ouvrir(machine, j.dsw_calme) != 0 || avancer(j.depart2) != 0)
	{
		free(son);
		free(pcm);
		return -1;
	}
	uint32_t joueurs[FRONTAL_JOUEURS] = { 0, 0 };
	joueurs[j.piece ? 0 : 1] = j.piece ? FRONTAL_PIECE : FRONTAL_DEPART;
	int code = 0;
	for (int k = 0; k < 3; k++)
	{
		machine->entrees(machine->contexte, joueurs, 0);
		frontal_coeur_trame(&code);
	}
	if (avancer(j.pret) != 0)
	{
		free(son);
		free(pcm);
		return -1;
	}
	for (int i = 0; i < VITRINE_SONS; i++)
	{
		if (!f->sons[i])
			continue;
		char nom[8];
		size_t n = 0, debut = 0, fin = 0;
		float pic = 0;
		machine->son_commande(machine->contexte, j.arret);
		if (avancer(frontal_coeur_numero() + 30) != 0)
			break;
		machine->son_commande(machine->contexte, (uint8_t)f->sons[i]);
		const size_t assez = i == VITRINE_PIECE ? place : (size_t)machine->frequence_son * BRUIT_MS / 1000;
		while (n < assez && frontal_coeur_trame(&code))
		{
			size_t k;
			while (n < assez && (k = machine->son(machine->contexte, son + n, assez - n)) > 0)
				n += k;
		}
		for (size_t k = 0; k < n; k++)
			pic = son[k] > pic ? son[k] : -son[k] > pic ? -son[k] : pic;
		if (pic <= 0)
			continue;
		while (debut < n && son[debut] < pic / 50 && son[debut] > -pic / 50)
			debut++;
		for (size_t k = debut; k < n; k++)
			if (son[k] > pic / 50 || son[k] < -pic / 50)
				fin = k + 1;
		/* au même niveau, et sans clic à la fin */
		const size_t fondu = (size_t)machine->frequence_son / 50;
		for (size_t k = debut; k < fin; k++)
			pcm[k] = (int16_t)(son[k] * 16383.0f / pic * (fin - k < fondu ? (float)(fin - k) / (float)fondu : 1.0f));
		snprintf(nom, sizeof(nom), "son%d", i);
		sections_ajouter(s, nom, pcm + debut, (fin - debut) * sizeof(int16_t));
	}
	free(son);
	free(pcm);
	return 0;
}

/* Écrit à côté puis renommé : jamais lu à moitié. Libère les sections ; rend 0, ou 1 */
static int ecrire(const char *dossier, const char *nom, frontal_sections *s)
{
	char chemin[1100], provisoire[1200];
	chemin_de(dossier, nom, chemin, sizeof(chemin));
	snprintf(provisoire, sizeof(provisoire), "%s.tmp", chemin);
	FILE *o = s->erreur || creer_dossiers(chemin) != 0 ? NULL : fopen(provisoire, "wb");
	int code = !o || fwrite(s->octets, 1, s->taille, o) != s->taille;
	if (o && fclose(o) != 0)
		code = 1;
	sections_liberer(s);
#ifdef _WIN32
	if (!code)
		remove(chemin);
#endif
	if (code || rename(provisoire, chemin) != 0)
	{
		remove(provisoire);
		return 1;
	}
	return 0;
}

int vitrine_calculer(const frontal_machine *m, const char *fiche, const char *dossier)
{
	lecture f;
	entete e;
	frontal_sections s, scene;
	char cle[64] = "";
	machine = m;
	memset(&e, 0, sizeof(e));
	lire_fiche(fiche, &f);
	faire_cle(&f, cle, sizeof(cle));
	if (frontal_coeur_ouvrir(m, m->dsw_repos) != 0)
		return 1;
	sections_ouvrir(&s);
	sections_ouvrir(&scene);
	sections_ajouter(&s, "cle", cle, sizeof(cle));
	sections_ajouter(&scene, "cle", cle, sizeof(cle));
	e.version = VERSION;
	e.frequence = m->frequence_son;
	/* (le logo et la démo, dans l'ordre où la borne les montre) */
	int code = f.logo <= f.demo ? ajouter_logo(&f, &s, &e) || ajouter_demo(&f, &scene, &e)
		: ajouter_demo(&f, &scene, &e) || ajouter_logo(&f, &s, &e);
	const frontal_police *p = m->police ? m->police(m->contexte) : NULL;
	if (!code && p && p->nombre > 0)
	{
		const size_t points = (size_t)p->nombre * (size_t)(p->largeur * p->hauteur);
		uint8_t *d = sections_reserver(&s, "police", sizeof(*p) + points);
		if (d)
		{
			memcpy(d, p, sizeof(*p));
			memcpy(d + sizeof(*p), p->points, points);
		}
	}
	code = code || ajouter_sons(&f, fiche, &s) != 0;
	sections_ajouter(&s, "entete", &e, sizeof(e));
	frontal_coeur_fermer();
	/* (la scène d'abord : vitrine.dat dit que tout est prêt) */
	if (!code)
		return ecrire(dossier, "demo", &scene) || ecrire(dossier, "vitrine", &s);
	sections_liberer(&scene);
	sections_liberer(&s);
	return 1;
}
