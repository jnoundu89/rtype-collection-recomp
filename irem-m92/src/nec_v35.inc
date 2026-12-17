/*
 * irem-m92 : le V35 traduit : son bus, sa zone interne, sa mise en route, sa pile dans les états
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Inclus par le runtime commun (irem-m72/src/v30.c, compilé avec -DIREM_M92 et -DNEC_V35) : ce que la carte M92 a en propre.
 */
/* ---- le bus du V35 : son espace de programme et sa zone interne ---- */


static int interne(uint32_t a)
{
	return ((a & 0xFFE00u) == v35i.idb && (v35i.ramen || ((a >> 8) & 1u))) || a == 0xFFFFFu;
}

static m92_temps clocks_en_temps(uint64_t horloges)
{
	/* device_t::clocks_to_attotime : secondes entières, puis le reste en périodes d'horloge d'une durée arrondie */
	const int64_t atto_par_horloge = (int64_t)(M92_ATTO_PAR_SECONDE / M92_HORLOGE_V35);
	m92_temps t;
	t.secondes = (int32_t)(horloges / M92_HORLOGE_V35);
	t.atto = (int64_t)(horloges % M92_HORLOGE_V35) * atto_par_horloge;
	return t;
}

static void armer_base_de_temps(unsigned pck, unsigned tb)
{
	const m92_temps duree = clocks_en_temps((uint64_t)pck << tb);
	m92_v35_minuteur(v30.carte, 3, duree, 1 << 16 /* INTTB */, duree);
}


/* prc_w : RAMEN, la base de temps, le diviseur d'horloge ; le minuteur de la base de temps est réarmé et l'ordonnanceur prévenu */
static void prc_ecrit(uint8_t d)
{
	static const unsigned bases[4] = { 10, 13, 16, 20 }, horloges[4] = { 2, 4, 8, 0 };
	v35i.ramen = (d & 0x40) == 0x40;
	v35i.tb = bases[(d & 0x0Cu) >> 2];
	v35i.pck = horloges[d & 3u];
	if (v35i.pck == 0)
		v35i.pck = 8;
	armer_base_de_temps(v35i.pck, v35i.tb);
	m92_v35_horloge(v30.carte, v35i.pck);
}

static void interne_ecrire(uint32_t a, uint32_t valeur, int bits)
{
	const uint32_t decalage = a & 0x1FFu;
	if (bits == 8 && decalage == 0x1E1u)
		return;                                        /* RFM */
	if (bits == 16 && decalage == 0x1E8u)
		return;                                        /* WTC */
	if (bits == 8 && decalage == 0x1EBu)
		prc_ecrit((uint8_t)valeur);                    /* PRC */
	else if (bits == 8 && decalage == 0x1FFu)
		v35i.idb = ((uint32_t)(valeur & 0xFFu) << 12) | 0xE00u;   /* IDB */
	else if (bits == 8 && decalage == 0x10Au)
		return;                                        /* PMC1 : le mode du port 1 (aucun port n'est branché) */
	else if (bits == 8 && decalage == 0x14Cu)
	{
		v35_ic_ecrit(0, (uint8_t)valeur);              /* EXIC0 : INTP0 et la priorité des sources externes */
		v35i.prio = (uint8_t)(valeur & 7u);
	}
	else if (bits == 8 && decalage == 0x14Du)
		v35_ic_ecrit(1, (uint8_t)valeur);              /* EXIC1 : INTP1 */
	else if (bits == 8 && decalage == 0x14Eu)
	{
		if (valeur & 0xB0u)
			v30_fatal("EXIC2 écrit à %02X : INTP2 démasquée ou demandée (V35), non modélisé", (unsigned)valeur);
	}
	else
		v30_fatal("écriture interne %d bits en %03X (V35) : non modélisée", bits, (unsigned)decalage);
}

static uint8_t v35_lire8(m92_carte *c, uint32_t a)
{
	a &= 0xFFFFFu;
	if (interne(a))
	{
		if (getenv("NEC_V35_SONDE"))
		{
			fprintf(stderr, "V35 interne R 8 %03X\n", (unsigned)(a & 0x1FFu));
			return 0;
		}
		v30_fatal("lecture interne en %05X (V35) : non modélisée", (unsigned)a);
	}
	return m92_son_lire8(c, a);
}

static uint16_t v35_lire16(m92_carte *c, uint32_t a)
{
	a &= 0xFFFFFu;
	if (a & 1u)
		return (uint16_t)(v35_lire8(c, a) | (v35_lire8(c, a + 1u) << 8));
	if (interne(a) || a == 0xFFFFEu)
		v30_fatal("lecture interne en %05X (V35) : non modélisée", (unsigned)a);
	return m92_son_lire16(c, a);
}

static void v35_ecrire8(m92_carte *c, uint32_t a, uint8_t v)
{
	a &= 0xFFFFFu;
	if (interne(a))
	{
		interne_ecrire(a, v, 8);
		return;
	}
	m92_son_ecrire8(c, a, v);
}

static void v35_ecrire16(m92_carte *c, uint32_t a, uint16_t v)
{
	a &= 0xFFFFFu;
	if (a & 1u)
	{
		v35_ecrire8(c, a, (uint8_t)v);
		v35_ecrire8(c, a + 1u, (uint8_t)(v >> 8));
		return;
	}
	if (a == 0xFFFFEu)
		v30_fatal("écriture en FFFFE (V35) : non modélisée");
	if (interne(a))
	{
		interne_ecrire(a, v, 16);
		return;
	}
	m92_son_ecrire16(c, a, v);
}

static uint8_t v35_regarder8(const m92_carte *c, uint32_t a) { return m92_son_regarder8(c, a & 0xFFFFFu); }

static const nec_bus bus_v35 = { v35_lire8, v35_lire16, v35_ecrire8, v35_ecrire16, v35_regarder8, NULL, NULL, NULL, NULL, NULL, NULL };

/* Le V35 perdu sur une adresse non traduite, puis sa commande de réveil à envoyer (voir perdre_v35) */
static int perdu_v35, reveil_v35;

/* device_reset du V25 : segments, drapeaux (IBRK = 1, MF = 0 avec une table), minuteurs ; les registres généraux (dans la RAM
 * interne), la file de préchargement et le budget ne bougent pas */
static void reinitialiser(void *contexte)
{
	(void)contexte;
	v30.ip = 0;
	v30.ibrk = 1;
	v30.f0 = v30.f1 = 0;
	v30.brk = v30.ie = v30.dir = 0;
	v30.s = v30.ov = v30.cy = v30.ac = 0;
	v30.z = 0;                      /* m_ZeroVal = 1 */
	v30.p = 0;                      /* m_ParityVal = 1 */
	v30.md = 0;                     /* m_MF = 0 : mode sécurisé, une table existe */
	v35i.pend = 0;
	v35i.demasque = 0;                  /* m_unmasked_irq = INT_IRQ | NMI_IRQ : les sources externes masquées */
	v35i.ispr = 0;
	v35i.prio = 7;
	v30.irq = 0;
	v30.arrete = 0;
	v35i.ramen = 1;
	v35i.tb = 20;
	v35i.pck = 8;
	v35i.idb = 0xFFE00;
	armer_base_de_temps(v35i.pck, v35i.tb);
	{
		const m92_temps jamais = { INT32_MAX, 0 }, zero = { 0, 0 };
		m92_v35_minuteur(v30.carte, 0, jamais, 0, zero);
		m92_v35_minuteur(v30.carte, 1, jamais, 0, zero);
		m92_v35_minuteur(v30.carte, 2, jamais, 0, zero);
	}
	v30.ps = 0xFFFFu;
	v30.ss = v30.ds0 = v30.ds1 = 0;
	if (co_v35)
		coroutine_detruire(co_v35);
	co_v35 = NULL;                  /* le programme repart du RESET sur une pile neuve */
	reprise_v35 = NULL;
	perdu_v35 = reveil_v35 = 0;
}

static void minuteur_v35(void *contexte, int numero, int32_t param)
{
	(void)contexte;
	(void)numero;
	(void)param;                    /* la demande d'interruption de la base de temps : masquée, jamais prise */
}

static void corps_v35(void *argument)
{
	(void)argument;
	if (reprise_v35)
	{
		/* l'état est celui d'un point de reprise : la fonction qui le porte saute à son étiquette, avec le budget en cours */
		const v30_reprise *r = reprise_v35;
		reprise_v35 = NULL;
		v30_reprise_cible = r->adresse;
		r->fonction();
		if (v30_reprise_cible)
			v30_fatal("la fonction de %05X n'a pas rejoint son point de reprise", (unsigned)r->adresse);
		v30.retours_ailleurs++;
	}
	for (;;)
	{
		aller(v30.ps, v30.ip);
		v30.retours_ailleurs++;
	}
}

#ifdef NEC_FORMES
/* Sans la table de déchiffrement (les jeux, depuis le 2026-12-16 : elle sort du code de MAME), l'interpréteur de secours ne sait
 * pas lire une adresse non traduite. Aucun scénario n'en rencontre ; si cela arrivait, le V35 repartirait du RESET, comme à la
 * mise sous tension, puis recevrait la commande 00 que la carte principale lui envoie alors (sans elle, il reste muet :
 * mesuré) : les bruitages reviennent, la musique à sa prochaine commande, et le jeu continue, son image inchangée. La coroutine
 * ne peut pas se détruire elle-même : elle rend la main, et executer_v35 le fait. */
#define REVEIL_V35 0x00u

static void perdre_v35(void)
{
	static unsigned pertes;
	if (pertes++ < 10)
		fprintf(stderr, "V35 : adresse non traduite %04X:%04X, le son redémarre\n", v30.ps, v30.ip);
	perdu_v35 = 1;
	v30.icount = 0;
	for (;;)
		coroutine_ceder();
}
#endif

static int32_t executer_v35(void *contexte, int32_t cycles)
{
	(void)contexte;
	v30.demandes = cycles;
	v30.icount = cycles;
	if (!co_v35)
		co_v35 = coroutine_creer(corps_v35, NULL, 1u << 18);
	coroutine_reprendre(co_v35);
#ifdef NEC_FORMES
	if (perdu_v35)
	{
		reinitialiser(NULL);
		reveil_v35 = 1;
	}
	else if (reveil_v35 && v30.ie && (v35i.demasque & 2u))
	{
		/* son programme est prêt (il écoute le verrou de commande) : une commande restée en attente est acquittée comme il le
		 * ferait, pour que celle-ci refasse un front */
		reveil_v35 = 0;
		m92_son_ecrire16(v30.carte, 0xA8044u, 0);
		m92_verrou_ecrit(v30.carte, REVEIL_V35);
	}
#endif
	return v30.demandes - v30.icount;
}

/* L'état interne du V35 que le runtime tient en plus de v30 (idb, pck...) */
size_t v30_v35_taille(void) { return sizeof(v35i); }
void v30_v35_sauver(void *tampon) { memcpy(tampon, &v35i, sizeof(v35i)); }
void v30_v35_restaurer(const void *tampon) { memcpy(&v35i, tampon, sizeof(v35i)); }

/* La pile de la coroutine du V35 (les états en mémoire : même processus, le V35 suspendu au milieu d'une fonction C ; le
 * rembobinage et les retours éclair). Un bloc de taille fixe (le rembobinage compare d'une trame à l'autre des blocs de même
 * taille) : l'entête, la pile en usage (à la même adresse) et le contexte des registres, chacun dans sa place de taille fixe. */
#define PILE_V35_CAPACITE 32768u
#define CONTEXTE_V35_CAPACITE 2048u
typedef struct pile_v35 { uint64_t fin, taille, contexte_taille; uint32_t presente, reserve; } pile_v35;

size_t v30_v35_pile_taille(void)
{
	return sizeof(pile_v35) + PILE_V35_CAPACITE + CONTEXTE_V35_CAPACITE;
}

/* La taille d'un bloc écrit par v30_v35_pile_sauver (la même toujours) */
size_t v30_v35_pile_taille_de(const void *tampon)
{
	(void)tampon;
	return v30_v35_pile_taille();
}

void v30_v35_pile_sauver(void *tampon)
{
	void *debut, *contexte;
	size_t taille, taille_contexte;
	pile_v35 e;
	char *p = (char *)tampon;
	memset(&e, 0, sizeof(e));
	memset(p, 0, v30_v35_pile_taille());
	if (co_v35)
	{
		coroutine_pile_en_usage(co_v35, &debut, &taille);
		coroutine_contexte(co_v35, &contexte, &taille_contexte);
		if (taille > PILE_V35_CAPACITE || taille_contexte > CONTEXTE_V35_CAPACITE)
			v30_fatal("la pile du V35 (%zu octets, contexte %zu) dépasse la place de l'état", taille, taille_contexte);
		e.presente = 1;
		e.fin = (uint64_t)(uintptr_t)((char *)debut + taille);
		e.taille = taille;
		e.contexte_taille = taille_contexte;
		memcpy(p, &e, sizeof(e));
		memcpy(p + sizeof(e), debut, taille);
		memcpy(p + sizeof(e) + PILE_V35_CAPACITE, contexte, taille_contexte);
		return;
	}
	memcpy(p, &e, sizeof(e));
}

/* 0, ou -1 : la pile du V35 n'est plus la même (une mise sous tension l'a refaite) */
int v30_v35_pile_restaurer(const void *tampon)
{
	void *debut, *contexte;
	size_t taille, taille_contexte;
	pile_v35 e;
	const char *p = (const char *)tampon;
	memcpy(&e, p, sizeof(e));
	if (!e.presente)
	{
		/* le V35 n'avait pas démarré : il repart du RESET sur une pile neuve */
		if (co_v35)
			coroutine_detruire(co_v35);
		co_v35 = NULL;
		return 0;
	}
	if (!co_v35)
		return -1;
	coroutine_pile_en_usage(co_v35, &debut, &taille);
	coroutine_contexte(co_v35, &contexte, &taille_contexte);
	if ((uint64_t)(uintptr_t)((char *)debut + taille) != e.fin || taille_contexte != e.contexte_taille)
		return -1;
	/* la pile revient à la même adresse : ses pointeurs restent justes dans ce processus */
	memcpy((void *)(uintptr_t)(e.fin - e.taille), p + sizeof(e), (size_t)e.taille);
	memcpy(contexte, p + sizeof(e) + PILE_V35_CAPACITE, taille_contexte);
	return 0;
}

/* Rebranche le V35 sur une carte déjà restaurée, depuis l'état d'un point de reprise : ni RESET ni minuteurs (ceux de la carte sont dans son état),
 * le programme repart sur une pile neuve à ce point (v30.ps:v30.ip de 'sauve') */
int v30_brancher_reprise(m92_carte *carte, const v30_entree *entrees, size_t nombre_entrees, const uint8_t *table, const v30_reprise *reprises,
	size_t nombre_reprises, const v30_etat *sauve)
{
	const uint32_t adresse = (((uint32_t)sauve->ps << 4) + sauve->ip) & 0xFFFFFu;
	const v30_reprise *trouvee = NULL;
	for (size_t i = 0; i < nombre_reprises; i++)
		if (reprises[i].adresse == adresse && reprises[i].cs == sauve->ps)
			trouvee = &reprises[i];
	if (!trouvee)
		return -1;
	v30 = *sauve;
	v30.carte = carte;
	v30.bus = &bus_v35;
	v30.entrees = entrees;
	v30.nombre_entrees = nombre_entrees;
	v30.table = table;
	v30.contexte = NULL;
	v30.ecoute_interruption = NULL;
	v30.ecoute_rep = NULL;
	v30.ecoute_appel = NULL;
	v30.ecoute_reprise = NULL;
	if (co_v35)
		coroutine_detruire(co_v35);
	co_v35 = NULL;
	reprise_v35 = trouvee;
	perdu_v35 = reveil_v35 = 0;
	static m92_processeur processeur;
	processeur.contexte = NULL;
	processeur.executer = executer_v35;
	processeur.cycles_faits = cycles_faits;
	processeur.abandonner = abandonner;
	processeur.ligne = ligne_int;
	processeur.reinitialiser = reinitialiser;
	processeur.minuteur = minuteur_v35;
	carte->v35 = processeur;
	carte->ord.v35.cpu = &carte->v35;
	return 0;
}

/* Branche le V35 traduit sur la carte (à la place du cœur de MAME) : l'état d'un V35 neuf, device_reset, puis la carte l'appelle
 * par executer ; 'entrees' : le programme traduit (entrees.c) */
void v30_brancher(m92_carte *carte, const v30_entree *entrees, size_t nombre_entrees, const uint8_t *table)
{
	memset(&v30, 0, sizeof(v30));
	v30.carte = carte;
	v30.bus = &bus_v35;
	v30.pref = 2;                    /* v35_device : 6 octets, 2 cycles */
	v30.cycles_pushf = 8;
	v30.cycles_decimal = v30.cycles_cmp4s = 19;
	v30.entrees = entrees;
	v30.nombre_entrees = nombre_entrees;
	v30.sans_interprete = 1;            /* l'hôte le baisse pour avoir l'interpréteur (NEC_FORMES) */
	v30.table = table;                  /* le déchiffrement des opcodes en mode sécurisé */
	v30.interpretee_min = 0xFFFFFFFFu;
	reinitialiser(NULL);
	static m92_processeur processeur;
	processeur.contexte = NULL;
	processeur.executer = executer_v35;
	processeur.cycles_faits = cycles_faits;
	processeur.abandonner = abandonner;
	processeur.ligne = ligne_int;
	processeur.reinitialiser = reinitialiser;
	processeur.minuteur = minuteur_v35;
	carte->v35 = processeur;
	carte->ord.v35.cpu = &carte->v35;
}
