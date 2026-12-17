/*
 * frontal : la fiche d'un jeu (voir fiche.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/fiche.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *rogner(char *s)
{
	while (isspace((unsigned char)*s))
		s++;
	size_t n = strlen(s);
	while (n > 0 && isspace((unsigned char)s[n - 1]))
		s[--n] = 0;
	return s;
}

static void copier(char *destination, size_t taille, const char *source)
{
	snprintf(destination, taille, "%s", source);
}

/* « a | b | c » : jusqu'à n morceaux, rognés */
static int morceaux(char *valeur, char **parts, int n)
{
	int k = 0;
	for (char *p = valeur; p && k < n;)
	{
		char *barre = strchr(p, '|');
		if (barre)
			*barre = 0;
		parts[k++] = rogner(p);
		p = barre ? barre + 1 : NULL;
	}
	return k;
}

static int nombre(const char *v, uint32_t *sortie)
{
	char *fin = NULL;
	const unsigned long n = strtoul(v, &fin, 0);
	if (!fin || fin == v || *fin)
		return 1;
	*sortie = (uint32_t)n;
	return 0;
}

/* « 0x42F1D:1 » : une adresse et une taille (1, 2 ou 4 octets) */
static int adresse_taille(char *v, uint32_t *adresse, uint32_t *taille)
{
	char *deux = strchr(v, ':');
	*taille = 1;
	if (deux)
	{
		*deux = 0;
		if (nombre(rogner(deux + 1), taille) != 0 || (*taille != 1 && *taille != 2 && *taille != 4))
			return 1;
	}
	return nombre(rogner(v), adresse);
}

/* « 0x42F1D:1 = 1 » */
static int moment_simple(char *v, uint32_t *adresse, uint32_t *taille, uint32_t *valeur, int *different)
{
	char *egal = strchr(v, '=');
	if (!egal)
		return 1;
	*different = egal > v && egal[-1] == '!';
	if (*different)
		egal[-1] = 0;
	*egal = 0;
	return adresse_taille(v, adresse, taille) || nombre(rogner(egal + 1), valeur);
}

/* « ADRESSE:TAILLE [& MASQUE] dans A-B », « ... = V » ou « ... != V », ajoutée à la condition ; rend 0, ou 1 si elle est mal
 * formée */
static int condition_ajouter(char *valeur, frontal_condition *c)
{
	if (c->n >= FICHE_ET)
		return 1;
	char *dans = strstr(valeur, " dans "), *et = strchr(valeur, '&');
	uint32_t adresse = 0, taille = 1, masque = 0xFFFFFFFFu, a = 0, b = 0;
	int sorte = 0;
	char *bornes;
	if (dans)
	{
		*dans = 0;
		bornes = rogner(dans + 6);
		char *tiret = strchr(bornes, '-');
		if (!tiret)
			return 1;
		*tiret = 0;
		if (nombre(rogner(bornes), &a) != 0 || nombre(rogner(tiret + 1), &b) != 0 || b < a)
			return 1;
		sorte = 3;
	}
	else
	{
		char *egal = strchr(valeur, '=');
		if (!egal)
			return 1;
		sorte = egal > valeur && egal[-1] == '!' ? 2 : 1;
		egal[sorte == 2 ? -1 : 0] = 0;
		if (nombre(rogner(egal + 1), &a) != 0)
			return 1;
	}
	if (et)
	{
		*et = 0;
		if (nombre(rogner(et + 1), &masque) != 0)
			return 1;
	}
	if (adresse_taille(valeur, &adresse, &taille) != 0)
		return 1;
	c->c[c->n].sorte = sorte;
	c->c[c->n].adresse = adresse;
	c->c[c->n].taille = taille;
	c->c[c->n].masque = masque;
	c->c[c->n].a = a;
	c->c[c->n].b = b;
	c->n++;
	return 0;
}

/* « CONDITION et CONDITION... », ajoutées */
static int conditions_et(char *valeur, frontal_condition *c)
{
	for (char *p = valeur; p;)
	{
		char *et = strstr(p, " et ");
		if (et)
			*et = 0;
		if (condition_ajouter(p, c) != 0)
			return 1;
		p = et ? et + 4 : NULL;
	}
	return 0;
}

/* « CONDITION [si CONDITION [et CONDITION]] » */
static int condition_lire(char *valeur, frontal_condition *c)
{
	memset(c, 0, sizeof(*c));
	char *si = strstr(valeur, " si ");
	if (si)
		*si = 0;
	return condition_ajouter(valeur, c) != 0 || (si && conditions_et(si + 4, c) != 0);
}

uint32_t fiche_lire_memoire(const frontal_machine *m, uint32_t adresse, uint32_t taille)
{
	uint32_t v = 0;
	for (uint32_t k = 0; m && m->lire && k < taille; k++)
	{
		const int o = m->lire(m->contexte, adresse + k);
		v |= (uint32_t)(o < 0 ? 0 : o) << (8 * k);
	}
	return v;
}

void fiche_ecrire(const frontal_machine *m, uint32_t adresse, uint32_t taille, uint32_t valeur)
{
	for (uint32_t k = 0; k < taille; k++)
		m->ecrire(m->contexte, adresse + k, (uint8_t)(valeur >> (8 * k)));
}

int fiche_condition(const frontal_machine *m, const frontal_condition *c, int sans)
{
	if (!c->n || !m || !m->lire)
		return sans;
	for (int i = 0; i < c->n; i++)
	{
		const uint32_t v = fiche_lire_memoire(m, c->c[i].adresse, c->c[i].taille) & c->c[i].masque;
		const int oui = c->c[i].sorte == 3 ? v >= c->c[i].a && v <= c->c[i].b : c->c[i].sorte == 1 ? v == c->c[i].a
			: v != c->c[i].a;
		if (!oui)
			return 0;
	}
	return 1;
}

/* « 0x42F1D:1 = 1 », suivi peut-être de « si CONDITION [et CONDITION] » */
static int moment(char *v, frontal_moment *m)
{
	int different = 0;
	char *si = strstr(v, " si ");
	memset(&m->si, 0, sizeof(m->si));
	if (si)
	{
		*si = 0;
		if (conditions_et(si + 4, &m->si) != 0)
			return 1;
	}
	return moment_simple(v, &m->adresse, &m->taille, &m->valeur, &different) != 0 || different;
}

int fiche_moment_lire(char *valeur, frontal_moment *m)
{
	m->present = moment(valeur, m) == 0;
	return !m->present;
}

/* Une ligne de [entrainement] ; rend 0, ou 1 si elle est mal formée */
static int entrainement(frontal_fiche *f, const char *cle, char *valeur)
{
	f->entrainement.present = 1;
	if (!strcmp(cle, "apres"))
		return nombre(valeur, &f->entrainement.apres);
	if (!strcmp(cle, "debut_partie") || !strcmp(cle, "en_jeu") || !strcmp(cle, "vies") || !strcmp(cle, "en_vie")
		|| !strcmp(cle, "depart_avec"))
	{
		frontal_moment *m = !strcmp(cle, "debut_partie") ? &f->entrainement.debut_partie
			: !strcmp(cle, "en_jeu") ? &f->entrainement.en_jeu : !strcmp(cle, "vies") ? &f->entrainement.vies
			: !strcmp(cle, "en_vie") ? &f->entrainement.en_vie : &f->entrainement.depart_avec;
		return fiche_moment_lire(valeur, m);
	}
	if (!strcmp(cle, "departs"))
	{
		char *parts[6];
		uint32_t v[6];
		char copie[256];
		copier(copie, sizeof(copie), valeur);
		int n = 0;
		for (char *p = copie; p && n < 6;)
		{
			char *virgule = strchr(p, ',');
			if (virgule)
				*virgule = 0;
			parts[n++] = rogner(p);
			p = virgule ? virgule + 1 : NULL;
		}
		if (n != 6)
			return 1;
		for (int i = 0; i < 6; i++)
			if (nombre(parts[i], &v[i]) != 0)
				return 1;
		f->entrainement.departs.present = 1;
		f->entrainement.departs.table = v[0];
		f->entrainement.departs.entrees = v[1];
		f->entrainement.departs.pas = v[2];
		f->entrainement.departs.distance = v[3];
		f->entrainement.departs.niveau = v[4];
		f->entrainement.departs.cible = v[5];
		return 0;
	}
	if (!strcmp(cle, "avec"))
	{
		char *parts[2] = { "", "" };
		if (morceaux(valeur, parts, 2) != 2 || f->entrainement.n_avec >= FICHE_AVEC || !parts[0][0])
			return 1;
		frontal_avec_fiche *a = &f->entrainement.avec[f->entrainement.n_avec];
		copier(a->cle, sizeof(a->cle), parts[0]);
		if (moment(parts[1], &a->m) != 0)
			return 1;
		a->m.present = 1;
		f->entrainement.n_avec++;
		return 0;
	}
	if (!strcmp(cle, "toujours"))
	{
		if (f->entrainement.n_toujours >= FICHE_TOUJOURS
			|| moment(valeur, &f->entrainement.toujours[f->entrainement.n_toujours]) != 0)
			return 1;
		f->entrainement.toujours[f->entrainement.n_toujours++].present = 1;
		return 0;
	}
	if (!strcmp(cle, "tenir"))
	{
		char *parts[4] = { "", "", "", "" };
		if (morceaux(valeur, parts, 4) < 3 || f->entrainement.n_tenir >= FICHE_TENIR || !parts[0][0])
			return 1;
		frontal_tenir_fiche *t = &f->entrainement.tenir[f->entrainement.n_tenir];
		memset(t, 0, sizeof(*t));
		copier(t->cle, sizeof(t->cle), parts[0]);
		if (moment(parts[1], &t->m) != 0)
			return 1;
		t->m.present = 1;
		copier(t->texte[0], sizeof(t->texte[0]), parts[2]);
		copier(t->texte[1], sizeof(t->texte[1]), parts[3][0] ? parts[3] : parts[2]);
		f->entrainement.n_tenir++;
		return 0;
	}
	if (!strcmp(cle, "choix"))
	{
		char *parts[6] = { "", "", "", "", "", "" };
		if (morceaux(valeur, parts, 6) != 6 || f->entrainement.n_choix >= FICHE_CHOIX)
			return 1;
		frontal_choix_fiche *c = &f->entrainement.choix[f->entrainement.n_choix];
		memset(c, 0, sizeof(*c));
		copier(c->cle, sizeof(c->cle), parts[0]);
		if (!strcmp(parts[1], "en_jeu"))
			c->en_jeu = 1;
		else if (strcmp(parts[1], "partie"))
			return 1;
		if (adresse_taille(parts[2], &c->adresse, &c->taille) != 0)
			return 1;
		copier(c->texte[0], sizeof(c->texte[0]), parts[3]);
		copier(c->texte[1], sizeof(c->texte[1]), parts[4][0] ? parts[4] : parts[3]);
		/* « 0=sans/none, 1, 2 » */
		for (char *p = parts[5]; p && *p && c->n_valeurs < FICHE_VALEURS;)
		{
			char *virgule = strchr(p, ',');
			if (virgule)
				*virgule = 0;
			char *un = rogner(p), *nom = strchr(un, '=');
			if (nom)
				*nom++ = 0;
			if (nombre(rogner(un), &c->valeurs[c->n_valeurs]) != 0)
				return 1;
			if (nom)
			{
				char *barre = strchr(nom, '/');
				if (barre)
					*barre++ = 0;
				copier(c->noms[c->n_valeurs][0], sizeof(c->noms[0][0]), rogner(nom));
				copier(c->noms[c->n_valeurs][1], sizeof(c->noms[0][0]), barre ? rogner(barre) : rogner(nom));
			}
			c->n_valeurs++;
			p = virgule ? virgule + 1 : NULL;
		}
		if (!c->n_valeurs)
			return 1;
		f->entrainement.n_choix++;
		return 0;
	}
	return 0;
}

/* Une ligne de [infos] : « partie = CONDITION », ou « clé = ADRESSE:TAILLE [bcd [x10]]
 * [- N] » ; rend 0, ou 1 si elle est mal formée */
static int infos(frontal_fiche *f, const char *cle, char *valeur)
{
	if (!strcmp(cle, "partie"))
		return condition_lire(valeur, &f->infos.partie);
	if (f->infos.n >= FICHE_INFOS || strlen(cle) >= sizeof(f->infos.valeurs[0].cle))
		return 1;
	frontal_info_fiche *i = &f->infos.valeurs[f->infos.n];
	memset(i, 0, sizeof(*i));
	copier(i->cle, sizeof(i->cle), cle);
	char *moins = strchr(valeur, '-');
	if (moins)
	{
		uint32_t d = 0;
		*moins = 0;
		if (nombre(rogner(moins + 1), &d) != 0)
			return 1;
		i->decalage = (int32_t)d;
	}
	char *v = rogner(valeur);
	char *espace = strchr(v, ' ');
	if (espace)
	{
		*espace = 0;
		char *quoi = rogner(espace + 1), *fois = strchr(quoi, ' ');
		if (fois)
		{
			*fois = 0;
			fois = rogner(fois + 1);
			uint32_t n = 0;
			if (*fois != 'x' || nombre(fois + 1, &n) != 0 || n < 1 || n > 1000)
				return 1;
			i->facteur = (int32_t)n;
		}
		if (strcmp(quoi, "bcd"))
			return 1;
		i->bcd = 1;
	}
	char *deux = strchr(v, ':');
	i->taille = 1;
	if (deux)
	{
		*deux = 0;
		if (nombre(rogner(deux + 1), &i->taille) != 0 || i->taille < 1 || i->taille > 4)
			return 1;
	}
	if (nombre(rogner(v), &i->adresse) != 0)
		return 1;
	f->infos.n++;
	return 0;
}

/* Une ligne de [equiper] : « si = CONDITION », « clé = ADRESSE:TAILLE = V », « >= V » ou « | v1, v2, ... » ; rend 0,
 * ou 1 si elle est mal formée */
static int equiper(frontal_fiche *f, const char *cle, char *valeur)
{
	if (!strcmp(cle, "si"))
		return condition_lire(valeur, &f->equiper.si);
	/* « vitesse_suivante » est à part : l'équipement ne la touche pas */
	const int vitesse = !strcmp(cle, "vitesse_suivante");
	if ((!vitesse && f->equiper.n >= FICHE_EQUIPER) || strlen(cle) >= sizeof(f->equiper.ecritures[0].cle))
		return 1;
	frontal_equiper_fiche *e = vitesse ? &f->equiper.vitesse : &f->equiper.ecritures[f->equiper.n];
	memset(e, 0, sizeof(*e));
	copier(e->cle, sizeof(e->cle), cle);
	char *barre = strchr(valeur, '|'), *plus = strstr(valeur, ">="), *egal = strchr(valeur, '=');
	char *bits = strstr(valeur, "|=");
	if (bits)
		barre = NULL;
	char *suite;
	if (barre)
	{
		*barre = 0;
		e->sorte = 3;
		suite = barre + 1;
		for (char *p = suite; p && *p && e->n < FICHE_VALEURS;)
		{
			char *virgule = strchr(p, ',');
			if (virgule)
				*virgule = 0;
			if (nombre(rogner(p), &e->valeurs[e->n]) != 0)
				return 1;
			e->n++;
			p = virgule ? virgule + 1 : NULL;
		}
		if (!e->n)
			return 1;
	}
	else if (plus || egal)
	{
		char *op = plus ? plus : bits ? bits : egal;
		e->sorte = plus ? 2 : bits ? 4 : 1;
		*op = 0;
		e->n = 1;
		if (nombre(rogner(op + (plus || bits ? 2 : 1)), &e->valeurs[0]) != 0)
			return 1;
	}
	else
		return 1;
	if (adresse_taille(valeur, &e->adresse, &e->taille) != 0 || (vitesse && e->sorte != 3))
		return 1;
	f->equiper.n += !vitesse;
	return 0;
}

int fiche_lire(frontal_fiche *f, const char *texte, char *erreur, size_t taille)
{
	char ligne[512], section[32] = "";
	int numero = 0;
	memset(f, 0, sizeof(*f));
	while (*texte)
	{
		size_t n = strcspn(texte, "\n");
		if (n >= sizeof(ligne))
			n = sizeof(ligne) - 1;
		memcpy(ligne, texte, n);
		ligne[n] = 0;
		texte += strcspn(texte, "\n");
		if (*texte)
			texte++;
		numero++;
		/* commentaire : « # » en début de ligne ou après une espace */
		for (char *p = ligne; *p; p++)
			if (*p == '#' && (p == ligne || isspace((unsigned char)p[-1])))
			{
				*p = 0;
				break;
			}
		char *l = rogner(ligne);
		if (!*l)
			continue;
		if (*l == '[')
		{
			char *fin = strchr(l, ']');
			if (!fin)
			{
				snprintf(erreur, taille, "fiche, ligne %d : section mal fermée", numero);
				return 1;
			}
			*fin = 0;
			copier(section, sizeof(section), l + 1);
			continue;
		}
		char *egal = strchr(l, '=');
		if (!egal)
		{
			snprintf(erreur, taille, "fiche, ligne %d : « = » manquant", numero);
			return 1;
		}
		*egal = 0;
		char *cle = rogner(l), *valeur = rogner(egal + 1);
		if (!strcmp(section, "jeu"))
		{
			if (!strcmp(cle, "nom")) copier(f->nom, sizeof(f->nom), valeur);
			else if (!strcmp(cle, "annee")) copier(f->annee, sizeof(f->annee), valeur);
			else if (!strcmp(cle, "editeur")) copier(f->editeur, sizeof(f->editeur), valeur);
		}
		else if (!strcmp(section, "boutons") && !strncmp(cle, "bouton", 6) && cle[6] >= '1'
			&& cle[6] < '1' + FICHE_BOUTONS && !cle[7])
		{
			const int b = cle[6] - '1';
			char *parts[3] = { "", "", "" };
			if (morceaux(valeur, parts, 3) < 2)
			{
				snprintf(erreur, taille, "fiche, ligne %d : « clé | texte français | texte anglais » attendu", numero);
				return 1;
			}
			copier(f->boutons[b].cle, sizeof(f->boutons[b].cle), parts[0]);
			copier(f->boutons[b].texte[0], sizeof(f->boutons[b].texte[0]), parts[1]);
			copier(f->boutons[b].texte[1], sizeof(f->boutons[b].texte[1]), parts[2][0] ? parts[2] : parts[1]);
			if (b + 1 > f->n_boutons)
				f->n_boutons = b + 1;
		}
		else if (!strcmp(section, "boutons") && (!strcmp(cle, "pause_depart") || !strcmp(cle, "pause_depart2")))
		{
			if (condition_lire(valeur, cle[12] ? &f->pause_depart2 : &f->pause_depart) != 0)
			{
				snprintf(erreur, taille, "fiche, ligne %d : « %s » mal formé (voir fiche.h)", numero, cle);
				return 1;
			}
		}
		else if (!strcmp(section, "lieu"))
		{
			int mauvais = 0;
			if (!strcmp(cle, "niveau"))
			{
				/* « 0xE38BE:1 - 0x30 » : un décalage retiré du niveau lu ; « + 1 » : ajouté (un niveau compté de 0) */
				char *moins = strchr(valeur, '-'), *plus = strchr(valeur, '+');
				if (!moins)
					moins = plus;
				uint32_t d = 0;
				if (moins)
				{
					*moins = 0;
					mauvais = nombre(rogner(moins + 1), &d);
				}
				f->lieu.decalage = plus ? -(int32_t)d : (int32_t)d;
				mauvais = mauvais || adresse_taille(rogner(valeur), &f->lieu.niveau, &f->lieu.taille_niveau);
			}
			else if (!strcmp(cle, "tour"))
				mauvais = adresse_taille(valeur, &f->lieu.tour, &f->lieu.taille_tour);
			else if (!strcmp(cle, "niveaux_par_tour"))
				mauvais = nombre(valeur, &f->lieu.par_tour);
			else if (!strcmp(cle, "seuils"))
			{
				f->lieu.n_seuils = 0;
				for (char *v = valeur; v && !mauvais;)
				{
					char *virgule = strchr(v, ',');
					uint32_t s = 0;
					if (virgule)
						*virgule++ = 0;
					mauvais = f->lieu.n_seuils == FICHE_SEUILS || nombre(rogner(v), &s) != 0
						|| (f->lieu.n_seuils && s <= f->lieu.seuils[f->lieu.n_seuils - 1]);
					if (!mauvais)
						f->lieu.seuils[f->lieu.n_seuils++] = s;
					v = virgule;
				}
			}
			if (mauvais)
			{
				snprintf(erreur, taille, "fiche, ligne %d : « %s » mal formé (voir fiche.h)", numero, cle);
				return 1;
			}
			f->lieu.present = f->lieu.taille_niveau > 0;
		}
		else if (!strcmp(section, "temps") && !strcmp(cle, "facteur_sans_ralentissements"))
		{
			if (nombre(valeur, &f->temps.facteur) != 0 || f->temps.facteur < 1 || f->temps.facteur > 8)
			{
				snprintf(erreur, taille, "fiche, ligne %d : « %s » mal formé (voir fiche.h)", numero, cle);
				return 1;
			}
		}
		else if (!strcmp(section, "equiper"))
		{
			if (equiper(f, cle, valeur) != 0)
			{
				snprintf(erreur, taille, "fiche, ligne %d : « %s » mal formé (voir fiche.h)", numero, cle);
				return 1;
			}
		}
		else if (!strcmp(section, "infos"))
		{
			if (infos(f, cle, valeur) != 0)
			{
				snprintf(erreur, taille, "fiche, ligne %d : « %s » mal formé (voir fiche.h)", numero, cle);
				return 1;
			}
		}
		else if (!strcmp(section, "entrainement"))
		{
			if (entrainement(f, cle, valeur) != 0)
			{
				snprintf(erreur, taille, "fiche, ligne %d : « %s » mal formé (voir fiche.h)", numero, cle);
				return 1;
			}
		}
		else if (!strcmp(section, "scores"))
		{
			uint32_t v = 0;
			if (!strcmp(cle, "debut") || !strcmp(cle, "taille") || !strcmp(cle, "trame"))
			{
				if (nombre(valeur, &v) != 0)
				{
					snprintf(erreur, taille, "fiche, ligne %d : nombre attendu pour « %s »", numero, cle);
					return 1;
				}
				if (!strcmp(cle, "debut")) f->scores.debut = v;
				else if (!strcmp(cle, "taille")) f->scores.taille = v;
				else f->scores.trame = v;
				f->scores.present = f->scores.taille > 0 && f->scores.trame > 0;
			}
			else if (!strcmp(cle, "meilleur"))
			{
				char *virgule = strchr(valeur, ',');
				if (virgule)
					*virgule = 0;
				if (!virgule || nombre(rogner(valeur), &f->scores.meilleur) != 0
					|| nombre(rogner(virgule + 1), &f->scores.taille_meilleur) != 0)
				{
					snprintf(erreur, taille, "fiche, ligne %d : « %s » mal formé (voir fiche.h)", numero, cle);
					return 1;
				}
			}
		}
	}
	for (int b = 0; b < f->n_boutons; b++)
		if (!f->boutons[b].cle[0])
		{
			snprintf(erreur, taille, "fiche : bouton%d manquant", b + 1);
			return 1;
		}
	if (!f->nom[0])
	{
		snprintf(erreur, taille, "fiche : [jeu] nom manquant");
		return 1;
	}
	return 0;
}
