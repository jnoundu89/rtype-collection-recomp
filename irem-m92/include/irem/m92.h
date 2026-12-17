/*
 * irem-m92 : le modèle de la carte d'arcade Irem M92 (V33, V35 chiffré, YM2151, GA20) pour les jeux traduits par ArcRecomp.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Même rôle et même découpage qu'irem-m72 : la carte est ce fichier, les processeurs, le YM2151 et l'image sont
 * branchés de l'extérieur (le banc de référence m92ref y met les cœurs de MAME ; le jeu traduit y mettra les siens).
 * Aucun code de MAME n'est ici : les faits viennent de la lecture de irem/m92.cpp, m92_v.cpp, machine/pic8259.cpp,
 * machine/gen_latch.cpp et emu/schedule.cpp de MAME 0.289, et de mesures dans MAME (oracle_m92.lua, son journal).
 */
#ifndef IREM_M92_H
#define IREM_M92_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Horloges et balayage (m92.cpp : V33 18 MHz / 2, V35 14,318181 MHz, écran 26,666666 MHz / 4, 424 x 262) ---- */
#define M92_HORLOGE_V33 9000000u
#define M92_HORLOGE_V35 14318181u
#define M92_HORLOGE_YM2151 3579545u          /* 14,318181 MHz / 4 */
#define M92_HORLOGE_GA20 3579545u
#define M92_PCK_DEFAUT 8                     /* le diviseur du V35 au RESET ; le programme le met à 2 (PRC) */
#define M92_LIGNES 262
#define M92_LIGNE_VBLANK 248                 /* visible_area().max_y + 1 */
#define M92_ATTO_PIXEL 150000015000LL        /* 1e18 / 6 666 666 (l'écran : set_raw(26,666666 MHz / 4...) ; mesuré : une trame
                                              * vaut 262 x 424 pixels, soit 16 663 201 666 320 000 as) */
#define M92_PIXELS_PAR_LIGNE 424
#define M92_ATTO_LIGNE ((int64_t)M92_ATTO_PIXEL * M92_PIXELS_PAR_LIGNE)
#define M92_ATTO_PAR_SECONDE 1000000000000000000LL

/* ---- Mémoires (m92_map) ---- */
#define M92_TAILLE_ROM 0xC0000u              /* 0x00000-0xBFFFF ; 0xC0000-0xCFFFF en est le miroir des 64 premiers Ko */
#define M92_TAILLE_VRAM 0x10000u             /* 0xD0000-0xDFFFF */
#define M92_TAILLE_RAM 0x10000u              /* 0xE0000-0xEFFFF */
#define M92_TAILLE_ROM_SON 0x20000u          /* le V35 : 0x00000-0x1FFFF */
#define M92_TAILLE_RAM_SON 0x4000u           /* 0xA0000-0xA3FFF */
#define M92_TAILLE_ECH 0x80000u              /* les échantillons du GA20 */

/* ---- Instants : secondes et attosecondes, comme l'attotime de MAME ---- */
typedef struct m92_temps {
	int32_t secondes;
	int64_t atto;
} m92_temps;

m92_temps m92_temps_plus(m92_temps a, m92_temps b);
m92_temps m92_temps_plus_atto(m92_temps a, int64_t atto);   /* 0 <= atto < 10^18 */
int m92_temps_cmp(m92_temps a, m92_temps b);

/* ---- Les processeurs, vus de la carte ---- */
enum { M92_LIGNE_INT = 0, M92_LIGNE_RESET = 1, M92_LIGNE_INTP0 = 10, M92_LIGNE_INTP1 = 11 };

typedef struct m92_processeur {
	void *contexte;
	/* Exécute 'cycles' cycles au moins (arrêt à la première frontière d'instruction ou de tour de REP) ; rend les cycles
	 * réellement consommés */
	int32_t (*executer)(void *contexte, int32_t cycles);
	int32_t (*cycles_faits)(void *contexte);       /* depuis le début de l'exécution en cours */
	void (*abandonner)(void *contexte);            /* fin de tranche demandée pendant l'exécution */
	void (*ligne)(void *contexte, int ligne, int etat);   /* M92_LIGNE_* : 1 levée, 0 baissée */
	void (*reinitialiser)(void *contexte);         /* device_reset, quand la ligne RESET redescend ; peut être nul */
	void (*minuteur)(void *contexte, int numero, int32_t param);   /* échéance d'un minuteur interne du cœur (V35) ; peut être nul */
} m92_processeur;

/* ---- Le YM2151, vu de la carte (comme irem-m72) ---- */
typedef struct m92_puce_son {
	void *contexte;
	uint8_t (*lire)(void *contexte, uint32_t decalage);              /* decalage 0 : adresse, 1 : donnée ou état */
	void (*ecrire)(void *contexte, uint32_t decalage, uint8_t donnee);
	void (*minuteur)(void *contexte, int numero);
	void (*mode)(void *contexte, uint8_t donnee);
	void (*interruptions)(void *contexte);
	void (*mise_a_jour)(void *contexte);                              /* toutes les 20 ms ; peut être nul */
} m92_puce_son;

/* ---- uPD71059 (8259) ---- */
typedef struct m92_pic {
	int etat;
	uint8_t irr, isr, imr, lignes, priorite, base, ocw3;
	uint8_t niveau_ligne, mode_x86, auto_eoi, cascade, icw4_attendu, imbrique, adi, esclaves;
	uint8_t adresse_basse, adresse_haute;
	int8_t niveau_courant;
	uint8_t sequence_inta;
} m92_pic;

void m92_pic_initialiser(m92_pic *pic);
int m92_pic_entree(m92_pic *pic, int entree, int niveau);
int m92_pic_evaluer(m92_pic *pic);
uint8_t m92_pic_acquitter(m92_pic *pic, int *reevaluer);
void m92_pic_ecrire(m92_pic *pic, int a0, uint8_t valeur);
uint8_t m92_pic_lire(const m92_pic *pic, int a0);

/* ---- Ordonnanceur ---- */
enum {
	M92_MIN_LIGNE = 1,        /* début d'une ligne : le minuteur de balayage du pilote et le VBLANK de l'écran */
	M92_MIN_SON,              /* mise à jour périodique du son de MAME, 50 Hz */
	M92_MIN_PIC,              /* réévaluation de l'uPD71059 (délai nul) */
	M92_MIN_INT_V33,          /* file des changements de la ligne INT du V33 */
	M92_MIN_RESET_V35,        /* file des changements de la ligne RESET du V35 */
	M92_MIN_INTP0_V35,        /* file de la ligne INTP0 du V35 (l'IRQ du YM2151) */
	M92_MIN_INTP1_V35,        /* file de la ligne INTP1 du V35 (le verrou de commande) */
	M92_MIN_VERROU,           /* écriture du verrou de commande (V33 vers V35), param = donnée */
	M92_MIN_VERROU2,          /* écriture du verrou de réponse (V35 vers V33), param = donnée */
	M92_MIN_YM_A, M92_MIN_YM_B, M92_MIN_YM_MODE, M92_MIN_YM_IRQ,
	M92_MIN_DMA,              /* fin du DMA des sprites */
	M92_MIN_V35_0,            /* les quatre minuteurs internes du V35 (M92_MIN_V35_0 + numéro) : TM0, TM1, TM2, base de temps */
	M92_MIN_V35_1, M92_MIN_V35_2, M92_MIN_V35_3
};
#define M92_MAX_MINUTEURS 32

typedef struct m92_minuteur {
	m92_temps echeance;
	int sorte;
	int32_t param;
} m92_minuteur;

typedef struct m92_appareil {
	m92_temps local;
	int64_t atto_par_cycle;
	int decalage;
	uint32_t diviseur;
	uint32_t cycles_par_seconde;
	uint32_t suspendu, prochain_suspendu;
	int mange, prochain_mange;
	int32_t demandes;
	const m92_processeur *cpu;
	int64_t atto_local_par_cycle;   /* pour dater un accès pendant une tranche (local_time) : cycles_to_attotime passe par les horloges */
} m92_appareil;

#define M92_SUSPENDU_RESET 0x0002u

typedef struct m92_ordonnanceur {
	m92_temps base;
	m92_minuteur minuteurs[M92_MAX_MINUTEURS];
	int n_minuteurs;
	int64_t quantum;
	m92_appareil v33, v35;
	int changements_suspension;
	int en_cours;                 /* 1 : le V33 exécute ; 2 : le V35 */
	int dans_minuteur;
	m92_temps echeance_minuteur;
	int file_int[8], n_file_int;
	int file_reset[8], n_file_reset;
	int file_p0[8], n_file_p0;
	int file_p1[8], n_file_p1;
	uint64_t tranches, abandons;
	int v33_garde;                /* le V33 traduit exécute (il a gardé la main : m92_v33_rendre) */
	m92_temps cible_v33;
} m92_ordonnanceur;

/* ---- La carte ---- */
typedef struct m92_carte m92_carte;
#define M92_GA20_ANNEAU 0x100000u          /* échantillons du GA20 gardés (1 048 576, plus de 1 s) */
typedef struct m92_voie_ga20 { uint32_t rate, pos, end; int32_t counter, volume; int play; } m92_voie_ga20;

typedef struct m92_ecoutes {
	void *contexte;
	/* Une lecture de données du V33 touche le mot aligné « mot » (adresse paire), comme une écoute (tap) de MAME sur un bus
	 * de 16 bits ; appelée pour chaque mot touché, après la lecture */
	void (*lecture)(void *contexte, m92_carte *carte, uint32_t mot);
	/* Chaque écriture de port, découpée en mots alignés : adresse paire, donnée placée dans le mot, masque */
	void (*port)(void *contexte, m92_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque);
	/* Chaque écriture du V35 dans son espace de programme qui touche un registre de la carte : GA20 (0xA8000-0xA803F), YM2151
	 * (0xA8040-0xA8043), verrou de réponse (0xA8046), avec l'adresse paire du mot, la donnée dans le mot et le masque */
	void (*son)(void *contexte, m92_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque);
	/* Chaque écriture du V33 en mémoire dans les registres F9000-F900F et F9800 (adresse paire, donnée, masque) */
	void (*registre)(void *contexte, m92_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque);
	/* Début du N-ième VBLANK, avant les entrées : le moment où MAME appelle ses scripts de trame ; rend 0 pour arrêter */
	int (*vblank)(void *contexte, m92_carte *carte, uint32_t numero);
	/* Le début de chaque ligne de l'écran (0 à 261), avant tout effet de la ligne (L4c : la mise à jour partielle de l'image) ; peut être nul */
	void (*ligne)(void *contexte, m92_carte *carte, int ligne);
} m92_ecoutes;

struct m92_carte {
	uint8_t rom[M92_TAILLE_ROM];
	uint8_t vram[M92_TAILLE_VRAM];
	uint8_t ram[M92_TAILLE_RAM];
	uint16_t spriteram[0x800];         /* m_spriteram : deux listes de 0x400 mots */
	uint16_t spriteram_tampon[0x400];  /* m_spriteram_buffer */
	uint16_t paletteram[0x1000];       /* m_paletteram : quatre banques de 0x400 mots */
	uint16_t palette_tampon[0x2000];   /* la mémoire du périphérique de palette : huit banques */
	uint8_t palette_ecrite[0x2000];    /* 1 : ce stylo a reçu une écriture (sinon il garde l'arc-en-ciel de départ de MAME : L4c) */
	uint16_t dmacontrol[8];
	uint16_t videocontrol;
	uint16_t pf_controle[3][4];
	uint16_t pf_maitre[4];
	uint8_t pf_maitre_ecrit[3];        /* le registre a été écrit : avant, les deux formes (512 et 1 024 de large) du plan sont actives (L4c) */
	int32_t ligne_raster;              /* m_raster_irq_position, -1 au départ */
	int dma_occupe;

	uint8_t rom_son[M92_TAILLE_ROM_SON];
	uint8_t ram_son[M92_TAILLE_RAM_SON];
	uint8_t ech[M92_TAILLE_ECH];
	uint8_t ga20[32];                  /* les registres du GA20 */
	m92_voie_ga20 ga20_voie[4];
	uint64_t ga20_ecrits;              /* échantillons déjà produits par le flot du GA20 */
	int32_t ga20_anneau[M92_GA20_ANNEAU];   /* sampleout de chacun (l'échantillon i est en i % M92_GA20_ANNEAU), pour le haut-parleur (son.c) */
	int son_en_reset;

	/* verrous (generic_latch_8) */
	uint8_t verrou, verrou2;
	int verrou_ecrit, verrou2_ecrit;

	/* entrées au repos et posées par le scénario */
	uint16_t p1_p2, coins_dsw3, dsw, p3_p4;
	uint16_t posees[4];                /* ce que le scénario pose au VBLANK N : lu par le jeu à partir du VBLANK N + 1 (p1_p2, coins, dsw, p3_p4) */

	m92_pic pic;
	m92_ordonnanceur ord;
	m92_processeur v33, v35;
	m92_puce_son ym;
	m92_ecoutes ecoutes;
	m92_temps ym_fin_occupation;
	uint32_t vblanks;
	int arret;
	/* ce que le V35 vu de la carte demande à l'ordonnanceur : le diviseur d'horloge */
	uint32_t pck;
	int32_t v35_param[4];              /* le paramètre et la période (secondes, atto) des minuteurs internes du V35 */
	m92_temps v35_periode[4];
};

void m92_initialiser(m92_carte *carte);
void m92_charger_rom(m92_carte *carte, const uint8_t *rom_768k, const uint8_t *rom_son_128k, const uint8_t *echantillons_512k);

/* Bus du V33 : mémoire et ports (les accès de données ; les instructions se lisent par m92_regarder8) */
uint8_t m92_lire8(m92_carte *carte, uint32_t adresse);
uint16_t m92_lire16(m92_carte *carte, uint32_t adresse);
void m92_ecrire8(m92_carte *carte, uint32_t adresse, uint8_t valeur);
void m92_ecrire16(m92_carte *carte, uint32_t adresse, uint16_t valeur);
uint8_t m92_regarder8(const m92_carte *carte, uint32_t adresse);     /* sans effet : instructions, empreintes */
uint8_t m92_port_lire8(m92_carte *carte, uint32_t port);
uint16_t m92_port_lire16(m92_carte *carte, uint32_t port);
void m92_port_ecrire8(m92_carte *carte, uint32_t port, uint8_t valeur);
void m92_port_ecrire16(m92_carte *carte, uint32_t port, uint16_t valeur);
/* Bus du V35 (espace de programme ; sa RAM interne et ses registres spéciaux sont dans son cœur) */
uint8_t m92_son_lire8(m92_carte *carte, uint32_t adresse);
uint16_t m92_son_lire16(m92_carte *carte, uint32_t adresse);
void m92_son_ecrire8(m92_carte *carte, uint32_t adresse, uint8_t valeur);
void m92_son_ecrire16(m92_carte *carte, uint32_t adresse, uint16_t valeur);
uint8_t m92_son_regarder8(const m92_carte *carte, uint32_t adresse);
/* Ce que le programme du V33 lit comme registres du V35 : la ligne RESET se commande par le port 0xC0 */
void m92_v35_horloge(m92_carte *carte, uint32_t pck);
/* L'horloge du V33 multipliée par 'facteur' (« Sans ralentissements » du frontal ; 1 : la borne d'origine) */
void m92_horloge_v33(m92_carte *carte, int facteur);
void m92_ga20_mettre_a_jour(m92_carte *carte);                      /* sound_stream::update : jusqu'à maintenant compris */               /* le V35 a changé son diviseur (PRC) */

/* Temps et ordonnanceur */
void m92_ord_initialiser(m92_carte *carte);
int m92_tranche(m92_carte *carte);
/* Le V33 traduit rend la main (budget épuisé, 'faits' cycles faits) : la fin de sa tranche, le V35, les minuteurs, puis
 * le budget de sa prochaine exécution ; 0 : la carte demande l'arrêt. Même morceaux que m92_tranche. */
int32_t m92_v33_rendre(m92_carte *carte, int32_t faits);
m92_temps m92_maintenant(const m92_carte *carte);
int m92_ligne(const m92_carte *carte);
void m92_ord_synchroniser(m92_carte *carte, int sorte, int32_t param);
void m92_ord_reevaluer_pic(m92_carte *carte);
void m92_ord_minuteur_dma(m92_carte *carte, int64_t atto_total);
/* emu_timer::adjust d'un minuteur interne du V35 : échéance dans `duree` (secondes INT32_MAX : jamais), puis tous les `periode`
 * (secondes INT32_MAX : une fois) */
void m92_v35_minuteur(m92_carte *carte, int numero, m92_temps duree, int32_t param, m92_temps periode);
uint8_t m92_acquitter(m92_carte *carte);          /* l'acquittement d'interruption du V33 : le vecteur */
void m92_ord_ligne_int_v33(m92_carte *carte, int etat);
void m92_ord_ligne_v35(m92_carte *carte, int ligne, int etat);
void m92_ym_minuteur(m92_carte *carte, int numero, int32_t horloges);
void m92_ym_synchro_mode(m92_carte *carte, uint8_t donnee);
void m92_ym_synchro_interruptions(m92_carte *carte);
void m92_ym_occupation(m92_carte *carte, uint32_t horloges);
int m92_ym_occupe(const m92_carte *carte);
void m92_ym_irq(m92_carte *carte, int actif);
/* Des fonctions de la carte appelées par l'ordonnanceur */
void m92_debut_ligne(m92_carte *carte, int ligne);
void m92_debut_vblank(m92_carte *carte);
void m92_verrou_ecrit(m92_carte *carte, uint8_t valeur);
void m92_verrou2_ecrit(m92_carte *carte, uint8_t valeur);
void m92_dma_fini(m92_carte *carte);

#ifdef __cplusplus
}
#endif
#endif
