/*
 * irem-m72 : lecture et jeu des scénarios d'entrées (voir include/irem/scenario.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les entrées et les interrupteurs sont ceux de R-Type dans MAME 0.289 (INPUT_PORTS rtype et common) : tout est
 * actif bas. IN0 : joueur 1 en bits 0-7 (droite, gauche, bas, haut, boutons 4, 3, 2, 1), joueur 2 en bits 8-15.
 * IN1 : départ 1 et 2, pièce 1 et 2, Service 1 (0x10), Service (0x20), bit 6 inutilisé, bit 7 « sprite DMA
 * complete » (toujours 1), bits 8-15 inconnus (1). Le DSW est la réunion des champs d'interrupteurs ; les champs
 * de monnayeur dépendent du « Coin Mode » (0x0400) : Coinage (0x00F0) en mode 1, Coin A (0x0030) et Coin B
 * (0x00C0) en mode 2.
 *
 * Un « dip » cherche le champ qui porte le bit. L'oracle prend le premier que lui donne pairs() de Lua, dans un
 * ordre que rien ne fixe, quand deux champs portent le même bit (monnayeur, bits 4 à 7) ; ici, c'est le champ
 * actif dans le mode courant. Les scénarios de R-Type ne touchent que SW2:7 (invulnérabilité).
 *
 * R-Type II (P8b, m72_scenario_modele) : les mêmes entrées (le bloc « common » de MAME) ; ses interrupteurs (INPUT_PORTS
 * rtype2) : vies 0x0003, difficulté 0x000C, monnayeur comme R-Type (Coinage en mode 1, Coin A et B en mode 2), écran
 * retourné 0x0100, sons de démo 0x0200, Coin Mode 0x0400, meuble 0x1800 (0x1000 : vertical), arrêt 0x2000, 0x4000
 * inutilisé, Service 0x8000 ; 0xF7FF au repos.
 *
 * Image Fight (I3, M72_MODELE_M72_8751) : les mêmes entrées (le second bouton est « force1 ») ; ses interrupteurs
 * (INPUT_PORTS imgfight) : vies 0x0003, difficulté 0x000C, monnayeur comme R-Type, écran retourné 0x0100, meuble
 * 0x0200 (0 : droite), Coin Mode 0x0400, sons de démo 0x0800 (0 : oui), 0x1000 inconnu, arrêt 0x2000, 0x4000
 * inutilisé, Service 0x8000 ; 0xF5FF au repos.
 */
#include "irem/scenario.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const struct
{
	const char *nom;
	int port;       /* 0 = IN0, 1 = IN1 */
	uint16_t bit;
} ENTREES[M72_SCN_ENTREES] = {
	{ "coin1", 1, 0x0004 }, { "coin2", 1, 0x0008 }, { "start1", 1, 0x0001 }, { "start2", 1, 0x0002 },
	{ "service", 1, 0x0020 }, { "service1", 1, 0x0010 },
	{ "up1", 0, 0x0008 }, { "down1", 0, 0x0004 }, { "left1", 0, 0x0002 }, { "right1", 0, 0x0001 },
	{ "fire1", 0, 0x0080 }, { "force1", 0, 0x0040 },
	{ "up2", 0, 0x0800 }, { "down2", 0, 0x0400 }, { "left2", 0, 0x0200 }, { "right2", 0, 0x0100 },
	{ "fire2", 0, 0x8000 }, { "force2", 0, 0x4000 },
	/* BUTTON3 et BUTTON4 de MAME (Ninja Spirit saute avec le troisième) */
	{ "jump1", 0, 0x0020 }, { "extra1", 0, 0x0010 }, { "jump2", 0, 0x2000 }, { "extra2", 0, 0x1000 },
};

/* Champs du DSW : masque, valeur par défaut, condition (0 aucune, 1 Coin Mode = 1, 2 Coin Mode = 2) */
typedef struct champ_dsw
{
	uint16_t masque, defaut;
	int condition;
} champ_dsw;

/* R-Type */
static const champ_dsw CHAMPS_RTYPE[] = {
	{ 0x0003, 0x0003, 0 }, { 0x0004, 0x0000, 0 }, { 0x0008, 0x0008, 0 },
	{ 0x00F0, 0x00F0, 1 }, { 0x0030, 0x0030, 2 }, { 0x00C0, 0x00C0, 2 },
	{ 0x0100, 0x0100, 0 }, { 0x0200, 0x0000, 0 }, { 0x0400, 0x0400, 0 }, { 0x0800, 0x0800, 0 },
	{ 0x1000, 0x1000, 0 }, { 0x2000, 0x2000, 0 }, { 0x4000, 0x4000, 0 }, { 0x8000, 0x8000, 0 },
};

/* R-Type II */
static const champ_dsw CHAMPS_RTYPE2[] = {
	{ 0x0003, 0x0003, 0 }, { 0x000C, 0x000C, 0 },
	{ 0x00F0, 0x00F0, 1 }, { 0x0030, 0x0030, 2 }, { 0x00C0, 0x00C0, 2 },
	{ 0x0100, 0x0100, 0 }, { 0x0200, 0x0200, 0 }, { 0x0400, 0x0400, 0 }, { 0x1800, 0x1000, 0 },
	{ 0x2000, 0x2000, 0 }, { 0x4000, 0x4000, 0 }, { 0x8000, 0x8000, 0 },
};

/* Image Fight (I3) */
static const champ_dsw CHAMPS_IMGFIGHT[] = {
	{ 0x0003, 0x0003, 0 }, { 0x000C, 0x000C, 0 },
	{ 0x00F0, 0x00F0, 1 }, { 0x0030, 0x0030, 2 }, { 0x00C0, 0x00C0, 2 },
	{ 0x0100, 0x0100, 0 }, { 0x0200, 0x0000, 0 }, { 0x0400, 0x0400, 0 }, { 0x0800, 0x0000, 0 },
	{ 0x1000, 0x1000, 0 }, { 0x2000, 0x2000, 0 }, { 0x4000, 0x4000, 0 }, { 0x8000, 0x8000, 0 },
};

/* La table du modèle de la carte, et la place du champ Coin Mode (0x0400) dans la table */
static const champ_dsw *champs(const m72_scenario *s)
{
	return s->modele == M72_MODELE_M84 ? CHAMPS_RTYPE2 : s->modele == M72_MODELE_M72_8751 ? CHAMPS_IMGFIGHT
		: CHAMPS_RTYPE;
}

static size_t n_champs(const m72_scenario *s)
{
	return s->modele == M72_MODELE_M84 ? sizeof(CHAMPS_RTYPE2) / sizeof(CHAMPS_RTYPE2[0])
		: s->modele == M72_MODELE_M72_8751 ? sizeof(CHAMPS_IMGFIGHT) / sizeof(CHAMPS_IMGFIGHT[0])
		: sizeof(CHAMPS_RTYPE) / sizeof(CHAMPS_RTYPE[0]);
}

static size_t champ_coin_mode(const m72_scenario *s)
{
	return s->modele == M72_MODELE_M84 || s->modele == M72_MODELE_M72_8751 ? 7 : 8;
}

const char *m72_scenario_nom_entree(int indice)
{
	return indice >= 0 && indice < M72_SCN_ENTREES ? ENTREES[indice].nom : NULL;
}

static int champ_actif(const m72_scenario *s, size_t i)
{
	const int mode1 = (s->dsw_champs[champ_coin_mode(s)] & 0x0400) != 0;
	return champs(s)[i].condition == 0 || (champs(s)[i].condition == 1) == mode1;
}

static uint16_t dsw(const m72_scenario *s)
{
	uint16_t valeur = 0;
	for (size_t i = 0; i < n_champs(s); i++)
		if (champ_actif(s, i))
			valeur = (uint16_t)((valeur & ~champs(s)[i].masque) | (s->dsw_champs[i] & champs(s)[i].masque));
	return valeur;
}

void m72_scenario_modele(m72_scenario *s, int modele)
{
	s->modele = modele;
	for (size_t i = 0; i < n_champs(s); i++)
		s->dsw_champs[i] = champs(s)[i].defaut;
}

void m72_scenario_repos(m72_scenario *s, uint16_t repos)
{
	for (size_t i = 0; i < n_champs(s); i++)
		s->dsw_champs[i] = (uint16_t)(repos & champs(s)[i].masque);
}

/* Un nombre de trame comme tonumber() de Lua : décimal, ou hexadécimal avec 0x */
static int lire_nombre(const char *texte, long *valeur)
{
	char *fin = NULL;
	if (texte[0] == '0' && (texte[1] == 'x' || texte[1] == 'X'))
		*valeur = strtol(texte + 2, &fin, 16);
	else
		*valeur = strtol(texte, &fin, 10);
	return fin && fin != texte && *fin == '\0';
}

static int lire_hexa(const char *texte, unsigned long *valeur)
{
	char *fin = NULL;
	*valeur = strtoul(texte, &fin, 16);
	return fin && fin != texte && *fin == '\0';
}

static int chercher_entree(const char *nom)
{
	for (int i = 0; i < M72_SCN_ENTREES; i++)
		if (strcmp(ENTREES[i].nom, nom) == 0)
			return i;
	return -1;
}

int m72_scenario_lire(m72_scenario *s, const char *chemin, char *erreur, size_t taille)
{
	memset(s, 0, sizeof(*s));
	s->fin = 1000000;
	m72_scenario_modele(s, M72_MODELE_M72);
	FILE *f = fopen(chemin, "r");
	if (!f)
	{
		snprintf(erreur, taille, "scénario introuvable : %s", chemin);
		return -1;
	}
	size_t capacite = 0;
	long derniere = 0;
	char ligne[1024];
	int numero = 0;
	while (fgets(ligne, sizeof(ligne), f))
	{
		numero++;
		char *diese = strchr(ligne, '#');
		if (diese)
			*diese = '\0';
		char *mots[8];
		int n = 0;
		for (char *mot = strtok(ligne, " \t\r\n"); mot && n < 8; mot = strtok(NULL, " \t\r\n"))
			mots[n++] = mot;
		if (n == 0)
			continue;
		long trame = 0;
		int ok = mots[0][0] == '+' ? lire_nombre(mots[0] + 1, &trame) : lire_nombre(mots[0], &trame);
		if (!ok)
		{
			snprintf(erreur, taille, "%s:%d : trame illisible", chemin, numero);
			fclose(f);
			return -1;
		}
		if (mots[0][0] == '+')
			trame += derniere;
		derniere = trame;
		if (n < 2)
		{
			snprintf(erreur, taille, "%s:%d : action manquante", chemin, numero);
			fclose(f);
			return -1;
		}
		m72_evenement e;
		memset(&e, 0, sizeof(e));
		e.trame = (uint32_t)trame;
		e.entree = -1;
		const char *action = mots[1];
		if (strcmp(action, "press") == 0 || strcmp(action, "hold") == 0 || strcmp(action, "release") == 0)
		{
			e.action = action[0] == 'p' ? M72_SCN_PRESS : action[0] == 'h' ? M72_SCN_HOLD : M72_SCN_RELEASE;
			e.entree = n > 2 ? chercher_entree(mots[2]) : -1;
			if (e.entree < 0)
			{
				snprintf(erreur, taille, "%s:%d : entrée inconnue « %s »", chemin, numero, n > 2 ? mots[2] : "");
				fclose(f);
				return -1;
			}
			long duree = 4;
			if (e.action == M72_SCN_PRESS && n > 3 && !lire_nombre(mots[3], &duree))
			{
				snprintf(erreur, taille, "%s:%d : durée illisible", chemin, numero);
				fclose(f);
				return -1;
			}
			e.duree = (uint32_t)duree;
		}
		else if (strcmp(action, "dip") == 0)
		{
			long bloc = 0, commutateur = 0;
			if (n < 5 || !lire_nombre(mots[2], &bloc) || !lire_nombre(mots[3], &commutateur)
				|| (strcmp(mots[4], "on") != 0 && strcmp(mots[4], "off") != 0) || bloc < 1 || bloc > 2
				|| commutateur < 1 || commutateur > 8)
			{
				snprintf(erreur, taille, "%s:%d : dip BLOC COMMUTATEUR on|off", chemin, numero);
				fclose(f);
				return -1;
			}
			e.action = M72_SCN_DIP;
			e.bloc = (int)bloc;
			e.commutateur = (int)commutateur;
			e.etat = strcmp(mots[4], "on") == 0;
		}
		else if (strcmp(action, "poke") == 0 || strcmp(action, "poke16") == 0 || strcmp(action, "tenir") == 0
			|| strcmp(action, "tenir16") == 0)
		{
			unsigned long adresse = 0, valeur = 0;
			const int mot = action[strlen(action) - 1] == '6';
			if (n < 4 || !lire_hexa(mots[2], &adresse) || !lire_hexa(mots[3], &valeur) || (mot && (adresse & 1)))
			{
				snprintf(erreur, taille, "%s:%d : %s ADRESSE VALEUR (hexadécimal%s)", chemin, numero, action,
					mot ? ", adresse paire" : "");
				fclose(f);
				return -1;
			}
			if (action[0] == 'p')
				e.action = mot ? M72_SCN_POKE16 : M72_SCN_POKE;
			else
				e.action = mot ? M72_SCN_TENIR16 : M72_SCN_TENIR;
			e.adresse = (uint32_t)adresse;
			e.valeur = (uint16_t)(mot ? valeur & 0xFFFFu : valeur & 0xFFu);
		}
		else if (strcmp(action, "lacher") == 0)
		{
			unsigned long adresse = 0;
			if (n < 3 || !lire_hexa(mots[2], &adresse))
			{
				snprintf(erreur, taille, "%s:%d : lacher ADRESSE (hexadécimal)", chemin, numero);
				fclose(f);
				return -1;
			}
			e.action = M72_SCN_LACHER;
			e.adresse = (uint32_t)adresse;
		}
		else if (strcmp(action, "end") == 0)
		{
			s->fin = (uint32_t)trame;
			continue;
		}
		else
		{
			snprintf(erreur, taille, "%s:%d : action inconnue « %s »", chemin, numero, action);
			fclose(f);
			return -1;
		}
		if (s->n_evenements == capacite)
		{
			capacite = capacite ? 2 * capacite : 256;
			m72_evenement *plus = realloc(s->evenements, capacite * sizeof(*plus));
			if (!plus)
			{
				snprintf(erreur, taille, "mémoire épuisée");
				fclose(f);
				return -1;
			}
			s->evenements = plus;
		}
		s->evenements[s->n_evenements++] = e;
	}
	fclose(f);

	/* Les évènements dans l'ordre des trames, l'ordre du fichier à trame égale (tri par insertion, stable) */
	for (size_t i = 1; i < s->n_evenements; i++)
	{
		const m72_evenement e = s->evenements[i];
		size_t j = i;
		while (j > 0 && s->evenements[j - 1].trame > e.trame)
		{
			s->evenements[j] = s->evenements[j - 1];
			j--;
		}
		s->evenements[j] = e;
	}
	return 0;
}

void m72_scenario_liberer(m72_scenario *s)
{
	free(s->evenements);
	free(s->relachements);
	memset(s, 0, sizeof(*s));
}

static void prevoir_relachement(m72_scenario *s, uint32_t trame, int entree)
{
	if (s->n_relachements == s->capacite_relachements)
	{
		const size_t capacite = s->capacite_relachements ? 2 * s->capacite_relachements : 64;
		m72_relachement *plus = realloc(s->relachements, capacite * sizeof(*plus));
		if (!plus)
			return;
		s->relachements = plus;
		s->capacite_relachements = capacite;
	}
	s->relachements[s->n_relachements].trame = trame;
	s->relachements[s->n_relachements].entree = entree;
	s->n_relachements++;
}

static void poser_dip(m72_scenario *s, int bloc, int commutateur, int etat)
{
	const uint16_t bit = (uint16_t)(1u << ((bloc - 1) * 8 + (commutateur - 1)));
	for (size_t i = 0; i < n_champs(s); i++)
		if ((champs(s)[i].masque & bit) && champ_actif(s, i))
		{
			uint16_t v = s->dsw_champs[i];
			v = etat ? (uint16_t)(v & ~bit) : (uint16_t)(v | bit);
			s->dsw_champs[i] = (uint16_t)(v & champs(s)[i].masque);
			return;
		}
}

/* Une valeur tenue : à la même adresse, elle remplace la précédente à sa place ; sinon elle vient en dernier */
static void tenir(m72_scenario *s, uint32_t adresse, uint16_t valeur, int mot)
{
	for (int i = 0; i < s->n_tenus; i++)
		if (s->tenus[i].adresse == adresse)
		{
			s->tenus[i].valeur = valeur;
			s->tenus[i].mot = mot;
			return;
		}
	if (s->n_tenus < M72_SCN_TENUS)
	{
		s->tenus[s->n_tenus].adresse = adresse;
		s->tenus[s->n_tenus].valeur = valeur;
		s->tenus[s->n_tenus].mot = mot;
		s->n_tenus++;
	}
}

static void lacher(m72_scenario *s, uint32_t adresse)
{
	for (int i = 0; i < s->n_tenus; i++)
		if (s->tenus[i].adresse == adresse)
		{
			memmove(&s->tenus[i], &s->tenus[i + 1], (size_t)(s->n_tenus - i - 1) * sizeof(s->tenus[0]));
			s->n_tenus--;
			return;
		}
}

void m72_scenario_vblank(m72_scenario *s, m72_carte *carte, uint32_t numero)
{
	/* les relâchements prévus pour cette trame (ceux posés pendant cette trame attendent pour toujours, comme
	 * dans l'oracle : un press de durée 0 ne se relâche jamais) */
	size_t garde = 0;
	for (size_t i = 0; i < s->n_relachements; i++)
	{
		if (s->relachements[i].trame == numero)
			s->actives[s->relachements[i].entree] = 0;
		else
			s->relachements[garde++] = s->relachements[i];
	}
	s->n_relachements = garde;

	while (s->prochain < s->n_evenements && s->evenements[s->prochain].trame < numero)
		s->prochain++;
	while (s->prochain < s->n_evenements && s->evenements[s->prochain].trame == numero)
	{
		const m72_evenement *e = &s->evenements[s->prochain++];
		switch (e->action)
		{
		case M72_SCN_PRESS:
			s->actives[e->entree] = 1;
			prevoir_relachement(s, numero + e->duree, e->entree);
			break;
		case M72_SCN_HOLD: s->actives[e->entree] = 1; break;
		case M72_SCN_RELEASE: s->actives[e->entree] = 0; break;
		case M72_SCN_DIP: poser_dip(s, e->bloc, e->commutateur, e->etat); break;
		case M72_SCN_POKE: m72_ecrire8(carte, e->adresse, (uint8_t)e->valeur); break;
		case M72_SCN_POKE16: m72_ecrire16(carte, e->adresse, e->valeur); break;
		case M72_SCN_TENIR:
		case M72_SCN_TENIR16: tenir(s, e->adresse, e->valeur, e->action == M72_SCN_TENIR16); break;
		case M72_SCN_LACHER: lacher(s, e->adresse); break;
		}
	}
	for (int i = 0; i < s->n_tenus; i++)
	{
		if (s->tenus[i].mot)
			m72_ecrire16(carte, s->tenus[i].adresse, s->tenus[i].valeur);
		else
			m72_ecrire8(carte, s->tenus[i].adresse, (uint8_t)s->tenus[i].valeur);
	}

	uint16_t ports[2] = { M72_IN0_REPOS, M72_IN1_REPOS };
	for (int i = 0; i < M72_SCN_ENTREES; i++)
		if (s->actives[i])
			ports[ENTREES[i].port] &= (uint16_t)~ENTREES[i].bit;
	carte->entrees_posees[0] = ports[0];
	carte->entrees_posees[1] = ports[1];
	carte->entrees_posees[2] = dsw(s);
}
