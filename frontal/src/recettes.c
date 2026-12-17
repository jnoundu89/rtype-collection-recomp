/*
 * frontal : l'entraînement posé dans la mémoire du jeu (voir recettes.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/recettes.h"

#include "frontal/textes.h"

#include <stdio.h>
#include <string.h>

#define DEPARTS_MAX 64

static const frontal_machine *machine;
static const frontal_fiche *fiche;
static int n_departs = -1;
static uint32_t distances[DEPARTS_MAX];
static int niveaux[DEPARTS_MAX], rangs[DEPARTS_MAX];
static uint32_t avant_partie, avant_en_jeu;
static int vu;                          /* les valeurs d'avant sont connues */
static int partie_vue;                  /* une partie a commencé depuis la mise sous tension */
static int partie_commence;             /* la partie a commencé à la dernière trame vue */
static int entre_en_jeu;                /* le joueur est entré en jeu à la dernière trame vue */

void recettes_brancher(const frontal_machine *m, const frontal_fiche *f)
{
	machine = m;
	fiche = f;
	n_departs = -1;
}

int recettes_present(void)
{
	return fiche && fiche->entrainement.present;
}

void recettes_defaut(frontal_recettes_choix *c)
{
	c->depart = -1;
	for (int i = 0; i < FICHE_CHOIX; i++)
		c->choix[i] = -1;
	c->vies_infinies = 0;
	for (int i = 0; i < FICHE_TENIR; i++)
		c->tenir[i] = 0;
}

void recettes_mise_sous_tension(void)
{
	vu = 0;
	partie_vue = 0;
}

void recettes_partie_commencee(void)
{
	partie_vue = 1;
}

static uint32_t lire(uint32_t adresse, uint32_t taille)
{
	return fiche_lire_memoire(machine, adresse, taille);
}

static void ecrire(uint32_t adresse, uint32_t taille, uint32_t valeur)
{
	fiche_ecrire(machine, adresse, taille, valeur);
}

/* La condition du moment tient-elle ? */
static int condition(const frontal_moment *m)
{
	return fiche_condition(machine, &m->si, 1);
}

/* La valeur prend 'cible' à cette trame (elle ne l'avait pas à la précédente), sa condition tenant */
static int arrive(const frontal_moment *m, uint32_t *avant)
{
	if (!m->present)
		return 0;
	const uint32_t v = lire(m->adresse, m->taille);
	const int oui = vu && v == m->valeur && *avant != m->valeur && condition(m);
	*avant = v;
	return oui;
}

/* Tient la valeur du moment, sa condition tenant ; rend 1 s'il a fallu l'écrire */
static int tenir(const frontal_moment *v)
{
	if (!condition(v) || lire(v->adresse, v->taille) == v->valeur)
		return 0;
	ecrire(v->adresse, v->taille, v->valeur);
	return 1;
}

/* Les écritures « avec » d'un choix qui vient d'être posé (toutes), ou d'une valeur tenue (celles qui ont changé) */
static int avec(const char *cle, int tenues)
{
	int ecrit = 0;
	for (int i = 0; i < fiche->entrainement.n_avec; i++)
	{
		const frontal_avec_fiche *a = &fiche->entrainement.avec[i];
		if (strcmp(a->cle, cle))
			continue;
		if (tenues)
			ecrit |= tenir(&a->m);
		else if (condition(&a->m))
		{
			ecrire(a->m.adresse, a->m.taille, a->m.valeur);
			ecrit = 1;
		}
	}
	return ecrit;
}

int recettes_partie_vue(void)
{
	return partie_vue;
}

int recettes_partie_commence(void)
{
	return partie_commence;
}

int recettes_entre_en_jeu(void)
{
	return entre_en_jeu;
}

int recettes_trame(const frontal_recettes_choix *c, uint32_t numero)
{
	partie_commence = entre_en_jeu = 0;
	if (!recettes_present() || !machine->lire || !machine->ecrire || numero < fiche->entrainement.apres)
		return 0;
	/* ce qu'une recette a posé pour une seule trame revient, avant de regarder les moments */
	for (int i = 0; i < fiche->entrainement.n_toujours; i++)
		tenir(&fiche->entrainement.toujours[i]);
	const int partie = arrive(&fiche->entrainement.debut_partie, &avant_partie);
	partie_commence = partie;
	const int en_jeu = arrive(&fiche->entrainement.en_jeu, &avant_en_jeu);
	entre_en_jeu = en_jeu;
	vu = 1;
	partie_vue |= partie;
	int ecrit = 0;
	if (partie && c->depart >= 0 && c->depart < recettes_n_departs())
	{
		ecrire(fiche->entrainement.departs.cible, 2, distances[c->depart]);
		if (fiche->entrainement.depart_avec.present && niveaux[c->depart] > niveaux[0])
			ecrire(fiche->entrainement.depart_avec.adresse, fiche->entrainement.depart_avec.taille,
				fiche->entrainement.depart_avec.valeur);
		ecrit = 1;
	}
	for (int i = 0; i < fiche->entrainement.n_choix; i++)
	{
		const frontal_choix_fiche *ch = &fiche->entrainement.choix[i];
		if (c->choix[i] < 0 || c->choix[i] >= ch->n_valeurs || !(ch->en_jeu ? en_jeu : partie))
			continue;
		ecrire(ch->adresse, ch->taille, ch->valeurs[c->choix[i]]);
		avec(ch->cle, 0);
		ecrit = 1;
	}
	/* les vies, tenues une fois la partie commencée (avant, le jeu n'en a pas encore) */
	if (c->vies_infinies && fiche->entrainement.vies.present && partie_vue)
		ecrit |= tenir(&fiche->entrainement.vies) | avec("vies", 1);
	/* les valeurs « tenir », de même */
	for (int i = 0; i < fiche->entrainement.n_tenir; i++)
		if (c->tenir[i] && partie_vue)
			ecrit |= tenir(&fiche->entrainement.tenir[i].m) | avec(fiche->entrainement.tenir[i].cle, 1);
	return ecrit;
}

/* ---- les noms ---- */

static void lire_departs(void)
{
	if (n_departs >= 0)
		return;
	n_departs = 0;
	if (!recettes_present() || !fiche->entrainement.departs.present || !machine->lire)
		return;
	const uint32_t table = fiche->entrainement.departs.table, pas = fiche->entrainement.departs.pas;
	for (uint32_t i = 0; i < fiche->entrainement.departs.entrees && n_departs < DEPARTS_MAX; i++)
	{
		distances[n_departs] = lire(table + i * pas + fiche->entrainement.departs.distance, 2);
		niveaux[n_departs] = (int)lire(table + i * pas + fiche->entrainement.departs.niveau, 1);
		/* le rang du point dans son niveau : 1 pour le début, puis les reprises */
		rangs[n_departs] = 1;
		for (int k = 0; k < n_departs; k++)
			if (niveaux[k] == niveaux[n_departs])
				rangs[n_departs]++;
		n_departs++;
	}
}

/* Les aperçus à calculer : un par départ de la table, ou, sans table, un par valeur du choix « niveau » */
int recettes_n_apercus(void)
{
	const int cd = recettes_choix_departs();
	return cd >= 0 ? fiche->entrainement.choix[cd].n_valeurs : recettes_n_departs();
}

int recettes_choix_departs(void)
{
	if (!fiche || recettes_n_departs() > 0)
		return -1;
	for (int i = 0; i < fiche->entrainement.n_choix; i++)
		if (!fiche->entrainement.choix[i].en_jeu && !strcmp(fiche->entrainement.choix[i].cle, "niveau"))
			return i;
	return -1;
}

int recettes_n_departs(void)
{
	lire_departs();
	return n_departs;
}

void recettes_nom_depart(int i, char *texte, size_t taille)
{
	lire_departs();
	if (i < 0 || i >= n_departs)
		snprintf(texte, taille, "%s", T(T_ORIGINE));
	else if (rangs[i] == 1)
		snprintf(texte, taille, T(T_NIVEAU_N), niveaux[i]);
	else
		snprintf(texte, taille, T(T_NIVEAU_REPRISE), niveaux[i], rangs[i]);
}

void recettes_nom_vitesse(uint32_t valeur, char *texte, size_t taille)
{
	for (int i = 0; recettes_present() && i < fiche->entrainement.n_choix; i++)
		for (int k = 0; !strcmp(fiche->entrainement.choix[i].cle, "vitesse") && k < fiche->entrainement.choix[i].n_valeurs; k++)
			if (fiche->entrainement.choix[i].valeurs[k] == valeur)
			{
				recettes_nom_valeur(i, k, texte, taille);
				return;
			}
	snprintf(texte, taille, "%u", (unsigned)valeur);
}

const frontal_choix_fiche *recettes_choix(int i)
{
	return recettes_present() && i >= 0 && i < fiche->entrainement.n_choix ? &fiche->entrainement.choix[i] : NULL;
}

void recettes_nom_valeur(int choix, int i, char *texte, size_t taille)
{
	if (!recettes_present() || choix < 0 || choix >= fiche->entrainement.n_choix || i < 0
		|| i >= fiche->entrainement.choix[choix].n_valeurs)
	{
		snprintf(texte, taille, "%s", T(T_ORIGINE));
		return;
	}
	const frontal_choix_fiche *ch = &fiche->entrainement.choix[choix];
	if (ch->noms[i][textes_langue_courante()][0])
		snprintf(texte, taille, "%s", ch->noms[i][textes_langue_courante()]);
	else
		snprintf(texte, taille, "%u", (unsigned)ch->valeurs[i]);
}
