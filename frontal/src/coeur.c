/*
 * frontal : le coeur (voir coeur.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/coeur.h"

#include "frontal/coroutine.h"
#include "frontal/textes.h"

#include <stdio.h>
#include <string.h>

/* La pile de la borne. Une interruption est un appel C imbriqué : 4 Mio laissent une marge très large (la pile en
 * usage mesurée au VBLANK sur R-Type est de quelques Kio, voir l'étude de la sauvegarde). */
#define TAILLE_PILE (4u << 20)

static const frontal_machine *machine;
static coroutine *borne;
static uint32_t numero_vblank;
static int arret_demande, code_fin, finie;
static int reprise_demandee, au_point_de_reprise;

static void corps(void *argument)
{
	(void)argument;
	code_fin = machine->executer(machine->contexte);
	finie = 1;
}

static void corps_reprise(void *argument)
{
	(void)argument;
	code_fin = machine->reprendre(machine->contexte);
	finie = 1;
}

int frontal_machine_point_de_reprise(void)
{
	if (arret_demande)
		return 0;
	if (!reprise_demandee)
		return 1;
	reprise_demandee = 0;
	machine->reprise_demander(machine->contexte, 0);
	au_point_de_reprise = 1;
	coroutine_ceder();
	return !arret_demande;
}

int frontal_coeur_demander_reprise(void)
{
	if (!borne || finie || !machine->reprise_demander)
		return 0;
	reprise_demandee = 1;
	machine->reprise_demander(machine->contexte, 1);
	return 1;
}

int frontal_coeur_au_point_de_reprise(void)
{
	return au_point_de_reprise;
}

int frontal_machine_fin_trame(uint32_t numero)
{
	numero_vblank = numero;
	if (arret_demande)
		return 0;
	coroutine_ceder();
	return !arret_demande;
}

int frontal_coeur_ouvrir(const frontal_machine *m, uint32_t dsw)
{
	frontal_coeur_fermer();
	machine = m;
	arret_demande = 0;
	code_fin = 0;
	finie = 0;
	numero_vblank = 0;
	reprise_demandee = au_point_de_reprise = 0;
	machine->reinitialiser(machine->contexte, dsw);
	borne = coroutine_creer(corps, NULL, TAILLE_PILE);
	return borne ? 0 : -1;
}

int frontal_coeur_ouvrir_reprise(const frontal_machine *m, uint32_t dsw, const uint8_t *bloc, size_t taille,
	char *erreur, size_t taille_erreur)
{
	if (!m->reprendre || !m->disque_lire)
	{
		snprintf(erreur, taille_erreur, TX("cette borne ne sait pas reprendre un état sur disque", "this machine can't load a saved state"));
		return -1;
	}
	frontal_coeur_fermer();
	machine = m;
	arret_demande = code_fin = finie = 0;
	reprise_demandee = au_point_de_reprise = 0;
	machine->reinitialiser(machine->contexte, dsw);
	if (machine->disque_lire(machine->contexte, bloc, taille, erreur, taille_erreur) != 0)
		return -1;
	borne = coroutine_creer(corps_reprise, NULL, TAILLE_PILE);
	if (!borne)
	{
		snprintf(erreur, taille_erreur, TX("impossible de créer la pile de la borne", "out of memory (machine stack)"));
		return -1;
	}
	return 0;
}

uint32_t frontal_coeur_trame(int *code)
{
	au_point_de_reprise = 0;
	if (!borne || finie || !coroutine_reprendre(borne) || finie)
	{
		if (code)
			*code = code_fin;
		return 0;
	}
	if (code)
		*code = 0;
	return numero_vblank;
}

void frontal_coeur_fermer(void)
{
	if (!borne)
		return;
	if (!finie)
	{
		/* la borne attend au VBLANK : l'écoute rend 0, la carte s'arrête et executer rend la main */
		arret_demande = 1;
		while (coroutine_reprendre(borne))
			continue;
	}
	coroutine_detruire(borne);
	borne = NULL;
}

uint32_t frontal_coeur_numero(void)
{
	return numero_vblank;
}

/* ---- l'état en mémoire ---- */

typedef struct entete_etat {
	uint64_t taille_machine;
	uint64_t pile_debut;             /* adresse */
	uint64_t pile_taille;
	uint64_t contexte_taille;
	uint32_t numero;
} entete_etat;

size_t frontal_coeur_etat_taille(void)
{
	void *pile, *contexte;
	size_t taille_pile, taille_contexte;
	if (!borne || finie || !machine->etat_taille)
		return 0;
	coroutine_pile_en_usage(borne, &pile, &taille_pile);
	coroutine_contexte(borne, &contexte, &taille_contexte);
	if (!pile || !contexte)
		return 0;
	return sizeof(entete_etat) + machine->etat_taille(machine->contexte) + taille_pile + taille_contexte;
}

int frontal_coeur_etat_sauver(void *tampon, size_t taille)
{
	void *pile, *contexte;
	size_t taille_pile, taille_contexte;
	entete_etat e;
	if (frontal_coeur_etat_taille() == 0 || taille < frontal_coeur_etat_taille())
		return -1;
	coroutine_pile_en_usage(borne, &pile, &taille_pile);
	coroutine_contexte(borne, &contexte, &taille_contexte);
	e.taille_machine = machine->etat_taille(machine->contexte);
	e.pile_debut = (uint64_t)(uintptr_t)pile;
	e.pile_taille = taille_pile;
	e.contexte_taille = taille_contexte;
	e.numero = numero_vblank;
	char *p = (char *)tampon;
	memcpy(p, &e, sizeof(e));
	p += sizeof(e);
	machine->etat_sauver(machine->contexte, p);
	p += e.taille_machine;
	memcpy(p, pile, taille_pile);
	p += taille_pile;
	memcpy(p, contexte, taille_contexte);
	return 0;
}

int frontal_coeur_etat_restaurer(const void *tampon, size_t taille)
{
	void *pile, *contexte;
	size_t taille_pile, taille_contexte;
	entete_etat e;
	const char *p = (const char *)tampon;
	if (!borne || finie || taille < sizeof(e))
		return -1;
	memcpy(&e, p, sizeof(e));
	p += sizeof(e);
	coroutine_pile_en_usage(borne, &pile, &taille_pile);
	coroutine_contexte(borne, &contexte, &taille_contexte);
	if (!contexte || e.contexte_taille != taille_contexte || taille < sizeof(e) + e.taille_machine + e.pile_taille
		+ e.contexte_taille)
		return -1;
	machine->etat_restaurer(machine->contexte, p);
	p += e.taille_machine;
	/* la pile revient à la même adresse : ses pointeurs restent justes dans ce processus */
	memcpy((void *)(uintptr_t)e.pile_debut, p, (size_t)e.pile_taille);
	p += e.pile_taille;
	memcpy(contexte, p, taille_contexte);
	numero_vblank = e.numero;
	return 0;
}

/* ---- la seule part de la coroutine ---- */

typedef struct entete_pile {
	uint64_t pile_debut, pile_taille, contexte_taille;
	uint32_t numero, reserve;
} entete_pile;

int frontal_coeur_pile_sauver(void *tampon)
{
	void *pile, *contexte;
	size_t taille_pile, taille_contexte;
	entete_pile e;
	if (!borne || finie)
		return -1;
	coroutine_pile_en_usage(borne, &pile, &taille_pile);
	coroutine_contexte(borne, &contexte, &taille_contexte);
	if (!pile || !contexte || sizeof(e) + taille_pile + taille_contexte > FRONTAL_PILE_ETAT)
		return -1;
	memset(&e, 0, sizeof(e));
	e.pile_debut = (uint64_t)(uintptr_t)pile;
	e.pile_taille = taille_pile;
	e.contexte_taille = taille_contexte;
	e.numero = numero_vblank;
	char *p = (char *)tampon;
	memcpy(p, &e, sizeof(e));
	memcpy(p + sizeof(e), contexte, taille_contexte);
	memcpy(p + sizeof(e) + taille_contexte, pile, taille_pile);
	/* le reste à zéro : deux blocs pris à deux trames ne diffèrent que par ce qui a changé */
	memset(p + sizeof(e) + taille_contexte + taille_pile, 0,
		FRONTAL_PILE_ETAT - sizeof(e) - taille_contexte - taille_pile);
	return 0;
}

int frontal_coeur_pile_restaurer(const void *tampon)
{
	void *pile, *contexte;
	size_t taille_pile, taille_contexte;
	entete_pile e;
	const char *p = (const char *)tampon;
	if (!borne || finie)
		return -1;
	memcpy(&e, p, sizeof(e));
	coroutine_pile_en_usage(borne, &pile, &taille_pile);
	coroutine_contexte(borne, &contexte, &taille_contexte);
	if (!contexte || e.contexte_taille != taille_contexte
		|| sizeof(e) + e.contexte_taille + e.pile_taille > FRONTAL_PILE_ETAT)
		return -1;
	memcpy(contexte, p + sizeof(e), taille_contexte);
	/* la pile revient à la même adresse : ses pointeurs restent justes dans ce processus */
	memcpy((void *)(uintptr_t)e.pile_debut, p + sizeof(e) + taille_contexte, (size_t)e.pile_taille);
	numero_vblank = e.numero;
	return 0;
}
