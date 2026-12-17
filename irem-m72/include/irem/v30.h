/*
 * irem-m72 : le runtime du programme traduit du NEC V30 (phase P5 d'ArcRecomp), au cycle près du cœur NEC de
 * MAME 0.289.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le C qu'écrit tools/core/v30/translate.py (une fonction par fonction du jeu, une instruction à la fois) lit et
 * écrit les registres et les drapeaux de la variable globale v30, passe par le bus de la carte (m72_lire8...), et
 * appelle ce runtime pour ce que le flot de MAME demande entre deux instructions. Ce qui suit refait, sans en
 * reprendre le code, ce que font nec.cpp et necinstr.hxx de MAME (lus dans arcrecomp/irem/reference/mame/nec/) :
 *
 * - Le temps. icount est le budget de l'exécution en cours (m_icount), demandes les cycles demandés moins ceux qu'un
 *   abandon a retirés (cycles_running de MAME) : les cycles faits sont demandes - icount. Chaque CLK retire ses
 *   cycles d'icount à sa place dans l'instruction (V30_CYCLES), parce qu'un accès au bus est daté par eux.
 * - La file de préchargement (prefetch, do_prefetch) : chaque octet de l'instruction la creuse ; à la fin, chaque
 *   octet manquant coûte 2 cycles, pris sur ceux de l'instruction s'il lui en reste plus de 2, sinon en plus ; une
 *   instruction qui change le flot (CHANGE_PC) la vide ; sinon les cycles qui restent la remplissent, 2 par octet,
 *   jusqu'à 6 (v30_file, v30_file_vide). Une interruption la vide à la fin de la première instruction de son
 *   gestionnaire (vider).
 * - La frontière entre deux instructions, la boucle d'execute_run : budget épuisé, le V30 rend la main à la carte
 *   (m72_v30_rendre : le Z80 et les minuteurs passent) qui rend un nouveau budget ; puis, si une interruption est
 *   demandée et IE mis, elle est prise : PSW poussé (8 cycles), IE et BRK effacés, le cycle INTA de la carte, le
 *   vecteur lu, PS et IP poussés, et le C du gestionnaire appelé. Son RETI pose v30.ip et v30.ps et traite lui-même
 *   la frontière qui suit. Une frontière protégée (après MOV vers un registre de segment, POP SS, BUSLOCK) ne prend
 *   pas d'interruption. HALT : chaque exécution mange tout son budget jusqu'à ce que la ligne INT monte.
 * - Les chaînes répétées : coupées quand le budget s'épuise après un tour, elles rendent la main (v30_coupure) ; à
 *   la reprise, une interruption demandée est prise et l'instruction recommence à son début au retour ; sinon elle
 *   reprend en payant 2 cycles.
 * - Les sauts et appels calculés : v30_appeler et v30_sauter cherchent l'entrée de PS:IP dans la table que la
 *   traduction écrit (entrees.c). Une adresse sans entrée, ou une entrée traduite pour un autre CS, passe à
 *   l'interpréteur de secours (plus bas) ; avec v30.sans_interprete, c'est une erreur fatale qui donne l'adresse.
 * - L'interpréteur de secours (src/v30.c, et ses formes src/v30_formes.inc, écrites par arcrecomp/v30/interprete.py
 *   depuis le lift) exécute une instruction à la fois, avec les mêmes règles : ses CLK à leur place, la file, la
 *   frontière (protégée après MOV vers un registre de segment, POP SS, BUSLOCK ; sinon il regarde la demande
 *   d'interruption à chaque frontière), les chaînes répétées coupées et reprises, les interruptions. Il prend la main
 *   à une adresse sans entrée traduite, et la rend : à une entrée traduite qu'il atteint (appelée comme une fonction
 *   C), et au RET qui sort de la fonction où il est entré. Il compte ses instructions (v30.interpretees), et
 *   ecoute_interpretation dit chaque adresse où il prend la main : ce sont des racines à ajouter à l'analyse.
 *
 * Le mode sans temps (phase P6, compilé avec V30_SANS_TEMPS) : la référence du C lisible, qui ne compte pas le temps.
 * Le programme prend un temps nul : les cycles, la file de préchargement et les frontières ne font plus rien, aucune
 * chaîne n'est coupée, et aucune interruption n'est prise entre deux instructions. Aux points d'attente du profil du
 * jeu (WAITS : la boucle de fond qui trouve sa file vide), V30_ATTENTE appelle v30_attendre : si aucune interruption
 * n'est demandée, le V30 mange son budget comme pendant HALT, et la carte (le Z80, les minuteurs, le balayage)
 * avance jusqu'à ce que la ligne INT monte ; l'interruption est alors prise. Le C lisible (v30.lisible) passe par les
 * mêmes fonctions, sans pousser PSW, PS et IP : il n'a pas de registres.
 */
#ifndef IREM_V30_H
#define IREM_V30_H

/* La famille de la carte (un seul runtime, 2026-12-16 ; voir src/v30.c) : le V30 des M72 et M84, ou, avec -DIREM_M92, le V33 de
 * la M92 et (src/v30.c compilé aussi avec -DNEC_V35) son V35. Toutes les unités d'un jeu M92 se compilent avec -DIREM_M92. */
#include "irem/famille.h"
typedef IREM_FAMILLE(carte) nec_carte;
typedef IREM_FAMILLE(ecoutes) nec_ecoutes;
typedef IREM_FAMILLE(processeur) nec_processeur;

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef IREM_M92
/* Le bus du processeur : la mémoire, les ports et ce que l'ordonnanceur rend (le V33 : la carte principale ; le V35 : l'espace
 * du son) */
typedef struct nec_bus {
	uint8_t (*lire8)(m92_carte *, uint32_t);
	uint16_t (*lire16)(m92_carte *, uint32_t);
	void (*ecrire8)(m92_carte *, uint32_t, uint8_t);
	void (*ecrire16)(m92_carte *, uint32_t, uint16_t);
	uint8_t (*regarder8)(const m92_carte *, uint32_t);
	uint8_t (*port_lire8)(m92_carte *, uint32_t);
	uint16_t (*port_lire16)(m92_carte *, uint32_t);
	void (*port_ecrire8)(m92_carte *, uint32_t, uint8_t);
	void (*port_ecrire16)(m92_carte *, uint32_t, uint16_t);
	uint8_t (*acquitter)(m92_carte *);
	int32_t (*rendre)(m92_carte *, int32_t faits);   /* m92_v33_rendre : le budget suivant, 0 pour s'arrêter */
} nec_bus;
#endif

typedef void (*v30_fonction)(void);

/* Une entrée du programme traduit : l'adresse linéaire, le CS sous lequel elle a été traduite, sa fonction */
typedef struct v30_entree {
	uint32_t adresse;
	uint16_t cs;
	v30_fonction fonction;
} v30_entree;

/* Un point de reprise (F2, la sauvegarde sur disque) : la destination d'un point d'attente du profil (WAITS), en
 * adresse linéaire, et la fonction traduite qui la porte. translate.py écrit la table (programme_reprises). */
typedef struct v30_reprise {
	uint32_t adresse;
	uint16_t cs;
	v30_fonction fonction;
} v30_reprise;

typedef struct v30_etat {
	/* registres, dans l'ordre de l'IR du lift (v30/lift.py) */
	uint16_t aw, cw, dw, bw, sp, bp, ix, iy, ds1, ps, ss, ds0;
	/* drapeaux, un bit chacun */
	uint8_t cy, p, ac, z, s, brk, ie, dir, ov, md;
#ifdef IREM_M92
	uint8_t ibrk, f0, f1;      /* V35 seulement : les drapeaux IBRK, F0 et F1 du PSW (bits 1, 3 et 5) */
#endif
	/* IP tel que le cœur de MAME le tient pendant l'instruction (pour les empreintes et les journaux) */
	uint16_t ip;

	int32_t icount;             /* m_icount */
	int32_t demandes;           /* cycles demandés, moins ceux qu'un abandon a retirés */
	int32_t cur;                /* m_cur_cycles, pour les instructions qui le tiennent dans v30 (chaînes) */
	int32_t file;               /* m_prefetch_count */
	uint8_t vider;              /* m_prefetch_reset */
	uint8_t irq;                /* m_pending_irq & INT_IRQ */
	uint8_t ligne;              /* m_irq_state */
	uint8_t arrete;             /* m_halted */
	uint32_t ea;                /* m_EA, la dernière adresse effective calculée (l'interpréteur de secours la tient ; le
	                             * code traduit, non : seules des formes registre invalides la lisent) */

	nec_carte *carte;
#ifdef IREM_M92
	const struct nec_bus *bus;
	int32_t pref;               /* cycles par octet de la file de préchargement : 1 (V33), 2 (V35) */
	const uint8_t *table;       /* V35 : la table de déchiffrement des opcodes (MF = 0) ; NULL sinon */
	uint8_t mode_etat;          /* V35 : m_mode_state, le mode (MF) qu'une interruption prend : 0 (sécurisé) ; un banc peut le changer */
	int32_t cycles_cmp4s;       /* CMP4S : 14 (V33), 19 (V35) */
	int32_t cycles_decimal;     /* cycles par octet des chaînes décimales : 18 (V33), 19 (V35) */
	int32_t cycles_pushf;       /* i_pushf, qu'une interruption exécute : CLKS(12, 8, 3), la colonne du V35 (8) ou du V33 (3) */
#endif
	const v30_entree *entrees;
	size_t nombre_entrees;

	/* mesures */
	uint64_t interruptions, rep_coupes, retours_ailleurs, appels_calcules;
	/* interruptions prises à une frontière sans que le budget soit épuisé (après EI, POP PSW, RETI, ou après une
	 * frontière protégée), et frontières protégées où une interruption attendait (elle passe à la suivante) */
	uint64_t prises_sans_rendre, differees;

	/* mode sans temps : les points d'attente passés ; le C lisible (1 : les interruptions ne poussent rien, et
	 * l'entrée du gestionnaire est cherchée par l'adresse que donne son vecteur) */
	uint64_t attentes;
	uint8_t lisible;

	/* l'interpréteur de secours : les instructions qu'il a exécutées, les fois où il a pris la main ; 1 : pas
	 * d'interpréteur, une adresse sans entrée traduite est une erreur fatale (comme en P5) */
	uint64_t interpretees, interpretations;
	/* la plus petite et la plus grande adresse linéaire où une instruction interprétée a commencé (0xFFFFFFFF et 0 :
	 * aucune), pour qu'une porte borne ce que l'interpréteur exécute (I4 : la DPRAM d'Image Fight seulement) */
	uint32_t interpretee_min, interpretee_max;
	uint8_t sans_interprete;

	/* écoutes du banc (peuvent être nulles) : chaque interruption prise (au cycle INTA, avec le vecteur), chaque
	 * REP coupé (v30.ip est le début de l'instruction, v30.cw le compte qui reste) */
	void *contexte;
	void (*ecoute_interruption)(void *contexte, uint8_t vecteur);
	void (*ecoute_rep)(void *contexte);
	/* mode sans temps : chaque point d'attente, avant que la carte avance (pour situer un écart entre deux trames) */
	void (*ecoute_attente)(void *contexte);
	/* chaque appel ou saut par adresse (v30_appeler, v30_sauter, v30_appeler_lineaire), avec l'adresse linéaire */
	void (*ecoute_appel)(void *contexte, uint32_t adresse);
	/* chaque fois que l'interpréteur de secours prend la main, avec l'adresse linéaire */
	void (*ecoute_interpretation)(void *contexte, uint32_t adresse);
	/* chaque point de reprise passé (V30_REPRISE), avec son adresse linéaire : l'hôte peut y sauver l'état */
	void (*ecoute_reprise)(void *contexte, uint32_t adresse);
} v30_etat;

extern v30_etat v30;

/* Branche le V30 traduit sur la carte (m72_brancher, avec 'ecoutes'), puis exécute le programme depuis le RESET
 * jusqu'à ce que la carte demande l'arrêt. Rend 0, ou un code d'erreur après une erreur fatale (message sur la
 * sortie d'erreur). */
int v30_executer(nec_carte *carte, const nec_ecoutes *ecoutes, const v30_entree *entrees, size_t nombre_entrees);

/* La reprise (F2) : comme v30_executer, mais sans RESET, depuis 'sauve' (un v30_etat pris par ecoute_reprise : ses
 * pointeurs et ses écoutes ne servent pas, ce sont ceux qui sont posés au moment de l'appel). La carte et le son ont
 * été relus par l'hôte. La fonction de 'reprises' qui porte le point de reprise de sauve->ps:sauve->ip est appelée,
 * et saute à son étiquette ; ensuite tout continue comme après v30_executer. Rend comme lui ; erreur fatale si
 * l'adresse n'est pas un point de reprise. */
int v30_reprendre(nec_carte *carte, const nec_ecoutes *ecoutes, const v30_entree *entrees, size_t nombre_entrees,
	const v30_reprise *reprises, size_t nombre_reprises, const v30_etat *sauve);
/* le point de reprise que la fonction appelée par v30_reprendre doit rejoindre (0 : aucun) */
extern uint32_t v30_reprise_cible;
#ifdef IREM_M92
/* Le V35 (-DNEC_V35) : l'état interne que le runtime tient en plus de v30, la pile de sa coroutine (les états en mémoire, même
 * processus : le bloc, sa sauvegarde, sa restauration ; 0, ou -1 si la pile n'est plus la même), son branchement sur la carte (un V35
 * neuf), et son rebranchement depuis un point de reprise (0, ou -1) */
size_t v30_v35_taille(void);
void v30_v35_sauver(void *tampon);
void v30_v35_restaurer(const void *tampon);
size_t v30_v35_pile_taille(void);
size_t v30_v35_pile_taille_de(const void *tampon);
void v30_v35_pile_sauver(void *tampon);
int v30_v35_pile_restaurer(const void *tampon);
void v30_brancher(m92_carte *carte, const v30_entree *entrees, size_t nombre_entrees, const uint8_t *table);
int v30_brancher_reprise(m92_carte *carte, const v30_entree *entrees, size_t nombre_entrees, const uint8_t *table, const v30_reprise *reprises,
	size_t nombre_reprises, const v30_etat *sauve);
/* FINT (V35) : le bit le plus bas de ISPR est effacé */
void v30_fint(void);
#endif

/* Ce qui dépend de la famille : le bus, et les cycles que le V30 tient pour des constantes */
#ifdef IREM_M92
#define V30_PREF v30.pref
#define V30_CYCLES_PUSHF v30.cycles_pushf
#define V30_CYCLES_CMP4S v30.cycles_cmp4s
#define V30_CYCLES_DECIMAL v30.cycles_decimal
#define V30_REGARDER8(a) v30.bus->regarder8(v30.carte, (a))
#define V30_ACQUITTER() v30.bus->acquitter(v30.carte)
#define V30_RENDRE_CARTE(faits) v30.bus->rendre(v30.carte, (faits))
#define V30_LIRE8(a) v30.bus->lire8(v30.carte, (a))
#define V30_LIRE16(a) v30.bus->lire16(v30.carte, (a))
#define V30_ECRIRE8(a, v) v30.bus->ecrire8(v30.carte, (a), (v))
#define V30_ECRIRE16(a, v) v30.bus->ecrire16(v30.carte, (a), (v))
#define V30_ENTREE8(p) v30.bus->port_lire8(v30.carte, (p))
#define V30_ENTREE16(p) v30.bus->port_lire16(v30.carte, (p))
#define V30_SORTIE8(p, v) v30.bus->port_ecrire8(v30.carte, (p), (uint8_t)(v))
#define V30_SORTIE16(p, v) v30.bus->port_ecrire16(v30.carte, (p), (uint16_t)(v))
#else
#define V30_PREF 2
#define V30_CYCLES_PUSHF 8
#define V30_CYCLES_CMP4S 19
#define V30_CYCLES_DECIMAL 19
#define V30_REGARDER8(a) m72_regarder8(v30.carte, (a))
#define V30_ACQUITTER() m72_acquitter(v30.carte)
#define V30_RENDRE_CARTE(faits) m72_v30_rendre(v30.carte, (faits))
#define V30_LIRE8(a) m72_lire8(v30.carte, (a))
#define V30_LIRE16(a) m72_lire16(v30.carte, (a))
#define V30_ECRIRE8(a, v) m72_ecrire8(v30.carte, (a), (v))
#define V30_ECRIRE16(a, v) m72_ecrire16(v30.carte, (a), (v))
#define V30_ENTREE8(p) m72_port_lire8(v30.carte, (p))
#define V30_ENTREE16(p) m72_port_lire16(v30.carte, (p))
#define V30_SORTIE8(p, v) m72_port_ecrire8(v30.carte, (p), (uint8_t)(v))
#define V30_SORTIE16(p, v) m72_port_ecrire16(v30.carte, (p), (uint16_t)(v))
#endif

/* PSW comme CompressFlags le compose */
uint16_t v30_psw(void);

/* ---- ce que le C traduit appelle ---- */

/* La frontière avant l'instruction en PS:ip quand le budget est épuisé ou qu'une interruption peut être prise.
 * Rend 1 si une interruption prise là est revenue ailleurs (la fonction rend alors la main à son appelante). */
int v30_frontiere(uint16_t ip);
/* Budget épuisé : la carte passe la main au reste de la machine, et rend un budget. */
void v30_rendre(void);
/* La même chose à une frontière protégée (aucune interruption n'y est prise). */
void v30_rendre_protegee(void);
/* Une chaîne coupée (budget épuisé après un tour) : 0 elle reprend, 1 une interruption a été prise et revenue au
 * début de l'instruction (ip_debut), 2 revenue ailleurs. */
int v30_coupure(uint16_t ip_debut);
/* Saut et appel calculés vers PS:ip ; erreur fatale sans entrée. */
void v30_sauter(uint16_t ip);
void v30_appeler(uint16_t ip);
/* Le C lisible : un appel au code d'une adresse linéaire (call_code, irem/lisible.h) ; erreur fatale sans entrée. */
void v30_appeler_lineaire(uint32_t adresse);
void v30_halte(void);
/* Mode sans temps : un point d'attente avant l'instruction en PS:ip. Le V30 attend (comme HALT) que la ligne INT
 * monte, puis prend l'interruption. Rend 1 si elle est revenue ailleurs qu'en PS:ip. Erreur fatale si IE vaut 0 (le
 * C lisible n'a pas IE : l'égalité des deux modes dépend de ce contrôle). */
int v30_attendre(uint16_t ip);
/* L'interpréteur de secours, pour les bancs pas à pas : vi remis à zéro (m_EA à 0, aucun préfixe) ; puis une étape
 * de execute_run en PS:IP (le pas à pas de BRK compris), sans frontière ni passage de main, sa file faite. Rend 1
 * si elle arrête le V30 (HALT). */
/* Le code traduit d'une fonction retirée (translate.py --retirer, pour éprouver l'interpréteur) : l'interpréteur en
 * PS:ip, jusqu'au RET qui sort de la fonction */
void v30_interpreter(uint16_t ip);
void v30_interpreteur_initialiser(void);
int v30_interpreteur_pas(void);
void v30_add4s(uint32_t base);
void v30_sub4s(uint32_t base);
void v30_cmp4s(uint32_t base);
void v30_fatal(const char *format, ...);

/* La file de préchargement à la fin d'une instruction : 'cur' ses cycles, 'octets' ceux qu'elle a lus */
static inline void v30_file(int32_t cur, int32_t octets)
{
	int32_t f = v30.file - octets;
	while (f < 0)
	{
		f++;
		if (cur > V30_PREF)
			cur -= V30_PREF;
		else
			v30.icount -= V30_PREF;
	}
	if (v30.vider)
	{
		v30.vider = 0;
		v30.file = 0;
		return;
	}
	while (cur >= V30_PREF && f < 6)
	{
		cur -= V30_PREF;
		f++;
	}
	v30.file = f;
}

static inline void v30_file_vide(int32_t cur, int32_t octets)
{
	int32_t f = v30.file - octets;
	while (f < 0)
	{
		f++;
		if (cur > V30_PREF)
			cur -= V30_PREF;
		else
			v30.icount -= V30_PREF;
	}
	v30.vider = 0;
	v30.file = 0;
}

#ifndef V30_SANS_TEMPS
#define V30_CYCLES(n) (v30.icount -= (int32_t)(n))
#define V30_CYCLES_G(n) do { const int32_t c_ = (int32_t)(n); v30.icount -= c_; v30.cur += c_; } while (0)
#define V30_FILE(cur, octets) v30_file((int32_t)(cur), (octets))
#define V30_FILE_VIDE(cur, octets) v30_file_vide((int32_t)(cur), (octets))
#define V30_FIN(cur, octets) do { const int32_t c_ = (int32_t)(cur); v30.icount -= c_; v30_file(c_, (octets)); } while (0)
#define V30_FIN_VIDE(cur, octets) do { const int32_t c_ = (int32_t)(cur); v30.icount -= c_; v30_file_vide(c_, (octets)); } while (0)

#define V30_FRONTIERE(ip_) do { if (v30.icount <= 0 && v30_frontiere(ip_)) return; } while (0)
#define V30_VERIFIER(ip_) do { if ((v30.icount <= 0 || (v30.irq && v30.ie)) && v30_frontiere(ip_)) return; } while (0)
#define V30_PROTEGEE(ip_) do { (void)(ip_); if (v30.icount <= 0) v30_rendre_protegee(); } while (0)
/* un point d'attente du profil : en mode exact, la frontière qu'il enveloppe */
#define V30_ATTENTE(frontiere, ip_) frontiere(ip_)
/* une chaîne répétée peut faire un tour de plus (do_rep* : m_icount > 0) */
#define V30_BUDGET() (v30.icount > 0)
#else
/* le mode sans temps : ni cycles, ni file, ni frontières ; on attend aux points d'attente seulement */
#define V30_CYCLES(n) ((void)(n))
#define V30_CYCLES_G(n) ((void)(n))
#define V30_FILE(cur, octets) ((void)(cur), (void)(octets))
#define V30_FILE_VIDE(cur, octets) ((void)(cur), (void)(octets))
#define V30_FIN(cur, octets) ((void)(cur), (void)(octets))
#define V30_FIN_VIDE(cur, octets) ((void)(cur), (void)(octets))
#define V30_FRONTIERE(ip_) ((void)(ip_))
#define V30_VERIFIER(ip_) ((void)(ip_))
#define V30_PROTEGEE(ip_) ((void)(ip_))
#define V30_ATTENTE(frontiere, ip_) do { if (v30_attendre(ip_)) return; } while (0)
#define V30_BUDGET() 1
#endif
#ifdef V30_TRACE
/* le banc (m92ref --trace-v33) : chaque frontière notée avant son traitement, pour comparer au crochet d'instruction de MAME */
void v30_trace(uint16_t ip);
#undef V30_FRONTIERE
#undef V30_VERIFIER
#undef V30_PROTEGEE
#define V30_FRONTIERE(ip_) do { v30_trace(ip_); if (v30.icount <= 0 && v30_frontiere(ip_)) return; } while (0)
#define V30_VERIFIER(ip_) do { v30_trace(ip_); if ((v30.icount <= 0 || (v30.irq && v30.ie)) && v30_frontiere(ip_)) return; } while (0)
#define V30_PROTEGEE(ip_) do { v30_trace(ip_); if (v30.icount <= 0) v30_rendre_protegee(); } while (0)
#endif
#define V30_AILLEURS(cs_, ip_) (v30.ip != (ip_) || v30.ps != (cs_))
/* un point de reprise, juste après la frontière d'un point d'attente : l'état est là entièrement dans v30 et la carte.
 * Pendant l'écoute, v30.ip vaut l'IP du point de reprise (ce que v30_reprendre cherche) ; il est remis ensuite, pour
 * que le passage qui continue ne change en rien */
#define V30_REPRISE(ip_, adresse_) do { if (v30.ecoute_reprise) { const uint16_t ip_avant_ = v30.ip; v30.ip = (ip_); \
	v30.ecoute_reprise(v30.contexte, (adresse_)); v30.ip = ip_avant_; } } while (0)
#define V30_PAS_A_PAS() do { if (v30.brk) v30_fatal("pas à pas (BRK) non pris en charge en %04X:%04X", v30.ps, v30.ip); } while (0)

/* ---- les opérateurs de l'IR (v30/emit_c.py), comme v30/interpreter.py ---- */

static inline uint32_t v30_shl32(uint32_t a, uint32_t n) { return a << (n & 31u); }
static inline uint32_t v30_shr32(uint32_t a, uint32_t n) { return a >> (n & 31u); }
static inline uint32_t v30_sar32(int32_t a, uint32_t n)
{
	n &= 31u;
	/* décalage arithmétique sans comportement défini par l'implémentation */
	return a < 0 ? ~(~(uint32_t)a >> n) : (uint32_t)a >> n;
}

static inline uint32_t v30_parite(uint32_t v)
{
	v &= 0xFFu;
	v ^= v >> 4;
	v ^= v >> 2;
	v ^= v >> 1;
	return (~v) & 1u;
}

static inline uint32_t v30_carry_add8(uint32_t a, uint32_t b, uint32_t c) { return ((a + b + c) >> 8) != 0; }
static inline uint32_t v30_carry_add16(uint32_t a, uint32_t b, uint32_t c) { return ((a + b + c) >> 16) != 0; }
static inline uint32_t v30_carry_sub8(uint32_t a, uint32_t b, uint32_t c) { return a < b + c; }
static inline uint32_t v30_carry_sub16(uint32_t a, uint32_t b, uint32_t c) { return a < b + c; }
static inline uint32_t v30_overflow_add8(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = (a + b + c) & 0xFFu;
	return ((a ^ r) & (b ^ r) & 0x80u) != 0;
}
static inline uint32_t v30_overflow_add16(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = (a + b + c) & 0xFFFFu;
	return ((a ^ r) & (b ^ r) & 0x8000u) != 0;
}
static inline uint32_t v30_overflow_sub8(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = (a - b - c) & 0xFFu;
	return ((a ^ b) & (a ^ r) & 0x80u) != 0;
}
static inline uint32_t v30_overflow_sub16(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t r = (a - b - c) & 0xFFFFu;
	return ((a ^ b) & (a ^ r) & 0x8000u) != 0;
}

/* ADJ4A et ADJ4S (ADJ4 de necmacro.h) : AL, CY et AC ajustés */
static inline void v30_adj4(uint32_t *al, uint32_t *ac, uint32_t *cy, int32_t premier, int32_t second)
{
	if (*ac || (*al & 0xFu) > 9u)
	{
		const uint32_t t = (*al + (uint32_t)premier) & 0xFFFFu;
		*al = t & 0xFFu;
		*ac = 1u;
		*cy = (*cy || (t & 0x100u)) ? 1u : 0u;
	}
	if (*cy || *al > 0x9Fu)
	{
		*al = (*al + (uint32_t)second) & 0xFFu;
		*cy = 1u;
	}
}
static inline uint32_t v30_h_adj4a(uint32_t al, uint32_t ac, uint32_t cy) { v30_adj4(&al, &ac, &cy, 6, 0x60); return al; }
static inline uint32_t v30_h_adj4a_cy(uint32_t al, uint32_t ac, uint32_t cy) { v30_adj4(&al, &ac, &cy, 6, 0x60); return cy; }
static inline uint32_t v30_h_adj4a_ac(uint32_t al, uint32_t ac, uint32_t cy) { v30_adj4(&al, &ac, &cy, 6, 0x60); return ac; }
static inline uint32_t v30_h_adj4s(uint32_t al, uint32_t ac, uint32_t cy) { v30_adj4(&al, &ac, &cy, -6, -0x60); return al; }
static inline uint32_t v30_h_adj4s_cy(uint32_t al, uint32_t ac, uint32_t cy) { v30_adj4(&al, &ac, &cy, -6, -0x60); return cy; }
static inline uint32_t v30_h_adj4s_ac(uint32_t al, uint32_t ac, uint32_t cy) { v30_adj4(&al, &ac, &cy, -6, -0x60); return ac; }

/* ADJBA et ADJBS (ADJB de necmacro.h) : AW ajusté, et 1 s'il l'a été ; AH suit AL déjà ajusté */
static inline uint32_t v30_adjb(uint32_t aw, uint32_t ac, int soustraire, uint32_t *ajuste)
{
	uint32_t al = aw & 0xFFu, ah = (aw >> 8) & 0xFFu;
	*ajuste = 0;
	if (ac || (al & 0xFu) > 9u)
	{
		if (soustraire)
		{
			al = (al - 6u) & 0xFFu;
			ah = (ah + (al < 6u ? 0xFEu : 0xFFu)) & 0xFFu;
		}
		else
		{
			al = (al + 6u) & 0xFFu;
			ah = (ah + (al > 0xF9u ? 2u : 1u)) & 0xFFu;
		}
		*ajuste = 1;
	}
	return (ah << 8) | (al & 0x0Fu);
}
static inline uint32_t v30_h_adjba(uint32_t aw, uint32_t ac) { uint32_t a; return v30_adjb(aw, ac, 0, &a); }
static inline uint32_t v30_h_adjba_cy(uint32_t aw, uint32_t ac) { uint32_t a; v30_adjb(aw, ac, 0, &a); return a; }
static inline uint32_t v30_h_adjbs(uint32_t aw, uint32_t ac) { uint32_t a; return v30_adjb(aw, ac, 1, &a); }
static inline uint32_t v30_h_adjbs_cy(uint32_t aw, uint32_t ac) { uint32_t a; v30_adjb(aw, ac, 1, &a); return a; }

/* CVTBD (AAM) et CVTDB (AAD), la base toujours 10 */
static inline uint32_t v30_h_cvtbd(uint32_t aw) { const uint32_t al = aw & 0xFFu; return ((al / 10u) << 8) | (al % 10u); }
static inline uint32_t v30_h_cvtdb(uint32_t aw) { return (((aw >> 8) & 0xFFu) * 10u + (aw & 0xFFu)) & 0xFFu; }

/* DIVUB, DIVB, DIVUW, DIVW de MAME : le reste au-dessus du quotient, et _ok (1 sans erreur de division) ; la division
 * du C (quotient tronqué vers 0, reste du signe du dividende), faite sur 64 bits */
static inline uint32_t v30_division(int sorte, uint32_t a, uint32_t b, uint32_t c, uint32_t *ok)
{
	int64_t dividende, diviseur, quotient, reste, bas, haut;
	uint32_t largeur;
	switch (sorte)
	{
	case 0: dividende = a & 0xFFFFu; diviseur = b & 0xFFu; bas = 0; haut = 0xFF; largeur = 8; break;       /* divu8 */
	case 1: dividende = (int16_t)(uint16_t)a; diviseur = (int8_t)(uint8_t)b; bas = -0x7F; haut = 0x7F; largeur = 8; break;
	case 2: dividende = (int64_t)((((a & 0xFFFFu) << 16) | (b & 0xFFFFu))); diviseur = c & 0xFFFFu; bas = 0; haut = 0xFFFF;
		largeur = 16; break;                                                                                  /* divu16 */
	default: dividende = (int32_t)(((a & 0xFFFFu) << 16) | (b & 0xFFFFu)); diviseur = (int16_t)(uint16_t)c; bas = -0x7FFF;
		haut = 0x7FFF; largeur = 16; break;                                                                    /* div16 */
	}
	if (!diviseur)
	{
		*ok = 0;
		return 0;
	}
	quotient = dividende / diviseur;
	reste = dividende - quotient * diviseur;
	*ok = quotient >= bas && quotient <= haut;
	{
		const uint32_t masque = largeur == 8 ? 0xFFu : 0xFFFFu;
		return (((uint32_t)reste & masque) << largeur) | ((uint32_t)quotient & masque);
	}
}
static inline uint32_t v30_h_divu8(uint32_t aw, uint32_t d) { uint32_t ok; return v30_division(0, aw, d, 0, &ok); }
static inline uint32_t v30_h_divu8_ok(uint32_t aw, uint32_t d) { uint32_t ok; v30_division(0, aw, d, 0, &ok); return ok; }
static inline uint32_t v30_h_div8(uint32_t aw, uint32_t d) { uint32_t ok; return v30_division(1, aw, d, 0, &ok); }
static inline uint32_t v30_h_div8_ok(uint32_t aw, uint32_t d) { uint32_t ok; v30_division(1, aw, d, 0, &ok); return ok; }
static inline uint32_t v30_h_divu16(uint32_t dw, uint32_t aw, uint32_t d) { uint32_t ok; return v30_division(2, dw, aw, d, &ok); }
static inline uint32_t v30_h_divu16_ok(uint32_t dw, uint32_t aw, uint32_t d) { uint32_t ok; v30_division(2, dw, aw, d, &ok); return ok; }
static inline uint32_t v30_h_div16(uint32_t dw, uint32_t aw, uint32_t d) { uint32_t ok; return v30_division(3, dw, aw, d, &ok); }
static inline uint32_t v30_h_div16_ok(uint32_t dw, uint32_t aw, uint32_t d) { uint32_t ok; v30_division(3, dw, aw, d, &ok); return ok; }

/* Les rotations comptées de MAME (ROL_BYTE... répétés 'n' fois) : la valeur, ou CY */
static inline uint32_t v30_rotation(int sorte, uint32_t v, uint32_t n, uint32_t *cy, int bits)
{
	const uint32_t plein = bits == 8 ? 0xFFu : 0xFFFFu;
	uint32_t c = *cy & 1u;
	for (uint32_t i = 0; i < (n & 0xFFu); i++)
	{
		switch (sorte)
		{
		case 0: c = (v >> (bits - 1)) & 1u; v = ((v << 1) | c) & plein; break;              /* rol */
		case 1: c = v & 1u; v = (v >> 1) | (c << (bits - 1)); break;                        /* ror */
		case 2: v = (v << 1) | c; c = (v >> bits) & 1u; v &= plein; break;                  /* rolc */
		default: v = (c << bits) | v; c = v & 1u; v >>= 1; break;                           /* rorc */
		}
	}
	*cy = c;
	return v;
}
#define V30_ROTATION(nom, sorte, bits) \
	static inline uint32_t v30_h_##nom##bits(uint32_t v, uint32_t n, uint32_t c) { return v30_rotation(sorte, v, n, &c, bits); } \
	static inline uint32_t v30_h_##nom##bits##_cy(uint32_t v, uint32_t n, uint32_t c) { v30_rotation(sorte, v, n, &c, bits); return c; }
V30_ROTATION(rol, 0, 8)
V30_ROTATION(rol, 0, 16)
V30_ROTATION(ror, 1, 8)
V30_ROTATION(ror, 1, 16)
V30_ROTATION(rolc, 2, 8)
V30_ROTATION(rolc, 2, 16)
V30_ROTATION(rorc, 3, 8)
V30_ROTATION(rorc, 3, 16)
#undef V30_ROTATION

#ifdef __cplusplus
}
#endif

#endif
