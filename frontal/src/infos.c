/*
 * frontal : des valeurs de la partie, lues dans la mémoire du jeu d'après la fiche (voir infos.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/infos.h"

#include <string.h>

static const frontal_machine *machine;
static const frontal_fiche *fiche;

void infos_brancher(const frontal_machine *m, const frontal_fiche *f)
{
	machine = m;
	fiche = f;
}

/* Petit-boutiste, 1 à 4 octets */
static uint32_t lire_memoire(uint32_t adresse, uint32_t taille)
{
	return fiche_lire_memoire(machine, adresse, taille);
}

int infos_condition(const frontal_condition *c, int sans)
{
	return fiche_condition(machine, c, sans);
}

int infos_depart_met_en_pause(void)
{
	if (!fiche)
		return 0;
	const int un = infos_condition(&fiche->pause_depart, 0);
	const int deux = fiche->pause_depart2.n ? infos_condition(&fiche->pause_depart2, 0) : un;
	return (un ? 1 : 0) | (deux ? 2 : 0);
}

/* La condition « partie » de [infos] : 1 sans condition */
static int condition_partie(void)
{
	return infos_condition(&fiche->infos.partie, 1);
}

int infos_lieu(uint32_t *niveau, uint32_t *tour)
{
	*niveau = *tour = 0;
	if (!fiche || !machine || !machine->lire || !fiche->lieu.present)
		return 0;
	const uint32_t lu = lire_memoire(fiche->lieu.niveau, fiche->lieu.taille_niveau);
	const uint32_t t = fiche->lieu.taille_tour ? lire_memoire(fiche->lieu.tour, fiche->lieu.taille_tour) : 0;
	/* le décalage de la fiche (un chiffre ASCII) ; en deçà, pas de partie en cours */
	uint32_t brut = (int64_t)lu > (int64_t)fiche->lieu.decalage ? lu - (uint32_t)fiche->lieu.decalage : 0;
	if (fiche->lieu.n_seuils && brut)
	{
		brut = 1;
		for (int i = 0; i < fiche->lieu.n_seuils; i++)
			brut += lu >= fiche->lieu.seuils[i];
	}
	if (!brut)
		return 0;
	*niveau = fiche->lieu.par_tour && brut > t * fiche->lieu.par_tour ? brut - t * fiche->lieu.par_tour : brut;
	*tour = t;
	return condition_partie();
}

int infos_en_partie(void)
{
	if (!fiche || !machine || !machine->lire)
		return 0;
	uint32_t n, t;
	if (fiche->lieu.present)
		return infos_lieu(&n, &t);
	return fiche->infos.partie.n ? condition_partie() : 0;
}

int infos_lire(const char *cle, int64_t *valeur)
{
	*valeur = 0;
	if (!infos_en_partie())
		return 0;
	if (!strcmp(cle, "niveau") || !strcmp(cle, "tour"))
	{
		uint32_t n, t;
		infos_lieu(&n, &t);
		*valeur = !strcmp(cle, "niveau") ? n : t;
		return 1;
	}
	for (int i = 0; i < fiche->infos.n; i++)
	{
		const frontal_info_fiche *f = &fiche->infos.valeurs[i];
		if (strcmp(cle, f->cle))
			continue;
		const uint32_t lu = lire_memoire(f->adresse, f->taille);
		int64_t v = 0;
		if (f->bcd)
		{
			/* l'octet de poids faible porte les deux derniers chiffres */
			for (int k = (int)f->taille - 1; k >= 0; k--)
			{
				const uint32_t o = (lu >> (8 * k)) & 0xFFu;
				v = v * 100 + (int64_t)((o >> 4) * 10 + (o & 0xFu));
			}
		}
		else
			v = lu;
		*valeur = v * (f->facteur ? f->facteur : 1) - f->decalage;
		return 1;
	}
	return 0;
}

int infos_ecrire(const char *cle, int64_t valeur)
{
	for (int i = 0; fiche && machine && machine->ecrire && i < fiche->infos.n; i++)
	{
		const frontal_info_fiche *f = &fiche->infos.valeurs[i];
		if (strcmp(f->cle, cle) || f->bcd)
			continue;
		fiche_ecrire(machine, f->adresse, f->taille, (uint32_t)(valeur + f->decalage));
		return 1;
	}
	return 0;
}
