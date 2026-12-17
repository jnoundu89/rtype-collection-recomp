/*
 * frontal : la cadence de l'écran choisie par le jeu (voir cadence.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include "frontal/cadence.h"

#include <stddef.h>
#include <stdint.h>

#define MARGE 0.02
#define BALAYAGES_MAX 8

int cadence_balayages(double ecran, double jeu)
{
	if (ecran <= 0 || jeu <= 0)
		return 0;
	const int n = (int)(ecran / jeu + 0.5);
	if (n < 1 || n > BALAYAGES_MAX)
		return 0;
	const double ecart = ecran / n - jeu;
	return (ecart < 0 ? -ecart : ecart) <= MARGE * jeu ? n : 0;
}

int cadence_meilleure(const int *frequences, int n, double jeu)
{
	int meilleure = 0;
	for (int i = 0; i < n; i++)
		if (frequences[i] > meilleure && cadence_balayages(frequences[i], jeu))
			meilleure = frequences[i];
	return meilleure;
}

#ifdef _WIN32

int cadence_gamescope_ouvrir(void) { return 0; }
int cadence_gamescope_demander(double jeu) { (void)jeu; return 0; }
int cadence_gamescope_relever(void) { return 0; }
void cadence_gamescope_fermer(void) { }

#else

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <unistd.h>

/* Les objets de la conversation : 1 est toujours le wl_display ; les suivants sont numérotés par le client */
enum { AFFICHAGE = 1, REGISTRE = 2, SYNCHRO_1 = 3, CONTROLE = 4, SYNCHRO_2 = 5 };
/* Les codes d'opération, dans l'ordre du protocole */
enum { AFFICHAGE_SYNC = 0, AFFICHAGE_REGISTRE = 1, AFFICHAGE_ERREUR = 0, REGISTRE_BIND = 0, REGISTRE_GLOBAL = 0,
	CONTROLE_FREQUENCE = 1, CONTROLE_CAPACITE = 0, CONTROLE_ECRAN = 1 };
#define ECRAN_INTERNE 1u
#define CHANGER_FREQUENCE 2u
#define SANS_PLAFOND 4u                     /* seulement la fréquence : pas de plafond d'images par seconde */
#define CAPACITE_SANS_PLAFOND 4u
#define FREQUENCES_MAX 64

static int prise = -1, tuyau = -1;
static pid_t gardien = -1;
static uint8_t recu[65536];
static size_t n_recu;
static int synchros, sans_plafond, ecran_change;
static uint32_t nom_controle, version_controle;
static int frequences[FREQUENCES_MAX], n_frequences;

static void fermer_prise(void)
{
	if (prise >= 0)
		close(prise);
	prise = -1;
}

/* Un message : l'objet, (taille << 16 | opération), les arguments */
static int envoyer(uint32_t objet, uint32_t operation, const uint32_t *arguments, size_t n)
{
	uint32_t m[32];
	if (prise < 0 || n + 2 > sizeof(m) / sizeof(m[0]))
		return -1;
	m[0] = objet;
	m[1] = (uint32_t)((n + 2) * 4) << 16 | operation;
	memcpy(m + 2, arguments, n * 4);
	const size_t taille = (n + 2) * 4;
	return send(prise, m, taille, MSG_NOSIGNAL) == (ssize_t)taille ? 0 : -1;
}

static int demander(uint32_t images)
{
	/* pour les deux sortes d'écran, celui du Deck et un écran branché : chacun garde sa propre valeur */
	const uint32_t interne[2] = { images, ECRAN_INTERNE | CHANGER_FREQUENCE | SANS_PLAFOND };
	const uint32_t externe[2] = { images, CHANGER_FREQUENCE | SANS_PLAFOND };
	return envoyer(CONTROLE, CONTROLE_FREQUENCE, interne, 2) | envoyer(CONTROLE, CONTROLE_FREQUENCE, externe, 2);
}

/* Passe une chaîne ou un tableau (sa longueur, puis ses octets complétés à 4) ; rend ses octets, ou NULL s'il dépasse */
static const uint8_t *bloc(const uint8_t **p, const uint8_t *fin, uint32_t *longueur)
{
	if (fin - *p < 4)
		return NULL;
	memcpy(longueur, *p, 4);
	const uint8_t *debut = *p + 4;
	if (*longueur > (uint32_t)(fin - debut))
		return NULL;
	const size_t complete = ((size_t)*longueur + 3) & ~(size_t)3;
	if (complete > (size_t)(fin - debut))
		return NULL;
	*p = debut + complete;
	return debut;
}

static int traiter(uint32_t objet, uint32_t operation, const uint8_t *p, const uint8_t *fin)
{
	if (objet == AFFICHAGE)
		return operation == AFFICHAGE_ERREUR ? -1 : 0;          /* (delete_id : rien à faire) */
	if (objet == SYNCHRO_1 || objet == SYNCHRO_2)
	{
		synchros++;
		return 0;
	}
	if (objet == REGISTRE && operation == REGISTRE_GLOBAL)
	{
		uint32_t nom, longueur, version;
		if (fin - p < 4)
			return -1;
		memcpy(&nom, p, 4);
		p += 4;
		const uint8_t *s = bloc(&p, fin, &longueur);
		if (!s || fin - p < 4)
			return -1;
		memcpy(&version, p, 4);
		if (longueur == sizeof("gamescope_control") && !memcmp(s, "gamescope_control", longueur))
		{
			nom_controle = nom;
			version_controle = version;
		}
		return 0;
	}
	if (objet == CONTROLE && operation == CONTROLE_CAPACITE)
	{
		uint32_t capacite;
		if (fin - p < 12)
			return -1;
		memcpy(&capacite, p, 4);
		sans_plafond |= capacite == CAPACITE_SANS_PLAFOND;
		return 0;
	}
	if (objet == CONTROLE && operation == CONTROLE_ECRAN)
	{
		uint32_t longueur;
		for (int i = 0; i < 3; i++)                             /* le connecteur, la marque, le modèle */
			if (!bloc(&p, fin, &longueur))
				return -1;
		if (fin - p < 4)
			return -1;
		p += 4;                                                 /* les drapeaux de l'écran */
		const uint8_t *t = bloc(&p, fin, &longueur);
		if (!t)
			return -1;
		n_frequences = 0;
		for (uint32_t i = 0; i + 4 <= longueur && n_frequences < FREQUENCES_MAX; i += 4)
		{
			uint32_t f;
			memcpy(&f, t + i, 4);
			if (f > 0 && f < 1000)
				frequences[n_frequences++] = (int)f;
		}
		ecran_change = 1;
	}
	return 0;
}

/* Lit ce que gamescope a envoyé, en attendant 'attente' ms au plus qu'il y ait quelque chose ; rend 0, ou -1 (fermé, illisible) */
static int lire(int attente)
{
	struct pollfd q = { prise, POLLIN, 0 };
	const int r = poll(&q, 1, attente);
	if (r < 0)
		return errno == EINTR ? 0 : -1;
	if (r == 0)
		return 0;
	const ssize_t n = recv(prise, recu + n_recu, sizeof(recu) - n_recu, MSG_DONTWAIT);
	if (n <= 0)
		return n < 0 && (errno == EAGAIN || errno == EINTR) ? 0 : -1;
	n_recu += (size_t)n;
	size_t i = 0;
	while (n_recu - i >= 8)
	{
		uint32_t entete[2];
		memcpy(entete, recu + i, 8);
		const size_t taille = entete[1] >> 16;
		if (taille < 8 || taille % 4)
			return -1;
		if (taille > n_recu - i)
			break;
		if (traiter(entete[0], entete[1] & 0xFFFFu, recu + i + 8, recu + i + taille) != 0)
			return -1;
		i += taille;
	}
	memmove(recu, recu + i, n_recu - i);
	n_recu -= i;
	return n_recu == sizeof(recu) ? -1 : 0;
}

/* Attend la n-ième réponse à un « sync », une seconde au plus */
static int attendre_synchro(int n)
{
	for (int i = 0; i < 20 && synchros < n; i++)
		if (lire(50) != 0)
			return -1;
	return synchros >= n ? 0 : -1;
}

static int connecter(void)
{
	const char *nom = getenv("GAMESCOPE_WAYLAND_DISPLAY"), *dossier = getenv("XDG_RUNTIME_DIR");
	struct sockaddr_un a;
	if (!nom || !nom[0] || (nom[0] != '/' && !dossier))
		return -1;
	memset(&a, 0, sizeof(a));
	a.sun_family = AF_UNIX;
	const int n = nom[0] == '/' ? snprintf(a.sun_path, sizeof(a.sun_path), "%s", nom)
		: snprintf(a.sun_path, sizeof(a.sun_path), "%s/%s", dossier, nom);
	if (n < 0 || (size_t)n >= sizeof(a.sun_path))
		return -1;
	prise = socket(AF_UNIX, SOCK_STREAM, 0);
	if (prise < 0 || fcntl(prise, F_SETFD, FD_CLOEXEC) != 0 || connect(prise, (const struct sockaddr *)&a, sizeof(a)) != 0)
		return -1;
	/* la liste des interfaces, puis « gamescope_control », en version 2 : celle qui a la demande de fréquence */
	const uint32_t registre = REGISTRE, s1 = SYNCHRO_1, s2 = SYNCHRO_2;
	if (envoyer(AFFICHAGE, AFFICHAGE_REGISTRE, &registre, 1) != 0 || envoyer(AFFICHAGE, AFFICHAGE_SYNC, &s1, 1) != 0
		|| attendre_synchro(1) != 0 || version_controle < 2)
		return -1;
	uint32_t m[2 + 5 + 2];
	memset(m, 0, sizeof(m));
	m[0] = nom_controle;
	m[1] = sizeof("gamescope_control");
	memcpy(m + 2, "gamescope_control", sizeof("gamescope_control"));
	m[7] = 2;
	m[8] = CONTROLE;
	if (envoyer(REGISTRE, REGISTRE_BIND, m, 9) != 0 || envoyer(AFFICHAGE, AFFICHAGE_SYNC, &s2, 1) != 0
		|| attendre_synchro(2) != 0 || !sans_plafond)
		return -1;
	return 0;
}

/* Le gardien : il attend la fin du jeu (le bout du tuyau se ferme, quelle que soit la façon), rend le réglage, et s'en va */
static void garder(void)
{
	int t[2];
	if (pipe(t) != 0)
		return;
	(void)fcntl(t[1], F_SETFD, FD_CLOEXEC);
	gardien = fork();
	if (gardien == 0)
	{
		char c;
		close(t[1]);
		signal(SIGTERM, SIG_IGN);
		signal(SIGINT, SIG_IGN);
		signal(SIGHUP, SIG_IGN);
		while (read(t[0], &c, 1) < 0 && errno == EINTR)
			;
		(void)demander(0);
		_exit(0);
	}
	close(t[0]);
	tuyau = t[1];
	if (gardien < 0)
	{
		close(tuyau);
		tuyau = -1;
	}
}

int cadence_gamescope_ouvrir(void)
{
	if (prise >= 0)
		return 1;
	if (connecter() != 0)
	{
		fermer_prise();
		return 0;
	}
	ecran_change = 0;
	garder();
	return 1;
}

int cadence_gamescope_demander(double jeu)
{
	/* comme gamescope choisit : la plus haute fréquence de l'écran qui soit un multiple exact des images demandées */
	const int images = (int)(jeu + 0.5);
	int choisie = 0;
	if (prise < 0)
		return 0;
	for (int i = 0; i < n_frequences; i++)
		if (frequences[i] % images == 0 && frequences[i] > choisie)
			choisie = frequences[i];
	if (demander(choisie ? (uint32_t)images : 0u) != 0)
	{
		fermer_prise();
		return 0;
	}
	return choisie;
}

int cadence_gamescope_relever(void)
{
	if (prise < 0)
		return 0;
	if (lire(0) != 0)
	{
		fermer_prise();
		return 1;
	}
	const int change = ecran_change;
	ecran_change = 0;
	return change;
}

void cadence_gamescope_fermer(void)
{
	if (prise >= 0)
		(void)demander(0);
	if (tuyau >= 0)
		close(tuyau);
	tuyau = -1;
	if (gardien > 0)
		(void)waitpid(gardien, NULL, 0);
	gardien = -1;
	fermer_prise();
}

#endif
