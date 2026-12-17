/*
 * frontal : l'équipement instantané, d'après la fiche (voir equiper.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/equiper.h"

#include "frontal/infos.h"
#include "frontal/recettes.h"

static const frontal_machine *machine;
static const frontal_fiche *fiche;
static int demandes, demandes_vitesse;  /* appuis pas encore posés : l'équipement, la vitesse */
static int deja_dans_cette_vie;         /* l'équipement a été posé depuis la dernière entrée en jeu */

void equiper_brancher(const frontal_machine *m, const frontal_fiche *f)
{
	machine = m;
	fiche = f;
	equiper_oublier();
}

static int equiper_present(void)
{
	return fiche && fiche->equiper.n > 0 && machine && machine->lire && machine->ecrire;
}

void equiper_oublier(void)
{
	demandes = demandes_vitesse = 0;
	deja_dans_cette_vie = 0;
}

static uint32_t lire(uint32_t adresse, uint32_t taille)
{
	return fiche_lire_memoire(machine, adresse, taille);
}

static void ecrire(uint32_t adresse, uint32_t taille, uint32_t valeur)
{
	fiche_ecrire(machine, adresse, taille, valeur);
}

static int demander(int *appuis, int present)
{
	if (!present)
		return EQUIPER_ABSENT;
	if (!infos_en_partie())
		return EQUIPER_HORS_PARTIE;
	++*appuis;
	return EQUIPER_EN_ATTENTE;
}

int equiper_demander(void)
{
	return demander(&demandes, equiper_present());
}

int equiper_demander_vitesse(void)
{
	return demander(&demandes_vitesse, fiche && fiche->equiper.vitesse.n > 0 && machine->lire && machine->ecrire);
}

/* La valeur 'pas' rangs après celle en mémoire ; absente de la liste : comme si elle précédait la première */
static uint32_t passer(const frontal_equiper_fiche *e, int pas)
{
	const uint32_t v = lire(e->adresse, e->taille);
	int k = -1;
	for (int j = 0; j < e->n; j++)
		if (e->valeurs[j] == v)
			k = j;
	k = (k + pas) % e->n;
	ecrire(e->adresse, e->taille, e->valeurs[k]);
	return e->valeurs[k];
}

int equiper_trame(uint32_t *vitesse)
{
	if (!fiche || !machine)
		return 0;
	/* une nouvelle vie (départ, réapparition) : le prochain appui pose l'équipement sans changer de laser */
	if (recettes_entre_en_jeu())
		deja_dans_cette_vie = 0;
	if (!demandes && !demandes_vitesse)
		return 0;
	if (!infos_en_partie())
	{
		demandes = demandes_vitesse = 0;  /* la partie est finie : les demandes tombent */
		return 0;
	}
	if (!infos_condition(&fiche->equiper.si, 1))
		return 0;                         /* mort, arrivée : elles attendent */
	int fait = 0;
	if (demandes)
	{
		/* les appuis suivants de la même vie font passer les listes */
		const int pas = deja_dans_cette_vie ? demandes : demandes - 1;
		for (int i = 0; i < fiche->equiper.n; i++)
		{
			const frontal_equiper_fiche *e = &fiche->equiper.ecritures[i];
			const uint32_t v = lire(e->adresse, e->taille), n = e->valeurs[0];
			if (e->sorte == 3)
			{
				if (pas > 0)
				{
					passer(e, pas);
					fait |= EQUIPE_LASER;
				}
			}
			else
				ecrire(e->adresse, e->taille, e->sorte == 1 ? n : e->sorte == 4 ? v | n : v < n ? n : v);
		}
		deja_dans_cette_vie = 1;
		fait |= EQUIPE_POSE;
	}
	if (demandes_vitesse)
	{
		*vitesse = passer(&fiche->equiper.vitesse, demandes_vitesse);
		fait |= EQUIPE_VITESSE;
	}
	demandes = demandes_vitesse = 0;
	return fait;
}
