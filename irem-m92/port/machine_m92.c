/*
 * irem-m92/port : la machine d'un jeu de la famille M92 pour le frontal (voir machine_m92.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les entrées suivent INPUT_PORTS m92_2player de m92.cpp (actifs bas) : P1_P2, joueur 1 en bits 0-7 (droite 0x01, gauche
 * 0x02, bas 0x04, haut 0x08, bouton 2 0x40, bouton 1 0x80), joueur 2 en bits 8-15 ; COINS_DSW3, départ 1 et 2 (0x01, 0x02),
 * pièce 1 et 2 (0x04, 0x08), Service 1 (0x10) et Service (0x20). Les interrupteurs DIP sont propres à chaque jeu.
 *
 * La carte M92 a deux processeurs traduits : le V33 (le programme, sur la pile de la coroutine du frontal) et le V35 (le son,
 * sur une seconde coroutine que le runtime de nec.c crée lui-même). Le V35 est le même runtime compilé une seconde fois, ses
 * symboles renommés v35* (construire_jeu.sh), ses programmes v35p_*.
 */
#include "machine_m92.h"

#include "image_m92.h"
#include "son_m92.h"

#include "irem/m92_etat.h"
#include "irem/son.h"
#include "frontal/textes.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Défauts injectés des épreuves (rtypeleo/tools/defauts_etat.sh), construits à part avec EN_PLUS=-DETAT_DEFAUT=n : l'état en mémoire
 * oublie 1 la pile du V35, 2 le son, 3 l'image, 4 la carte ; l'état sur disque, 5 l'état interne du V35. 0 dans le jeu. */
#ifndef ETAT_DEFAUT
#define ETAT_DEFAUT 0
#endif

/* Le runtime du V35 (nec.c, -DNEC_V35, renommé) : voir arcrecomp/irem/reference/m92ref.cpp */
extern v30_etat v35;
void v35_brancher(m92_carte *carte, const v30_entree *entrees, size_t nombre_entrees, const uint8_t *table);
int v35_brancher_reprise(m92_carte *carte, const v30_entree *entrees, size_t nombre_entrees, const uint8_t *table,
	const v30_reprise *reprises, size_t nombre_reprises, const v30_etat *sauve);
size_t v35_v35_taille(void);
void v35_v35_sauver(void *tampon);
void v35_v35_restaurer(const void *tampon);
size_t v35_v35_pile_taille(void);
size_t v35_v35_pile_taille_de(const void *tampon);
void v35_v35_pile_sauver(void *tampon);
int v35_v35_pile_restaurer(const void *tampon);

static const jeu_m92 *jeu;
static frontal_machine machine;
static m92_carte carte;
static uint8_t *regions[JEU_M92_REGIONS];
static machine_m92_ecoutes rejeu;

const jeu_m92 *jeu_m92_actif(void)
{
	return jeu;
}

const frontal_machine *jeu_m92_machine(void)
{
	return &machine;
}

m92_carte *jeu_m92_carte(void)
{
	return &carte;
}

void machine_m92_rejeu(const machine_m92_ecoutes *e)
{
	if (e)
		rejeu = *e;
	else
		memset(&rejeu, 0, sizeof(rejeu));
}

/* ---- la police de la borne ---- */

static frontal_police police;
static uint8_t points_police[64 * 64];

static void preparer_police(void)
{
	int n = 0;
	police.largeur = police.hauteur = 8;
	for (int c = 0; c < 128; c++)
		police.glyphe[c] = -1;
	if (!jeu->police_signes)
		return;
	for (const char *s = jeu->police_signes; *s; s++, n++)
	{
		const uint8_t *t = image_m92_tuile((unsigned char)*s);
		if (!t || n >= 64)
			return;
		for (int i = 0; i < 64; i++)
			points_police[n * 64 + i] = t[i] == jeu->police_fond ? 0 : t[i];   /* le fond, transparent */
		police.glyphe[(unsigned char)*s] = (int16_t)n;
	}
	if (jeu->police_deux_points >= 0 && n < 64)
	{
		const uint8_t *t = image_m92_tuile((unsigned)jeu->police_deux_points);
		if (t)
		{
			for (int i = 0; i < 64; i++)
				points_police[n * 64 + i] = t[i] == jeu->police_fond ? 0 : t[i];
			police.glyphe[':'] = (int16_t)n++;
		}
	}
	police.nombre = n;
	police.points = points_police;
	/* le trait de la M92 est un dégradé de plusieurs stylos : tous ceux qui ne sont ni le fond ni l'ombre */
	for (int i = 0; i < 16; i++)
		if (i != jeu->police_fond)
			police.couleurs[i] = 0xE8F4FFu;
	police.couleurs[jeu->police_ombre] = 0x5878A8u;
	police.majuscules_seulement = 1;
}

/* ---- l'interface ---- */

static int charger(void *c, const char *chemin, char *erreur, size_t taille)
{
	size_t tailles[JEU_M92_REGIONS];
	(void)c;
	for (int i = 0; i < JEU_M92_REGIONS; i++)
	{
		tailles[i] = jeu->regions[i];
		if (tailles[i] && !regions[i] && !(regions[i] = (uint8_t *)malloc(tailles[i])))
		{
			snprintf(erreur, taille, TX("plus de mémoire pour les ROM", "out of memory for the ROMs"));
			return 1;
		}
	}
	if (frontal_roms_charger(jeu->roms, jeu->n_roms, regions, tailles, JEU_M92_REGIONS, jeu->zip, chemin, erreur, taille) != 0)
		return 1;
	if (image_m92_brancher(regions[JEU_M92_TUILES], regions[JEU_M92_SPRITES]) != 0)
	{
		snprintf(erreur, taille, TX("plus de mémoire pour les graphismes", "out of memory for the graphics"));
		return 1;
	}
	return 0;
}

/* « Sans ralentissements » (comme machine_m72.c) : le facteur choisi par le joueur, reposé après chaque mise sous tension et
 * chaque état relu (l'horloge est dans l'état de la carte) ; 1 avant le VBLANK 'vblank_acceleration' du jeu */
static int facteur_v33 = 1;

static void poser_horloge(void)
{
	m92_horloge_v33(&carte, carte.vblanks >= jeu->vblank_acceleration ? facteur_v33 : 1);
}

static void accelerer(void *c, int facteur)
{
	(void)c;
	facteur_v33 = facteur < 1 ? 1 : facteur;
	poser_horloge();
}

/* Les gains linéaires du frontal (1 : la borne), pour le seul flot rendu par son() : le YM2151 puis le GA20 */
static void gains_son(void *c, const float *gains, int n)
{
	(void)c;
	son_m92_gains(n > 0 ? gains[0] : 1.0f, n > 1 ? gains[1] : 1.0f);
}

static void reinitialiser(void *c, uint32_t dsw)
{
	(void)c;
	m92_initialiser(&carte);
	m92_charger_rom(&carte, regions[JEU_M92_PROGRAMME], regions[JEU_M92_SON], regions[JEU_M92_ECHANTILLONS]);
	carte.dsw = carte.posees[2] = (uint16_t)dsw;
	son_m92_brancher(&carte);
	image_m92_reinitialiser();
	/* le V35, neuf (device_reset : ses minuteurs sont armés sur la carte) */
	v35_brancher(&carte, jeu->entrees_v35, jeu->n_entrees_v35, jeu->table_v35);
	v35.sans_interprete = 0;
	carte.ord.v35.cpu = &carte.v35;
	carte.ord.v33.cpu = &carte.v33;
	if (!police.nombre)
		preparer_police();
	poser_horloge();
}

static void sur_lecture(void *contexte, m92_carte *c, uint32_t mot)
{
	(void)contexte;
	if (rejeu.lecture)
		rejeu.lecture(c, mot);
}

static void sur_port(void *contexte, m92_carte *c, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	(void)contexte;
	if (rejeu.port)
		rejeu.port(c, mot, donnee, masque);
}

static void sur_son(void *contexte, m92_carte *c, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	(void)contexte;
	if (rejeu.son)
		rejeu.son(c, mot, donnee, masque);
}

static void sur_registre(void *contexte, m92_carte *c, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	(void)contexte;
	if (rejeu.registre)
		rejeu.registre(c, mot, donnee, masque);
}

static void sur_ligne(void *contexte, m92_carte *c, int ligne)
{
	(void)contexte;
	image_m92_ligne(c, ligne);
}

static int sur_vblank(void *contexte, m92_carte *c, uint32_t numero)
{
	(void)contexte;
	if (jeu->vblank_acceleration && numero == jeu->vblank_acceleration)
		poser_horloge();
	image_m92_vblank(c, numero);
	return frontal_machine_fin_trame(numero);
}

static void poser_ecoutes(m92_ecoutes *e)
{
	memset(e, 0, sizeof(*e));
	e->lecture = rejeu.lecture ? sur_lecture : NULL;
	e->port = rejeu.port ? sur_port : NULL;
	e->son = rejeu.son ? sur_son : NULL;
	e->registre = rejeu.registre ? sur_registre : NULL;
	e->vblank = sur_vblank;
	e->ligne = sur_ligne;
}

static int executer(void *c)
{
	m92_ecoutes ecoutes;
	(void)c;
	poser_ecoutes(&ecoutes);
	return v30_executer(&carte, &ecoutes, jeu->entrees_v33, jeu->n_entrees_v33);
}

static void entrees(void *c, const uint32_t joueurs[FRONTAL_JOUEURS], uint32_t carte_bits)
{
	uint16_t p1p2 = 0, coins = 0;
	(void)c;
	for (int j = 0; j < 2; j++)
	{
		const uint32_t b = joueurs[j];
		uint16_t v = 0;
		if (b & FRONTAL_DROITE) v |= 0x01;
		if (b & FRONTAL_GAUCHE) v |= 0x02;
		if (b & FRONTAL_BAS) v |= 0x04;
		if (b & FRONTAL_HAUT) v |= 0x08;
		if (b & FRONTAL_BOUTON2) v |= 0x40;
		if (b & FRONTAL_BOUTON1) v |= 0x80;
		p1p2 |= (uint16_t)(v << (8 * j));
		if (b & FRONTAL_DEPART) coins |= (uint16_t)(0x01 << j);
		if (b & FRONTAL_PIECE) coins |= (uint16_t)(0x04 << j);
	}
	if (carte_bits & FRONTAL_SERVICE) coins |= 0x20;
	carte.posees[0] = (uint16_t)~p1p2;
	carte.posees[1] = (uint16_t)~coins;
}

static void poser_dsw(void *c, uint32_t dsw)
{
	(void)c;
	carte.posees[2] = (uint16_t)dsw;
}

static const uint32_t *image(void *c)
{
	(void)c;
	return image_m92_pixels();
}

static size_t son(void *c, float *echantillons, size_t max)
{
	(void)c;
	return son_m92_prendre(echantillons, max);
}

static int lire(void *c, uint32_t adresse)
{
	(void)c;
	return m92_regarder8(&carte, adresse);
}

static int ecrire(void *c, uint32_t adresse, uint8_t valeur)
{
	(void)c;
	m92_ecrire8(&carte, adresse, valeur);
	return 0;
}

static const frontal_police *police_borne(void *c)
{
	(void)c;
	return police.nombre ? &police : NULL;
}

static int voix(void *c, frontal_voix *v, int max)
{
	(void)c;
	return son_m92_voix(v, max);
}

static void son_commande(void *c, uint8_t commande)
{
	(void)c;
	son_m92_commande(commande);
}


/* ---- le point de reprise : la boucle de fond du V33 qui attend, avec le V35 au repos à son point d'attente ---- */

static void sur_reprise(void *contexte, uint32_t adresse)
{
	(void)contexte;
	(void)adresse;
	/* le V35 est-il à son point d'attente, hors de toute interruption ? sinon la demande reste, au prochain passage */
	if ((((uint32_t)v35.ps << 4) + v35.ip) % 0x100000u != jeu->point_attente_v35)
		return;
	/* le frontal prend l'état ici (la coroutine lui rend la main), puis la borne continue ; s'il demande l'arrêt, la borne
	 * s'arrêtera au prochain VBLANK */
	frontal_machine_point_de_reprise();
}

static void reprise_demander(void *c, int oui)
{
	(void)c;
	v30.ecoute_reprise = oui ? sur_reprise : NULL;
}

/* Les deux processeurs repartent de l'état relu : le V35 sur une pile neuve à son point d'attente, puis le V33 */
static int reprendre(void *c)
{
	m92_ecoutes ecoutes;
	(void)c;
	poser_ecoutes(&ecoutes);
	const v30_etat sauve33 = v30, sauve35 = v35;
	if (v35_brancher_reprise(&carte, jeu->entrees_v35, jeu->n_entrees_v35, jeu->table_v35, jeu->reprises_v35, jeu->n_reprises_v35,
		&sauve35) != 0)
	{
		fprintf(stderr, "reprendre : le V35 n'a pas de point de reprise en %04X:%04X\n", sauve35.ps, sauve35.ip);
		return 1;
	}
	carte.ord.v35.cpu = &carte.v35;
	carte.ord.v33.cpu = &carte.v33;
	return v30_reprendre(&carte, &ecoutes, jeu->entrees_v33, jeu->n_entrees_v33, jeu->reprises_v33, jeu->n_reprises_v33, &sauve33);
}

/* ---- l'état en mémoire : la carte, les deux processeurs (et la pile du V35), le son, l'image ---- */

/* Les écoutes que l'hôte pose sur un processeur ne font pas partie de l'état : elles gardent celles d'aujourd'hui */
typedef struct ecoutes_v30
{
	void *contexte;
	void (*interruption)(void *, uint8_t);
	void (*rep)(void *);
	void (*attente)(void *);
	void (*appel)(void *, uint32_t);
	void (*interpretation)(void *, uint32_t);
	void (*reprise)(void *, uint32_t);
} ecoutes_v30;

static ecoutes_v30 prendre_ecoutes(const v30_etat *p)
{
	const ecoutes_v30 e = { p->contexte, p->ecoute_interruption, p->ecoute_rep, p->ecoute_attente, p->ecoute_appel,
		p->ecoute_interpretation, p->ecoute_reprise };
	return e;
}

static void poser_ecoutes_v30(v30_etat *p, const ecoutes_v30 *e)
{
	p->contexte = e->contexte;
	p->ecoute_interruption = e->interruption;
	p->ecoute_rep = e->rep;
	p->ecoute_attente = e->attente;
	p->ecoute_appel = e->appel;
	p->ecoute_interpretation = e->interpretation;
	p->ecoute_reprise = e->reprise;
}

static size_t etat_taille(void *c)
{
	(void)c;
	return m92_etat_carte_taille(&carte, son_m92_debut_anneau()) + sizeof(v30) + sizeof(v35) + v35_v35_taille() + v35_v35_pile_taille()
		+ son_m92_etat_taille() + image_m92_etat_taille();
}

static void etat_sauver(void *c, void *tampon)
{
	char *p = (char *)tampon;
	(void)c;
	m92_etat_carte_ecrire(&carte, son_m92_debut_anneau(), p);
	p += m92_etat_carte_taille(&carte, son_m92_debut_anneau());
	memcpy(p, &v30, sizeof(v30)); p += sizeof(v30);
	memcpy(p, &v35, sizeof(v35)); p += sizeof(v35);
	v35_v35_sauver(p); p += v35_v35_taille();
	v35_v35_pile_sauver(p); p += v35_v35_pile_taille();
	son_m92_etat_sauver(p); p += son_m92_etat_taille();
	image_m92_etat_sauver(p);
}

static void etat_restaurer(void *c, const void *tampon)
{
	const char *p = (const char *)tampon;
	(void)c;
	const ecoutes_v30 e33 = prendre_ecoutes(&v30), e35 = prendre_ecoutes(&v35);
	const size_t taille_carte = m92_etat_carte_taille_de(p);
#if ETAT_DEFAUT != 4
	m92_etat_carte_lire(&carte, p, taille_carte);
#endif
	p += taille_carte;
	memcpy(&v30, p, sizeof(v30)); p += sizeof(v30);
	memcpy(&v35, p, sizeof(v35)); p += sizeof(v35);
	v35_v35_restaurer(p); p += v35_v35_taille();
	const size_t taille_pile = v35_v35_pile_taille_de(p);
#if ETAT_DEFAUT != 1
	v35_v35_pile_restaurer(p);
#endif
	p += taille_pile;
	poser_ecoutes_v30(&v30, &e33);
	poser_ecoutes_v30(&v35, &e35);
#if ETAT_DEFAUT != 2
	son_m92_etat_restaurer(p);
#endif
	p += son_m92_etat_taille();
#if ETAT_DEFAUT != 3
	image_m92_etat_restaurer(p);
#endif
	poser_horloge();
}

/* ---- l'état sur disque (lot F2) : des sections sans pointeur ---- */

/* Des processeurs, les registres, les drapeaux, le budget, la file de préchargement et m_EA : tout ce qui précède leurs
 * branchements (nec.h les range ainsi) */
#define TAILLE_V30 offsetof(v30_etat, carte)

static uint32_t disposition(void)
{
	return m92_etat_disposition() ^ (uint32_t)TAILLE_V30 * 2654435761u ^ son_m92_disposition() ^ (uint32_t)v35_v35_taille() * 40503u;
}

static void disque_ecrire(void *c, frontal_sections *s)
{
	(void)c;
	const uint32_t d = disposition();
	sections_ajouter(s, "dispos", &d, sizeof(d));
	const size_t n = m92_etat_carte_taille(&carte, son_m92_debut_anneau());
	uint8_t *octets = (uint8_t *)sections_reserver(s, "carte", n);
	if (octets)
		m92_etat_carte_ecrire(&carte, son_m92_debut_anneau(), octets);
	sections_ajouter(s, "v33", &v30, TAILLE_V30);
	sections_ajouter(s, "v35", &v35, TAILLE_V30);
	uint8_t *interne = (uint8_t *)sections_reserver(s, "v35i", v35_v35_taille());
	if (interne)
		v35_v35_sauver(interne);
	if (s->leger)
	{
		/* (le rembobinage : même processus, le V35 est suspendu au milieu d'une fonction C ; sa pile revient avec lui) */
		uint8_t *pile = (uint8_t *)sections_reserver(s, "v35.pile", v35_v35_pile_taille());
		if (pile)
			v35_v35_pile_sauver(pile);
	}
	son_m92_disque_ecrire(s);
	image_m92_disque_ecrire(s);
}

static int disque_lire(void *c, const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur)
{
	(void)c;
	uint32_t d = 0;
	size_t n = 0;
	if (sections_lire(bloc, taille, "dispos", &d, sizeof(d), erreur, taille_erreur) != 0)
		return -1;
	if (d != disposition())
	{
		snprintf(erreur, taille_erreur, TX("état écrit par une autre construction du jeu (disposition %08x, celle-ci %08x)", "saved by another build of the game (layout %08x, this one %08x)"), (unsigned)d,
			(unsigned)disposition());
		return -1;
	}
	const uint8_t *octets = (const uint8_t *)sections_trouver(bloc, taille, "carte", &n);
	if (!octets)
	{
		snprintf(erreur, taille_erreur, TX("la section « carte » manque", "section \"carte\" is missing"));
		return -1;
	}
	const size_t taille_carte = n;
	const uint8_t *r33 = (const uint8_t *)sections_trouver(bloc, taille, "v33", &n);
	if (!r33 || n != TAILLE_V30)
	{
		snprintf(erreur, taille_erreur, TX("la section « v33 » manque ou n'a pas la bonne taille", "section \"v33\" is missing or has the wrong size"));
		return -1;
	}
	const uint8_t *r35 = (const uint8_t *)sections_trouver(bloc, taille, "v35", &n);
	if (!r35 || n != TAILLE_V30)
	{
		snprintf(erreur, taille_erreur, TX("la section « v35 » manque ou n'a pas la bonne taille", "section \"v35\" is missing or has the wrong size"));
		return -1;
	}
	const uint8_t *interne = (const uint8_t *)sections_trouver(bloc, taille, "v35i", &n);
	if (!interne || n != v35_v35_taille())
	{
		snprintf(erreur, taille_erreur, TX("la section « v35i » manque ou n'a pas la bonne taille", "section \"v35i\" is missing or has the wrong size"));
		return -1;
	}
	const uint8_t *pile = (const uint8_t *)sections_trouver(bloc, taille, "v35.pile", &n);
	/* le son et l'image vérifient leurs sections avant d'y toucher ; la carte et les processeurs passent en dernier */
	if (son_m92_disque_lire(bloc, taille, erreur, taille_erreur) != 0 || image_m92_disque_lire(bloc, taille, erreur, taille_erreur) != 0)
		return -1;
	if (m92_etat_carte_lire(&carte, octets, taille_carte) != 0)
	{
		snprintf(erreur, taille_erreur, TX("état d'une autre carte", "saved state of another board"));
		return -1;
	}
	memcpy(&v30, r33, TAILLE_V30);
	memcpy(&v35, r35, TAILLE_V30);
#if ETAT_DEFAUT != 5
	v35_v35_restaurer(interne);
#endif
	if (pile && v35_v35_pile_restaurer(pile) != 0)
	{
		snprintf(erreur, taille_erreur, TX("la pile du V35 n'est plus celle de l'état (une mise sous tension l'a refaite)", "the V35 stack no longer matches this saved state"));
		return -1;
	}
#ifdef REPRISE_DEFAUT
	/* défaut injecté (le témoin de l'épreuve des reprises) : deux cycles de moins au budget du V33 relu */
	v30.icount -= 2;
#endif
	poser_horloge();
	return 0;
}

void machine_m92_preparer(const jeu_m92 *j)
{
	if (jeu && jeu != j)
	{
		/* (la collection) un autre jeu : ses régions, ses graphismes et sa police */
		for (int i = 0; i < JEU_M92_REGIONS; i++)
		{
			free(regions[i]);
			regions[i] = NULL;
		}
		image_m92_oublier();
		memset(&police, 0, sizeof(police));
		facteur_v33 = 1;
	}
	const frontal_machine m = {
		j->nom, j->cle, IMAGE_M92_LARGEUR, IMAGE_M92_HAUTEUR, 4, 3, 0,
		6666666.0 / ((double)M92_PIXELS_PAR_LIGNE * M92_LIGNES), M92_SON_FREQUENCE,
		j->dips, j->n_dips, j->dsw_repos, NULL,
		charger, reinitialiser, executer, entrees, poser_dsw, image, son, lire, ecrire, police_borne,
		etat_taille, etat_sauver, etat_restaurer,
		j->version_disque, disque_ecrire, disque_lire,
		reprise_demander, reprendre,
		accelerer,
		j->puces_son, j->n_puces_son, j->n_puces_son ? gains_son : NULL,
		son_commande,
		NULL, 0, NULL, voix,
	};
	jeu = j;
	machine = m;
}
