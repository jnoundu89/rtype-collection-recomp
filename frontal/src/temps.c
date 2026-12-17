/*
 * frontal : le temps (voir temps.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/temps.h"

#include "frontal/coeur.h"
#include "frontal/hors_partie.h"

#include <stdlib.h>
#include <string.h>

#define FONDU_SECONDES 0.020
#define FENETRE_SECONDES 0.040              /* après un changement, les sauts comptent à part pendant 40 ms */

static struct {
	const frontal_machine *machine;
	uint32_t frequence_sortie;
	int vitesse, vitesse_acceleree, run_ahead;
	int accelere;
	/* les images montrées au-dessus de 100 % */
	double derniere_image;
	int deja_montree;
	/* le pas à pas */
	int pas;
	/* le run-ahead : l'état de la trame réelle, et l'image de l'avance */
	uint8_t *etat;
	size_t etat_capacite;
	uint32_t *vue;
	size_t vue_points;
	int vue_prete;
	/* le son : le gain du fondu, la mesure */
	double gain;
	int16_t precedent[2];
	int a_precedent, pourcent_vu;
	uint64_t fenetre;                   /* paires qui restent dans la fenêtre d'un changement */
	temps_bilan_son bilan;
} t;

static int borner(int valeur, int bas, int haut)
{
	return valeur < bas ? bas : valeur > haut ? haut : valeur;
}

int temps_ouvrir(const frontal_machine *m, uint32_t frequence_sortie)
{
	temps_fermer();
	t.machine = m;
	t.frequence_sortie = frequence_sortie;
	t.vitesse = 100;
	t.vitesse_acceleree = 300;
	t.gain = 1.0;
	t.vue_points = (size_t)m->largeur * (size_t)m->hauteur;
	t.vue = (uint32_t *)malloc(t.vue_points * sizeof(uint32_t));
	return t.vue ? 0 : -1;
}

void temps_fermer(void)
{
	free(t.etat);
	free(t.vue);
	memset(&t, 0, sizeof(t));
}

void temps_regler(int vitesse, int vitesse_acceleree, int run_ahead)
{
	t.vitesse = borner(vitesse, TEMPS_VITESSE_MIN, TEMPS_VITESSE_MAX);
	t.vitesse_acceleree = borner(vitesse_acceleree, 100, TEMPS_VITESSE_MAX);
	t.run_ahead = borner(run_ahead, 0, TEMPS_RUN_AHEAD_MAX);
}

void temps_accelerer(int tenu)
{
	t.accelere = tenu != 0;
}

static int pourcent(void)
{
	const int p = t.accelere ? t.vitesse_acceleree : t.vitesse;
	return p ? p : 100;                   /* (sans temps_ouvrir : la vitesse d'origine) */
}

int temps_pourcent(void)
{
	return pourcent();
}

int temps_accelere_tenu(void)
{
	return t.accelere;
}

double temps_facteur(void)
{
	return pourcent() / 100.0;
}

int temps_hors_origine(void)
{
	return pourcent() != 100;
}

static int temps_son_garde(void)
{
	return !t.accelere && pourcent() <= TEMPS_SON_JUSQUA;
}

int temps_montrer(double secondes, double frequence_ecran)
{
	if (pourcent() <= 100)
	{
		t.deja_montree = 0;
		return 1;
	}
	const double periode = 1.0 / (frequence_ecran > 0 ? frequence_ecran : 60.0);
	/* (9/10 du balayage : une trame qui tombe un peu tôt ne fait pas attendre l'écran, et n'est pas sautée pour rien) */
	if (!t.deja_montree || secondes - t.derniere_image >= 0.9 * periode)
	{
		t.derniere_image = secondes;
		t.deja_montree = 1;
		return 1;
	}
	return 0;
}

void temps_pas_demander(void)
{
	t.pas = 1;
}

int temps_pas_prendre(void)
{
	const int pas = t.pas;
	t.pas = 0;
	return pas;
}

int temps_run_ahead_trames(void)
{
	return t.run_ahead;
}

int temps_run_ahead(uint32_t (*trame)(int *code))
{
	t.vue_prete = 0;
	if (!t.run_ahead || !t.machine || !t.vue)
		return 0;
	const size_t taille = frontal_coeur_etat_taille();
	if (!taille)
		return -1;
	if (taille > t.etat_capacite)
	{
		uint8_t *p = (uint8_t *)realloc(t.etat, taille);
		if (!p)
			return -1;
		t.etat = p;
		t.etat_capacite = taille;
	}
	if (frontal_coeur_etat_sauver(t.etat, taille) != 0)
		return -1;
	float poubelle[4096];
	int arrete = 0;
	frontal_hors_partie(1);
	for (int k = 0; k < t.run_ahead && !arrete; k++)
	{
		int code = 0;
		if (!trame(&code))
			arrete = 1;
		/* le son de l'avance n'est jamais entendu : pris ici, avant que l'état soit remis */
		while (t.machine->son(t.machine->contexte, poubelle, sizeof(poubelle) / sizeof(poubelle[0])) > 0)
			continue;
	}
	if (!arrete)
		memcpy(t.vue, t.machine->image(t.machine->contexte), t.vue_points * sizeof(uint32_t));
	const int remis = frontal_coeur_etat_restaurer(t.etat, taille);
	frontal_hors_partie(0);
	if (remis != 0)
		return -1;
	t.vue_prete = !arrete;
	return t.vue_prete;
}

void temps_image_oublier(void)
{
	t.vue_prete = 0;
}

const uint32_t *temps_image(void)
{
	return t.vue_prete ? t.vue : NULL;
}

static void changement(void)
{
	t.fenetre = (uint64_t)(FENETRE_SECONDES * (t.frequence_sortie ? t.frequence_sortie : 48000));
	t.bilan.changements++;
}

static void mesurer(const int16_t *e)
{
	for (int c = 0; c < 2; c++)
	{
		if (t.a_precedent)
		{
			const int saut = abs((int)e[c] - (int)t.precedent[c]);
			int *max = t.fenetre || t.gain < 1.0 ? &t.bilan.saut_changement : &t.bilan.saut_regime;
			if (saut > *max)
				*max = saut;
		}
		t.precedent[c] = e[c];
	}
	t.a_precedent = 1;
	if (t.fenetre)
		t.fenetre--;
}

void temps_son_filtrer(int16_t *stereo, size_t paires, uint32_t file_octets, uint32_t tampon_octets)
{
	if (!paires || !t.machine)
		return;
	if (tampon_octets && t.bilan.paires)
	{
		t.bilan.trous += file_octets < tampon_octets;
		t.bilan.vides += file_octets == 0;
	}
	if (pourcent() != t.pourcent_vu)
	{
		if (t.pourcent_vu)
			changement();
		t.pourcent_vu = pourcent();
	}
	const double cible = temps_son_garde() ? 1.0 : 0.0;
	const double pas = 1.0 / (FONDU_SECONDES * (t.frequence_sortie ? t.frequence_sortie : 48000));
	for (size_t i = 0; i < paires; i++)
	{
		if (t.gain < cible)
			t.gain = t.gain + pas > cible ? cible : t.gain + pas;
		else if (t.gain > cible)
			t.gain = t.gain - pas < cible ? cible : t.gain - pas;
		if (t.gain < 1.0)
			for (int c = 0; c < 2; c++)
				stereo[2 * i + c] = (int16_t)((double)stereo[2 * i + c] * t.gain);   /* (vers zéro) */
		mesurer(&stereo[2 * i]);
	}
	t.bilan.paires += paires;
}

size_t temps_son_eteindre(int16_t *stereo, size_t paires_max)
{
	if (!t.machine || !t.a_precedent)
		return 0;
	size_t n = (size_t)(FONDU_SECONDES * (t.frequence_sortie ? t.frequence_sortie : 48000));
	if (n > paires_max)
		n = paires_max;
	changement();
	const int16_t depart[2] = { t.precedent[0], t.precedent[1] };
	for (size_t i = 0; i < n; i++)
	{
		const double g = 1.0 - (double)(i + 1) / (double)n;
		for (int c = 0; c < 2; c++)
			stereo[2 * i + c] = (int16_t)((double)depart[c] * g);
		mesurer(&stereo[2 * i]);
	}
	t.bilan.paires += n;
	return n;
}

void temps_son_reprendre(void)
{
	if (!t.machine)
		return;
	/* la file amorcée finit sur du silence : la suite part de zéro et remonte */
	t.gain = 0.0;
	t.precedent[0] = t.precedent[1] = 0;
	t.a_precedent = 1;
	changement();
}

void temps_son_bilan(temps_bilan_son *b)
{
	*b = t.bilan;
}

