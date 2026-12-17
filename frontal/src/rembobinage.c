/*
 * frontal : le rembobinage (voir rembobinage.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/rembobinage.h"

#include "frontal/coeur.h"
#include "frontal/etat.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct difference {
	size_t debut, taille;               /* dans l'anneau des octets */
} difference;

static struct {
	const frontal_machine *machine;
	int ouvert, en_cours;
	/* l'état courant (la trame la plus récente retenue) et un état de travail, de même taille : la pile de la
	 * coroutine (FRONTAL_PILE_ETAT octets), puis les sections de la machine, complétées jusqu'à un multiple de 8 */
	uint8_t *courant, *travail;
	size_t taille, taille_sections;
	int a_un_etat;
	frontal_sections sections;
	/* les différences, de la plus ancienne à la plus récente : un anneau d'entrées, et un anneau d'octets */
	difference *diffs;
	uint32_t capacite_trames, premiere, n;
	uint8_t *octets;
	size_t capacite_octets, ecrits, utilises;
	uint8_t *code;                      /* la différence de la trame en cours d'écriture */
} r;

/* ---- le codage : OU exclusif par mots de 8 octets, suites de zéros comptées ---- */

/* « zéros, mots » sur 4 octets chacun, puis les mots ; rend la taille écrite */
static size_t coder(const uint8_t *avant, const uint8_t *apres, size_t taille, uint8_t *sortie)
{
	const size_t mots = taille / 8;
	size_t i = 0, n = 0;
	while (i < mots)
	{
		uint32_t zeros = 0, ecrits = 0;
		uint64_t a, b;
		for (; i < mots; i++, zeros++)
		{
			memcpy(&a, avant + 8 * i, 8);
			memcpy(&b, apres + 8 * i, 8);
			if (a != b)
				break;
		}
		const size_t entete = n;
		n += 8;
		for (; i < mots; i++, ecrits++)
		{
			memcpy(&a, avant + 8 * i, 8);
			memcpy(&b, apres + 8 * i, 8);
			if (a == b)
				break;
			a ^= b;
			memcpy(sortie + n, &a, 8);
			n += 8;
		}
		memcpy(sortie + entete, &zeros, 4);
		memcpy(sortie + entete + 4, &ecrits, 4);
	}
	return n;
}

/* Applique une différence à un état (dans les deux sens : le OU exclusif est son propre inverse) */
static void appliquer(uint8_t *etat, const uint8_t *code, size_t taille_code)
{
	size_t i = 0, n = 0;
	while (n + 8 <= taille_code)
	{
		uint32_t zeros, ecrits;
		memcpy(&zeros, code + n, 4);
		memcpy(&ecrits, code + n + 4, 4);
		n += 8;
		i += zeros;
		for (uint32_t k = 0; k < ecrits; k++, i++, n += 8)
		{
			uint64_t a, d;
			memcpy(&a, etat + 8 * i, 8);
			memcpy(&d, code + n, 8);
			a ^= d;
			memcpy(etat + 8 * i, &a, 8);
		}
	}
}

/* ---- l'historique ---- */

int rembobinage_ouvrir(const frontal_machine *m, uint32_t trames, size_t octets)
{
	rembobinage_fermer();
	if (!m->disque_ecrire || !m->disque_lire || !trames || octets < (1u << 20))
		return -1;
	r.machine = m;
	r.capacite_trames = trames;
	r.capacite_octets = octets;
	r.diffs = (difference *)calloc(trames, sizeof(difference));
	r.octets = (uint8_t *)malloc(octets);
	sections_ouvrir(&r.sections);
	r.sections.leger = 1;
	if (!r.diffs || !r.octets)
	{
		rembobinage_fermer();
		return -1;
	}
	r.ouvert = 1;
	return 0;
}

void rembobinage_fermer(void)
{
	free(r.courant);
	free(r.travail);
	free(r.code);
	free(r.diffs);
	free(r.octets);
	sections_liberer(&r.sections);
	memset(&r, 0, sizeof(r));
}

void rembobinage_oublier(void)
{
	r.a_un_etat = 0;
	r.premiere = r.n = 0;
	r.ecrits = r.utilises = 0;
}

static void oublier_la_plus_ancienne(void)
{
	r.utilises -= r.diffs[r.premiere].taille;
	r.premiere = (r.premiere + 1) % r.capacite_trames;
	r.n--;
}

static int remettre(const uint8_t *tampon)
{
	char erreur[256];
	if (r.machine->disque_lire(r.machine->contexte, tampon + FRONTAL_PILE_ETAT, r.taille_sections, erreur,
		sizeof(erreur)) != 0)
	{
		fprintf(stderr, "rembobinage : état refusé : %s\n", erreur);
		return -1;
	}
	return frontal_coeur_pile_restaurer(tampon);
}

void rembobinage_retenir(void)
{
	if (!r.ouvert)
		return;
	/* les sections de la machine ; leur taille ne change pas d'une trame à l'autre (si elle change, l'historique
	 * repart de zéro) */
	sections_vider(&r.sections);
	r.sections.leger = 1;
	r.machine->disque_ecrire(r.machine->contexte, &r.sections);
	if (r.sections.erreur)
		return;
	const size_t taille = FRONTAL_PILE_ETAT + (r.sections.taille + 7) / 8 * 8;
	if (taille != r.taille)
	{
		free(r.courant);
		free(r.travail);
		free(r.code);
		r.taille = taille;
		r.taille_sections = r.sections.taille;
		r.courant = (uint8_t *)malloc(taille);
		r.travail = (uint8_t *)malloc(taille);
		r.code = (uint8_t *)malloc(2 * taille + 64);     /* au pire : un en-tête de 8 octets par mot de 8 octets */
		rembobinage_oublier();
		if (!r.courant || !r.travail || !r.code)
		{
			fprintf(stderr, "rembobinage : plus de mémoire\n");
			rembobinage_fermer();
			return;
		}
	}
	if (frontal_coeur_pile_sauver(r.travail) != 0)
	{
		rembobinage_oublier();
		return;
	}
	memcpy(r.travail + FRONTAL_PILE_ETAT, r.sections.octets, r.sections.taille);
	memset(r.travail + FRONTAL_PILE_ETAT + r.sections.taille, 0, r.taille - FRONTAL_PILE_ETAT - r.sections.taille);
	if (!r.a_un_etat)
	{
		memcpy(r.courant, r.travail, r.taille);
		r.a_un_etat = 1;
		return;
	}
	const size_t n = coder(r.courant, r.travail, r.taille, r.code);
	if (n > r.capacite_octets)
	{
		rembobinage_oublier();
		return;
	}
	/* sa place dans l'anneau des octets : à la suite, ou au début s'il n'y a plus la place au bout ; les plus anciennes
	 * qui la recouvrent partent */
	size_t debut = r.ecrits;
	if (debut + n > r.capacite_octets)
		debut = 0;
	while (r.n > 0)
	{
		const difference *d = &r.diffs[r.premiere];
		const int recouvre = d->debut < debut + n && debut < d->debut + d->taille;
		if (!recouvre && r.n < r.capacite_trames)
			break;
		oublier_la_plus_ancienne();
	}
	memcpy(r.octets + debut, r.code, n);
	difference *d = &r.diffs[(r.premiere + r.n) % r.capacite_trames];
	d->debut = debut;
	d->taille = n;
	r.n++;
	r.ecrits = debut + n;
	r.utilises += n;
	/* l'état courant devient celui-ci */
	uint8_t *t = r.courant;
	r.courant = r.travail;
	r.travail = t;
}

int rembobinage_reculer(int (*rejouer)(void))
{
	if (!r.ouvert || !r.a_un_etat || r.n == 0)
		return -1;
	/* la dernière différence ramène l'état courant à la trame d'avant */
	const difference *d = &r.diffs[(r.premiere + r.n - 1) % r.capacite_trames];
	appliquer(r.courant, r.octets + d->debut, d->taille);
	r.utilises -= d->taille;
	r.ecrits = d->debut;
	r.n--;
	if (rejouer && r.n > 0)
	{
		/* l'image de cette trame : l'état d'avant-avant, puis une trame jouée */
		const difference *e = &r.diffs[(r.premiere + r.n - 1) % r.capacite_trames];
		memcpy(r.travail, r.courant, r.taille);
		appliquer(r.travail, r.octets + e->debut, e->taille);
		if (remettre(r.travail) == 0)
		{
			r.en_cours = 1;
			rejouer();
			r.en_cours = 0;
		}
	}
	return remettre(r.courant);
}

int rembobinage_en_cours(void)
{
	return r.en_cours;
}

uint32_t rembobinage_trames(void)
{
	return r.n;
}

size_t rembobinage_octets(void)
{
	return r.utilises;
}

size_t rembobinage_taille_etat(void)
{
	return r.taille;
}
