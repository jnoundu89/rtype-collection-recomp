/*
 * irem-m72/port : le main d'un jeu de la famille (voir jeu_m72.h) : le jeu par le frontal commun d'ArcRecomp, ou le
 * rejeu sans fenêtre d'un scénario. Venu de rtype/ports/sdl/jeu.c et rtype2/ports/sdl/jeu_rtype2.c (dettes de code,
 * 2026-12-14), avec les options des deux.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Deux façons de lancer un jeu (JEU : son nom d'exécutable, la clé de sa description) :
 *
 *   JEU [options du frontal]
 *       le jeu (voir frontal/include/frontal/frontal.h) ;
 *
 *   JEU --scenario FICHIER --sortie DOSSIER [--roms CHEMIN] [options du rejeu, voir usage()]
 *       le rejeu sans fenêtre d'un scénario de tests/controls/, qui écrit les mêmes empreintes que le banc commun
 *       (hashes.txt, details.txt, fin.txt ; les journaux comme banc.c), images.txt (l'empreinte de chaque image), le
 *       flot natif du son (--wav-natif, 55 930 Hz, comme -wavwrite de MAME) et le journal des écritures au YM2151
 *       (--journal-ym pour le mélange direct, --journal-son, avec le DAC, pour le haut-parleur). La borne y avance
 *       trame par trame par le coeur du frontal, comme dans le jeu : le rejeu éprouve donc le chemin du jeu lui-même.
 *       --scores : remet ce tableau des scores gardé au VBLANK de la fiche, comme le jeu.
 *       --essai-etat : le banc de la sauvegarde d'état en mémoire (étude de F1, FRONTAL.md section 5). À chaque
 *       VBLANK K, l'état est pris ; la partie va jusqu'à K + D ; l'état de K est remis, et la partie refait les D
 *       trames. Les empreintes de la carte, des images et du son des deux passages doivent être égales, et la suite
 *       de la partie aussi (hashes.txt reste égal à la référence). --essai-disque et --essai-rembobinage : de même,
 *       par l'état sur disque et par le rembobinage.
 *       --processeur N[@V] : « sans ralentissements », l'horloge du V30 multipliée par N (1 à 4 ; 1, le défaut, est
 *       la borne d'origine, égale à MAME ; au-delà, la partie ne suit plus MAME), dès la mise sous tension, ou
 *       seulement à partir du VBLANK V (au milieu de la trame, comme quand le joueur change le réglage du menu).
 *       --gains-son M,V (haut-parleur) : les gains en dB de la musique (YM2151) et des voix (DAC) dans le flot rendu
 *       au frontal (--wav-sortie), jamais dans le flot natif (--wav-natif).
 *       --son-commandes V:C,... et --journal-commandes F (bonus, le jukebox) : la commande C au verrou du son à la fin
 *       du VBLANK V, comme le jukebox ; chaque commande du jeu au verrou, avec son VBLANK.
 */
#include "image_m72.h"
#include "jeu_m72.h"
#include "machine_m72.h"
#include "son_m72.h"

#include "frontal/coeur.h"
#include "frontal/fiche.h"
#include "frontal/frontal.h"
#include "frontal/hors_partie.h"
#include "frontal/infos.h"
#include "frontal/recettes.h"
#include "frontal/reglages.h"
#include "frontal/rembobinage.h"
#include "frontal/scores.h"
#include "frontal/son.h"
#include "frontal/succes.h"
#include "frontal/temps.h"

#include "irem/empreinte.h"
#include "irem/m72.h"
#include "irem/scenario.h"
#include "irem/v30.h"

#include <SDL.h>

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#endif

/* Le jeu lancé (sa description) et sa machine pour le frontal */
static const jeu_m72 *jeu;
static const frontal_machine *machine;

static void usage(void)
{
	const char *n = jeu->cle;
	fprintf(stderr, "Usage : %s [options du frontal : --plein-ecran, --fenetre, --reglages F...]\n"
		"        %s --scenario FICHIER --sortie DOSSIER [--roms CHEMIN] [--interruptions F] [--rep F]\n"
		"            [--temoin-trame F] [--wav-natif F] [--wav-sortie F] [%s F]%s\n"
		"            [--scores FICHIER] [--essai-etat K1,K2,...:D] [--essai-disque K1,K2,...:D] [--ppm N,N,...]\n"
		"            [--essai-rembobinage K1,K2,...:D] [--memoire ADRESSE:TAILLE,...]\n"
		"            [--recettes depart=N,force=V,vies_infinies=oui...] [--journal-succes FICHIER]\n"
		"            [--son-commandes V:C,...] [--journal-commandes FICHIER]\n"
		"            [--sauver-reprise K:FICHIER] [--reprendre FICHIER] [--processeur N[@V]]\n"
		"            [--run-ahead K] [--vitesse P,P@V,+@V,-@V,p@V,r@V...] [--rythme]%s\n"
		"            [--lectures-rom FICHIER] [--poison K:PLAGES]   (épreuves : irem-m72/port/epreuves)\n", n, n,
		jeu->haut_parleur ? "--journal-son" : "--journal-ym", jeu->greffon ? " [--entrainement]" : "",
		jeu->haut_parleur ? " [--gains-son MUSIQUE_DB,VOIX_DB]" : "");
	exit(2);
}

static int creer_dossier(const char *chemin)
{
	char d[4096];
	snprintf(d, sizeof(d), "%s/", chemin);
	for (char *p = d + 1; *p; p++)
		if (*p == '/' || *p == '\\')
		{
			const char c = *p;
			*p = 0;
#ifdef _WIN32
			const int r = _mkdir(d);
#else
			const int r = mkdir(d, 0755);
#endif
			if (r != 0 && errno != EEXIST && !(d[1] == ':' && d[2] == 0))
				return 1;
			*p = c;
		}
	return 0;
}

static FILE *ouvrir(const char *chemin)
{
	/* binaire : les mêmes octets sous Windows */
	FILE *f = fopen(chemin, "wb");
	if (!f)
	{
		fprintf(stderr, "%s : impossible d'écrire\n", chemin);
		exit(1);
	}
	return f;
}

/* ======================================================================================================== */
/* Le rejeu sans fenêtre                                                                                      */
/* ======================================================================================================== */

typedef struct options_rejeu {
	const char *scenario, *sortie, *interruptions, *rep, *temoin_trame, *wav_natif, *wav_sortie, *scores;
	const char *journal_ym;              /* --journal-ym F (mélange direct) : les écritures au YM2151 et leur indice */
	const char *journal_son;             /* --journal-son F (haut-parleur) : les écritures au DAC et au YM2151, datées */
	const char *essai_etat;
	int essai_disque;                    /* --essai-disque : le même banc, la machine passant par l'état sur disque ;
	                                      * 2 : --essai-rembobinage, la machine revenant par le rembobinage */
	const char *images_brutes;           /* --ppm N,N,... : ces images en PPM dans le dossier de sortie */
	const char *sauver_reprise;          /* --sauver-reprise K:FICHIER : au premier point de reprise après le VBLANK K,
	                                      * l'état sur disque (et l'état du banc) dans FICHIER (lot F2a) */
	const char *reprendre;               /* --reprendre FICHIER : la partie repart de cet état, dans ce processus neuf */
	const char *journal_commandes;       /* --journal-commandes F (bonus) : chaque commande du jeu au verrou du son */
	const char *son_commandes;           /* --son-commandes V:C,... (bonus, le jukebox) : la commande C au verrou du son
	                                      * à la fin du VBLANK V, comme le jukebox (pour mesurer la liste de [son]) */
	const char *journal_succes;          /* --journal-succes F (bonus) : chaque évènement et succès de la fiche, avec son
	                                      * VBLANK (lus dans la mémoire, rien n'y est écrit ; toute partie comptée) */
	const char *recettes;                /* --recettes depart=7,force=3,... : l'entraînement du frontal, posé par son
	                                      * moteur à chaque VBLANK (lot F2 : comparé aux scénarios f2_* de MAME) */
	const char *memoire;                 /* --memoire ADRESSE:TAILLE,... : ces octets, à chaque changement, dans
	                                      * memoire.txt (pour chercher les recettes d'entraînement, lot F2) */
	int entrainement;
	int processeur;                      /* --processeur N : l'horloge du V30 multipliée par N (« sans ralentissements ») */
	int run_ahead;                       /* --run-ahead K (lot F3) : après chaque trame, K trames d'avance par le chemin du
	                                      * jeu (entrées tenues, hors partie), leur image dans images_vues.txt */
	const char *vitesse;                 /* --vitesse (lot F3) : le calendrier de la vitesse, de l'accéléré et du pas à pas
	                                      * (le son de --wav-sortie le suit comme celui du jeu) */
	int rythme;                          /* --rythme : les trames au rythme réel de la vitesse (comme le jeu) */
	uint32_t processeur_vblank;          /* --processeur N@V : seulement à partir du VBLANK V */
	const char *gains_son;               /* --gains-son M,V (haut-parleur) : gains en dB du YM2151 et du DAC (flot de
	                                      * sortie) */
	const char *lectures_rom;            /* (épreuves) --lectures-rom F : chaque mot de la ROM du programme lu comme
	                                      * donnée par le V30, avec le premier et le dernier VBLANK et le premier lecteur */
	const char *poison;                  /* (épreuves) --poison K:PLAGES : au VBLANK K, chaque octet des plages reçoit 0xCC
	                                      * dans la ROM ; toute lecture d'un mot empoisonné va dans poison.txt */
} options_rejeu;

static m72_scenario scenario;
static m72_empreinte empreinte;
static FILE *hashes, *details, *journal_int, *journal_rep, *temoin_trame, *images, *wav_sortie;
static uint32_t octets_sortie;

static void sur_empreinte(m72_carte *c)
{
	if (rembobinage_en_cours() || frontal_est_hors_partie())
		return;                           /* la trame rejouée en reculant, ou d'avance (run-ahead), ne compte pas */
	const uint16_t registres[14] = { v30.aw, v30.bw, v30.cw, v30.dw, v30.sp, v30.bp, v30.ix, v30.iy, v30.ps, v30.ss,
		v30.ds0, v30.ds1, v30.ip, v30_psw() };
	char texte[128];
	size_t n = 0;
	for (int i = 0; i < 14; i++)
		n += (size_t)snprintf(texte + n, sizeof(texte) - n, i ? ",%04x" : "%04x", registres[i]);
	if (jeu->modele == M72_MODELE_M72_8751)
		empreinte.registres_mcu = machine_m72_registres_mcu();
	m72_empreinte_prendre(&empreinte, c, texte, c->vblanks, hashes, details);
}

/* (8751) les écritures du MCU qui touchent les voix (adresse de la voix, DAC) : la colonne « dac », comme m72ref */
static void sur_mcu(m72_carte *c, uint32_t adresse, uint8_t donnee)
{
	(void)c;
	if (!rembobinage_en_cours())
		m72_empreinte_mcu(&empreinte, adresse, donnee);
}

/* (bonus) --journal-commandes : les commandes du jeu au verrou du son (pour nommer les entrées du jukebox) */
static FILE *journal_commandes;

static void sur_port(m72_carte *c, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	if (!rembobinage_en_cours() && !frontal_est_hors_partie())
		m72_empreinte_port(&empreinte, mot, donnee, masque);
	if (journal_commandes && mot == 0x00 && (masque & 0x00FFu))
		fprintf(journal_commandes, "%u %02X\n", c->vblanks, (unsigned)(donnee & 0xFFu));
}

static void sur_port_z80(m72_carte *c, uint32_t port, uint8_t donnee)
{
	(void)c;
	if (!rembobinage_en_cours() && !frontal_est_hors_partie())
		m72_empreinte_ym(&empreinte, port, donnee);
}

static void sur_interruption(void *contexte, uint8_t vecteur)
{
	m72_carte *carte = jeu_m72_carte();
	(void)contexte;
	if (rembobinage_en_cours() || frontal_est_hors_partie())
		return;
	if (journal_int)
		fprintf(journal_int, "%u %d %02X %04X:%04X\n", carte->vblanks, m72_ligne(carte), vecteur, v30.ps, v30.ip);
	if (temoin_trame && vecteur == 0x20)
		fprintf(temoin_trame, "%u %u\n", carte->vblanks, m72_regarder8(carte, jeu->adresse_reentree));
}

static void sur_rep(void *contexte)
{
	m72_carte *carte = jeu_m72_carte();
	(void)contexte;
	if (rembobinage_en_cours() || frontal_est_hors_partie())
		return;
	if (journal_rep)
		fprintf(journal_rep, "%u %d %04X:%04X %04X\n", carte->vblanks, m72_ligne(carte), v30.ps, v30.ip, v30.cw);
}

/* ---- les épreuves (2026-12-14, irem-m72/port/epreuves) : la ROM lue comme donnée, et le poison ----
 * Le code traduit ne lit jamais ses instructions dans la ROM : seules ses lectures de données passent par le bus (et
 * l'écoute de la carte), l'interpréteur de secours lit ses instructions par m72_regarder8, sans écoute. Les deux
 * options ne changent rien à la partie tant que le poison n'est pas posé. */
static uint32_t *lecture_premiere, *lecture_derniere;    /* par mot de la ROM : VBLANK + 1 (0 : jamais lu) */
static uint32_t *lecture_lecteur, *lecture_dernier_lecteur;   /* l'adresse linéaire du premier et du dernier lecteur */
static uint8_t *empoisonne;                                                /* par mot : 1 si un de ses octets est 0xCC */
static int poison_pose;
static uint32_t poison_trame;
static FILE *journal_poison;
static uint64_t lectures_empoisonnees;

static uint32_t taille_rom(const m72_carte *c)
{
	return c->modele == M72_MODELE_M72 ? M72_TAILLE_ROM : M72_TAILLE_ROM_MAX;
}

static void sur_lecture_rom(m72_carte *c, uint32_t mot)
{
	if (mot >= taille_rom(c) || rembobinage_en_cours() || frontal_est_hors_partie())
		return;
	const uint32_t i = mot >> 1;
	if (lecture_premiere)
	{
		if (!lecture_premiere[i])
		{
			lecture_premiere[i] = c->vblanks + 1;
			lecture_lecteur[i] = (((uint32_t)v30.ps << 4) + v30.ip) & 0xFFFFFu;
		}
		lecture_derniere[i] = c->vblanks + 1;
		lecture_dernier_lecteur[i] = (((uint32_t)v30.ps << 4) + v30.ip) & 0xFFFFFu;
	}
	if (poison_pose && empoisonne[i] && lectures_empoisonnees++ < 1000)
		fprintf(journal_poison, "%u %05X %04X:%04X\n", c->vblanks, mot, v30.ps, v30.ip);
}

/* Le poison : chaque octet des plages (« DEBUT FIN » en hexadécimal, fin exclue, # pour un commentaire) devient 0xCC
 * dans la ROM du programme. Rend le nombre d'octets empoisonnés, ou -1. */
static long poser_poison(m72_carte *c, const char *plages)
{
	FILE *f = fopen(plages, "r");
	if (!f)
		return -1;
	char ligne[256];
	long n = 0;
	const uint32_t taille = taille_rom(c);
	while (fgets(ligne, sizeof(ligne), f))
	{
		unsigned long debut, fin;
		if (ligne[0] == '#' || sscanf(ligne, "%lx %lx", &debut, &fin) != 2)
			continue;
		for (unsigned long a = debut; a < fin && a < taille; a++)
		{
			c->rom[a] = 0xCC;
			empoisonne[a >> 1] = 1;
			n++;
		}
	}
	fclose(f);
	poison_pose = 1;
	return n;
}

static int ecrire_lectures_rom(const m72_carte *c, const char *chemin)
{
	FILE *f = ouvrir(chemin);
	fprintf(f, "# mot de la ROM lu comme donnée par le V30 : adresse, premier VBLANK, dernier VBLANK, premier et dernier "
		"lecteurs (adresses linéaires des instructions)\n");
	for (uint32_t i = 0; i < taille_rom(c) / 2; i++)
		if (lecture_premiere[i])
			fprintf(f, "%05X %u %u %05X %05X\n", 2 * i, lecture_premiere[i] - 1, lecture_derniere[i] - 1,
				lecture_lecteur[i], lecture_dernier_lecteur[i]);
	return fclose(f);
}

/* Le son natif de la trame : vers la sortie à 48 kHz (--wav-sortie, par le rééchantillonneur du frontal), et dans une
 * empreinte (le banc de l'état) */
static uint64_t empreinte_son, empreinte_images;
static int son_muet;                       /* lot F3, --vitesse p@V : le pas à pas, muet */

static void ecrire_sortie(const int16_t *sortie, size_t n)
{
	for (size_t i = 0; i < n; i++)
	{
		const uint8_t o[2] = { (uint8_t)sortie[2 * i], (uint8_t)((uint16_t)sortie[2 * i] >> 8) };
		fwrite(o, 1, 2, wav_sortie);
		octets_sortie += 2;
	}
}

static void prendre_son(void)
{
	float natif[8192];
	int16_t sortie[4096 * 2];
	size_t n;
	while ((n = son_m72_prendre(natif, 8192)) > 0)
	{
		empreinte_son = m72_fnv(natif, n * sizeof(float), empreinte_son);
		if (wav_sortie && !son_muet)
			son_sortie_ajouter(natif, n);
	}
	if (!wav_sortie)
		return;
	/* (lot F3) la vitesse et le fondu du frontal ; sans --vitesse ni --run-ahead : 1,0 et rien */
	son_sortie_produire(temps_facteur(), 1.0f);
	while ((n = son_sortie_prendre(sortie, 4096)) > 0)
	{
		temps_son_filtrer(sortie, n, 0, 0);
		ecrire_sortie(sortie, n);
	}
}

/* ---- lot F3 : --vitesse, le calendrier du temps ---- */

typedef struct temps_evenement {
	uint32_t vblank;
	char quoi;                            /* 'v' : vitesse, '+' / '-' : accéléré tenu / lâché, 'p' : pas à pas, 'r' : reprise */
	int valeur;
} temps_evenement;

static temps_evenement calendrier[64];
static int n_calendrier, vitesse_depart = 100;

/* « 50,200@600,+@900,-@1200,p@1500,r@1600 » : vitesse de départ, puis les changements au VBLANK donné */
static int lire_calendrier(const char *texte)
{
	const char *p = texte;
	while (*p)
	{
		temps_evenement e = { 0, 'v', 0 };
		if (*p == '+' || *p == '-' || *p == 'p' || *p == 'r')
			e.quoi = *p++;
		else
		{
			char *fin;
			e.valeur = (int)strtol(p, &fin, 10);
			if (fin == p || e.valeur < TEMPS_VITESSE_MIN || e.valeur > TEMPS_VITESSE_MAX)
				return -1;
			p = fin;
		}
		if (*p == '@')
		{
			char *fin;
			e.vblank = (uint32_t)strtoul(p + 1, &fin, 10);
			if (fin == p + 1)
				return -1;
			p = fin;
		}
		else if (e.quoi != 'v')
			return -1;
		if (e.quoi == 'v' && !e.vblank)
			vitesse_depart = e.valeur;
		else if (n_calendrier < 64)
			calendrier[n_calendrier++] = e;
		else
			return -1;
		if (*p == ',')
			p++;
		else if (*p)
			return -1;
	}
	return 0;
}

static void appliquer_calendrier(uint32_t numero, int run_ahead)
{
	static int vitesse = 0;
	if (!vitesse)
		vitesse = vitesse_depart;
	for (int i = 0; i < n_calendrier; i++)
	{
		const temps_evenement *e = &calendrier[i];
		if (e->vblank != numero)
			continue;
		if (e->quoi == 'v')
		{
			vitesse = e->valeur;
			temps_regler(vitesse, 300, run_ahead);
		}
		else if (e->quoi == '+' || e->quoi == '-')
			temps_accelerer(e->quoi == '+');
		else if (e->quoi == 'p' && !son_muet)
		{
			/* la pause du frontal : la file finit par la descente vers le silence, puis les trames passent muettes */
			int16_t descente[2 * 4096];
			const size_t n = temps_son_eteindre(descente, 4096);
			if (wav_sortie)
				ecrire_sortie(descente, n);
			son_muet = 1;
		}
		else if (e->quoi == 'r' && son_muet)
		{
			/* la reprise du frontal : le rééchantillonneur vidé, le son remonte par un fondu */
			son_sortie_vider();
			temps_son_reprendre();
			son_muet = 0;
		}
	}
}

/* ---- --memoire : des octets de la mémoire du jeu, à chaque changement ---- */

static FILE *memoire;

/* « 42FCD:1,42F38:2 » : une ligne « trame adresse=valeur... » quand une des valeurs change (mots en petit-boutiste,
 * comme le V30 les lit) */
static void memoire_relever(const char *spec, uint32_t numero)
{
	static char avant[1024];
	char ligne[1024];
	size_t n = 0;
	const m72_carte *carte = jeu_m72_carte();
	ligne[0] = 0;
	for (const char *p = spec; *p && n < sizeof(ligne) - 32;)
	{
		char *fin;
		const unsigned long adresse = strtoul(p, &fin, 16);
		unsigned long taille = 1;
		if (*fin == ':')
			taille = strtoul(fin + 1, &fin, 10);
		uint32_t v = 0;
		for (unsigned long k = 0; k < taille && k < 4; k++)
			v |= (uint32_t)m72_regarder8((m72_carte *)carte, (uint32_t)(adresse + k)) << (8 * k);
		n += (size_t)snprintf(ligne + n, sizeof(ligne) - n, " %05lX=%0*X", adresse, (int)(2 * taille), v);
		p = *fin == ',' ? fin + 1 : fin;
		if (*fin != ',')
			break;
	}
	if (strcmp(ligne, avant))
	{
		fprintf(memoire, "%u%s\n", numero, ligne);
		snprintf(avant, sizeof(avant), "%s", ligne);
	}
}

/* ---- le banc de l'état en mémoire ---- */

typedef struct etat_banc {
	uint32_t numero;                     /* le VBLANK de l'état */
	void *coeur;
	size_t taille_coeur;
	m72_scenario scenario;
	m72_relachement *relachements;
	m72_empreinte empreinte;
	char *commandes;
	uint64_t empreinte_son, empreinte_images;
	long position_hashes, position_details;
	FILE *vrai_hashes, *vrai_details;
} etat_banc;

/* Une trame jouée par le rembobinage (pour refaire l'image de la trame où il recule) */
static int rejouer_trame(void)
{
	int code = 0;
	frontal_coeur_trame(&code);
	return code;
}

/* ---- le banc de la reprise (lot F2a) : sauver au point de reprise, reprendre dans un autre processus ---- */

/* Ce que le banc tient lui-même et qui doit suivre l'état : où en est le scénario, et ce que l'empreinte a accumulé
 * depuis la dernière interruption de trame (l'état est pris en pleine trame) */
typedef struct banc_scenario {
	uint64_t prochain, n_relachements;
	int actives[M72_SCN_ENTREES];
	uint16_t dsw_champs[16];
	m72_tenu tenus[M72_SCN_TENUS];
	int n_tenus;
} banc_scenario;

typedef struct banc_empreinte {
	uint8_t port_ecrit[256];
	uint16_t port_valeur[256];
	uint32_t dma, interruptions;
	uint64_t ym_h, dac_h, total, h_zones[16], h_registres, h_ports, h_son, h_dac, long_commandes;
	int controle_ecrit;
	uint16_t controle_valeur;
} banc_empreinte;

static void banc_sections_ecrire(frontal_sections *s)
{
	banc_scenario b;
	banc_empreinte e;
	memset(&b, 0, sizeof(b));
	memset(&e, 0, sizeof(e));
	b.prochain = scenario.prochain;
	b.n_relachements = scenario.n_relachements;
	memcpy(b.actives, scenario.actives, sizeof(b.actives));
	memcpy(b.dsw_champs, scenario.dsw_champs, sizeof(b.dsw_champs));
	memcpy(b.tenus, scenario.tenus, sizeof(b.tenus));
	b.n_tenus = scenario.n_tenus;
	sections_ajouter(s, "banc.scn", &b, sizeof(b));
	sections_ajouter(s, "banc.rel", scenario.relachements, scenario.n_relachements * sizeof(m72_relachement));
	memcpy(e.port_ecrit, empreinte.port_ecrit, sizeof(e.port_ecrit));
	memcpy(e.port_valeur, empreinte.port_valeur, sizeof(e.port_valeur));
	e.dma = empreinte.dma;
	e.interruptions = empreinte.interruptions;
	e.ym_h = empreinte.ym_h;
	e.dac_h = empreinte.dac_h;
	e.total = empreinte.total;
	memcpy(e.h_zones, empreinte.h_zones, sizeof(e.h_zones));
	e.h_registres = empreinte.h_registres;
	e.h_ports = empreinte.h_ports;
	e.h_son = empreinte.h_son;
	e.h_dac = empreinte.h_dac;
	e.controle_ecrit = empreinte.controle_ecrit;
	e.controle_valeur = empreinte.controle_valeur;
	e.long_commandes = empreinte.long_commandes;
	sections_ajouter(s, "banc.emp", &e, sizeof(e));
	sections_ajouter(s, "banc.cmd", empreinte.commandes ? empreinte.commandes : "", empreinte.long_commandes);
}

static int banc_sections_lire(const uint8_t *bloc, size_t taille)
{
	char erreur[256];
	banc_scenario b;
	banc_empreinte e;
	size_t n = 0;
	if (sections_lire(bloc, taille, "banc.scn", &b, sizeof(b), erreur, sizeof(erreur)) != 0
		|| sections_lire(bloc, taille, "banc.emp", &e, sizeof(e), erreur, sizeof(erreur)) != 0)
	{
		fprintf(stderr, "reprendre : %s\n", erreur);
		return -1;
	}
	scenario.prochain = (size_t)b.prochain;
	memcpy(scenario.actives, b.actives, sizeof(b.actives));
	memcpy(scenario.dsw_champs, b.dsw_champs, sizeof(b.dsw_champs));
	memcpy(scenario.tenus, b.tenus, sizeof(b.tenus));
	scenario.n_tenus = b.n_tenus;
	const void *rel = sections_trouver(bloc, taille, "banc.rel", &n);
	if (n != b.n_relachements * sizeof(m72_relachement))
		return -1;
	if (b.n_relachements > scenario.capacite_relachements)
	{
		scenario.relachements = (m72_relachement *)realloc(scenario.relachements, n + 1);
		scenario.capacite_relachements = (size_t)b.n_relachements;
	}
	if (n)
		memcpy(scenario.relachements, rel, n);
	scenario.n_relachements = (size_t)b.n_relachements;
	memcpy(empreinte.port_ecrit, e.port_ecrit, sizeof(e.port_ecrit));
	memcpy(empreinte.port_valeur, e.port_valeur, sizeof(e.port_valeur));
	empreinte.dma = e.dma;
	empreinte.interruptions = e.interruptions;
	empreinte.ym_h = e.ym_h;
	empreinte.dac_h = e.dac_h;
	empreinte.total = e.total;
	memcpy(empreinte.h_zones, e.h_zones, sizeof(e.h_zones));
	empreinte.h_registres = e.h_registres;
	empreinte.h_ports = e.h_ports;
	empreinte.h_son = e.h_son;
	empreinte.h_dac = e.h_dac;
	empreinte.controle_ecrit = e.controle_ecrit;
	empreinte.controle_valeur = e.controle_valeur;
	const char *cmd = (const char *)sections_trouver(bloc, taille, "banc.cmd", &n);
	if (!cmd || n != e.long_commandes)
		return -1;
	if (n + 1 > empreinte.capacite_commandes)
	{
		empreinte.commandes = (char *)realloc(empreinte.commandes, n + 1);
		empreinte.capacite_commandes = n + 1;
	}
	memcpy(empreinte.commandes, cmd, n);
	empreinte.commandes[n] = 0;
	empreinte.long_commandes = n;
	return 0;
}

/* L'état au point de reprise : les sections de la machine et celles du banc, dans un vrai fichier d'état */
static void banc_ecrire_reprise(const char *chemin)
{
	char erreur[300];
	frontal_sections s;
	frontal_etat_entete t;
	size_t taille = 0;
	sections_ouvrir(&s);
	machine->disque_ecrire(NULL, &s);
	banc_sections_ecrire(&s);
	uint8_t *bloc = sections_prendre(&s, &taille);
	memset(&t, 0, sizeof(t));
	snprintf(t.jeu, sizeof(t.jeu), "%s", machine->cle);
	t.version_machine = machine->version_disque;
	t.date = (int64_t)time(NULL);
	t.trame = frontal_coeur_numero();
	if (!bloc || etat_fichier_ecrire(chemin, &t, image_pixels(), IMAGE_LARGEUR, IMAGE_HAUTEUR, bloc, taille, erreur,
		sizeof(erreur)) != 0)
	{
		fprintf(stderr, "sauver-reprise : %s\n", bloc ? erreur : "plus de mémoire");
		exit(1);
	}
	free(bloc);
	fprintf(stderr, "sauver-reprise : état pris au point de reprise après le VBLANK %u, %llu échantillons de son "
		"produits -> %s\n", frontal_coeur_numero(), (unsigned long long)son_m72_produits(), chemin);
}

/* --essai-disque : le fichier de l'état, dans le dossier de sortie */
static char fichier_essai[1100];
static long fichier_essai_max;           /* la taille du plus grand fichier d'état écrit par le banc */

static void banc_sauver(etat_banc *e, int disque)
{
	if (disque == 2)
	{
		/* le rembobinage : la machine reviendra par l'historique, le banc ne garde que ses comptes */
		e->taille_coeur = rembobinage_taille_etat();
		e->coeur = malloc(1);
	}
	else if (disque)
	{
		/* la pile de la coroutine en mémoire (ce processus) ; toute la machine dans un vrai fichier d'état */
		char erreur[300];
		frontal_sections s;
		size_t taille = 0;
		frontal_etat_entete t;
		e->taille_coeur = FRONTAL_PILE_ETAT;
		e->coeur = malloc(e->taille_coeur);
		if (!e->coeur || frontal_coeur_pile_sauver(e->coeur) != 0)
		{
			fprintf(stderr, "essai-disque : pile indisponible\n");
			exit(1);
		}
		sections_ouvrir(&s);
		machine->disque_ecrire(NULL, &s);
		uint8_t *bloc = sections_prendre(&s, &taille);
		memset(&t, 0, sizeof(t));
		snprintf(t.jeu, sizeof(t.jeu), "%s", machine->cle);
		t.version_machine = machine->version_disque;
		t.date = (int64_t)time(NULL);
		t.trame = frontal_coeur_numero();
		if (!bloc || etat_fichier_ecrire(fichier_essai, &t, image_pixels(), IMAGE_LARGEUR, IMAGE_HAUTEUR, bloc, taille,
			erreur, sizeof(erreur)) != 0)
		{
			fprintf(stderr, "essai-disque : %s\n", bloc ? erreur : "plus de mémoire");
			exit(1);
		}
		free(bloc);
		FILE *f = fopen(fichier_essai, "rb");
		if (f && fseek(f, 0, SEEK_END) == 0 && ftell(f) > fichier_essai_max)
			fichier_essai_max = ftell(f);
		if (f)
			fclose(f);
	}
	else
	{
		e->taille_coeur = frontal_coeur_etat_taille();
		e->coeur = malloc(e->taille_coeur);
		if (!e->coeur || frontal_coeur_etat_sauver(e->coeur, e->taille_coeur) != 0)
		{
			fprintf(stderr, "essai-etat : état indisponible\n");
			exit(1);
		}
	}
	e->numero = frontal_coeur_numero();
	e->scenario = scenario;
	e->relachements = (m72_relachement *)malloc(scenario.capacite_relachements * sizeof(m72_relachement) + 1);
	memcpy(e->relachements, scenario.relachements, scenario.n_relachements * sizeof(m72_relachement));
	e->empreinte = empreinte;
	e->commandes = (char *)malloc(empreinte.capacite_commandes + 1);
	if (empreinte.commandes)
		memcpy(e->commandes, empreinte.commandes, empreinte.long_commandes + 1);
}

static void banc_restaurer(const etat_banc *e, int disque)
{
	m72_relachement *relachements = scenario.relachements;
	char *commandes = empreinte.commandes;
	if (disque == 2)
	{
		/* recule d'autant de trames que l'aller : chaque trame reculée est rejouée pour son image, comme en jeu */
		const uint32_t depuis = frontal_coeur_numero();
		while (frontal_coeur_numero() > e->numero)
			if (rembobinage_reculer(rejouer_trame) != 0)
			{
				fprintf(stderr, "essai-rembobinage : historique épuisé au VBLANK %u (parti du %u, visé %u)\n",
					frontal_coeur_numero(), depuis, e->numero);
				exit(1);
			}
	}
	else if (disque)
	{
		char erreur[300];
		frontal_etat_entete t;
		size_t taille = 0;
		uint8_t *bloc = etat_fichier_lire(fichier_essai, machine->cle, &t, &taille, erreur, sizeof(erreur));
		if (!bloc || t.version_machine != machine->version_disque
			|| machine->disque_lire(NULL, bloc, taille, erreur, sizeof(erreur)) != 0
			|| frontal_coeur_pile_restaurer(e->coeur) != 0)
		{
			fprintf(stderr, "essai-disque : restauration refusée : %s\n", erreur);
			exit(1);
		}
		free(bloc);
	}
	else if (frontal_coeur_etat_restaurer(e->coeur, e->taille_coeur) != 0)
	{
		fprintf(stderr, "essai-etat : restauration refusée\n");
		exit(1);
	}
	/* le scénario et les accumulateurs de l'empreinte, dans leurs tampons d'aujourd'hui (assez grands) */
	scenario = e->scenario;
	if (scenario.capacite_relachements > e->scenario.capacite_relachements)
		scenario.capacite_relachements = e->scenario.capacite_relachements;
	scenario.relachements = relachements;
	memcpy(scenario.relachements, e->relachements, e->scenario.n_relachements * sizeof(m72_relachement));
	const size_t capacite = empreinte.capacite_commandes;
	empreinte = e->empreinte;
	empreinte.commandes = commandes;
	empreinte.capacite_commandes = capacite;
	if (commandes && e->empreinte.commandes)
		memcpy(commandes, e->commandes, e->empreinte.long_commandes + 1);
}

static char *lire_morceau(FILE *f, long debut, long fin)
{
	char *t = (char *)malloc((size_t)(fin - debut) + 1);
	fflush(f);
	FILE *g = f;
	const long ici = ftell(g);
	fseek(g, debut, SEEK_SET);
	const size_t n = fread(t, 1, (size_t)(fin - debut), g);
	t[n] = 0;
	fseek(g, ici, SEEK_SET);
	return t;
}

static char *lire_tout(FILE *f)
{
	fflush(f);
	const long fin = ftell(f);
	char *t = (char *)malloc((size_t)fin + 1);
	rewind(f);
	const size_t n = fread(t, 1, (size_t)fin, f);
	t[n] = 0;
	return t;
}

/* ---- la boucle du rejeu ---- */

static int rejouer(const options_rejeu *o, const char *roms)
{
	char chemin[4096], erreur[1024];
	m72_carte *carte = jeu_m72_carte();
	if (machine->charger(NULL, roms, erreur, sizeof(erreur)) != 0)
	{
		fprintf(stderr, "ROM : %s\n", erreur);
		return 1;
	}
	if (creer_dossier(o->sortie) != 0)
	{
		fprintf(stderr, "%s : impossible de créer le dossier\n", o->sortie);
		return 1;
	}
	if (m72_scenario_lire(&scenario, o->scenario, erreur, sizeof(erreur)) != 0)
	{
		fprintf(stderr, "%s\n", erreur);
		return 1;
	}
	if (jeu->modele != M72_MODELE_M72)
	{
		m72_scenario_modele(&scenario, jeu->modele);
		if (jeu->modele == M72_MODELE_M72_8751)
			m72_scenario_repos(&scenario, (uint16_t)jeu->dsw_repos);
	}
	/* les zones et les témoins de l'oracle du jeu (tools/game_profile.py) */
	m72_empreinte_initialiser(&empreinte, jeu->zones, jeu->n_zones, jeu->temoins, jeu->n_temoins);
	if (jeu->modele == M72_MODELE_M84)
		m72_empreinte_m84(&empreinte);
	else if (jeu->modele == M72_MODELE_M72_8751)
		m72_empreinte_8751(&empreinte);
	snprintf(chemin, sizeof(chemin), "%s/hashes.txt", o->sortie);
	hashes = fopen(chemin, "w+b");
	snprintf(chemin, sizeof(chemin), "%s/details.txt", o->sortie);
	details = fopen(chemin, "w+b");
	if (!hashes || !details)
	{
		fprintf(stderr, "%s : impossible d'écrire\n", o->sortie);
		return 1;
	}
	m72_empreinte_entete(&empreinte, details);
	snprintf(chemin, sizeof(chemin), "%s/images.txt", o->sortie);
	images = ouvrir(chemin);
	if (o->memoire)
	{
		snprintf(chemin, sizeof(chemin), "%s/memoire.txt", o->sortie);
		memoire = ouvrir(chemin);
	}
	if (o->interruptions)
		journal_int = ouvrir(o->interruptions);
	if (o->rep)
		journal_rep = ouvrir(o->rep);
	if (o->temoin_trame)
		temoin_trame = ouvrir(o->temoin_trame);
	if (o->wav_natif)
		son_m72_wav_natif(ouvrir(o->wav_natif));
	if (o->journal_ym)
		son_m72_journal_ym(ouvrir(o->journal_ym));
	if (o->journal_son)
		son_m72_journal(ouvrir(o->journal_son));
	if (o->wav_sortie)
	{
		wav_sortie = ouvrir(o->wav_sortie);
		son_entete_wav(wav_sortie, 48000, 1, 0);
		son_sortie_preparer(machine->frequence_son, 48000);
	}
	frontal_fiche fiche;
	if (fiche_lire(&fiche, jeu->fiche, erreur, sizeof(erreur)) != 0)
	{
		fprintf(stderr, "%s\n", erreur);
		return 1;
	}
	if (o->scores && scores_rejeu(machine, &fiche, o->scores) != 0)
	{
		fprintf(stderr, "%s : tableau des scores illisible\n", o->scores);
		return 1;
	}
	/* l'entraînement du frontal : les mêmes réglages que dans le fichier (« entrainement.QUOI = VALEUR ») */
	static frontal_reglages regl_entrainement;
	if (o->recettes)
	{
		frontal_contexte_reglages cr = { machine, &fiche, NULL };
		reglages_brancher(&cr);
		recettes_defaut(&regl_entrainement.entrainement);
		recettes_brancher(machine, &fiche);
		char liste[512];
		snprintf(liste, sizeof(liste), "%s", o->recettes);
		for (char *p = strtok(liste, ","); p; p = strtok(NULL, ","))
		{
			char *egal = strchr(p, '=');
			if (!egal || (*egal = 0, reglages_lire_entrainement(&regl_entrainement, p, egal + 1) != 0))
			{
				fprintf(stderr, "--recettes : « %s » refusé\n", p);
				return 1;
			}
		}
	}

	/* (bonus) le journal des succès : les évènements et les succès de la fiche, lus dans la mémoire à chaque VBLANK */
	static frontal_recettes_choix sans_recette;
	FILE *journal_succes = NULL;
	if (o->journal_succes)
	{
		char erreur_succes[300];
		if (!o->recettes)
		{
			recettes_defaut(&sans_recette);
			recettes_brancher(machine, &fiche);
		}
		infos_brancher(machine, &fiche);
		if (succes_brancher(machine, jeu->fiche, o->sortie, erreur_succes, sizeof(erreur_succes)) != 0)
		{
			fprintf(stderr, "--journal-succes : %s\n", erreur_succes);
			return 1;
		}
		journal_succes = fopen(o->journal_succes, "w");
		if (!journal_succes)
		{
			fprintf(stderr, "--journal-succes : %s : impossible d'écrire\n", o->journal_succes);
			return 1;
		}
		succes_journal(journal_succes);
		succes_mise_sous_tension();
	}

	/* le banc de l'état : les VBLANK où prendre l'état, et la longueur de l'aller et retour */
	uint32_t points[64], longueur = 0;
	int n_points = 0;
	snprintf(fichier_essai, sizeof(fichier_essai), "%s/essai.etat", o->sortie);
	if (o->essai_etat)
	{
		const char *p = o->essai_etat;
		while (*p && *p != ':' && n_points < 64)
		{
			points[n_points++] = (uint32_t)strtoul(p, (char **)&p, 10);
			if (*p == ',')
				p++;
		}
		longueur = *p == ':' ? (uint32_t)strtoul(p + 1, NULL, 10) : 100;
	}

	if (o->gains_son)
	{
		/* (comme le réglage du menu : le flot de sortie seulement) */
		const double m = strtod(o->gains_son, NULL);
		const char *virgule = strchr(o->gains_son, ',');
		const double v = virgule ? strtod(virgule + 1, NULL) : 0.0;
		son_m72_gains((float)pow(10.0, m / 20.0), (float)pow(10.0, v / 20.0));
	}
	if (o->journal_commandes)
		journal_commandes = ouvrir(o->journal_commandes);
	machine_m72_ecoutes ecoutes = { sur_empreinte, sur_port, sur_port_z80, NULL, 0, sur_mcu };
	if (o->lectures_rom || o->poison)
	{
		/* (épreuves) */
		const size_t mots = M72_TAILLE_ROM_MAX / 2;
		lecture_premiere = (uint32_t *)calloc(mots, sizeof(uint32_t));
		lecture_derniere = (uint32_t *)calloc(mots, sizeof(uint32_t));
		lecture_lecteur = (uint32_t *)calloc(mots, sizeof(uint32_t));
		lecture_dernier_lecteur = (uint32_t *)calloc(mots, sizeof(uint32_t));
		empoisonne = (uint8_t *)calloc(mots, 1);
		if (!lecture_premiere || !lecture_derniere || !lecture_lecteur || !lecture_dernier_lecteur || !empoisonne)
		{
			fprintf(stderr, "épreuves : plus de mémoire\n");
			return 1;
		}
		ecoutes.lecture = sur_lecture_rom;
		ecoutes.lecture_fin = M72_TAILLE_ROM_MAX - 2;
		if (o->poison)
		{
			poison_trame = (uint32_t)strtoul(o->poison, NULL, 10);
			if (!strchr(o->poison, ':'))
				usage();
			snprintf(chemin, sizeof(chemin), "%s/poison.txt", o->sortie);
			journal_poison = ouvrir(chemin);
			fprintf(journal_poison, "# lecture d'un mot empoisonné : VBLANK, mot, PS:IP du lecteur\n");
		}
	}
	machine_m72_rejeu(&ecoutes);
	/* posé avant la mise sous tension : la machine le repose après elle et après chaque état relu (--processeur 1
	 * passe par le même chemin que le menu, qui le pose toujours) */
	if (o->processeur && !o->processeur_vblank)
		machine->accelerer(NULL, o->processeur);
	v30.ecoute_interruption = sur_interruption;
	v30.ecoute_rep = sur_rep;
	/* jeu->dsw_repos au départ, comme MAME et le banc : le scénario règle les interrupteurs lui-même */
	if (o->reprendre)
	{
		/* lot F2a : la partie repart d'un état sur disque, à son point de reprise */
		frontal_etat_entete t;
		size_t taille = 0;
		uint8_t *bloc = etat_fichier_lire(o->reprendre, machine->cle, &t, &taille, erreur, sizeof(erreur));
		if (!bloc || frontal_coeur_ouvrir_reprise(machine, jeu->dsw_repos, bloc, taille, erreur,
			sizeof(erreur)) != 0 || banc_sections_lire(bloc, taille) != 0)
		{
			fprintf(stderr, "reprendre : %s\n", erreur);
			return 1;
		}
		fprintf(stderr, "reprendre : %s, pris après le VBLANK %u ; %llu échantillons de son déjà produits\n",
			o->reprendre, t.trame, (unsigned long long)son_m72_produits());
		free(bloc);
	}
	else if (frontal_coeur_ouvrir(machine, jeu->dsw_repos) != 0)
		return 1;
	uint32_t trame_reprise = 0;
	char fichier_reprise[1100] = "";
	if (o->sauver_reprise)
	{
		trame_reprise = (uint32_t)strtoul(o->sauver_reprise, NULL, 10);
		const char *deux = strchr(o->sauver_reprise, ':');
		snprintf(fichier_reprise, sizeof(fichier_reprise), "%s", deux ? deux + 1 : "reprise.etat");
	}
	if (o->entrainement)
		jeu->greffon->brancher(NULL);
	/* lot F3 : le temps du frontal (vitesse, son, run-ahead) */
	FILE *images_vues = NULL;
	uint64_t avances = 0;
	double secondes_avance = 0.0, avance_max = 0.0;
	if (o->run_ahead || o->vitesse || o->rythme)
	{
		if (o->run_ahead && (o->essai_etat || o->sauver_reprise))
		{
			fprintf(stderr, "--run-ahead : pas avec --essai-etat, --essai-disque, --essai-rembobinage ni "
				"--sauver-reprise\n");
			return 2;
		}
		if (o->vitesse && lire_calendrier(o->vitesse) != 0)
		{
			fprintf(stderr, "--vitesse : « %s » illisible\n", o->vitesse);
			return 2;
		}
		if (temps_ouvrir(machine, 48000) != 0)
			return 1;
		temps_regler(vitesse_depart, 300, o->run_ahead);
		if (o->run_ahead)
		{
			snprintf(chemin, sizeof(chemin), "%s/images_vues.txt", o->sortie);
			images_vues = ouvrir(chemin);
		}
	}
	Uint64 echeance = SDL_GetPerformanceCounter();
	if (o->essai_disque == 2 && rembobinage_ouvrir(machine, 4096, (size_t)1 << 30) != 0)
	{
		fprintf(stderr, "essai-rembobinage : rembobinage indisponible\n");
		return 1;
	}
	uint32_t recettes_ecrites = 0;
	double secondes_retenir = 0.0;
	uint32_t trames_retenues = 0;
	size_t octets_max = 0;

	const clock_t debut = clock();
	int code = 0, prochain_point = 0, essais_egaux = 0, essais = 0;
	etat_banc banc;
	uint32_t fin_essai = 0;
	memset(&banc, 0, sizeof(banc));
	double secondes_sauver = 0.0, secondes_restaurer = 0.0;
	size_t taille_max = 0, pile_max = 0;
	/* l'étude des points de reprise : au VBLANK, le V30 est-il dans sa boucle de fond (le point d'attente du jeu ;
	 * R-Type : 0040:00D0 à 0040:00DD), sans interruption en cours (SP à sa valeur de la boucle) ? */
	uint32_t reprise_oui = 0, reprise_non = 0, sans_reprise = 0, sans_reprise_max = 0;
	uint16_t sp_fond = 0;
	for (;;)
	{
		const uint32_t numero = frontal_coeur_trame(&code);
		if (!numero)
			break;
		if (n_calendrier)
			appliquer_calendrier(numero, o->run_ahead);
		if (o->rythme)
		{
			/* (lot F3) au rythme réel de la vitesse, comme le jeu calé sur son horloge */
			echeance += (Uint64)((double)SDL_GetPerformanceFrequency() / (machine->frequence_trames
				* temps_facteur()));
			for (;;)
			{
				const Uint64 maintenant = SDL_GetPerformanceCounter();
				if (maintenant >= echeance)
					break;
				const Uint64 reste = (echeance - maintenant) * 1000u / SDL_GetPerformanceFrequency();
				if (reste > 1)
					SDL_Delay((Uint32)(reste - 1));
			}
		}
		if (o->processeur && o->processeur_vblank && numero == o->processeur_vblank)
			machine->accelerer(NULL, o->processeur);
		if (o->poison && !poison_pose && numero >= poison_trame && !frontal_coeur_au_point_de_reprise())
		{
			const long n = poser_poison(carte, strchr(o->poison, ':') + 1);
			if (n < 0)
			{
				fprintf(stderr, "poison : plages illisibles (%s)\n", strchr(o->poison, ':') + 1);
				return 1;
			}
			fprintf(stderr, "poison : %ld octets de la ROM remplacés par 0xCC à la fin du VBLANK %u\n", n, numero);
		}
		if (frontal_coeur_au_point_de_reprise())
		{
			/* en pleine trame, au point de reprise demandé : l'état sur disque, puis la trame continue */
			banc_ecrire_reprise(fichier_reprise);
			continue;
		}
		if (n_points)
		{
			const int dans_boucle = v30.ps == jeu->boucle_ps && v30.ip >= jeu->boucle_ip_debut
				&& v30.ip <= jeu->boucle_ip_fin;
			if (dans_boucle && !sp_fond)
				sp_fond = v30.sp;
			if (dans_boucle && v30.sp == sp_fond)
			{
				reprise_oui++;
				sans_reprise = 0;
			}
			else if (sp_fond)
			{
				/* (le démarrage, avant que la boucle de fond ne tourne, ne compte pas) */
				reprise_non++;
				if (++sans_reprise > sans_reprise_max)
					sans_reprise_max = sans_reprise;
			}
		}
		prendre_son();
		/* l'empreinte de l'image, calculée une fois (393 Ko à parcourir) */
		const uint64_t empreinte_image = image_empreinte();
		empreinte_images = (empreinte_images ^ empreinte_image) * M72_FNV_PREMIER;
		if (!banc.vrai_hashes)
			fprintf(images, "%u %016llx\n", numero, (unsigned long long)empreinte_image);
		if (o->entrainement)
			jeu->greffon->trame(NULL, numero);
		if (memoire)
			memoire_relever(o->memoire, numero);
		if (o->images_brutes)
		{
			/* « 100,200,300 » : écrire ces images (pour les regarder ; elles ne vont jamais dans git) */
			const char *p = o->images_brutes;
			while (*p)
			{
				char *fin;
				const unsigned long n = strtoul(p, &fin, 10);
				if (n == numero)
				{
					snprintf(chemin, sizeof(chemin), "%s/image_%u.ppm", o->sortie, numero);
					FILE *ppm = ouvrir(chemin);
					const uint32_t *px = image_pixels();
					fprintf(ppm, "P6\n%d %d\n255\n", IMAGE_LARGEUR, IMAGE_HAUTEUR);
					for (int i = 0; i < IMAGE_LARGEUR * IMAGE_HAUTEUR; i++)
					{
						const uint8_t rvb[3] = { (uint8_t)(px[i] >> 16), (uint8_t)(px[i] >> 8), (uint8_t)px[i] };
						fwrite(rvb, 1, 3, ppm);
					}
					fclose(ppm);
				}
				p = *fin == ',' ? fin + 1 : fin;
				if (fin == p && !*p)
					break;
				if (*fin != ',' && *fin)
					break;
			}
		}
		if (o->scores)
			scores_trame(numero);
		if (numero >= scenario.fin)
			break;
		m72_scenario_vblank(&scenario, carte, numero);
		if (o->son_commandes)
		{
			/* (bonus) les commandes du jukebox, posées comme les entrées : à la fin du VBLANK */
			const char *p = o->son_commandes;
			while (*p)
			{
				char *fin;
				const unsigned long v = strtoul(p, &fin, 0);
				if (*fin != ':')
					break;
				const unsigned long c = strtoul(fin + 1, &fin, 0);
				if (v == numero)
					machine->son_commande(NULL, (uint8_t)c);
				p = *fin == ',' ? fin + 1 : fin;
				if (*fin != ',')
					break;
			}
		}
		if (trame_reprise && numero == trame_reprise && !frontal_coeur_demander_reprise())
		{
			fprintf(stderr, "sauver-reprise : cette borne ne sait pas s'arrêter à un point de reprise\n");
			return 1;
		}
		if (o->recettes && recettes_trame(&regl_entrainement.entrainement, numero))
			recettes_ecrites++;
		if (journal_succes)
		{
			if (!o->recettes)
				recettes_trame(&sans_recette, numero);
			succes_trame(numero, recettes_partie_commence(), machine->dsw_repos);
		}
		if (o->run_ahead)
		{
			/* lot F3 : entrées posées, les trames d'avance par le chemin du jeu ; l'image vue de la trame, et les
			 * entrées posées (la comparaison saura où elles sont restées les mêmes) */
			const clock_t t0 = clock();
			const int r = temps_run_ahead(frontal_coeur_trame);
			const double s = (double)(clock() - t0) / CLOCKS_PER_SEC;
			if (r < 0)
			{
				fprintf(stderr, "run-ahead : l'état n'a pas pu être pris ou remis (VBLANK %u)\n", numero);
				return 1;
			}
			secondes_avance += s;
			if (s > avance_max)
				avance_max = s;
			avances++;
			const m72_carte *posees = jeu_m72_carte();
			if (temps_image())
				fprintf(images_vues, "%u %016llx %04x %04x %04x\n", numero, (unsigned long long)m72_fnv(temps_image(),
					(size_t)IMAGE_LARGEUR * IMAGE_HAUTEUR * 4u, M72_FNV_BASE), posees->entrees_posees[0],
					posees->entrees_posees[1], posees->entrees_posees[2]);
			else
				fprintf(images_vues, "%u - %04x %04x %04x\n", numero, posees->entrees_posees[0],
					posees->entrees_posees[1], posees->entrees_posees[2]);
		}
		if (o->essai_disque == 2)
		{
			/* le rembobinage retient la trame, entrées posées */
			const clock_t t0 = clock();
			rembobinage_retenir();
			secondes_retenir += (double)(clock() - t0) / CLOCKS_PER_SEC;
			trames_retenues++;
			if (rembobinage_octets() > octets_max)
				octets_max = rembobinage_octets();
		}

		/* le banc de l'état */
		if (fin_essai && numero == fin_essai)
		{
			if (banc.vrai_hashes)
			{
				/* le second passage est fini : les deux passages doivent être égaux */
				char *a = lire_morceau(banc.vrai_hashes, banc.position_hashes, ftell(banc.vrai_hashes));
				char *b = lire_tout(hashes);
				char *c = lire_morceau(banc.vrai_details, banc.position_details, ftell(banc.vrai_details));
				char *d = lire_tout(details);
				const uint64_t son_second = empreinte_son, images_second = empreinte_images;
				const int egal = !strcmp(a, b) && !strcmp(c, d) && son_second == banc.empreinte_son
					&& images_second == banc.empreinte_images;
				fprintf(stderr, "essai-etat : VBLANK %u à %u : %s (carte %s, images %s, son %s)\n",
					points[prochain_point - 1], fin_essai, egal ? "égal" : "DIFFÉRENT", !strcmp(a, b) && !strcmp(c, d)
					? "égale" : "différente", images_second == banc.empreinte_images ? "égales" : "différentes",
					son_second == banc.empreinte_son ? "égal" : "différent");
				essais++;
				essais_egaux += egal;
				fclose(hashes);
				fclose(details);
				hashes = banc.vrai_hashes;
				details = banc.vrai_details;
				banc.vrai_hashes = banc.vrai_details = NULL;
				free(a);
				free(b);
				free(c);
				free(d);
				free(banc.coeur);
				free(banc.relachements);
				free(banc.commandes);
				memset(&banc, 0, sizeof(banc));
				fin_essai = 0;
			}
			else
			{
				/* fin du premier passage : on retient son son, on remet l'état de K, et on refait les D trames en
				 * écrivant les empreintes à part */
				const uint64_t son_premier = empreinte_son, images_premier = empreinte_images;
				const clock_t t0 = clock();
				banc_restaurer(&banc, o->essai_disque);
				secondes_restaurer += (double)(clock() - t0) / CLOCKS_PER_SEC;
				banc.empreinte_son = son_premier;
				banc.empreinte_images = images_premier;
				empreinte_son = empreinte_images = M72_FNV_BASE;
				banc.vrai_hashes = hashes;
				banc.vrai_details = details;
				hashes = tmpfile();
				details = tmpfile();
			}
		}
		while (!fin_essai && prochain_point < n_points && points[prochain_point] < numero)
			prochain_point++;             /* un point tombé pendant l'aller et retour précédent : sauté */
		if (!fin_essai && prochain_point < n_points && numero == points[prochain_point])
		{
			const clock_t t0 = clock();
			banc_sauver(&banc, o->essai_disque);
			secondes_sauver += (double)(clock() - t0) / CLOCKS_PER_SEC;
			if (banc.taille_coeur > taille_max)
				taille_max = banc.taille_coeur;
			banc.position_hashes = ftell(hashes);
			banc.position_details = ftell(details);
			{
				const size_t taille_machine = o->essai_disque ? 0 : machine->etat_taille(NULL);
				const size_t pile = banc.taille_coeur > taille_machine ? banc.taille_coeur - taille_machine : 0;
				if (pile > pile_max)
					pile_max = pile;
			}
			/* le son et les images du premier passage se comptent à partir d'ici */
			empreinte_son = empreinte_images = M72_FNV_BASE;
			fin_essai = numero + longueur;
			prochain_point++;
		}
	}
	const double secondes = (double)(clock() - debut) / CLOCKS_PER_SEC;
	frontal_coeur_fermer();
	if (o->essai_disque == 2)
		fprintf(stderr, "essai-rembobinage : %u trames gardées à la fin, %.1f Mo\n", rembobinage_trames(),
			(double)rembobinage_octets() / 1048576.0);

	fclose(hashes);
	fclose(details);
	fclose(images);
	if (memoire)
		fclose(memoire);
	snprintf(chemin, sizeof(chemin), "%s/fin.txt", o->sortie);
	FILE *f = ouvrir(chemin);
	fprintf(f, "vblank=%u interruptions=%u\n", carte->vblanks, empreinte.interruptions);
	fclose(f);
	if (journal_int)
		fclose(journal_int);
	if (journal_rep)
		fclose(journal_rep);
	if (temoin_trame)
		fclose(temoin_trame);
	if (journal_commandes)
		fclose(journal_commandes);
	son_m72_fermer();
	if (wav_sortie)
	{
		fseek(wav_sortie, 0, SEEK_SET);
		son_entete_wav(wav_sortie, 48000, 1, octets_sortie);
		fclose(wav_sortie);
	}
	fprintf(stderr, "vblank=%u interruptions=%u ; %llu tranches, %llu abandons, %llu REP coupés\n", carte->vblanks,
		empreinte.interruptions, (unsigned long long)carte->ord.tranches, (unsigned long long)carte->ord.abandons,
		(unsigned long long)v30.rep_coupes);
	if (o->recettes)
		fprintf(stderr, "recettes : l'entraînement a écrit à %u trames\n", recettes_ecrites);
	if (images_vues)
	{
		fclose(images_vues);
		fprintf(stderr, "run-ahead : %d trames d'avance après chacune des %llu trames ; %.3f ms en moyenne (état pris et "
			"remis compris), %.3f ms au plus\n", o->run_ahead, (unsigned long long)avances,
			avances ? 1000.0 * secondes_avance / (double)avances : 0.0, 1000.0 * avance_max);
	}
	if (o->run_ahead || o->vitesse || o->rythme)
	{
		temps_bilan_son b;
		temps_son_bilan(&b);
		fprintf(stderr, "temps : son de sortie, %llu paires ; plus grand saut %d en régime, %d dans les 40 ms d'un "
			"changement (%llu changements)\n", (unsigned long long)b.paires, b.saut_regime, b.saut_changement,
			(unsigned long long)b.changements);
		temps_fermer();
	}
	fprintf(stderr, "rejeu : %.2f s, %.0f trames par seconde ; %llu échantillons de son%s%s\n", secondes,
		secondes > 0 ? carte->vblanks / secondes : 0.0, (unsigned long long)son_m72_produits(),
		o->entrainement ? " ; affichage d'entraînement calculé à chaque trame" : "",
		o->scores ? " ; tableau des scores remis" : "");
	if (n_points && o->essai_disque == 2)
		fprintf(stderr, "essai-rembobinage : %d allers et retours égaux sur %d (recul de %u trames, chacune rejouée pour "
			"son image) ; état entier de %zu octets ; retenir une trame %.3f ms en moyenne ; reculer %.3f ms par trame "
			"en moyenne ; différences gardées : %.1f Mo au plus (%.1f Ko par trame)\n", essais_egaux, essais, longueur,
			rembobinage_taille_etat(), trames_retenues ? 1000.0 * secondes_retenir / trames_retenues : 0.0,
			essais ? 1000.0 * secondes_restaurer / essais / longueur : 0.0, (double)octets_max / 1048576.0,
			rembobinage_trames() ? (double)rembobinage_octets() / rembobinage_trames() / 1024.0 : 0.0);
	else if (n_points && o->essai_disque)
		fprintf(stderr, "essai-disque : %d allers et retours égaux sur %d ; fichier d'état de %ld octets au plus (avec "
			"sa vignette) ; prise et écriture %.3f ms, lecture et remise %.3f ms en moyenne\n", essais_egaux, essais,
			fichier_essai_max, essais ? 1000.0 * secondes_sauver / essais : 0.0,
			essais ? 1000.0 * secondes_restaurer / essais : 0.0);
	else if (n_points)
	{
		fprintf(stderr, "%s : %d allers et retours égaux sur %d ; état de %zu octets au plus, dont %zu de pile "
			"et de registres ; prise %.3f ms, remise %.3f ms en moyenne\n", o->essai_disque ? "essai-disque"
			: "essai-etat", essais_egaux, essais, taille_max, pile_max,
			essais ? 1000.0 * secondes_sauver / essais : 0.0, essais ? 1000.0 * secondes_restaurer / essais : 0.0);
		fprintf(stderr, "essai-etat : au VBLANK, après le démarrage, le V30 attend dans sa boucle de fond (SP %04X) %u fois "
			"sur %u ; au plus %u trames de suite sans ce point de reprise\n", sp_fond, reprise_oui,
			reprise_oui + reprise_non, sans_reprise_max);
	}
	if (o->lectures_rom || o->poison)
	{
		/* (épreuves) */
		if (o->lectures_rom && ecrire_lectures_rom(carte, o->lectures_rom) != 0)
			code = 1;
		if (journal_poison)
		{
			fclose(journal_poison);
			fprintf(stderr, "poison : %llu lectures de mots empoisonnés%s\n", (unsigned long long)lectures_empoisonnees,
				poison_pose ? "" : " (poison jamais posé)");
		}
		if (v30.interpretees)
			fprintf(stderr, "interpréteur de secours : %llu instructions en %llu prises de main, de %05X à %05X\n",
				(unsigned long long)v30.interpretees, (unsigned long long)v30.interpretations,
				v30.interpretee_min, v30.interpretee_max);
		else
			fprintf(stderr, "interpréteur de secours : 0 instruction\n");
	}
	m72_empreinte_liberer(&empreinte);
	m72_scenario_liberer(&scenario);
	if (code)
		return code;
	return n_points && essais_egaux != essais ? 6 : 0;
}

/* ======================================================================================================== */

int jeu_m72_lancer(const jeu_m72 *j, int argc, char *argv[])
{
	options_rejeu o;
	const char *roms = NULL, *reglages = NULL;
	memset(&o, 0, sizeof(o));
	machine_m72_preparer(j);
	jeu = j;
	machine = jeu_m72_machine();
	/* le rejeu a ses options ; tout le reste va au frontal */
	for (int i = 1; i < argc; i++)
		if (!strcmp(argv[i], "--scenario"))
		{
			for (int k = 1; k < argc; k++)
			{
				const char *a = argv[k];
#define SUIVANT() (k + 1 < argc ? argv[++k] : (usage(), (char *)NULL))
				if (!strcmp(a, "--scenario")) o.scenario = SUIVANT();
				else if (!strcmp(a, "--sortie")) o.sortie = SUIVANT();
				else if (!strcmp(a, "--roms")) roms = SUIVANT();
				else if (!strcmp(a, "--reglages")) reglages = SUIVANT();
				else if (!strcmp(a, "--interruptions")) o.interruptions = SUIVANT();
				else if (!strcmp(a, "--rep")) o.rep = SUIVANT();
				else if (!strcmp(a, "--temoin-trame")) o.temoin_trame = SUIVANT();
				else if (!strcmp(a, "--wav-natif")) o.wav_natif = SUIVANT();
				else if (!strcmp(a, "--wav-sortie")) o.wav_sortie = SUIVANT();
				else if (!strcmp(a, "--journal-ym") && !jeu->haut_parleur) o.journal_ym = SUIVANT();
				else if (!strcmp(a, "--journal-son") && jeu->haut_parleur) o.journal_son = SUIVANT();
				else if (!strcmp(a, "--gains-son") && jeu->haut_parleur) o.gains_son = SUIVANT();
				else if (!strcmp(a, "--lectures-rom")) o.lectures_rom = SUIVANT();
				else if (!strcmp(a, "--poison")) o.poison = SUIVANT();
				else if (!strcmp(a, "--son-commandes")) o.son_commandes = SUIVANT();
				else if (!strcmp(a, "--journal-commandes")) o.journal_commandes = SUIVANT();
				else if (!strcmp(a, "--scores")) o.scores = SUIVANT();
				else if (!strcmp(a, "--essai-etat")) o.essai_etat = SUIVANT();
				else if (!strcmp(a, "--essai-disque"))
				{
					o.essai_etat = SUIVANT();
					o.essai_disque = 1;
				}
				else if (!strcmp(a, "--essai-rembobinage"))
				{
					o.essai_etat = SUIVANT();
					o.essai_disque = 2;
				}
				else if (!strcmp(a, "--ppm")) o.images_brutes = SUIVANT();
				else if (!strcmp(a, "--memoire")) o.memoire = SUIVANT();
				else if (!strcmp(a, "--recettes")) o.recettes = SUIVANT();
				else if (!strcmp(a, "--journal-succes")) o.journal_succes = SUIVANT();
				else if (!strcmp(a, "--sauver-reprise")) o.sauver_reprise = SUIVANT();
				else if (!strcmp(a, "--reprendre")) o.reprendre = SUIVANT();
				else if (!strcmp(a, "--entrainement") && jeu->greffon) o.entrainement = 1;
				else if (!strcmp(a, "--run-ahead"))
				{
					o.run_ahead = atoi(SUIVANT());
					if (o.run_ahead < 1 || o.run_ahead > TEMPS_RUN_AHEAD_MAX)
						usage();
				}
				else if (!strcmp(a, "--vitesse")) o.vitesse = SUIVANT();
				else if (!strcmp(a, "--rythme")) o.rythme = 1;
				else if (!strcmp(a, "--processeur"))
				{
					const char *v = SUIVANT();
					o.processeur = atoi(v);
					if (o.processeur < 1 || o.processeur > 4)
						usage();
					if (strchr(v, '@'))
						o.processeur_vblank = (uint32_t)strtoul(strchr(v, '@') + 1, NULL, 10);
				}
				else usage();
#undef SUIVANT
			}
			if (!o.sortie)
				usage();
			char chemin[1024];
			if (!roms)
				frontal_chemin_roms(machine, reglages, chemin, sizeof(chemin));
			return rejouer(&o, roms ? roms : chemin);
		}
	const frontal_jeu fj = { machine, jeu->fiche, jeu->greffon, NULL };
	return frontal_lancer(&fj, argc, argv);
}

/* ======================================================================================================== */
/* La collection (frontal_lancer_jeux)                                                                        */
/* ======================================================================================================== */

static void collection_preparer(const void *description)
{
	jeu = (const jeu_m72 *)description;
	machine_m72_preparer(jeu);
	machine = jeu_m72_machine();
}

static int collection_lancer(const void *description, int argc, char **argv)
{
	return jeu_m72_lancer((const jeu_m72 *)description, argc, argv);
}

frontal_collection_jeu jeu_m72_collection(const jeu_m72 *j)
{
	const frontal_collection_jeu c = { j->cle, { jeu_m72_machine(), j->fiche, j->greffon, NULL }, j, collection_preparer,
		collection_lancer };
	return c;
}
