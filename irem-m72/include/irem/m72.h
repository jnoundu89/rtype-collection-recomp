/*
 * irem-m72 : modèle de la carte d'arcade Irem M72 (R-Type) et de sa voisine M84 (R-Type II), en C99 sans dépendance.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Phase P8b : la variante M84 (m72_initialiser_modele). Elle garde l'ordonnanceur, le uPD71059, le verrou, le tampon
 * RST et le YM2151 de la M72, et change ceci (MAME 0.289, irem/m72.cpp : rtype2, rtype2_map, m84_cpu1_common_map,
 * m84_portmap, sound_rom_map, rtype2_sound_portmap ; m72_a.cpp ; emu/diexec.cpp pour la NMI périodique) :
 * - la mémoire du V30 : ROM de 512 Ko, RAM en 0xE0000, palettes en 0xC8000 et 0xD8000, plans en 0xD0000 et 0xD4000 ;
 *   la ligne de l'interruption raster (0xB0000, un mot) et le DMA des sprites (0xBC000, octet bas) sont écrits en
 *   mémoire et non plus par les ports 0x06 et 0x04, qui ne font plus rien ;
 * - le port 0x02 n'a plus de RESET du Z80, et le Z80 n'est jamais tenu en RESET : il part au temps 0 ;
 * - le Z80 a sa ROM (0x0000-0xEFFF) et sa RAM (0xF000-0xFFFF), que le V30 ne voit pas ; ses ports : 0x00-0x01 le
 *   YM2151, 0x80 lecture du verrou, 0x80-0x81 adresse de la voix, 0x82 le DAC, 0x83 acquittement du verrou, 0x84
 *   lecture de la ROM des voix ;
 * - une NMI périodique du Z80 (nmi_line_pulse, toutes les 128 µs) : un minuteur de plus dans l'ordonnanceur.
 *
 * Phase I3 (Image Fight) : la variante M72_MODELE_M72_8751, la M72 avec le microcontrôleur i8751 de la protection et
 * des voix (configuration m72_8751 de MAME : m72_protected_map, m72_protected_portmap, sound_protected_portmap,
 * mcu_data_map ; machine/mb8421.h, machine/gen_latch.cpp, emu/diexec.cpp, cpu/mcs51/) :
 * - le V30 : ROM de 512 Ko (0xFFFF0 lit 0x7FFF0), RAM de travail en 0xA0000, la DPRAM (MB8421, 2 K mots de 16 bits)
 *   en 0xB0000-0xB0FFF ; le port 0xC0 écrit le second verrou du son (« soundlatch2 ») ; le reste comme R-Type ;
 * - le Z80 comme R-Type (RAM son remplie par le V30, RESET par le port 0x02), plus le port 0x82 (écriture du verrou
 *   du MCU, « mculatch ») et le port 0x84 (lecture du second verrou, qui l'acquitte) ; la « donnée en attente » du
 *   second verrou est sa NMI ;
 * - le MCU, troisième processeur de l'ordonnanceur (8 MHz, 12 périodes par cycle : 666 667 cycles par seconde, soit
 *   1 499 999 250 000 as par cycle pour les tranches ; mais un accès pendant une tranche est daté à 1,5 µs par cycle,
 *   comme local_time de MAME, qui passe par l'horloge et non par la période des cycles) ; sa ROM interne de 4 Ko ;
 *   sa mémoire externe (MOVX) : 0x0000 lit la voix (et l'adresse avance) et écrit les bits 5-12 de l'adresse, 0x0001
 *   en écrit les bits 13 et plus, 0x0002 lit le verrou du MCU et l'acquitte, 0xC000-0xCFFF la DPRAM ; son port 1
 *   est le DAC ;
 * - la DPRAM : les écritures des deux côtés passent par une synchronisation (delayed_ram16_w, delayed_ram8_w) ; le
 *   V30 qui écrit le mot 0x7FF lève INT0 du MCU, le MCU qui le lit (0xCFFE ou 0xCFFF) la baisse ; l'autre sens
 *   (INTL) n'est pas branché ;
 * - les lignes INT0 et INT1 du MCU et la NMI du Z80 passent par leurs files (device_input).
 *
 * Phases P4a et P4b d'ArcRecomp : la carte principale (bus du V30, ports, uPD71059, balayage, DMA des sprites,
 * palettes, plans, défilement), le sous-système son de R-Type (Z80 sur la RAM son, verrou du son, tampon RST des
 * interruptions du Z80, YM2151) et l'ordonnancement du temps, réglé pour donner le même état que MAME 0.289 trame
 * par trame. Les processeurs ne sont pas dans ce dépôt : la carte pilote le V30 et le Z80 par une petite interface
 * (m72_processeur) et leur offre leurs bus (m72_lire8, m72_port_lire16... pour le V30 ; m72_z80_lire8,
 * m72_z80_port_ecrire8... pour le Z80). Le YM2151 non plus : la carte lui offre ce que MAME offre à ymfm
 * (minuteurs, synchronisations, ligne d'interruption, attente), et il se branche par m72_puce_son.
 *
 * Les faits viennent du pilote irem/m72*.cpp de MAME 0.289, de son ordonnanceur (emu/schedule.cpp,
 * emu/diexec.cpp), de son contrôleur d'interruptions (machine/pic8259.cpp), du verrou (machine/gen_latch.cpp), du
 * tampon RST (machine/rstbuf.cpp) et de l'interface ymfm de MAME (sound/ymfm_mame.h), lus et décrits ici, mais
 * aucune ligne n'en est reprise : ce dépôt deviendra le moteur du jeu traduit, où le code de MAME n'entre pas
 * (docs/arcrecomp/REGLES.md).
 *
 * Le temps. Une trame fait 284 lignes de 512 cycles du V30 (8 MHz), soit 145 408 cycles (55,017 Hz). Au temps 0, le
 * faisceau est au début de la ligne 256 (début du VBLANK) ; la ligne L commence donc au temps (k × 512) cycles
 * avec L = (k + 256) mod 284. Le N-ième VBLANK (N = 1, 2...) est au temps N × 145 408 cycles. Les instants sont
 * comptés en attosecondes, comme dans MAME, pour que les arrondis des horloges qui ne divisent pas la seconde
 * (le Z80 et le YM2151 à 3,579545 MHz) tombent au même endroit.
 */
#ifndef IREM_M72_H
#define IREM_M72_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Balayage ---- */
#define M72_CYCLES_PAR_LIGNE 512
#define M72_LIGNES 284
#define M72_LIGNE_VBLANK 256
#define M72_CYCLES_PAR_TRAME (M72_CYCLES_PAR_LIGNE * M72_LIGNES)
#define M72_HORLOGE_V30 8000000u
#define M72_HORLOGE_Z80 3579545u
#define M72_HORLOGE_YM2151 3579545u

/* ---- Les modèles de carte (P8b) ---- */
enum { M72_MODELE_M72 = 0, M72_MODELE_M84 = 1, M72_MODELE_M72_8751 = 2 };

/* ---- Mémoire de R-Type (rtype_map de MAME) ---- */
#define M72_TAILLE_ROM 0x40000u        /* 0x00000-0x3FFFF ; 0xFFFF0-0xFFFFF lit 0x3FFF0-0x3FFFF (reset) */
#define M72_TAILLE_ROM_MAX 0x80000u    /* la place du plus grand programme (la M84) */
#define M72_RAM_DEBUT 0x40000u
#define M72_TAILLE_RAM 0x4000u
#define M72_SPRITES_DEBUT 0xC0000u
#define M72_TAILLE_SPRITES 0x400u
#define M72_PALETTE1_DEBUT 0xC8000u    /* sprites */
#define M72_PALETTE2_DEBUT 0xCC000u    /* tuiles */
#define M72_TAILLE_PALETTE 0xC00u      /* 0x600 mots ; A9 n'est pas câblé */
#define M72_PLAN_A_DEBUT 0xD0000u
#define M72_PLAN_B_DEBUT 0xD8000u
#define M72_TAILLE_PLAN 0x4000u
#define M72_SON_DEBUT 0xE0000u         /* RAM du Z80, vue par le V30 */
#define M72_TAILLE_SON 0x10000u

/* ---- Mémoire de R-Type II (rtype2_map et m84_cpu1_common_map de MAME) ----
 * Sprites et palette 1 aux mêmes adresses que la M72 ; la RAM de travail a la même taille. */
#define M84_TAILLE_ROM 0x80000u        /* 0x00000-0x7FFFF ; 0xFFFF0-0xFFFFF lit 0x7FFF0-0x7FFFF (reset) */
#define M84_RAM_DEBUT 0xE0000u
#define M84_PALETTE2_DEBUT 0xD8000u    /* tuiles */
#define M84_PLAN_B_DEBUT 0xD4000u
#define M84_LIGNE_IRQ 0xB0000u         /* irq_line_w, un mot (0xB0000-0xB0001) */
#define M84_DMA 0xBC000u               /* dmaon_w, l'octet bas */
#define M84_Z80_RAM_DEBUT 0xF000u      /* le Z80 : ROM 0x0000-0xEFFF, RAM 0xF000-0xFFFF */
#define M84_TAILLE_ROM_Z80 0xF000u
#define M84_TAILLE_VOIX 0x20000u       /* la ROM des voix, lue en miroir sur les bits hauts de l'adresse */
#define M84_PERIODE_NMI 128000000000000LL   /* attotime::from_hz(32 MHz / 8 / 512), exactement 128 µs */

/* ---- Mémoire et horloges de la M72 avec un i8751 (Image Fight : m72_protected_map de MAME) ----
 * Sprites, palettes, plans et RAM du Z80 aux adresses de R-Type ; la RAM de travail a la même taille. */
#define M72_8751_TAILLE_ROM 0x80000u    /* 0x00000-0x7FFFF ; 0xFFFF0-0xFFFFF lit 0x7FFF0-0x7FFFF (reset) */
#define M72_8751_RAM_DEBUT 0xA0000u
#define M72_8751_DPRAM_DEBUT 0xB0000u
#define M72_8751_TAILLE_DPRAM 0x1000u   /* 2 K mots */
#define M72_8751_PORT_VERROU2 0xC0u     /* soundlatch2, l'octet bas */
#define M72_8751_TAILLE_ROM_MCU 0x1000u
#define M72_8751_TAILLE_VOIX 0x20000u   /* lue par le MCU ; MAME n'y met pas de masque (jamais dépassée, mesuré) */
#define M72_HORLOGE_MCU 8000000u
#define M72_MCU_CYCLES_PAR_SECONDE 666667u          /* execute_clocks_to_cycles : (8 000 000 + 11) / 12 */
#define M72_MCU_ATTO_LOCAL_PAR_CYCLE 1500000000000LL /* 12 périodes de 125 ns : local_time pendant une tranche */

/* ---- Instants : secondes et attosecondes (0 <= atto < 10^18), comme l'attotime de MAME ---- */
#define M72_ATTO_PAR_SECONDE 1000000000000000000LL

typedef struct m72_temps {
	int32_t secondes;
	int64_t atto;
} m72_temps;

m72_temps m72_temps_plus(m72_temps a, m72_temps b);
m72_temps m72_temps_plus_atto(m72_temps a, int64_t atto);   /* 0 <= atto < 10^18 */
int m72_temps_cmp(m72_temps a, m72_temps b);                 /* -1, 0 ou 1 */
double m72_temps_secondes(m72_temps t);

/* ---- Le processeur principal, vu de la carte ---- */
typedef struct m72_processeur {
	void *contexte;
	/* Exécute 'cycles' cycles au moins : le processeur s'arrête à la première frontière (fin d'instruction, ou
	 * tour d'une répétition REP) où il ne lui en reste plus. Rend les cycles réellement consommés. */
	int32_t (*executer)(void *contexte, int32_t cycles);
	/* Cycles consommés depuis le début de l'exécution en cours (pour dater un accès au bus). */
	int32_t (*cycles_faits)(void *contexte);
	/* Fin de tranche demandée pendant l'exécution : le processeur s'arrête après l'instruction en cours. */
	void (*abandonner)(void *contexte);
	/* Ligne d'interruption (INT du V30, INT du Z80) : 1 levée, 0 baissée. */
	void (*ligne_int)(void *contexte, int etat);
	/* Remise à zéro du processeur (device_reset de MAME), quand sa ligne RESET redescend. Peut être nul. */
	void (*reinitialiser)(void *contexte);
	/* Ligne NMI (P8b, le Z80 de la M84) : 1 levée, 0 baissée ; seul le front montant compte. Peut être nul. */
	void (*ligne_nmi)(void *contexte, int etat);
	/* I3, le MCU : une ligne d'entrée numérotée (0 INT0, 1 INT1), 1 levée, 0 baissée. Peut être nul. */
	void (*ligne)(void *contexte, int ligne, int etat);
	/* I3, le MCU : un octet de sa RAM interne (0x00-0x7F), sans effet, pour les empreintes. Peut être nul. */
	uint8_t (*regarder)(void *contexte, uint32_t adresse);
} m72_processeur;

/* ---- Le YM2151, vu de la carte ----
 * La puce elle-même (registres, minuteurs internes, son) est branchée de l'extérieur, comme les processeurs : la
 * carte lui transmet les accès du Z80 et les échéances, et lui offre en retour ce que MAME offre à ymfm (voir
 * m72_ym_minuteur et les suivantes, plus bas). Les noms entre parenthèses sont ceux de l'interface de ymfm. */
typedef struct m72_puce_son {
	void *contexte;
	/* Accès du Z80 aux ports 0x00 et 0x01 (decalage 0 : adresse, 1 : donnée ou état) ; MAME met d'abord le flot
	 * du son à jour, puis lit ou écrit la puce. */
	uint8_t (*lire)(void *contexte, uint32_t decalage);
	void (*ecrire)(void *contexte, uint32_t decalage, uint8_t donnee);
	/* Échéance d'un minuteur posé par m72_ym_minuteur (engine_timer_expired). */
	void (*minuteur)(void *contexte, int numero);
	/* Écriture du registre de mode, faite à part après une synchronisation (engine_mode_write). */
	void (*mode)(void *contexte, uint8_t donnee);
	/* Vérification des interruptions (engine_check_interrupts). */
	void (*interruptions)(void *contexte);
	/* Mise à jour périodique du son de MAME (toutes les 20 ms) ; peut être nul. */
	void (*mise_a_jour)(void *contexte);
} m72_puce_son;

/* ---- uPD71059 (8259), tel que la carte le câble : IR0 = trame, IR2 = ligne raster ---- */
typedef struct m72_pic {
	int etat;                 /* M72_PIC_PRET, M72_PIC_ICW2, M72_PIC_ICW3, M72_PIC_ICW4 */
	uint8_t irr, isr, imr;
	uint8_t lignes;           /* niveau des entrées IR0-IR7 */
	uint8_t priorite;         /* entrée la plus prioritaire */
	uint8_t base;             /* vecteur de base (ICW2 & 0xF8) */
	uint8_t ocw3;
	uint8_t niveau_ligne, mode_x86, auto_eoi, cascade, icw4_attendu, imbrique, adi, esclaves;
	uint8_t adresse_basse, adresse_haute;
	int8_t niveau_courant;    /* entrée présentée au processeur, -1 si aucune */
	uint8_t sequence_inta;    /* mode 8080 seulement */
} m72_pic;

/* ---- Ordonnanceur ---- */
enum {
	M72_MIN_LIGNE = 1,        /* début d'une ligne (le minuteur de balayage du pilote, et le VBLANK de l'écran) */
	M72_MIN_SON,              /* mise à jour périodique du son de MAME, 50 Hz : le son généré, et une frontière */
	M72_MIN_PIC,              /* réévaluation du uPD71059 (délai nul) */
	M72_MIN_INT_V30,          /* file des changements de la ligne INT du V30 (délai nul) */
	M72_MIN_RESET_Z80,        /* file des changements de la ligne RESET du Z80 (délai nul) */
	M72_MIN_VERROU,           /* écriture du verrou du son (délai nul) */
	M72_MIN_QUANTUM,          /* ajout du quantum de 1,5 µs pour 25 s (synch_callback du pilote) */
	M72_MIN_INT_Z80,          /* file des changements de la ligne INT du Z80 (délai nul) */
	M72_MIN_RST_MONTE,        /* une entrée du tampon RST monte (délai nul ; param = son bit) */
	M72_MIN_RST_DESCEND,      /* une entrée du tampon RST descend (délai nul ; param = son bit) */
	M72_MIN_YM_A,             /* minuteur A du YM2151 (un minuteur de MAME, déplacé à chaque réglage) */
	M72_MIN_YM_B,             /* minuteur B du YM2151 */
	M72_MIN_YM_MODE,          /* écriture du registre de mode du YM2151 (délai nul ; param = donnée) */
	M72_MIN_YM_IRQ,           /* vérification des interruptions du YM2151 (délai nul) */
	M72_MIN_NMI,              /* M84 : la NMI périodique du Z80 (trigger_periodic_interrupt), toutes les 128 µs */
	M72_MIN_NMI_Z80,          /* M84 et 8751 : file des changements de la ligne NMI du Z80 (délai nul) */
	M72_MIN_DPRAM_V30,        /* 8751 : écriture du V30 dans la DPRAM (delayed_ram16_w ; param comme MAME) */
	M72_MIN_DPRAM_MCU,        /* 8751 : écriture du MCU dans la DPRAM (delayed_ram8_w ; param = décalage << 8 | donnée) */
	M72_MIN_VERROU2,          /* 8751 : écriture du second verrou du son par le V30 (délai nul) */
	M72_MIN_VERROU_MCU,       /* 8751 : écriture du verrou du MCU par le Z80 (délai nul) */
	M72_MIN_INT0_MCU,         /* 8751 : file des changements de la ligne INT0 du MCU (délai nul) */
	M72_MIN_INT1_MCU          /* 8751 : file des changements de la ligne INT1 du MCU (délai nul) */
};

#define M72_MAX_MINUTEURS 32

typedef struct m72_minuteur {
	m72_temps echeance;
	int sorte;
	int32_t param;
} m72_minuteur;

typedef struct m72_appareil {
	m72_temps local;              /* temps propre du processeur */
	int64_t atto_par_cycle;
	int decalage;                 /* division des cycles : (delta >> decalage) / diviseur, comme MAME */
	uint32_t diviseur;
	uint32_t cycles_par_seconde;
	uint32_t suspendu, prochain_suspendu;
	int mange, prochain_mange;    /* suspendu mais « mange » ses cycles (RESET) */
	int32_t demandes;             /* cycles demandés dans l'exécution en cours */
	const m72_processeur *cpu;    /* le processeur branché (nul : il mange ses cycles sans rien exécuter) */
	int64_t atto_local_par_cycle; /* pour dater un accès pendant une tranche (local_time de MAME, par l'horloge de
	                               * l'appareil) ; égal à atto_par_cycle, sauf pour le MCU (I3) */
} m72_appareil;

#define M72_SUSPENDU_RESET 0x0002u

typedef struct m72_quantum {
	int64_t atto;
	m72_temps fin;                /* expire à cet instant (secondes = INT32_MAX : jamais) */
} m72_quantum;

typedef struct m72_ordonnanceur {
	m72_temps base;               /* temps commun : fin de la dernière tranche */
	m72_minuteur minuteurs[M72_MAX_MINUTEURS];
	int n_minuteurs;
	m72_quantum quanta[4];        /* rangés du plus court au plus long */
	int n_quanta;
	m72_appareil v30, z80;
	int changements_suspension;
	int en_cours;                 /* 1 : le V30 exécute ; 2 : le Z80 */
	int dans_minuteur;            /* un minuteur est en cours d'exécution */
	m72_temps echeance_minuteur;  /* son échéance (le « maintenant » des minuteurs) */
	/* files des lignes d'entrée (device_input de MAME) */
	int file_int[8], n_file_int;
	int file_reset[8], n_file_reset;
	int file_int_z80[8], n_file_int_z80;
	int file_nmi_z80[8], n_file_nmi_z80;        /* M84 */
	/* le V30 qui garde la main (programme traduit, m72_v30_rendre) : une exécution est en cours, vers cette cible */
	int v30_garde;
	m72_temps cible_v30;
	/* mesures */
	uint64_t tranches;
	uint64_t abandons;
	/* I3 : le MCU, troisième processeur (après le Z80), et les files de ses lignes INT0 et INT1 */
	m72_appareil mcu;
	int file_int0_mcu[8], n_file_int0_mcu;
	int file_int1_mcu[8], n_file_int1_mcu;
} m72_ordonnanceur;

/* ---- Entrées ---- */
/* Valeurs au repos (rtype de MAME 0.289) : tout est actif bas ; IN1 bit 7 = « sprite DMA complete », toujours 1 */
#define M72_IN0_REPOS 0xFFFFu
#define M72_IN1_REPOS 0xFFFFu
#define M72_DSW_REPOS 0xFDFBu         /* 3 vies, sons de démo, 100K, 1C_1C, mode 1, Normal, continuer, sans arrêt */
#define M84_DSW_REPOS 0xF7FFu         /* R-Type II : 3 vies, Normal, 1C_1C, mode 1, sons de démo, verticale, sans arrêt */
#define M72_8751_DSW_REPOS 0xF5FFu    /* Image Fight : 3 vies, Normal, 1C_1C, mode 1, sons de démo, droite, sans arrêt */

/* ---- La carte ---- */
typedef struct m72_carte m72_carte;

typedef struct m72_ecoutes {
	void *contexte;
	/* Chaque accès en lecture du V30 (données, pas les instructions) dont le mot aligné touche [lecture_debut,
	 * lecture_fin] : l'adresse paire du mot, comme une écoute (tap) de MAME sur un bus de 16 bits. */
	uint32_t lecture_debut, lecture_fin;
	void (*lecture)(void *contexte, m72_carte *carte, uint32_t mot);
	/* Chaque écriture de port, découpée en mots alignés : adresse paire, donnée placée dans le mot, masque. Sur la
	 * M84, aussi chaque écriture des registres de la carte en mémoire (M84_LIGNE_IRQ, M84_DMA), avec leur adresse
	 * paire sur 20 bits (toujours > 0xFF). */
	void (*port)(void *contexte, m72_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque);
	/* Début du N-ième VBLANK, après la mise à jour des entrées (le moment où MAME appelle ses scripts de trame).
	 * Rend 0 pour arrêter. */
	int (*vblank)(void *contexte, m72_carte *carte, uint32_t numero);
	/* Chaque écriture du Z80 sur un port (adresse masquée sur 8 bits, comme la carte des ports du Z80). */
	void (*port_z80)(void *contexte, m72_carte *carte, uint32_t port, uint8_t donnee);
	/* I3 : les écritures du MCU qui touchent les voix : son adresse (MOVX 0x0000 et 0x0001 : adresse 0 et 1) et son
	 * port 1, le DAC (adresse 0x90, celle du registre spécial), comme les écoutes de l'oracle. Pas celles du RESET. */
	void (*mcu)(void *contexte, m72_carte *carte, uint32_t adresse, uint8_t donnee);
} m72_ecoutes;

/* ---- L'écran, vu de la carte (P7a) : les moments où MAME dessine (irem/video.h les branche) ----
 * Rien n'est dessiné entre ces moments : la carte n'appelle l'écran qu'aux minuteurs du balayage, dans le même ordre
 * que MAME. Chaque crochet peut être nul. */
typedef struct m72_ecran {
	void *contexte;
	/* Début de la ligne 0, avant tout le reste de la ligne (reset_partial_updates de MAME). */
	void (*debut_image)(void *contexte, m72_carte *carte);
	/* Début de la ligne raster (port 0x06), avant que IR2 monte : MAME dessine jusqu'à elle comprise. */
	void (*ligne_raster)(void *contexte, m72_carte *carte, int ligne);
	/* Début du N-ième VBLANK, avant les entrées et l'écoute vblank : MAME finit l'image et la présente. */
	void (*fin_image)(void *contexte, m72_carte *carte, uint32_t numero);
} m72_ecran;

struct m72_carte {
	int modele;                                        /* M72_MODELE_M72 ou M72_MODELE_M84 */

	/* mémoires */
	uint8_t rom[M72_TAILLE_ROM_MAX];
	uint8_t ram[M72_TAILLE_RAM];
	uint8_t sprites[M72_TAILLE_SPRITES];
	uint16_t sprites_copie[M72_TAILLE_SPRITES / 2];   /* liste prise par le DMA (port 0x04) */
	uint16_t palette[2][M72_TAILLE_PALETTE / 2];
	uint8_t stylo_ecrit[512];                          /* 1 : la couleur du stylo a été écrite (P7a, voir video.h) */
	uint8_t plan[2][M72_TAILLE_PLAN];
	uint8_t ram_son[M72_TAILLE_SON];                   /* l'espace du Z80 ; M84 : sa ROM, puis sa RAM en 0xF000 */
	/* M84 : les voix (m72_audio_device) */
	uint8_t voix[M84_TAILLE_VOIX];
	uint32_t voix_adresse;                             /* m_sample_addr */
	uint8_t dac;                                       /* la dernière valeur écrite au DAC */
	uint64_t ecritures_dac;

	/* registres écrits par les ports */
	uint16_t defilement_x[2], defilement_y[2];         /* 0x82/0x86 et 0x80/0x84 : plan A, plan B */
	int32_t ligne_raster;                              /* (port 0x06 & 0x1FF) - 128 ; -1 au départ */
	uint8_t port02;
	int video_coupee, ecran_retourne;
	uint32_t copies_dma;

	/* son : le verrou (generic_latch_8, acquittement séparé), le tampon RST (rst_neg_buffer), le YM2151 */
	uint8_t verrou_son;                                /* valeur que lit le Z80 au port 0x02 */
	int verrou_ecrit;                                  /* écrit et pas encore acquitté (port 0x06 du Z80) */
	uint8_t rst;                                       /* entrées actives du tampon : 0x20 verrou, 0x10 YM2151 */
	int z80_en_reset;
	int z80_bloque;                                    /* banc : le bit 4 du port 0x02 forcé à 0 (Z80 en RESET) */
	m72_temps ym_fin_occupation;                       /* fin de l'état « occupé » du YM2151 */
	m72_puce_son ym;

	m72_pic pic;

	/* entrées : celles que le jeu lit, et celles posées pour le prochain VBLANK */
	uint16_t entrees[3];                               /* IN0, IN1, DSW */
	uint16_t entrees_posees[3];

	/* temps */
	m72_ordonnanceur ord;
	m72_processeur cpu;                                /* le V30 */
	m72_processeur z80;
	m72_ecoutes ecoutes;
	m72_ecran ecran;
	uint32_t vblanks;
	int arret;

	/* mesure des lectures de la RAM du Z80 par le V30 */
	uint64_t lectures_son;
	uint64_t lectures_son_apres_depart;                /* après la première sortie du Z80 de son RESET */
	uint32_t lecture_son_premiere_trame, lecture_son_derniere_trame;
	uint32_t lecture_son_derniere_adresse;
	int z80_parti;

	/* I3, la M72 avec un i8751 (Image Fight). Les voix sont voix[] (la ROM de 128 Ko), leur adresse voix_adresse
	 * (m_mcu_sample_addr), le DAC dac et ecritures_dac, comme sur la M84. */
	uint16_t dpram[M72_8751_TAILLE_DPRAM / 2];         /* le MB8421 de 2 K mots */
	uint8_t rom_mcu[M72_8751_TAILLE_ROM_MCU];
	uint8_t verrou2;                                   /* soundlatch2 : V30 port 0xC0 -> Z80 port 0x84, NMI */
	int verrou2_ecrit;
	uint8_t verrou_mcu;                                /* mculatch : Z80 port 0x82 -> MCU 0x0002, INT1 */
	int verrou_mcu_ecrit;
	uint64_t lectures_voix_hors;                       /* lectures des voix au-delà des 128 Ko (MAME : hors région) */
	m72_processeur mcu;
};

/* (la galerie du frontal) Une écoute des écritures du V30 dans la liste des sprites : qui les pose. Nulle : aucune. Hors de la carte :
 * un champ de plus changerait sa disposition, et les sauvegardes d'avant ne se reliraient plus (etat.h). */
extern void (*m72_sprite_ecrit)(uint32_t adresse);

/* Mise en route : tout à zéro, ROM chargée à part, temps 0, RESET. m72_initialiser est la M72 de R-Type ;
 * m72_initialiser_modele choisit la carte (M72_MODELE_M84 : R-Type II). */
void m72_initialiser(m72_carte *carte);
void m72_initialiser_modele(m72_carte *carte, int modele);
/* Les quatre ROM du programme (M72-ROM-C) : h0/l0 en 0x00000, h1/l1 en 0x20000, 64 Ko chacune, entrelacées
 * (h = octets impairs, l = octets pairs). */
void m72_charger_programme(m72_carte *carte, const uint8_t *h0, const uint8_t *l0, const uint8_t *h1,
	const uint8_t *l1);
/* Ou l'image du programme déjà entrelacée (256 Ko au moins). */
void m72_charger_image(m72_carte *carte, const uint8_t *image, size_t taille);
/* M84 : le programme entrelacé (512 Ko), la ROM du Z80 (ses 0xF000 premiers octets comptent) et celle des voix
 * (128 Ko). */
void m72_charger_m84(m72_carte *carte, const uint8_t *programme, const uint8_t *son, const uint8_t *voix);
/* La M72 avec un i8751 (I3) : le programme entrelacé (512 Ko), la ROM du MCU (4 Ko) et celle des voix (128 Ko). */
void m72_charger_8751(m72_carte *carte, const uint8_t *programme, const uint8_t *mcu, const uint8_t *voix);
void m72_brancher(m72_carte *carte, const m72_processeur *cpu, const m72_ecoutes *ecoutes);
/* Le Z80 et le YM2151 (P4b). Sans Z80 branché, il mange ses cycles comme s'il était tenu en RESET ; sans YM2151,
 * ses ports lisent 0xFF et ses écritures sont perdues. */
void m72_brancher_son(m72_carte *carte, const m72_processeur *z80, const m72_puce_son *ym);
/* L'écran (P7a) : ses crochets de balayage (irem/video.h : m72_video_brancher). */
void m72_brancher_ecran(m72_carte *carte, const m72_ecran *ecran);
/* Le MCU (I3), troisième processeur de l'ordonnanceur. Sans MCU branché, il mange ses cycles. Le brancher avant les
 * écoutes, ou le remettre à zéro avant de brancher les écoutes : MAME ne voit pas les écritures de ports du RESET. */
void m72_brancher_mcu(m72_carte *carte, const m72_processeur *mcu);

/* Une tranche de l'ordonnanceur (timeslice de MAME) : le V30 et le Z80 avancent jusqu'au prochain minuteur, par
 * quanta, puis les minuteurs échus s'exécutent. Rend 0 quand l'écoute vblank a demandé l'arrêt. */
int m72_tranche(m72_carte *carte);
/* La même chose pour un V30 qui garde la main (le programme traduit, P5) : au lieu d'être appelé par executer, il
 * appelle ceci quand son budget est épuisé. 'faits' : les cycles consommés par l'exécution qui se termine (ignoré au
 * premier appel). La machine se déroule exactement comme par m72_tranche (le même code : la fin de la tranche, le Z80,
 * les minuteurs, les tranches suivantes) jusqu'à la prochaine exécution du V30, dont le budget est rendu (> 0) ; 0
 * quand l'écoute vblank a demandé l'arrêt. Le processeur branché par m72_brancher garde ses cycles_faits, abandonner
 * et ligne_int ; son executer n'est jamais appelé. */
int32_t m72_v30_rendre(m72_carte *carte, int32_t faits);
/* Le temps « maintenant » : celui du processeur qui exécute, d'un minuteur en cours, ou la base. */
m72_temps m72_maintenant(const m72_carte *carte);
/* Le numéro de ligne en cours au temps du processeur (0 à 283). */
int m72_ligne(const m72_carte *carte);

/* ---- Le bus du V30, pour le cœur ou le programme traduit (adresses sur 20 bits) ---- */
uint8_t m72_lire8(m72_carte *carte, uint32_t adresse);
uint16_t m72_lire16(m72_carte *carte, uint32_t adresse);       /* adresse impaire : deux accès, comme MAME */
void m72_ecrire8(m72_carte *carte, uint32_t adresse, uint8_t valeur);
void m72_ecrire16(m72_carte *carte, uint32_t adresse, uint16_t valeur);
uint8_t m72_lire_instruction(const m72_carte *carte, uint32_t adresse);
/* Lecture sans écoute ni effet, pour les empreintes et les vidages (lit les palettes avec | 0xFFE0). */
uint8_t m72_regarder8(const m72_carte *carte, uint32_t adresse);

uint8_t m72_port_lire8(m72_carte *carte, uint32_t port);
uint16_t m72_port_lire16(m72_carte *carte, uint32_t port);
void m72_port_ecrire8(m72_carte *carte, uint32_t port, uint8_t valeur);
void m72_port_ecrire16(m72_carte *carte, uint32_t port, uint16_t valeur);

/* Acquittement d'interruption (cycle INTA) : le vecteur rendu par le uPD71059. */
uint8_t m72_acquitter(m72_carte *carte);

/* ---- Le bus du Z80 (sound_ram_map et rtype_sound_portmap de MAME) ----
 * Mémoire : 0x0000-0xFFFF, la RAM son (0xE0000-0xEFFFF du V30). Ports, adresse masquée sur 8 bits : 0x00-0x01 le
 * YM2151 (lecture et écriture), 0x02 lecture du verrou du son, 0x06 écriture : acquittement du verrou. Le reste
 * lit 0 et ignore les écritures. */
uint8_t m72_z80_lire8(m72_carte *carte, uint32_t adresse);
void m72_z80_ecrire8(m72_carte *carte, uint32_t adresse, uint8_t valeur);
uint8_t m72_z80_port_lire8(m72_carte *carte, uint32_t port);
void m72_z80_port_ecrire8(m72_carte *carte, uint32_t port, uint8_t valeur);
/* Acquittement d'interruption du Z80 : le vecteur du tampon RST (0xFF ^ entrées actives : RST 18h pour le verrou,
 * RST 28h pour le YM2151, RST 08h pour les deux, RST 38h si aucune). */
uint8_t m72_z80_acquitter(m72_carte *carte);
/* Lecture de l'espace du Z80 sans effet, pour les empreintes (la RAM du Z80 de la M84). */
uint8_t m72_z80_regarder8(const m72_carte *carte, uint32_t adresse);

/* ---- Le bus du MCU (I3 : mcu_data_map de MAME ; ses ports) ----
 * Programme : la ROM interne (0x0000-0x0FFF), 0 au-delà. Mémoire externe, adresse sur 16 bits : voir m72.h, en tête.
 * Ports : rien n'est branché en entrée (0xFF) ; le port 1 en sortie est le DAC. */
uint8_t m72_mcu_programme(const m72_carte *carte, uint32_t adresse);
uint8_t m72_mcu_lire(m72_carte *carte, uint32_t adresse);
void m72_mcu_ecrire(m72_carte *carte, uint32_t adresse, uint8_t valeur);
uint8_t m72_mcu_port_lire(m72_carte *carte, int port);
void m72_mcu_port_ecrire(m72_carte *carte, int port, uint8_t valeur);

/* ---- Ce que la carte offre au YM2151 (ymfm_interface, telle que MAME l'implémente dans ymfm_mame.h) ---- */
/* ymfm_set_timer : le minuteur 'numero' (0 = A, 1 = B) échoit dans 'horloges' périodes de l'horloge du YM2151 à
 * partir de maintenant ; horloges < 0 l'arrête. */
void m72_ym_minuteur(m72_carte *carte, int numero, int32_t horloges);
/* ymfm_sync_mode_write : l'écriture du registre de mode passe par une synchronisation (délai nul). */
void m72_ym_synchro_mode(m72_carte *carte, uint8_t donnee);
/* ymfm_sync_check_interrupts : par une synchronisation si un processeur exécute, tout de suite sinon. */
void m72_ym_synchro_interruptions(m72_carte *carte);
/* ymfm_update_irq : la sortie IRQ du YM2151, vers l'entrée RST 28h du tampon. */
void m72_ym_irq(m72_carte *carte, int etat);
/* ymfm_set_busy_end et ymfm_is_busy */
void m72_ym_occupation(m72_carte *carte, uint32_t horloges);
int m72_ym_occupe(const m72_carte *carte);

/* ---- uPD71059 (pic.c) ---- */
void m72_pic_initialiser(m72_pic *pic);
/* Changement d'une entrée ; rend 1 si le contrôleur doit être réévalué. */
int m72_pic_entree(m72_pic *pic, int entree, int niveau);
void m72_pic_ecrire(m72_pic *pic, int a0, uint8_t valeur);
uint8_t m72_pic_lire(const m72_pic *pic, int a0);
/* Réévaluation : rend la sortie INT (0 ou 1) et met niveau_courant à jour. */
int m72_pic_evaluer(m72_pic *pic);
/* Cycle INTA : rend le vecteur ; *reevaluer à 1 si le contrôleur doit être réévalué ensuite. */
uint8_t m72_pic_acquitter(m72_pic *pic, int *reevaluer);

/* « Sans ralentissements » (lot F2 du frontal d'ArcRecomp) : l'horloge du V30 multipliée par 'facteur' (1 : les 8 MHz
 * d'origine, le défaut ; moins de 1 vaut 1). Le reste de la carte garde son temps : balayage et VBLANK, Z80, YM2151,
 * MCU. Le programme finit donc son travail plus tôt dans la trame, et une trame qui ralentissait ne ralentit plus ;
 * au-delà de 1, la carte ne suit plus MAME. Appelé pendant une tranche, le changement compte aussi les cycles déjà
 * faits dans cette tranche (au plus une ligne, 64 µs). m72_initialiser remet l'horloge d'origine, et l'état sur
 * disque (irem/etat.h) garde celle du moment où il est pris. */
void m72_horloge_v30(m72_carte *carte, int facteur);

/* ---- Ordonnanceur (ordonnanceur.c), appelé par la carte ---- */
void m72_ord_initialiser(m72_carte *carte);
/* Pose un minuteur à délai nul (synchronize de MAME), au temps « maintenant » ; abandonne la tranche du
 * processeur en cours s'il devient le premier de la liste. */
void m72_ord_synchroniser(m72_carte *carte, int sorte, int32_t param);
/* Le minuteur du uPD71059 (un seul, déplacé à chaque demande). */
void m72_ord_reevaluer_pic(m72_carte *carte);
/* Lignes d'entrée des processeurs, par leur file (une synchronisation au premier changement de la file). */
void m72_ord_ligne_int_v30(m72_carte *carte, int etat);
void m72_ord_ligne_reset_z80(m72_carte *carte, int etat);
void m72_ord_ligne_int_z80(m72_carte *carte, int etat);
void m72_ord_ligne_nmi_z80(m72_carte *carte, int etat);
/* I3 : une ligne du MCU (0 INT0, 1 INT1), par sa file */
void m72_ord_ligne_mcu(m72_carte *carte, int ligne, int etat);
/* Le processeur qui exécute (1 : V30, 2 : Z80, 3 : le MCU), 0 sinon (entre deux tranches, ou dans un minuteur). */
int m72_ord_executant(const m72_carte *carte);

/* Événements de la carte, appelés par l'ordonnanceur (carte.c) */
void m72_debut_ligne(m72_carte *carte, int ligne);
void m72_debut_vblank(m72_carte *carte);
/* La synchronisation du verrou du son (sync_callback de generic_latch_8) */
void m72_verrou_ecrit(m72_carte *carte, uint8_t valeur);
/* Les synchronisations du tampon RST (sync_set_input et sync_clear_input de rst_buffer_device) */
void m72_rst_monte(m72_carte *carte, uint8_t bit);
void m72_rst_descend(m72_carte *carte, uint8_t bit);
/* I3 : les synchronisations de la DPRAM (delayed_ram16_w, delayed_ram8_w) et des deux verrous (sync_callback) */
void m72_dpram_v30_ecrit(m72_carte *carte, int32_t param);
void m72_dpram_mcu_ecrit(m72_carte *carte, int32_t param);
void m72_verrou2_ecrit(m72_carte *carte, uint8_t valeur);
void m72_verrou_mcu_ecrit(m72_carte *carte, uint8_t valeur);

#ifdef __cplusplus
}
#endif

#endif
