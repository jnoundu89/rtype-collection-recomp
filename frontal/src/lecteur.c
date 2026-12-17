/*
 * frontal : le lecteur du jukebox (voir lecteur.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/lecteur.h"

#include "frontal/coeur.h"

#include <SDL.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Entre l'arrêt et la musique suivante, les trames qu'il faut au pilote du son pour lire les deux : son verrou ne tient qu'une
 * commande (envoyés ensemble, l'arrêt est perdu et les deux musiques jouent mélangées : mesuré aux notes du YM2151) */
#define ECART 3
#define REPERE_S 5                      /* secondes entre deux repères */
#define REPERES 48
#define PASSAGES 2                      /* ce qui joue d'une musique avant la suivante : deux boucles, */
#define AU_MOINS 60.0                   /* et une minute ; puis elle s'éteint */
#define EXTINCTION 5.0
#define BLANC 1.0                       /* entre un air et le suivant */
#define SPECTRE 2048
#define PI 3.14159265358979

static const jukebox_liste *liste;
static const frontal_machine *machine;
static double fps;
static lecteur_vue vue;
static int attente;                     /* les trames avant d'envoyer la commande de la piste (0 : c'est fait) */
static uint32_t place, total;           /* en trames depuis la commande ; la fin de la boucle ou de l'air */
static uint32_t jouees;                 /* les trames entendues depuis le début du morceau */
static uint32_t graine;
static double gain;                     /* celui de l'extinction */
static int vers;                        /* le repère demandé, pas encore posé (-1 : aucun) */

static uint8_t *reperes[REPERES], *vif, *eclaireur;
static size_t taille;
static int n_reperes, eclaire;          /* 'eclaire' : l'éclaireur a encore du chemin */
static uint32_t place_eclaireur;
static float crete;
static int trait;

static float ecoute[SPECTRE];
static size_t n_ecoute;

/* ---- l'éclaireur et les repères ---- */

static void oublier_reperes(void)
{
	for (int i = 0; i < n_reperes; i++)
		free(reperes[i]);
	n_reperes = 0;
	eclaire = 0;
	vers = -1;
	trait = 0;
	crete = 0;
	for (int i = 0; i < LECTEUR_PROFIL; i++)
		vue.profil[i] = -1;
}

static int poser_repere(void)
{
	uint8_t *p = n_reperes < REPERES ? malloc(taille) : NULL;
	if (!p || frontal_coeur_etat_sauver(p, taille) != 0)
	{
		free(p);
		return -1;
	}
	reperes[n_reperes++] = p;
	return 0;
}

/* La commande vient de partir : la borne est au tout début du morceau */
static void commencer(void)
{
	oublier_reperes();
	place = jouees = 0;
	gain = 1;
	const size_t t = frontal_coeur_etat_taille();
	if (t != taille)
	{
		free(vif);
		free(eclaireur);
		vif = malloc(t ? t : 1);
		eclaireur = malloc(t ? t : 1);
		taille = t;
	}
	/* (sans état en mémoire ou sans durée dans la fiche : le morceau se joue, sans déplacement ni profil) */
	if (!taille || !vif || !eclaireur || !total || poser_repere() != 0)
		return;
	memcpy(eclaireur, reperes[0], taille);
	place_eclaireur = 0;
	eclaire = 1;
}

void lecteur_eclairer(double secondes)
{
	const Uint64 debut = SDL_GetPerformanceCounter(), assez = (Uint64)(secondes * (double)SDL_GetPerformanceFrequency());
	if (!eclaire || frontal_coeur_etat_sauver(vif, taille) != 0)
		return;
	if (frontal_coeur_etat_restaurer(eclaireur, taille) != 0)
	{
		eclaire = 0;
		return;
	}
	while (eclaire && SDL_GetPerformanceCounter() - debut < assez)
	{
		float son[4096];
		int code = 0;
		size_t n;
		if (!frontal_coeur_trame(&code))
		{
			eclaire = 0;
			break;
		}
		while ((n = machine->son(machine->contexte, son, 4096)) > 0)
			for (size_t i = 0; i < n; i++)
				crete = son[i] > crete ? son[i] : -son[i] > crete ? -son[i] : crete;
		place_eclaireur++;
		for (; trait < LECTEUR_PROFIL && (uint64_t)place_eclaireur * LECTEUR_PROFIL >= (uint64_t)(trait + 1) * total; trait++, crete = 0)
			vue.profil[trait] = crete;
		if (place_eclaireur % (uint32_t)(REPERE_S * fps) == 0 && poser_repere() != 0)
			eclaire = 0;
		if (place_eclaireur >= total)
			eclaire = 0;
	}
	if (eclaire && frontal_coeur_etat_sauver(eclaireur, taille) != 0)
		eclaire = 0;
	frontal_coeur_etat_restaurer(vif, taille);
}

/* ---- la suite ---- */

static int musical(int i)
{
	return liste->entrees[i].genre == JUKEBOX_MUSIQUE || liste->entrees[i].genre == JUKEBOX_AIR;
}

static void jouer(int i)
{
	if (i < 0 || i >= liste->n)
		return;
	if (!musical(i))
	{
		/* un bruitage se joue par-dessus */
		vue.bruit = i;
		machine->son_commande(machine->contexte, liste->entrees[i].commande);
		return;
	}
	const jukebox_entree *e = &liste->entrees[i];
	oublier_reperes();
	vue.piste = i;
	vue.bruit = -1;
	vue.pause = 0;
	vue.boucle = e->boucle > 0;
	vue.entree = e->entree;
	vue.duree = e->entree + e->boucle;
	total = (uint32_t)(vue.duree * fps + 0.5);
	machine->son_commande(machine->contexte, liste->arret);
	attente = ECART;
}

/* Le morceau d'après (ou d'avant) dans le même genre, au hasard s'il le faut */
static int voisine(int sens, int hasard)
{
	int n = 0, choix = vue.piste;
	const int genre = liste->entrees[vue.piste].genre;
	for (int i = 0; i < liste->n; i++)
		n += liste->entrees[i].genre == genre;
	if (n < 2)
		return vue.piste;
	graine = graine * 1103515245u + 12345u;
	for (int pas = hasard ? 1 + (int)((graine >> 16) % (uint32_t)(n - 1)) : 1; pas > 0; pas--)
		do
			choix = (choix + sens + liste->n) % liste->n;
		while (liste->entrees[choix].genre != genre);
	return choix;
}

/* Le même endroit dans le premier passage */
static uint32_t lieu(void)
{
	const uint32_t entree = (uint32_t)(vue.entree * fps + 0.5);
	return place < total || !vue.boucle || total <= entree ? place : entree + (place - entree) % (total - entree);
}

static void deplacer(int sens)
{
	const uint32_t pas = (uint32_t)(REPERE_S * fps), l = lieu();
	/* (reculer juste après un repère va au précédent) */
	int k = (int)(l / pas) + (sens > 0 ? 1 : l % pas > (uint32_t)(1.5 * fps) ? 0 : -1);
	if (vue.piste < 0 || attente || !n_reperes)
		return;
	if (k < 0)
		k = 0;
	if ((uint32_t)k * pas >= total)
	{
		if (!vue.boucle)
		{
			jouer(voisine(1, vue.hasard));
			return;
		}
		k = (int)((vue.entree * fps + (double)pas - 1) / pas);
		k = (uint32_t)k * pas < total ? k : 0;
	}
	vers = k;
}

void lecteur_geste(int geste, int entree)
{
	if (!liste)
		return;
	switch (geste)
	{
	case LECTEUR_JOUER: jouer(entree); break;
	case LECTEUR_PAUSE: vue.pause = vue.piste >= 0 && !vue.pause; break;
	case LECTEUR_RECULER: deplacer(-1); break;
	case LECTEUR_AVANCER: deplacer(1); break;
	case LECTEUR_PRECEDENTE:
		/* (d'abord au début du morceau, comme sur tous les lecteurs) */
		if (vue.piste >= 0)
			jouer(place > (uint32_t)(3 * fps) ? vue.piste : voisine(-1, 0));
		break;
	case LECTEUR_SUIVANTE:
		if (vue.piste >= 0)
			jouer(voisine(1, vue.hasard));
		break;
	case LECTEUR_REPETER: vue.repeter = !vue.repeter; break;
	case LECTEUR_HASARD: vue.hasard = !vue.hasard; break;
	default: break;
	}
}

int lecteur_trame(void)
{
	if (!liste || vue.piste < 0 || frontal_coeur_numero() < liste->pret)
		return 0;
	if (attente)
	{
		if (--attente == 0)
		{
			machine->son_commande(machine->contexte, liste->entrees[vue.piste].commande);
			commencer();
		}
		return 0;
	}
	place++;
	jouees++;
	if (vers >= 0 && vers < n_reperes)
	{
		const int code = frontal_coeur_etat_restaurer(reperes[vers], taille);
		place = (uint32_t)vers * (uint32_t)(REPERE_S * fps);
		vers = -1;
		return code == 0;
	}
	if (vers >= 0 && !eclaire)
		vers = -1;
	/* la fin : un air et un instant de silence ; une musique, assez de boucles, puis elle s'éteint */
	if (!total || vue.repeter)
	{
		gain = 1;
		if (total && !vue.boucle && place >= total + (uint32_t)(BLANC * fps))
			jouer(vue.piste);
		return 0;
	}
	const double boucle = vue.duree - vue.entree;
	const double assez = vue.entree + boucle * fmax(PASSAGES, ceil(AU_MOINS / (boucle > 0 ? boucle : 1))), t = jouees / fps;
	if (vue.boucle && t > assez)
		gain = t < assez + EXTINCTION ? 1 - (t - assez) / EXTINCTION : 0;
	if (vue.boucle ? t >= assez + EXTINCTION : place >= total + (uint32_t)(BLANC * fps))
		jouer(voisine(1, vue.hasard));
	return 0;
}

int lecteur_en_pause(void)
{
	return liste && vue.pause;
}

/* ---- le son et ce qui se montre ---- */

void lecteur_son(float *e, size_t n)
{
	static double applique = 1;
	const double cible = vue.piste >= 0 ? gain : 1;
	for (size_t i = 0; i < n; i++)
	{
		applique += (cible - applique) * 0.002;
		e[i] = (float)(e[i] * applique);
		ecoute[n_ecoute++ % SPECTRE] = e[i];
	}
}

const lecteur_vue *lecteur_voir(void)
{
	vue.temps = attente || !fps ? 0 : lieu() / fps;
	static float fenetres[2][SPECTRE];
	for (int i = 0; !fenetres[0][SPECTRE / 2] && i < SPECTRE; i++)
	{
		fenetres[0][i] = (float)(0.5 - 0.5 * cos(2 * PI * i / SPECTRE));
		fenetres[1][i] = (float)(0.5 - 0.5 * cos(2 * PI * i / (SPECTRE / 4)));
	}
	const double boucle = vue.duree - vue.entree;
	vue.tour = vue.boucle && boucle > 0 && place / fps > vue.entree ? 1 + (int)((place / fps - vue.entree) / boucle) : 1;
	/* le spectre : 28 bandes de 60 Hz à 9 kHz (l'algorithme de Goertzel sur les derniers instants) ; il retombe en douceur */
	for (int b = 0; machine && b < LECTEUR_BANDES; b++)
	{
		const double f = 60 * pow(150, b / (LECTEUR_BANDES - 1.0)), w = 2 * PI * f / machine->frequence_son, c = 2 * cos(w);
		/* (les graves demandent une longue écoute, les aigus une courte) */
		const size_t m = b < LECTEUR_BANDES / 2 ? SPECTRE : SPECTRE / 4;
		double s1 = 0, s2 = 0;
		for (size_t i = 0; i < m; i++)
		{
			const double s = ecoute[(n_ecoute + SPECTRE - m + i) % SPECTRE] * fenetres[m < SPECTRE][i] + c * s1 - s2;
			s2 = s1;
			s1 = s;
		}
		const double p = sqrt(fmax(0, s1 * s1 + s2 * s2 - c * s1 * s2)) * 4 / (double)m;
		const double h = vue.pause || p <= 0 ? 0 : fmin(1, fmax(0, 1 + log10(p * (1 + b * 0.12)) / 2.6));
		vue.bandes[b] = (float)(h > vue.bandes[b] ? h : vue.bandes[b] + (h - vue.bandes[b]) * 0.16);
	}
	return &vue;
}

int lecteur_joue(void)
{
	return !liste ? -1 : vue.piste >= 0 ? vue.piste : vue.bruit;
}

/* ---- la séance ---- */

void lecteur_ouvrir(const jukebox_liste *l, const frontal_machine *m)
{
	const int repeter = vue.repeter, hasard = vue.hasard;
	lecteur_fermer();
	liste = l;
	machine = m;
	fps = m->frequence_trames;
	memset(&vue, 0, sizeof(vue));
	vue.piste = vue.bruit = vers = -1;
	/* (les deux modes restent d'une séance à l'autre) */
	vue.repeter = repeter;
	vue.hasard = hasard;
	graine = SDL_GetTicks();
	gain = 1;
	attente = 0;
	place = jouees = total = 0;
	memset(ecoute, 0, sizeof(ecoute));
	oublier_reperes();
}

void lecteur_fermer(void)
{
	oublier_reperes();
	free(vif);
	free(eclaireur);
	vif = eclaireur = NULL;
	taille = 0;
	liste = NULL;
	vue.piste = vue.bruit = -1;
	vue.pause = 0;
}
