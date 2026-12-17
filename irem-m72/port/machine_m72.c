/*
 * irem-m72/port : la machine d'un jeu de la famille pour le frontal (voir machine_m72.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Les entrées suivent INPUT_PORTS common de m72.cpp (actifs bas), les mêmes pour tous les jeux de la famille : IN0,
 * joueur 1 en bits 0-7 (droite 0x01, gauche 0x02, bas 0x04, haut 0x08, bouton 2 0x40, bouton 1 0x80), joueur 2 en
 * bits 8-15 ; IN1, départ 1 et 2 (0x01, 0x02), pièce 1 et 2 (0x04, 0x08), Service (0x20), bit 7 toujours à 1, bits
 * 8-15 à 1. Les interrupteurs DIP, eux, sont propres à chaque jeu (sa description).
 */
#include "machine_m72.h"

#include "image_m72.h"
#include "son_m72.h"

#include "irem/etat.h"
#include "irem/mcs51.h"
#include "irem/v30.h"
#include "irem/ym2151.h"
#include "frontal/textes.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const jeu_m72 *jeu;
static const char *const CALQUES[3] = { "A", "B", "sprites" };
static frontal_machine machine;
static m72_carte carte;
static uint8_t *regions[JEU_M72_REGIONS];
static machine_m72_ecoutes rejeu;
static mcs51 mcu;                        /* le i8751 (M72_MODELE_M72_8751) */

#define A_UN_MCU (jeu->modele == M72_MODELE_M72_8751)

const jeu_m72 *jeu_m72_actif(void)
{
	return jeu;
}

const frontal_machine *jeu_m72_machine(void)
{
	return &machine;
}

m72_carte *jeu_m72_carte(void)
{
	return &carte;
}

void machine_m72_rejeu(const machine_m72_ecoutes *e)
{
	if (e)
		rejeu = *e;
	else
		memset(&rejeu, 0, sizeof(rejeu));
}

/* ---- la police de la borne ---- */

static frontal_police police;
static uint8_t points_police[64 * 64];

static void police_glyphe(int n, const uint8_t *t)
{
	for (int y = 0; y < 8; y++)
		for (int x = 0; x < 8; x++)
		{
			/* couchée dans la ROM : un quart de tour à gauche */
			const uint8_t p = jeu->police_couchee ? t[x * 8 + (7 - y)] : t[y * 8 + x];
			points_police[n * 64 + y * 8 + x] = p == jeu->police_fond ? 0 : p;   /* le fond, transparent */
		}
}

static void preparer_police(void)
{
	int n = 0;
	police.largeur = police.hauteur = 8;
	for (int c = 0; c < 128; c++)
		police.glyphe[c] = -1;
	for (const char *s = jeu->police_signes; *s; s++, n++)
	{
		const uint8_t *t = image_tuile(0, (unsigned char)*s);
		if (!t)
			return;
		police_glyphe(n, t);
		police.glyphe[(unsigned char)*s] = (int16_t)n;
	}
	if (jeu->police_deux_points >= 0)
	{
		const uint8_t *t = image_tuile(0, (unsigned)jeu->police_deux_points);
		if (t)
		{
			police_glyphe(n, t);
			police.glyphe[':'] = (int16_t)n++;
		}
	}
	police.nombre = n;
	police.points = points_police;
	police.couleurs[jeu->police_trait] = 0xE8F4FFu;
	police.couleurs[jeu->police_ombre] = 0x5878A8u;
	police.majuscules_seulement = 1;
}

/* ---- le i8751 : notre MCS-51, branché comme dans le banc commun (BANC_MCU) ---- */

static uint8_t mcu_programme(void *c, uint16_t a) { (void)c; return m72_mcu_programme(&carte, a); }
static uint8_t mcu_lire(void *c, uint16_t a) { (void)c; return m72_mcu_lire(&carte, a); }
static void mcu_ecrire(void *c, uint16_t a, uint8_t v) { (void)c; m72_mcu_ecrire(&carte, a, v); }
static uint8_t mcu_port_lire(void *c, int port) { (void)c; return m72_mcu_port_lire(&carte, port); }
static void mcu_port_ecrire(void *c, int port, uint8_t v) { (void)c; m72_mcu_port_ecrire(&carte, port, v); }
static int32_t mcu_executer(void *c, int32_t cycles) { (void)c; return mcs51_executer(&mcu, cycles); }
static int32_t mcu_cycles_faits(void *c) { (void)c; return mcs51_cycles_faits(&mcu); }
static void mcu_abandonner(void *c) { (void)c; mcs51_abandonner(&mcu); }
static void mcu_ligne(void *c, int ligne, int etat) { (void)c; mcs51_ligne(&mcu, ligne, etat); }
static uint8_t mcu_regarder(void *c, uint32_t a) { (void)c; return a < 0x80u ? mcu.ram[a] : 0; }

/* mis en route et remis à zéro au temps 0, avant les écoutes (comme le banc) */
static void brancher_mcu(void)
{
	static m72_processeur processeur;
	mcs51_bus bus;
	memset(&bus, 0, sizeof(bus));
	bus.lire_programme = mcu_programme;
	bus.lire_externe = mcu_lire;
	bus.ecrire_externe = mcu_ecrire;
	bus.lire_port = mcu_port_lire;
	bus.ecrire_port = mcu_port_ecrire;
	mcs51_initialiser(&mcu, &bus);
	memset(&processeur, 0, sizeof(processeur));
	processeur.executer = mcu_executer;
	processeur.cycles_faits = mcu_cycles_faits;
	processeur.abandonner = mcu_abandonner;
	processeur.ligne = mcu_ligne;
	processeur.regarder = mcu_regarder;
	m72_brancher_mcu(&carte, &processeur);
}

const char *machine_m72_registres_mcu(void)
{
	/* comme le banc : P3 sans les lignes INT0 et INT1 tenues */
	static char texte[160];
	const unsigned p3 = mcu.p[3] & 0xFFu & ~((mcu.lignes & 1u) ? 4u : 0u) & ~((mcu.lignes & 2u) ? 8u : 0u);
	const unsigned v[18] = { mcu.pc, mcu.sp, mcu.psw, mcu.a, mcu.b, mcu.dptr, mcu.ie, mcu.ip, mcu.tcon, mcu.tmod,
		mcu.tl0, mcu.th0, mcu.tl1, mcu.th1, mcu.p[0], mcu.p[1], mcu.p[2], p3 };
	size_t n = 0;
	for (int i = 0; i < 18; i++)
		n += (size_t)snprintf(texte + n, sizeof(texte) - n, i ? ",%04x" : "%04x", v[i]);
	return texte;
}

/* ---- l'interface ---- */

static int charger(void *c, const char *chemin, char *erreur, size_t taille)
{
	size_t tailles[JEU_M72_REGIONS];
	(void)c;
	for (int i = 0; i < JEU_M72_REGIONS; i++)
	{
		tailles[i] = jeu->regions[i];
		if (tailles[i] && !regions[i] && !(regions[i] = (uint8_t *)malloc(tailles[i])))
		{
			snprintf(erreur, taille, TX("plus de mémoire pour les ROM", "out of memory for the ROMs"));
			return 1;
		}
	}
	return frontal_roms_charger(jeu->roms, jeu->n_roms, regions, tailles, JEU_M72_REGIONS, jeu->zip, chemin, erreur,
		taille);
}

/* « Sans ralentissements » : le facteur de l'horloge du V30 choisi par le joueur (1 : d'origine). Un état relu
 * (mémoire, disque, rembobinage, retour éclair) porte l'horloge du moment où il a été pris : le choix du moment est
 * reposé après chaque lecture, et après chaque mise sous tension. */
static int facteur_v30 = 1;

/* Le facteur posé à la carte : celui du joueur, mais 1 avant le VBLANK 'vblank_acceleration' du jeu (Image Fight : une
 * horloge accélérée dès la mise sous tension fait échouer la poignée de main du 8751) ; 0 : dès la mise sous tension */
static void poser_horloge(void)
{
	m72_horloge_v30(&carte, carte.vblanks >= jeu->vblank_acceleration ? facteur_v30 : 1);
}

static void reinitialiser(void *c, uint32_t dsw)
{
	(void)c;
	jeu->preparer_carte(&carte, regions);
	carte.entrees[2] = carte.entrees_posees[2] = (uint16_t)dsw;
	son_m72_brancher(&carte, jeu->haut_parleur);
	if (A_UN_MCU)
		brancher_mcu();
	image_brancher(&carte, regions[JEU_M72_SPRITES], jeu->regions[JEU_M72_SPRITES], regions[JEU_M72_TUILES_A],
		jeu->regions[JEU_M72_TUILES_A], jeu->regions[JEU_M72_TUILES_B] ? regions[JEU_M72_TUILES_B] : NULL,
		jeu->regions[JEU_M72_TUILES_B]);
	if (!police.nombre)
		preparer_police();
	poser_horloge();
}

static void sur_lecture(void *contexte, m72_carte *c, uint32_t mot)
{
	(void)contexte;
	/* (épreuves) le rejeu voit chaque mot de sa plage, le vecteur de la trame compris, avant l'empreinte */
	if (rejeu.lecture && mot <= rejeu.lecture_fin)
		rejeu.lecture(c, mot);
	if (mot == 0x80)
	{
		if (rejeu.empreinte)
			rejeu.empreinte(c);
		return;
	}
	/* le jeu ne voit que sa plage d'avant, 0x80 (exclu) à jeu->lecture_fin, même quand le rejeu l'élargit */
	if (jeu->lecture && mot > 0x80 && mot <= jeu->lecture_fin)
		jeu->lecture(mot);
}

static void sur_port(void *contexte, m72_carte *c, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	(void)contexte;
	if (rejeu.port)
		rejeu.port(c, mot, donnee, masque);
}

static void sur_port_z80(void *contexte, m72_carte *c, uint32_t port, uint8_t donnee)
{
	(void)contexte;
	if (rejeu.port_z80)
		rejeu.port_z80(c, port, donnee);
}

/* (8751) Les écritures du MCU qui touchent les voix : le DAC (son port 1, adresse 0x90) va au haut-parleur */
static void sur_mcu(void *contexte, m72_carte *c, uint32_t adresse, uint8_t donnee)
{
	(void)contexte;
	if (adresse == 0x90u)
		son_m72_dac(donnee);
	if (rejeu.mcu)
		rejeu.mcu(c, adresse, donnee);
}

static int sur_vblank(void *contexte, m72_carte *c, uint32_t numero)
{
	(void)contexte;
	(void)c;
	if (jeu->vblank_acceleration && numero == jeu->vblank_acceleration)
		poser_horloge();
	son_m72_fin_trame();
	return frontal_machine_fin_trame(numero);
}

static void poser_ecoutes(m72_ecoutes *ecoutes)
{
	memset(ecoutes, 0, sizeof(*ecoutes));
	/* une seule écoute en lecture : le vecteur de l'interruption de trame (empreintes du rejeu), et ce que le jeu y
	 * ajoute ; elle ne change rien à la carte */
	ecoutes->lecture_debut = 0x80;
	ecoutes->lecture_fin = jeu->lecture_fin;
	if (rejeu.lecture)
	{
		/* (épreuves) l'écoute élargie à la plage du rejeu (la ROM du programme) : la carte n'en sait rien */
		ecoutes->lecture_debut = 0;
		if (rejeu.lecture_fin > ecoutes->lecture_fin)
			ecoutes->lecture_fin = rejeu.lecture_fin;
	}
	ecoutes->lecture = sur_lecture;
	ecoutes->port = sur_port;
	ecoutes->port_z80 = sur_port_z80;
	if (A_UN_MCU)
		ecoutes->mcu = sur_mcu;
	ecoutes->vblank = sur_vblank;
}

static int executer(void *c)
{
	m72_ecoutes ecoutes;
	(void)c;
	poser_ecoutes(&ecoutes);
	return v30_executer(&carte, &ecoutes, jeu->entrees, jeu->n_entrees);
}

/* ---- le point de reprise (lot F2a) : la boucle de fond qui attend, où rien n'est sur la pile C ---- */

static void sur_reprise(void *contexte, uint32_t adresse)
{
	(void)contexte;
	(void)adresse;
	/* le frontal prend l'état ici (la coroutine lui rend la main), puis la borne continue ; s'il demande l'arrêt, la
	 * borne s'arrêtera au prochain VBLANK */
	frontal_machine_point_de_reprise();
}

static void reprise_demander(void *c, int oui)
{
	(void)c;
	v30.ecoute_reprise = oui ? sur_reprise : NULL;
}

/* Après disque_lire : le V30 repart de l'état relu (v30.ps:v30.ip est le point de reprise), sans RESET */
static int reprendre(void *c)
{
	m72_ecoutes ecoutes;
	(void)c;
	poser_ecoutes(&ecoutes);
	const v30_etat sauve = v30;
	return v30_reprendre(&carte, &ecoutes, jeu->entrees, jeu->n_entrees, jeu->reprises, jeu->n_reprises, &sauve);
}

/* Les jeux câblés autrement que 0x80 et 0x40 (jeu_m72_cabler_boutons) ; une collection peut en réunir plusieurs */
static struct { const jeu_m72 *jeu; uint8_t bits[4]; } cablages[8];
static int n_cablages;

void jeu_m72_cabler_boutons(const jeu_m72 *j, const uint8_t bits[4])
{
	int k = 0;
	while (k < n_cablages && cablages[k].jeu != j)
		k++;
	if (k == (int)(sizeof(cablages) / sizeof(cablages[0])))
		return;
	if (k == n_cablages)
		n_cablages++;
	cablages[k].jeu = j;
	memcpy(cablages[k].bits, bits, sizeof(cablages[k].bits));
}

static const uint8_t *cablage(void)
{
	static const uint8_t deux_boutons[4] = { 0x80, 0x40, 0, 0 };
	for (int k = 0; k < n_cablages; k++)
		if (cablages[k].jeu == jeu)
			return cablages[k].bits;
	return deux_boutons;
}

static void entrees(void *c, const uint32_t joueurs[FRONTAL_JOUEURS], uint32_t carte_bits)
{
	const uint8_t *boutons = cablage();
	uint16_t in0 = 0, in1 = 0;
	(void)c;
	for (int j = 0; j < 2; j++)
	{
		const uint32_t b = joueurs[j];
		uint16_t v = 0;
		if (b & FRONTAL_DROITE) v |= 0x01;
		if (b & FRONTAL_GAUCHE) v |= 0x02;
		if (b & FRONTAL_BAS) v |= 0x04;
		if (b & FRONTAL_HAUT) v |= 0x08;
		for (int k = 0; k < 4; k++)
			if (b & ((uint32_t)FRONTAL_BOUTON1 << k))
				v |= boutons[k];
		in0 |= (uint16_t)(v << (8 * j));
		if (b & FRONTAL_DEPART) in1 |= (uint16_t)(0x01 << j);
		if (b & FRONTAL_PIECE) in1 |= (uint16_t)(0x04 << j);
	}
	if (carte_bits & FRONTAL_SERVICE) in1 |= 0x20;
	carte.entrees_posees[0] = (uint16_t)~in0;
	carte.entrees_posees[1] = (uint16_t)~in1;
}

static void poser_dsw(void *c, uint32_t dsw)
{
	(void)c;
	carte.entrees_posees[2] = (uint16_t)dsw;
}

static const uint32_t *image(void *c)
{
	(void)c;
	return image_pixels();
}

static size_t son(void *c, float *echantillons, size_t max)
{
	(void)c;
	return son_m72_prendre(echantillons, max);
}

static int lire(void *c, uint32_t adresse)
{
	(void)c;
	return m72_regarder8(&carte, adresse);
}

static int ecrire(void *c, uint32_t adresse, uint8_t valeur)
{
	(void)c;
	m72_ecrire8(&carte, adresse, valeur);
	return 0;
}

static const frontal_police *police_borne(void *c)
{
	(void)c;
	return police.nombre ? &police : NULL;
}

/* ---- l'état en mémoire : la carte, le V30, le son, l'image ---- */

static size_t etat_taille(void *c)
{
	(void)c;
	return sizeof(carte) + sizeof(v30) + (A_UN_MCU ? sizeof(mcu) : 0) + son_m72_etat_taille() + image_etat_taille();
}

static void etat_sauver(void *c, void *tampon)
{
	char *p = (char *)tampon;
	(void)c;
	memcpy(p, &carte, sizeof(carte)); p += sizeof(carte);
	memcpy(p, &v30, sizeof(v30)); p += sizeof(v30);
	if (A_UN_MCU)
	{
		memcpy(p, &mcu, sizeof(mcu));
		p += sizeof(mcu);
	}
	son_m72_etat_sauver(p); p += son_m72_etat_taille();
	image_etat_sauver(p);
}

static void etat_restaurer(void *c, const void *tampon)
{
	const char *p = (const char *)tampon;
	(void)c;
	memcpy(&carte, p, sizeof(carte)); p += sizeof(carte);
	memcpy(&v30, p, sizeof(v30)); p += sizeof(v30);
	if (A_UN_MCU)
	{
		memcpy(&mcu, p, sizeof(mcu));
		p += sizeof(mcu);
	}
	son_m72_etat_restaurer(p); p += son_m72_etat_taille();
	image_etat_restaurer(p);
	poser_horloge();
}

/* (bonus, le jukebox) La commande droit dans le verrou du son, comme le OUT 0x00 du V30 */
static void sans_calques(void *c, uint32_t bits)
{
	(void)c;
	image_sans_calques(bits);
}

static int voix(void *c, frontal_voix *v, int max)
{
	(void)c;
	return son_m72_voix(v, max);
}

static void son_commande(void *c, uint8_t commande)
{
	(void)c;
	m72_verrou_ecrit(&carte, commande);
}

static void accelerer(void *c, int facteur)
{
	(void)c;
	facteur_v30 = facteur < 1 ? 1 : facteur;
	poser_horloge();
}

/* Les gains linéaires du frontal (1 : la borne), pour le seul flot rendu par son() : le YM2151 puis le DAC */
static void gains_son(void *c, const float *gains, int n)
{
	(void)c;
	son_m72_gains(n > 0 ? gains[0] : 1.0f, n > 1 ? gains[1] : 1.0f);
}

/* ---- l'état sur disque (lot F2) : des sections sans pointeur ---- */

/* Du V30, les registres, les drapeaux, le budget, la file de préchargement et m_EA : tout ce qui précède ses
 * branchements (v30.h les range ainsi) */
#define TAILLE_V30 offsetof(v30_etat, carte)

static uint32_t disposition(void)
{
	return m72_etat_disposition() ^ (uint32_t)TAILLE_V30 * 2654435761u ^ son_m72_disposition();
}

static void disque_ecrire(void *c, frontal_sections *s)
{
	(void)c;
	const uint32_t d = disposition();
	sections_ajouter(s, "dispos", &d, sizeof(d));
	uint8_t *octets = (uint8_t *)sections_reserver(s, "carte", m72_etat_carte_taille());
	if (octets)
		m72_etat_carte_ecrire(&carte, octets);
	sections_ajouter(s, "v30", &v30, TAILLE_V30);
	if (A_UN_MCU)
	{
		uint8_t *m = (uint8_t *)sections_reserver(s, "mcs51", m72_etat_mcs51_taille());
		if (m)
			m72_etat_mcs51_ecrire(&mcu, m);
	}
	son_m72_disque_ecrire(s);
	image_disque_ecrire(s);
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
		snprintf(erreur, taille_erreur, TX("état écrit par une autre construction du jeu (disposition %08x, celle-ci %08x)", "saved by another build of the game (layout %08x, this one %08x)"), (unsigned)d, (unsigned)disposition());
		return -1;
	}
	const uint8_t *octets = (const uint8_t *)sections_trouver(bloc, taille, "carte", &n);
	if (!octets || n != m72_etat_carte_taille())
	{
		snprintf(erreur, taille_erreur, TX("la section « carte » manque ou n'a pas la bonne taille", "section \"carte\" is missing or has the wrong size"));
		return -1;
	}
	const uint8_t *registres = (const uint8_t *)sections_trouver(bloc, taille, "v30", &n);
	if (!registres || n != TAILLE_V30)
	{
		snprintf(erreur, taille_erreur, TX("la section « v30 » manque ou n'a pas la bonne taille", "section \"v30\" is missing or has the wrong size"));
		return -1;
	}
	const uint8_t *etat_mcu = NULL;
	if (A_UN_MCU)
	{
		etat_mcu = (const uint8_t *)sections_trouver(bloc, taille, "mcs51", &n);
		if (!etat_mcu || n != m72_etat_mcs51_taille())
		{
			snprintf(erreur, taille_erreur, TX("la section « mcs51 » manque ou n'a pas la bonne taille", "section \"mcs51\" is missing or has the wrong size"));
			return -1;
		}
	}
	/* le son et l'image vérifient leurs sections avant d'y toucher ; la carte, le V30 et le MCU passent en dernier */
	if (son_m72_disque_lire(bloc, taille, erreur, taille_erreur) != 0
		|| image_disque_lire(bloc, taille, erreur, taille_erreur) != 0)
		return -1;
	if (m72_etat_carte_lire(&carte, octets) != 0)
	{
		snprintf(erreur, taille_erreur, TX("état d'un autre modèle de carte", "saved state of another board"));
		return -1;
	}
	memcpy(&v30, registres, TAILLE_V30);
	if (etat_mcu)
		m72_etat_mcs51_lire(&mcu, etat_mcu);
#ifdef REPRISE_DEFAUT
	/* défaut injecté (le témoin de l'épreuve des reprises, irem-m72/port/epreuves/reprises.sh) : deux cycles de moins
	 * au budget du V30 relu, une erreur de temps que rien ne montre tout de suite */
	v30.icount -= 2;
#endif
	poser_horloge();
	return 0;
}

void machine_m72_preparer(const jeu_m72 *j)
{
	if (jeu && jeu != j)
	{
		/* (la collection) un autre jeu : ses régions (d'autres tailles), ses graphismes et sa police */
		for (int i = 0; i < JEU_M72_REGIONS; i++)
		{
			free(regions[i]);
			regions[i] = NULL;
		}
		image_oublier();
		memset(&police, 0, sizeof(police));
		facteur_v30 = 1;
	}
	const frontal_machine m = {
		j->nom, j->cle, IMAGE_LARGEUR, IMAGE_HAUTEUR, 4, 3, j->rotation,
		8000000.0 / (512.0 * 284.0), M72_YM_ECHANTILLONS_PAR_SECONDE,
		j->dips, j->n_dips, j->dsw_repos, NULL,
		charger, reinitialiser, executer, entrees, poser_dsw, image, son, lire, ecrire, police_borne,
		etat_taille, etat_sauver, etat_restaurer,
		j->version_disque, disque_ecrire, disque_lire,
		reprise_demander, reprendre,
		accelerer,
		j->puces_son, j->n_puces_son, j->n_puces_son ? gains_son : NULL,
		son_commande,
		CALQUES, 3, sans_calques, voix,
	};
	jeu = j;
	machine = m;
}
