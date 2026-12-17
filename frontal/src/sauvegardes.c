/*
 * frontal : les sauvegardes sur disque (voir sauvegardes.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/sauvegardes.h"

#include "frontal/infos.h"

#include "frontal/textes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

static void sauvegardes_oublier(void);

static const frontal_machine *machine;
static const frontal_fiche *fiche;
static char dossier[1024];

/* ce qui a été relu de chaque emplacement */
static struct {
	int lu, present;
	int64_t date_fichier;
	frontal_etat_entete entete;
	uint16_t vignette[ETAT_VIGNETTE_MAX];
} relus[SAUVEGARDES_FICHIERS];

void sauvegardes_brancher(const frontal_machine *m, const frontal_fiche *f, const char *dossier_donnees)
{
	machine = m;
	fiche = f;
	/* les infos de la partie (le lieu qui nomme les états) se branchent avec les sauvegardes */
	infos_brancher(m, f);
#ifdef _WIN32
	snprintf(dossier, sizeof(dossier), "%s\\etats", dossier_donnees);
#else
	snprintf(dossier, sizeof(dossier), "%s/etats", dossier_donnees);
#endif
	sauvegardes_oublier();
}

static void sauvegardes_chemin(int n, char *chemin, size_t taille)
{
#ifdef _WIN32
	const char separateur = '\\';
#else
	const char separateur = '/';
#endif
	if (n == SAUVEGARDE_CONTINUER)
		snprintf(chemin, taille, "%s%ccontinuer.etat", dossier, separateur);
	else if (n == SAUVEGARDE_RAPIDE)
		snprintf(chemin, taille, "%s%crapide.etat", dossier, separateur);
	else
		snprintf(chemin, taille, "%s%cemplacement-%d.etat", dossier, separateur, n);
}

static void sauvegardes_oublier(void)
{
	for (int i = 0; i < SAUVEGARDES_FICHIERS; i++)
		relus[i].lu = 0;
}

static int64_t date_du_fichier(const char *chemin)
{
	struct stat s;
	return stat(chemin, &s) == 0 ? (int64_t)s.st_mtime : -1;
}

static void relire(int n)
{
	char chemin[1100], erreur[256];
	if (n < 0 || n >= SAUVEGARDES_FICHIERS)
		return;
	sauvegardes_chemin(n, chemin, sizeof(chemin));
	const int64_t d = date_du_fichier(chemin);
	if (relus[n].lu && relus[n].date_fichier == d)
		return;
	relus[n].lu = 1;
	relus[n].date_fichier = d;
	relus[n].present = d >= 0 && etat_fichier_entete(chemin, &relus[n].entete, relus[n].vignette, erreur,
		sizeof(erreur)) == 0 && !strcmp(relus[n].entete.jeu, machine->cle);
}

const frontal_etat_entete *sauvegardes_entete(int n)
{
	relire(n);
	return n >= 0 && n < SAUVEGARDES_FICHIERS && relus[n].present ? &relus[n].entete : NULL;
}

const uint16_t *sauvegardes_vignette(int n)
{
	return sauvegardes_entete(n) ? relus[n].vignette : NULL;
}

int sauvegardes_lieu(char *texte, size_t taille)
{
	texte[0] = 0;
	if (!fiche || !fiche->lieu.present || !machine->lire)
		return 1;
	/* le niveau et le tour d'une partie en cours (infos.c : le décalage, les tours, et hors de la démo si la fiche a
	 * une ligne « partie » dans [infos]) */
	uint32_t niveau, tour;
	if (!infos_lieu(&niveau, &tour))
		return 0;
	if (tour)
		snprintf(texte, taille, T(T_LIEU_TOUR), (int)niveau, (int)tour + 1);
	else
		snprintf(texte, taille, T(T_NIVEAU_N), (int)niveau);
	return 1;
}

void sauvegardes_date(int64_t date, char *texte, size_t taille)
{
	const time_t t = (time_t)date;
	const struct tm *l = localtime(&t);
	if (!l)
	{
		snprintf(texte, taille, "?");
		return;
	}
	if (textes_langue_courante())
		snprintf(texte, taille, "%04d-%02d-%02d %02d:%02d", l->tm_year + 1900, l->tm_mon + 1, l->tm_mday, l->tm_hour,
			l->tm_min);
	else
		snprintf(texte, taille, "%02d/%02d/%04d %02d:%02d", l->tm_mday, l->tm_mon + 1, l->tm_year + 1900, l->tm_hour,
			l->tm_min);
}

int sauvegardes_ecrire(int n, const uint32_t *image, uint32_t trame, const char *marque, char *erreur,
	size_t taille_erreur)
{
	char chemin[1100];
	frontal_sections s;
	frontal_etat_entete e;
	size_t taille = 0;
	if (!machine->disque_ecrire)
	{
		snprintf(erreur, taille_erreur, TX("cette borne ne sait pas écrire son état", "this machine can't save its state"));
		return -1;
	}
	sections_ouvrir(&s);
	machine->disque_ecrire(machine->contexte, &s);
	uint8_t *bloc = sections_prendre(&s, &taille);
	if (!bloc)
	{
		snprintf(erreur, taille_erreur, TX("plus de mémoire", "out of memory"));
		return -1;
	}
	memset(&e, 0, sizeof(e));
	snprintf(e.jeu, sizeof(e.jeu), "%s", machine->cle);
	e.version_machine = machine->version_disque;
	e.date = (int64_t)time(NULL);
	e.trame = trame;
	/* le lieu en français : la langue du menu peut changer d'ici la relecture, le nom se refait alors depuis la fiche */
	sauvegardes_lieu(e.lieu, sizeof(e.lieu));
	snprintf(e.marque, sizeof(e.marque), "%s", marque ? marque : "");
	sauvegardes_chemin(n, chemin, sizeof(chemin));
	const int code = etat_fichier_ecrire(chemin, &e, image, machine->largeur, machine->hauteur, bloc, taille, erreur,
		taille_erreur);
	free(bloc);
	sauvegardes_oublier();
	return code;
}

uint8_t *sauvegardes_lire(int n, frontal_etat_entete *e, size_t *taille, char *erreur, size_t taille_erreur)
{
	char chemin[1100];
	sauvegardes_chemin(n, chemin, sizeof(chemin));
	uint8_t *bloc = etat_fichier_lire(chemin, machine->cle, e, taille, erreur, taille_erreur);
	if (bloc && e->version_machine != machine->version_disque)
	{
		snprintf(erreur, taille_erreur, TX("état d'une autre version du jeu (format %u, celui-ci %u)", "saved state of another version of the game (format %u, this one %u)"),
			(unsigned)e->version_machine, (unsigned)machine->version_disque);
		free(bloc);
		return NULL;
	}
	return bloc;
}

int sauvegardes_effacer(int n)
{
	char chemin[1100];
	sauvegardes_chemin(n, chemin, sizeof(chemin));
	sauvegardes_oublier();
	return remove(chemin);
}
