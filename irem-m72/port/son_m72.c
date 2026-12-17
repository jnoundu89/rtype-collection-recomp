/*
 * irem-m72/port : le son de la borne (voir son_m72.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le Z80, la puce et le DAC sont branchés comme dans les bancs (rtype/ports/banc/banc_son_nous.c,
 * rtype2/ports/banc/banc_son_haut_parleur.c), dont les flots égalent celui de MAME (-wavwrite en -samplerate 55930) à
 * l'échantillon près ; le flot natif est donné au frontal au lieu d'un WAV, et l'état du son se sauve en mémoire et
 * sur disque.
 */
#include "son_m72.h"

#include "synthese.h"

#include "frontal/hors_partie.h"
#include "frontal/textes.h"
#include "irem/etat.h"
#include "irem/son.h"
#include "irem/ym2151.h"
#include "irem/ym2151_voix.h"
#include "irem/z80.h"

#include <stdlib.h>
#include <string.h>

/* Contrôle de la mesure (mélange direct) : décale chaque écriture de SON_DEFAUT échantillons (0 dans le jeu ; un défaut
 * injecté pour vérifier que la comparaison avec MAME le voit, construit à part avec EN_PLUS=-DSON_DEFAUT=1) */
#ifndef SON_DEFAUT
#define SON_DEFAUT 0
#endif

/* (haut-parleur) Les échantillons du YM2151 produits et pas encore mêlés (le haut-parleur les mêle à chaque début de
 * VBLANK : au plus une trame, environ 1 017, entre deux) */
#define YM_MAX 8192u

static int haut_parleur_actif;             /* le mélange choisi par le jeu (0 : direct) */
static m72_carte *carte_son;
static z80 processeur_son;
static m72_ym2151 puce_ym;
static m72_puce_son puce_temps;            /* la partie temps d'irem-m72, que la puce du jeu enveloppe */
static m72_son haut_parleur;
static int32_t ym[2 * YM_MAX];             /* paires gauche, droite */
static uint32_t ym_n;
static uint64_t ym_produits;               /* échantillons du YM2151 produits depuis le départ (haut-parleur) */
static uint64_t produits;                  /* échantillons natifs produits */
static float *natif;                       /* produits et pas encore pris */
static size_t natif_n, natif_capacite;
static FILE *wav_natif, *journal_ym, *journal;
static uint32_t octets_natifs;
/* Les gains par puce du flot rendu au frontal (réglages « Musique » et « Voix ») : jamais dans l'état, jamais dans le
 * flot natif (le WAV natif reste celui que l'on compare à MAME) */
static float gain_ym = 1.0f, gain_dac = 1.0f;

static void ecrire_natif(int16_t s)
{
	const uint8_t o[2] = { (uint8_t)s, (uint8_t)((uint16_t)s >> 8) };
	fwrite(o, 1, 2, wav_natif);
	octets_natifs += 2;
}

/* ---- le Z80 ---- */

static uint8_t z80_lire(void *contexte, uint16_t adresse) { (void)contexte; return m72_z80_lire8(carte_son, adresse); }
static void z80_ecrire(void *contexte, uint16_t adresse, uint8_t valeur)
{
	(void)contexte;
	m72_z80_ecrire8(carte_son, adresse, valeur);
}
static uint8_t z80_entree(void *contexte, uint16_t port) { (void)contexte; return m72_z80_port_lire8(carte_son, port); }
static void z80_sortie(void *contexte, uint16_t port, uint8_t valeur)
{
	(void)contexte;
	/* sample_w de la M84 : le DAC (et l'adresse de la voix avance, dans la carte) */
	if (haut_parleur_actif && carte_son->modele == M72_MODELE_M84 && (port & 0xFFu) == 0x82u)
		son_m72_dac(valeur);
	m72_z80_port_ecrire8(carte_son, port, valeur);
}
static int32_t z80_acquitter_bus(void *contexte) { (void)contexte; return m72_z80_acquitter(carte_son); }

static int32_t executer(void *contexte, int32_t cycles) { (void)contexte; return z80_executer(&processeur_son, cycles); }
static int32_t cycles_faits(void *contexte) { (void)contexte; return z80_cycles_faits(&processeur_son); }
static void abandonner(void *contexte) { (void)contexte; z80_abandonner(&processeur_son); }
static void ligne_int(void *contexte, int etat) { (void)contexte; z80_ligne_irq(&processeur_son, etat); }
static void ligne_nmi(void *contexte, int etat) { (void)contexte; z80_ligne_nmi(&processeur_son, etat); }
static void reinitialiser(void *contexte) { (void)contexte; z80_reinitialiser(&processeur_son); }

/* (debug) les registres du YM2151 et le dernier mouvement du DAC */
static ym2151_voix voix_ym;
static uint8_t dac_dernier = 128;
static int dac_force;
static uint32_t dac_trame;

int son_m72_voix(frontal_voix *v, int max)
{
	int n = 0;
	for (; n < 8 && n < max; n++)
	{
		snprintf(v[n].nom, sizeof(v[n].nom), "FM %d", n + 1);
		v[n].jouee = ym2151_voix_lire(&voix_ym, n, &v[n].note, &v[n].niveau);
	}
	if (haut_parleur_actif && n < max)
	{
		snprintf(v[n].nom, sizeof(v[n].nom), "DAC");
		v[n].jouee = carte_son && carte_son->vblanks - dac_trame < 2 && dac_force > 0;
		v[n].note = -1;
		v[n].niveau = dac_force * 100 / 128;
		n++;
	}
	return n;
}

void son_m72_dac(uint8_t valeur)
{
	/* (la plus grande course de la trame) */
	if (carte_son->vblanks != dac_trame)
		dac_force = 0;
	dac_trame = carte_son->vblanks;
	dac_force = abs(valeur - dac_dernier) > dac_force ? abs(valeur - dac_dernier) : dac_force;
	dac_dernier = valeur;
	const m72_temps t = m72_maintenant(carte_son);
	m72_son_dac(&haut_parleur, t, valeur);
	if (journal)
		fprintf(journal, "%d %lld %u %u\n", t.secondes, (long long)t.atto, carte_son->vblanks, valeur);
}

/* ---- le mélange direct : le flot natif à mesure que le YM2151 produit ---- */

/* L'indice de l'échantillon du temps présent, plus un : le nombre d'échantillons que MAME a produits quand il met le
 * flot à jour maintenant (aucun au temps 0). Le même calcul que src/ym2151.c (avancer). */
static uint64_t cible_presente(void)
{
	const m72_temps t = m72_maintenant(carte_son);
	const uint64_t f = M72_YM_ECHANTILLONS_PAR_SECONDE;
	if (t.secondes == 0 && t.atto == 0)
		return 0;
	const uint64_t haut = (uint64_t)t.atto / 1000000000u, bas = (uint64_t)t.atto % 1000000000u;
	return (uint64_t)t.secondes * f + (haut * f + bas * f / 1000000000u) / 1000000000u + 1;
}

static void produire_direct(uint64_t jusqua)
{
	int32_t brut[2 * 256];
	while (produits < jusqua)
	{
		const size_t n = jusqua - produits > 256 ? 256 : (size_t)(jusqua - produits);
		synthese_generer(brut, n);
		if (natif_n + n > natif_capacite)
		{
			natif_capacite = (natif_n + n) * 2 + 4096;
			natif = (float *)realloc(natif, natif_capacite * sizeof(float));
			if (!natif)
				abort();
		}
		for (size_t i = 0; i < n; i++)
		{
			/* le haut-parleur mono de MAME : les deux sorties, gain 0,33 chacune */
			const float m = (float)brut[2 * i] * (1.0f / 32768.0f) * 0.33f + (float)brut[2 * i + 1] * (1.0f / 32768.0f)
				* 0.33f;
			natif[natif_n++] = m;
			if (wav_natif && !frontal_est_hors_partie())   /* (pas le son des trames d'avance du run-ahead, lot F3) */
			{
				float x = m * 32768.0f;
				if (x > 32767.0f)
					x = 32767.0f;
				else if (x < -32768.0f)
					x = -32768.0f;
				ecrire_natif((int16_t)x);          /* vers zéro : mesuré, c'est ce que fait MAME (-wavwrite) */
			}
		}
		produits += n;
	}
}

/* ---- le haut-parleur : le YM2151 produit à part, mêlé avec le DAC à chaque début de VBLANK ---- */

/* Le flot du YM2151 jusqu'à 'jusqua' échantillons depuis le départ */
static void produire_ym(uint64_t jusqua)
{
	if (jusqua <= ym_produits)
		return;
	const size_t n = (size_t)(jusqua - ym_produits);
	if (ym_n + n > YM_MAX)
	{
		fprintf(stderr, "son : %zu échantillons du YM2151 en attente, le haut-parleur n'est plus mêlé\n", ym_n + n);
		abort();
	}
	synthese_generer(ym + 2 * ym_n, n);
	ym_n += (uint32_t)n;
	ym_produits = jusqua;
}

/* m : le haut-parleur de la borne (le flot natif, égal à MAME) ; sortie : ce que le frontal reçoit (les gains par puce
 * appliqués, ou m lui-même) */
static void ajouter(const float *m, const float *sortie, size_t n)
{
	if (natif_n + n > natif_capacite)
	{
		natif_capacite = (natif_n + n) * 2 + 4096;
		natif = (float *)realloc(natif, natif_capacite * sizeof(float));
		if (!natif)
			abort();
	}
	memcpy(natif + natif_n, sortie, n * sizeof(float));
	natif_n += n;
	if (wav_natif && !frontal_est_hors_partie())
		for (size_t i = 0; i < n; i++)
			ecrire_natif(m72_son_16bits(m[i]));
	produits += n;
}

static void meler(void)
{
	/* le haut-parleur jusqu'au temps présent, comme une mise à jour du son de MAME (que irem-m72 redécoupe) */
	produire_ym(m72_son_echantillons(m72_maintenant(carte_son)));
	float melange[1024], sortie[1024], dac[1024];
	size_t fait = 0;
	while (fait < ym_n)
	{
		const size_t n = ym_n - fait > 1024 ? 1024 : ym_n - fait;
		if (gain_ym == 1.0f && gain_dac == 1.0f)
		{
			m72_son_produire(&haut_parleur, ym + 2 * fait, n, melange);
			ajouter(melange, melange, n);
		}
		else
		{
			/* La part du DAC : le même haut-parleur, copié juste avant, avec un YM2151 muet (le haut-parleur ne garde
			 * rien du YM2151 : la copie fait exactement les mêmes pas). Il rend 0 + 0 + 0 + dac, et le vrai rend
			 * (0 + g + d) + dac : avec les deux gains à 1, la somme ci-dessous est l'échantillon natif à l'octet près. */
			static m72_son ombre;
			static const int32_t muet[2 * 1024];
			memcpy(&ombre, &haut_parleur, sizeof(ombre));
			m72_son_produire(&ombre, muet, n, dac);
			m72_son_produire(&haut_parleur, ym + 2 * fait, n, melange);
			for (size_t i = 0; i < n; i++)
			{
				/* la part du YM2151, dans l'ordre de m72_son_produire */
				float y = 0.0f;
				y += (float)((double)ym[2 * (fait + i)] / 32768) * 0.33f;
				y += (float)((double)ym[2 * (fait + i) + 1] / 32768) * 0.33f;
				sortie[i] = gain_ym * y + gain_dac * dac[i];
			}
			ajouter(melange, sortie, n);
		}
		fait += n;
	}
	ym_n = 0;
}

/* ---- la puce vue de la carte : la partie temps d'irem-m72, plus la synthèse ---- */

static uint8_t puce_lire(void *contexte, uint32_t decalage)
{
	(void)contexte;
	return puce_temps.lire(puce_temps.contexte, decalage);
}

static void puce_ecrire(void *contexte, uint32_t decalage, uint8_t donnee)
{
	(void)contexte;
	ym2151_voix_ecrire(&voix_ym, decalage, donnee);
	/* MAME : le flot jusqu'au présent, puis l'écriture */
	if (!haut_parleur_actif)
	{
		produire_direct(cible_presente() + SON_DEFAUT);
		puce_temps.ecrire(puce_temps.contexte, decalage, donnee);
		synthese_ecrire(decalage, donnee);
		if (journal_ym && !frontal_est_hors_partie())
			fprintf(journal_ym, "%u %llu %u %02x\n", carte_son->vblanks, (unsigned long long)produits,
				(unsigned)(decalage & 1u), donnee);
		return;
	}
	produire_ym(m72_son_echantillons(m72_maintenant(carte_son)));
	if (journal)
	{
		const m72_temps t = m72_maintenant(carte_son);
		fprintf(journal, "%d %lld %u ym%u %02x\n", t.secondes, (long long)t.atto, carte_son->vblanks, decalage & 1u,
			donnee);
	}
	puce_temps.ecrire(puce_temps.contexte, decalage, donnee);
	synthese_ecrire(decalage, donnee);
}

static void puce_minuteur(void *contexte, int numero) { (void)contexte; puce_temps.minuteur(puce_temps.contexte, numero); }
static void puce_mode(void *contexte, uint8_t donnee) { (void)contexte; puce_temps.mode(puce_temps.contexte, donnee); }
static void puce_interruptions(void *contexte) { (void)contexte; puce_temps.interruptions(puce_temps.contexte); }
/* La mise à jour périodique de MAME (toutes les 20 ms) produit tous les flots jusqu'au présent. Le Z80 peut être en
 * retard d'un cycle au plus sur elle (l'ordonnanceur ne le fait pas tourner pour moins d'un cycle) : une écriture
 * qui suit, datée d'avant, ne vaut alors qu'après les échantillons déjà produits. D'où le flot produit ici aussi
 * (mesuré par p7-image sur la démo de R-Type II : 1 526 échantillons faux sans cela, 0 avec). */
static void puce_mise_a_jour(void *contexte)
{
	(void)contexte;
	if (!haut_parleur_actif)
	{
		produire_direct(cible_presente());
		puce_temps.mise_a_jour(puce_temps.contexte);
		return;
	}
	if (puce_temps.mise_a_jour)
		puce_temps.mise_a_jour(puce_temps.contexte);
	const m72_temps t = m72_maintenant(carte_son);
	produire_ym(m72_son_echantillons(t));
	m72_son_mise_a_jour(&haut_parleur, t);
}

void son_m72_brancher(m72_carte *carte, int haut_parleur_oui)
{
	static m72_processeur processeur;
	static m72_puce_son puce;
	z80_bus bus;
	haut_parleur_actif = haut_parleur_oui;
	memset(&bus, 0, sizeof(bus));
	carte_son = carte;
	bus.lire_opcode = z80_lire;
	bus.lire_argument = z80_lire;
	bus.lire = z80_lire;
	bus.ecrire = z80_ecrire;
	bus.entree = z80_entree;
	bus.sortie = z80_sortie;
	bus.acquitter = z80_acquitter_bus;
	z80_initialiser(&processeur_son, &bus);
	memset(&processeur, 0, sizeof(processeur));
	processeur.contexte = NULL;
	processeur.executer = executer;
	processeur.cycles_faits = cycles_faits;
	processeur.abandonner = abandonner;
	processeur.ligne_int = ligne_int;
	processeur.reinitialiser = reinitialiser;
	processeur.ligne_nmi = ligne_nmi;      /* (seule la M84 a une NMI : la M72 ne l'appelle jamais) */
	m72_ym2151_initialiser(&puce_ym, carte);
	puce_temps = m72_ym2151_puce(&puce_ym);
	puce = puce_temps;
	puce.contexte = NULL;
	puce.lire = puce_lire;
	puce.ecrire = puce_ecrire;
	puce.minuteur = puce_minuteur;
	puce.mode = puce_mode;
	puce.interruptions = puce_interruptions;
	puce.mise_a_jour = puce_mise_a_jour;
	m72_brancher_son(carte, &processeur, &puce);
	m72_ym2151_reinitialiser(&puce_ym);
	synthese_reinitialiser();
	if (haut_parleur_actif)
	{
		m72_son_initialiser(&haut_parleur, carte->modele);
		/* Le RESET du 8751 met ses ports à 0xFF (MAME : device_reset de mcs51, p1_w(0xff)), et le port 1 est le DAC. Au
		 * temps 0, MAME ne met pas le flot du DAC à jour : la valeur vaut dès le premier échantillon (mesuré sur la
		 * démo d'Image Fight : sans cela, les échantillons 2 à 5 diffèrent). */
		if (carte->modele == M72_MODELE_M72_8751)
			haut_parleur.dac_valeur = -1.0f + (float)0xFFu * (float)(1.0 / 256.0f) * (1.0f - -1.0f);
	}
	ym_n = 0;
	ym_produits = 0;
	produits = 0;
	natif_n = 0;
}

void son_m72_fin_trame(void)
{
	if (!carte_son)
		return;
	if (haut_parleur_actif)
		meler();
	else
		produire_direct(cible_presente());
}

void son_m72_gains(float ym2151, float voix)
{
	gain_ym = ym2151;
	gain_dac = voix;
}

size_t son_m72_prendre(float *echantillons, size_t max)
{
	const size_t n = natif_n < max ? natif_n : max;
	memcpy(echantillons, natif, n * sizeof(float));
	memmove(natif, natif + n, (natif_n - n) * sizeof(float));
	natif_n -= n;
	return n;
}

uint64_t son_m72_produits(void)
{
	return produits;
}

void son_entete_wav(FILE *f, uint32_t frequence, int canaux, uint32_t octets_donnees)
{
	uint8_t e[44];
	const uint32_t octets_par_seconde = frequence * (uint32_t)canaux * 2u;
	const uint32_t champs[] = { 0x46464952u, 36u + octets_donnees, 0x45564157u, 0x20746d66u, 16u };
	for (int i = 0; i < 5; i++)
		for (int k = 0; k < 4; k++)
			e[4 * i + k] = (uint8_t)(champs[i] >> (8 * k));
	e[20] = 1; e[21] = 0;                                   /* PCM */
	e[22] = (uint8_t)canaux; e[23] = 0;
	for (int k = 0; k < 4; k++)
	{
		e[24 + k] = (uint8_t)(frequence >> (8 * k));
		e[28 + k] = (uint8_t)(octets_par_seconde >> (8 * k));
	}
	e[32] = (uint8_t)(canaux * 2); e[33] = 0;
	e[34] = 16; e[35] = 0;
	e[36] = 'd'; e[37] = 'a'; e[38] = 't'; e[39] = 'a';
	for (int k = 0; k < 4; k++)
		e[40 + k] = (uint8_t)(octets_donnees >> (8 * k));
	fwrite(e, 1, sizeof(e), f);
}

void son_m72_wav_natif(FILE *wav)
{
	wav_natif = wav;
	octets_natifs = 0;
	if (wav)
		son_entete_wav(wav, M72_SON_FREQUENCE, 1, 0);
}

void son_m72_journal_ym(FILE *f)
{
	journal_ym = f;
}

void son_m72_journal(FILE *f)
{
	journal = f;
}

void son_m72_fermer(void)
{
	if (wav_natif)
	{
		fseek(wav_natif, 0, SEEK_SET);
		son_entete_wav(wav_natif, M72_SON_FREQUENCE, 1, octets_natifs);
		fclose(wav_natif);
		wav_natif = NULL;
	}
	if (journal_ym)
	{
		fclose(journal_ym);
		journal_ym = NULL;
	}
	if (journal)
	{
		fclose(journal);
		journal = NULL;
	}
}

/* ---- l'état ---- */

/* Le mélange direct ne garde que ce qu'il a : la même taille et le même coût qu'avant la mise en commun (le rembobinage
 * et le run-ahead copient cet état à chaque trame) */
size_t son_m72_etat_taille(void)
{
	size_t n = sizeof(processeur_son) + sizeof(puce_ym) + sizeof(produits) + sizeof(uint32_t) + synthese_etat_taille();
	if (haut_parleur_actif)
		n += sizeof(haut_parleur) + sizeof(ym_produits) + sizeof(ym_n) + sizeof(ym);
	return n;
}

void son_m72_etat_sauver(void *tampon)
{
	char *p = (char *)tampon;
	const uint32_t taille_synthese = (uint32_t)synthese_etat_taille();
	memcpy(p, &processeur_son, sizeof(processeur_son)); p += sizeof(processeur_son);
	memcpy(p, &puce_ym, sizeof(puce_ym)); p += sizeof(puce_ym);
	if (haut_parleur_actif)
	{
		memcpy(p, &haut_parleur, sizeof(haut_parleur)); p += sizeof(haut_parleur);
		memcpy(p, &ym_produits, sizeof(ym_produits)); p += sizeof(ym_produits);
	}
	memcpy(p, &produits, sizeof(produits)); p += sizeof(produits);
	if (haut_parleur_actif)
	{
		memcpy(p, &ym_n, sizeof(ym_n)); p += sizeof(ym_n);
		memcpy(p, ym, sizeof(ym)); p += sizeof(ym);
	}
	memcpy(p, &taille_synthese, sizeof(taille_synthese)); p += sizeof(taille_synthese);
	synthese_etat_sauver(p);
}

void son_m72_etat_restaurer(const void *tampon)
{
	const char *p = (const char *)tampon;
	uint32_t taille_synthese;
	memcpy(&processeur_son, p, sizeof(processeur_son)); p += sizeof(processeur_son);
	memcpy(&puce_ym, p, sizeof(puce_ym)); p += sizeof(puce_ym);
	if (haut_parleur_actif)
	{
		memcpy(&haut_parleur, p, sizeof(haut_parleur)); p += sizeof(haut_parleur);
		memcpy(&ym_produits, p, sizeof(ym_produits)); p += sizeof(ym_produits);
	}
	memcpy(&produits, p, sizeof(produits)); p += sizeof(produits);
	if (haut_parleur_actif)
	{
		memcpy(&ym_n, p, sizeof(ym_n)); p += sizeof(ym_n);
		memcpy(ym, p, sizeof(ym)); p += sizeof(ym);
	}
	memcpy(&taille_synthese, p, sizeof(taille_synthese)); p += sizeof(taille_synthese);
	synthese_etat_restaurer(p, taille_synthese);
	natif_n = 0;
}

/* ---- l'état pour le disque : les sections de chaque mélange, telles qu'avant la mise en commun ---- */

uint32_t son_m72_disposition(void)
{
	if (!haut_parleur_actif)
		return 0;
	return (uint32_t)sizeof(m72_son) * 2246822519u ^ (uint32_t)M72_SON_ECRITURES * 3266489917u
		^ (uint32_t)M72_SON_GROUPES;
}

void son_m72_disque_ecrire(frontal_sections *s)
{
	uint8_t z[sizeof(z80)], y[sizeof(m72_ym2151)];
	m72_etat_z80_ecrire(&processeur_son, z);
	m72_etat_ym2151_ecrire(&puce_ym, y);
	sections_ajouter(s, "z80", z, m72_etat_z80_taille());
	sections_ajouter(s, "ym2151", y, m72_etat_ym2151_taille());
	if (haut_parleur_actif)
	{
		/* le haut-parleur (des nombres et des tableaux, sans pointeur) tel quel ; son_m72_disposition le contrôle */
		sections_ajouter(s, "son.hp", &haut_parleur, sizeof(haut_parleur));
		sections_ajouter(s, "son.ymp", &ym_produits, sizeof(ym_produits));
	}
	sections_ajouter(s, "son.prod", &produits, sizeof(produits));
	/* les échantillons du YM2151 pas encore mêlés (l'état sur disque est pris en pleine trame) */
	if (haut_parleur_actif)
		sections_ajouter(s, "son.ym", ym, (size_t)ym_n * 2u * sizeof(int32_t));
	const size_t n = synthese_disque_ecrire(NULL, 0);
	uint8_t *octets = (uint8_t *)sections_reserver(s, synthese_disque_section(), n);
	if (octets && synthese_disque_ecrire(octets, n) != n)
		s->erreur = 1;
}

int son_m72_disque_lire(const uint8_t *bloc, size_t taille, char *erreur, size_t taille_erreur)
{
	static m72_son hp;                     /* (grand : hors de la pile) */
	uint8_t z[sizeof(z80)], y[sizeof(m72_ym2151)];
	uint64_t yp = 0, p = 0;
	size_t n = 0, n_ym = 0;
	const uint8_t *attente = NULL;
	if (sections_lire(bloc, taille, "z80", z, m72_etat_z80_taille(), erreur, taille_erreur) != 0
		|| sections_lire(bloc, taille, "ym2151", y, m72_etat_ym2151_taille(), erreur, taille_erreur) != 0
		|| (haut_parleur_actif && (sections_lire(bloc, taille, "son.hp", &hp, sizeof(hp), erreur, taille_erreur) != 0
			|| sections_lire(bloc, taille, "son.ymp", &yp, sizeof(yp), erreur, taille_erreur) != 0))
		|| sections_lire(bloc, taille, "son.prod", &p, sizeof(p), erreur, taille_erreur) != 0)
		return -1;
	if (haut_parleur_actif)
	{
		attente = (const uint8_t *)sections_trouver(bloc, taille, "son.ym", &n_ym);
		if (!attente || n_ym % (2u * sizeof(int32_t)) || n_ym / (2u * sizeof(int32_t)) > YM_MAX)
		{
			snprintf(erreur, taille_erreur, TX("la section « son.ym » manque ou n'a pas la bonne taille", "section \"son.ym\" is missing or has the wrong size"));
			return -1;
		}
	}
	/* notre section, ou l'ancienne section « ymfm » des sauvegardes d'avant notre synthèse */
	int ancienne = 0;
	const uint8_t *synthese = (const uint8_t *)sections_trouver(bloc, taille, synthese_disque_section(), &n);
	if (synthese && n != synthese_disque_ecrire(NULL, 0))
		synthese = NULL;
	if (!synthese)
	{
		synthese = (const uint8_t *)sections_trouver(bloc, taille, "ymfm", &n);
		ancienne = 1;
		if (synthese && n != synthese_disque_taille_ancienne())
			synthese = NULL;
	}
	if (!synthese)
	{
		snprintf(erreur, taille_erreur, TX("la section « %s » manque ou n'a pas la bonne taille", "section \"%s\" is missing or has the wrong size"), synthese_disque_section());
		return -1;
	}
	/* tout est vérifié : rien n'a été touché avant ici */
	m72_etat_z80_lire(&processeur_son, z);
	m72_etat_ym2151_lire(&puce_ym, y);
	if (haut_parleur_actif)
	{
		memcpy(&haut_parleur, &hp, sizeof(hp));
		ym_produits = yp;
		ym_n = (uint32_t)(n_ym / (2u * sizeof(int32_t)));
		if (n_ym)
			memcpy(ym, attente, n_ym);
	}
	produits = p;
	if (ancienne)
		synthese_disque_lire_ancienne(synthese, n);
	else
		synthese_disque_lire(synthese, n);
	natif_n = 0;
	return 0;
}
