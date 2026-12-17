/*
 * irem-m92 : la carte principale M92 de R-Type Leo (bus du V33, ports, balayage, DMA des sprites et de la palette,
 * verrous, bus du V35).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Faits de MAME 0.289 (irem/m92.cpp, m92_v.cpp ; décrits ici, pas recopiés) :
 * - V33 : ROM 0x00000-0xBFFFF et son miroir des 64 premiers Ko en 0xC0000, VRAM 0xD0000-0xDFFFF, RAM 0xE0000-0xEFFFF,
 *   sprites 0xF8000-0xF87FF, palette 0xF8800-0xF8FFF, registres du DMA 0xF9000-0xF900F (le mot 4 déclenche le DMA : la
 *   donnée écrite ne compte pas) et registre vidéo 0xF9800, ROM en 0xFFFF0 (les 16 derniers octets du premier mégaoctet
 *   de la région) ; ports 0x00 (lecture P1/P2, écriture du verrou de commande), 0x02 (pièces et DSW3 ; bit 7 = DMA
 *   occupé ; écriture : compteurs), 0x04 DSW, 0x06 P3/P4, 0x08 (lecture du verrou de réponse), 0x40-0x43 (l'uPD71059, voie
 *   basse), 0x80-0x97 (défilement des trois plans, quatre mots chacun), 0x98-0x9F (registre maître : le mot 3 règle la
 *   ligne de l'interruption raster : (valeur & 0x1FF) - 128), 0xC0 (RESET du V35 : actif quand la donnée est nulle) ;
 * - sprites et palette : deux jeux de mémoires (accès directs ou tampons selon dmacontrol[1]) ;
 * - le DMA (dmacontrol_w, offset 4) : copie 0x400 mots de la banque de palette de la source vers celle de la destination,
 *   efface le tampon des sprites, copie la liste (triée par couche si dmacontrol[2] bit 0) quand dmacontrol[0] & 0xFF est
 *   non nul ; dure (0x400 + nombre de mots) demi-points ; pendant ce temps le bit 7 du port 0x02 vaut 0 et IR1 est bas ;
 *   à la fin, IR1 monte ;
 * - le balayage (scanline_interrupt) : à chaque ligne, IR2 monte si c'est la ligne raster, sinon descend ; IR0 monte à la
 *   ligne 248, sinon descend ;
 * - verrous (generic_latch_8) : l'écriture passe par une synchronisation ; le verrou de commande a un acquittement séparé
 *   (le V35 l'acquitte en écrivant en 0xA8044), sa sortie est la ligne INTP1 du V35 ; le verrou de réponse (écrit par le
 *   V35 en 0xA8046, lu par le V33 au port 0x08, ce qui l'acquitte) lève IR3 de l'uPD71059 ;
 * - V35 : ROM 0x00000-0x1FFFF, RAM 0xA0000-0xA3FFF, GA20 0xA8000-0xA803F, YM2151 0xA8040-0xA8043 (voie basse), verrou de
 *   commande 0xA8044, verrou de réponse 0xA8046 (écriture), ROM en 0xFFFF0.
 */
#include "irem/m92.h"

#include <string.h>

void m92_initialiser(m92_carte *carte)
{
	memset(carte, 0, sizeof(*carte));
	m92_pic_initialiser(&carte->pic);
	carte->ligne_raster = -1;
	carte->dma_occupe = 1;
	carte->p1_p2 = 0xFFFF;
	carte->coins_dsw3 = 0xFF7F;
	carte->dsw = 0xFFBF;                 /* 3 vies, Normal, continuer, sons de démo, 1C_1C (valeurs au repos, rtypeleo) */
	carte->p3_p4 = 0xFFFF;
	carte->posees[0] = carte->p1_p2; carte->posees[1] = carte->coins_dsw3; carte->posees[2] = carte->dsw; carte->posees[3] = carte->p3_p4;
	m92_ord_initialiser(carte);
}

void m92_charger_rom(m92_carte *carte, const uint8_t *rom, const uint8_t *rom_son, const uint8_t *ech)
{
	memcpy(carte->rom, rom, M92_TAILLE_ROM);
	memcpy(carte->rom_son, rom_son, M92_TAILLE_ROM_SON);
	memcpy(carte->ech, ech, M92_TAILLE_ECH);
}

/* ---- l'uPD71059 vu de la carte ---- */

static void pic_entree(m92_carte *carte, int entree, int niveau)
{
	if (m92_pic_entree(&carte->pic, entree, niveau))
		m92_ord_reevaluer_pic(carte);
}

uint8_t m92_acquitter(m92_carte *carte)
{
	int reevaluer;
	const uint8_t vecteur = m92_pic_acquitter(&carte->pic, &reevaluer);
	if (reevaluer)
		m92_ord_reevaluer_pic(carte);
	return vecteur;
}

/* ---- le GA20 (iremga20.cpp) : quatre voix PCM, un échantillon de la ROM tous les 4 coups d'horloge ----
 * Registres de voix (huit octets, quatre voix) : 0-1 début, 2-3 fin, 4 taux, 5 volume, 6 commande (bit 1 : démarrer), 7 état
 * (lecture : 1 si la voix joue). Chaque accès commence par mettre le flot à jour : les échantillons produits jusqu'à
 * maintenant compris (rien au temps 0), comme sound_stream::update. Une voix qui lit un octet nul s'arrête. */
#define M92_FREQUENCE_GA20 (M92_HORLOGE_GA20 / 4)

void m92_ga20_mettre_a_jour(m92_carte *carte)
{
	const m92_temps t = m92_maintenant(carte);
	if (t.secondes == 0 && t.atto == 0)
		return;
	/* floor(secondes x f + atto x f / 10^18), sans dépasser 64 bits : atto = a1 x 10^9 + a0 */
	const uint64_t f = M92_FREQUENCE_GA20;
	const uint64_t a1 = (uint64_t)t.atto / 1000000000u, a0 = (uint64_t)t.atto % 1000000000u;
	const uint64_t indice = (uint64_t)t.secondes * f + (a1 * f + a0 * f / 1000000000u) / 1000000000u;
	const int64_t a_faire = (int64_t)indice - (int64_t)carte->ga20_ecrits + 1;
	for (int64_t i = 0; i < a_faire; i++)
	{
		int32_t sortie = 0;
		for (int v = 0; v < 4; v++)
		{
			m92_voie_ga20 *ch = &carte->ga20_voie[v];
			if (!ch->play)
				continue;
			const uint8_t echantillon = ch->pos < M92_TAILLE_ECH ? carte->ech[ch->pos] : 0;
			if (echantillon == 0)
				ch->play = 0;
			else
			{
				sortie += ((int32_t)echantillon - 0x80) * ch->volume;      /* sampleout += (sample - 0x80) * volume */
				ch->counter--;
				if (ch->counter <= (int32_t)ch->rate)
				{
					ch->pos++;
					ch->counter = 0x100;
				}
			}
		}
		carte->ga20_anneau[(carte->ga20_ecrits + (uint64_t)i) % M92_GA20_ANNEAU] = sortie;
	}
	if (a_faire > 0)
		carte->ga20_ecrits += (uint64_t)a_faire;
}

static void ga20_ecrire(m92_carte *carte, uint32_t decalage, uint8_t donnee)
{
	m92_ga20_mettre_a_jour(carte);
	decalage &= 0x1f;
	carte->ga20[decalage] = donnee;
	const int v = (int)(decalage >> 3);
	switch (decalage & 7)
	{
	case 4: carte->ga20_voie[v].rate = donnee; break;
	case 5: carte->ga20_voie[v].volume = (int32_t)((donnee * 256) / (donnee + 10)); break;
	case 6:
		if (donnee & 2)
		{
			carte->ga20_voie[v].play = 1;
			carte->ga20_voie[v].pos = (uint32_t)(carte->ga20[v << 3 | 0] | carte->ga20[v << 3 | 1] << 8) << 4;
			carte->ga20_voie[v].end = (uint32_t)(carte->ga20[v << 3 | 2] | carte->ga20[v << 3 | 3] << 8) << 4;
			carte->ga20_voie[v].counter = 0x100;
		}
		else
			carte->ga20_voie[v].play = 0;
		break;
	}
}

static uint8_t ga20_lire(m92_carte *carte, uint32_t decalage)
{
	m92_ga20_mettre_a_jour(carte);
	decalage &= 0x1f;
	return (decalage & 7) == 7 ? (uint8_t)carte->ga20_voie[decalage >> 3].play : 0;
}

/* ---- les verrous ---- */

static void marquer_commande(m92_carte *carte, int ecrit)
{
	if (carte->verrou_ecrit != ecrit)
	{
		carte->verrou_ecrit = ecrit;
		m92_ord_ligne_v35(carte, M92_LIGNE_INTP1, ecrit);
	}
}

void m92_verrou_ecrit(m92_carte *carte, uint8_t valeur)
{
	carte->verrou = valeur;
	marquer_commande(carte, 1);
}

static void marquer_reponse(m92_carte *carte, int ecrit)
{
	if (carte->verrou2_ecrit != ecrit)
	{
		carte->verrou2_ecrit = ecrit;
		pic_entree(carte, 3, ecrit);
	}
}

void m92_verrou2_ecrit(m92_carte *carte, uint8_t valeur)
{
	carte->verrou2 = valeur;
	marquer_reponse(carte, 1);
}

void m92_ym_irq(m92_carte *carte, int actif)
{
	m92_ord_ligne_v35(carte, M92_LIGNE_INTP0, actif);
}

/* ---- le DMA des sprites et de la palette ---- */

static void dma_sprites(m92_carte *carte, int quantite)
{
	const unsigned banque = (carte->videocontrol << 7) & 0x400;
	const int trier = carte->dmacontrol[2] & 1;
	const int sauter_couche7 = !(carte->dmacontrol[2] & 8);
	int destination = 0;
	for (int couche = 0; couche < 8; couche++)
	{
		for (int decalage = 0, colonnes = 0; decalage < 0x400; decalage += 4 * colonnes)
		{
			const int courante = (carte->spriteram[banque + decalage] >> 13) & 7;
			colonnes = 1 << ((carte->spriteram[banque + decalage] >> 11) & 3);
			if ((!trier || couche == courante) && !(courante == 7 && sauter_couche7))
			{
				for (int i = 0; i < 4; i++)
					carte->spriteram_tampon[destination + i] = carte->spriteram[banque + decalage + i];
				destination += 4 * colonnes;
				if (destination >= quantite)
					return;
			}
		}
		if (couche == 6 && sauter_couche7)
			return;
	}
}

static void dma_demarrer(m92_carte *carte)
{
	int horloges = 0x400;
	const unsigned source = (carte->videocontrol << 6) & 0xc00;
	const unsigned destination = (carte->dmacontrol[2] << 2) & 0x1c00;
	for (unsigned i = 0; i < 0x400; i++)
	{
		carte->palette_tampon[i | destination] = carte->paletteram[i | source];
		carte->palette_ecrite[i | destination] = 1;
	}
	memset(carte->spriteram_tampon, 0, sizeof(carte->spriteram_tampon));
	if (carte->dmacontrol[0] & 0xff)
	{
		const int quantite = (0x100 - (carte->dmacontrol[0] & 0xff)) * 4;
		horloges += quantite;
		dma_sprites(carte, quantite);
	}
	/* pixel_period() / 2 * clocks : un mot par deux périodes de point */
	m92_ord_minuteur_dma(carte, (int64_t)(M92_ATTO_PIXEL / 2) * horloges);
	carte->dma_occupe = 0;
	pic_entree(carte, 1, 0);
}

void m92_dma_fini(m92_carte *carte)
{
	carte->dma_occupe = 1;
	pic_entree(carte, 1, 1);
}

/* ---- balayage ---- */

void m92_debut_ligne(m92_carte *carte, int ligne)
{
	if (carte->ecoutes.ligne)
		carte->ecoutes.ligne(carte->ecoutes.contexte, carte, ligne);
	pic_entree(carte, 2, ligne == carte->ligne_raster);
	pic_entree(carte, 0, ligne == M92_LIGNE_VBLANK);
}

void m92_debut_vblank(m92_carte *carte)
{
	carte->vblanks++;
	/* frame_update de MAME : les entrées posées par les scripts de la trame précédente deviennent lisibles */
	carte->p1_p2 = carte->posees[0]; carte->coins_dsw3 = carte->posees[1]; carte->dsw = carte->posees[2]; carte->p3_p4 = carte->posees[3];
	if (carte->ecoutes.vblank && !carte->ecoutes.vblank(carte->ecoutes.contexte, carte, carte->vblanks))
		carte->arret = 1;
}

/* ---- mémoire du V33 : registres par mots alignés ---- */

static uint16_t combiner(uint16_t ancien, uint16_t donnee, uint16_t masque)
{
	return (uint16_t)((ancien & ~masque) | (donnee & masque));
}

static uint16_t sprites_lire(const m92_carte *carte, uint32_t mot)
{
	if (carte->dmacontrol[1] & 1)
		return carte->spriteram_tampon[mot];
	return carte->spriteram[mot | ((carte->videocontrol << 10) & 0x400)];
}

static uint16_t palette_lire(const m92_carte *carte, uint32_t mot)
{
	if (carte->dmacontrol[1] & 2)
		return carte->palette_tampon[mot | ((carte->videocontrol << 2) & 0x1c00)];
	return carte->paletteram[mot | ((carte->videocontrol << 9) & 0xc00)];
}

/* Le mot aligné de la mémoire du V33 vu du bus, sans effet */
static uint16_t memoire_mot(const m92_carte *carte, uint32_t a)
{
	a &= 0xFFFFE;
	if (a < M92_TAILLE_ROM)
		return (uint16_t)(carte->rom[a] | carte->rom[a + 1] << 8);
	if (a >= 0xC0000 && a < 0xD0000)
		return (uint16_t)(carte->rom[a - 0xC0000] | carte->rom[a - 0xC0000 + 1] << 8);
	if (a >= 0xD0000 && a < 0xE0000)
		return (uint16_t)(carte->vram[a - 0xD0000] | carte->vram[a - 0xD0000 + 1] << 8);
	if (a >= 0xE0000 && a < 0xF0000)
		return (uint16_t)(carte->ram[a - 0xE0000] | carte->ram[a - 0xE0000 + 1] << 8);
	if (a >= 0xF8000 && a < 0xF8800)
		return sprites_lire(carte, (a - 0xF8000) >> 1);
	if (a >= 0xF8800 && a < 0xF9000)
		return palette_lire(carte, (a - 0xF8800) >> 1);
	if (a >= 0xFFFF0)
		return (uint16_t)(carte->rom[0x7FFF0 + (a - 0xFFFF0)] | carte->rom[0x7FFF0 + (a - 0xFFFF0) + 1] << 8);
	return 0;
}

uint8_t m92_regarder8(const m92_carte *carte, uint32_t a)
{
	a &= 0xFFFFF;
	const uint16_t mot = memoire_mot(carte, a);
	return (a & 1) ? (uint8_t)(mot >> 8) : (uint8_t)mot;
}

static void ecoute_lecture(m92_carte *carte, uint32_t premier, uint32_t dernier)
{
	if (!carte->ecoutes.lecture)
		return;
	for (uint32_t mot = premier & ~1u; mot <= dernier; mot += 2)
		if (mot < 0x30)
			carte->ecoutes.lecture(carte->ecoutes.contexte, carte, mot);
}

uint8_t m92_lire8(m92_carte *carte, uint32_t a)
{
	a &= 0xFFFFF;
	const uint8_t v = m92_regarder8(carte, a);
	ecoute_lecture(carte, a, a);
	return v;
}

uint16_t m92_lire16(m92_carte *carte, uint32_t a)
{
	a &= 0xFFFFF;
	uint16_t v;
	if (a & 1)
		v = (uint16_t)(m92_regarder8(carte, a) | m92_regarder8(carte, a + 1) << 8);
	else
		v = memoire_mot(carte, a);
	ecoute_lecture(carte, a, (a + 1) & 0xFFFFF);
	return v;
}

/* Une écriture dans un mot aligné de la mémoire : donnée placée dans le mot, masque des voies écrites */
static void memoire_ecrire_mot(m92_carte *carte, uint32_t a, uint16_t donnee, uint16_t masque)
{
	a &= 0xFFFFE;
	if (a >= 0xD0000 && a < 0xE0000)
	{
		const uint32_t i = a - 0xD0000;
		if (masque & 0x00FF) carte->vram[i] = (uint8_t)donnee;
		if (masque & 0xFF00) carte->vram[i + 1] = (uint8_t)(donnee >> 8);
	}
	else if (a >= 0xE0000 && a < 0xF0000)
	{
		const uint32_t i = a - 0xE0000;
		if (masque & 0x00FF) carte->ram[i] = (uint8_t)donnee;
		if (masque & 0xFF00) carte->ram[i + 1] = (uint8_t)(donnee >> 8);
	}
	else if (a >= 0xF8000 && a < 0xF8800)
	{
		const uint32_t mot = (a - 0xF8000) >> 1;
		uint16_t *cible = (carte->dmacontrol[1] & 1) ? &carte->spriteram_tampon[mot]
			: &carte->spriteram[mot | ((carte->videocontrol << 10) & 0x400)];
		*cible = combiner(*cible, donnee, masque);
	}
	else if (a >= 0xF8800 && a < 0xF9000)
	{
		const uint32_t mot = (a - 0xF8800) >> 1;
		uint16_t *cible = (carte->dmacontrol[1] & 2) ? &carte->palette_tampon[mot | ((carte->videocontrol << 2) & 0x1c00)]
			: &carte->paletteram[mot | ((carte->videocontrol << 9) & 0xc00)];
		*cible = combiner(*cible, donnee, masque);
		if (carte->dmacontrol[1] & 2)
			carte->palette_ecrite[mot | ((carte->videocontrol << 2) & 0x1c00)] = 1;
	}
	else if (a >= 0xF9000 && a < 0xF9010)
	{
		const uint32_t o = (a - 0xF9000) >> 1;
		carte->dmacontrol[o] = combiner(carte->dmacontrol[o], donnee, masque);
		if (carte->ecoutes.registre)
			carte->ecoutes.registre(carte->ecoutes.contexte, carte, a, donnee, masque);
		if (o == 4)
			dma_demarrer(carte);
	}
	else if (a == 0xF9800)
	{
		carte->videocontrol = combiner(carte->videocontrol, donnee, masque);
		if (carte->ecoutes.registre)
			carte->ecoutes.registre(carte->ecoutes.contexte, carte, a, donnee, masque);
	}
}

void m92_ecrire8(m92_carte *carte, uint32_t a, uint8_t v)
{
	a &= 0xFFFFF;
	if (a & 1)
		memoire_ecrire_mot(carte, a, (uint16_t)(v << 8), 0xFF00);
	else
		memoire_ecrire_mot(carte, a, v, 0x00FF);
}

void m92_ecrire16(m92_carte *carte, uint32_t a, uint16_t v)
{
	a &= 0xFFFFF;
	if (a & 1)
	{
		memoire_ecrire_mot(carte, a, (uint16_t)((v & 0xFF) << 8), 0xFF00);
		memoire_ecrire_mot(carte, a + 1, (uint16_t)(v >> 8), 0x00FF);
	}
	else
		memoire_ecrire_mot(carte, a, v, 0xFFFF);
}

/* ---- ports du V33 ---- */

static void port_ecrire_mot(m92_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	mot &= 0xFFFE;
	if (carte->ecoutes.port)
		carte->ecoutes.port(carte->ecoutes.contexte, carte, mot, donnee, masque);
	if (mot == 0x00)
	{
		if (masque & 0x00FF)
			m92_ord_synchroniser(carte, M92_MIN_VERROU, donnee & 0xFF);
	}
	else if (mot == 0x40 || mot == 0x42)
	{
		if (masque & 0x00FF)
		{
			m92_pic_ecrire(&carte->pic, mot == 0x42, (uint8_t)donnee);
			m92_ord_reevaluer_pic(carte);
		}
	}
	else if (mot >= 0x80 && mot < 0x98)
	{
		uint16_t *c = &carte->pf_controle[(mot - 0x80) >> 3][((mot - 0x80) >> 1) & 3];
		*c = combiner(*c, donnee, masque);
	}
	else if (mot >= 0x98 && mot < 0xA0)
	{
		const uint32_t o = (mot - 0x98) >> 1;
		carte->pf_maitre[o] = combiner(carte->pf_maitre[o], donnee, masque);
		if (o < 3)
			carte->pf_maitre_ecrit[o] = 1;      /* master_control_w a réglé l'activation des deux formes de ce plan (L4c) */
		if (o == 3)
		{
			carte->ligne_raster = (int32_t)(carte->pf_maitre[3] & 0x1ff) - 128;
			pic_entree(carte, 2, 0);
		}
	}
	else if (mot == 0xC0)
		m92_ord_ligne_v35(carte, M92_LIGNE_RESET, donnee == 0);
}

void m92_port_ecrire8(m92_carte *carte, uint32_t p, uint8_t v)
{
	p &= 0xFFFF;
	if (p & 1)
		port_ecrire_mot(carte, p, (uint16_t)(v << 8), 0xFF00);
	else
		port_ecrire_mot(carte, p, v, 0x00FF);
}

void m92_port_ecrire16(m92_carte *carte, uint32_t p, uint16_t v)
{
	p &= 0xFFFF;
	if (p & 1)
	{
		port_ecrire_mot(carte, p, (uint16_t)((v & 0xFF) << 8), 0xFF00);
		port_ecrire_mot(carte, p + 1, (uint16_t)(v >> 8), 0x00FF);
	}
	else
		port_ecrire_mot(carte, p, v, 0xFFFF);
}

/* Le mot aligné d'un port ; `voies` : celles qui sont lues (les effets de bord ne touchent que la voie basse du verrou) */
static uint16_t port_lire_mot(m92_carte *carte, uint32_t mot, uint16_t voies)
{
	switch (mot)
	{
	case 0x00: return carte->p1_p2;
	case 0x02: return (uint16_t)((carte->coins_dsw3 & ~0x80u) | (carte->dma_occupe ? 0x80u : 0));
	case 0x04: return carte->dsw;
	case 0x06: return carte->p3_p4;
	case 0x08:
		if (voies & 0x00FF)
		{
			const uint8_t v = carte->verrou2;
			marquer_reponse(carte, 0);
			return v;
		}
		return 0;
	case 0x40:
	case 0x42:
		return (voies & 0x00FF) ? m92_pic_lire(&carte->pic, mot == 0x42) : 0;
	}
	return 0;
}

uint8_t m92_port_lire8(m92_carte *carte, uint32_t p)
{
	p &= 0xFFFF;
	const uint16_t mot = port_lire_mot(carte, p & 0xFFFE, (p & 1) ? 0xFF00 : 0x00FF);
	return (p & 1) ? (uint8_t)(mot >> 8) : (uint8_t)mot;
}

uint16_t m92_port_lire16(m92_carte *carte, uint32_t p)
{
	p &= 0xFFFF;
	if (p & 1)
		return (uint16_t)(m92_port_lire8(carte, p) | m92_port_lire8(carte, p + 1) << 8);
	return port_lire_mot(carte, p, 0xFFFF);
}

/* ---- bus du V35 ---- */

uint8_t m92_son_regarder8(const m92_carte *carte, uint32_t a)
{
	a &= 0xFFFFF;
	if (a < M92_TAILLE_ROM_SON)
		return carte->rom_son[a];
	if (a >= 0xA0000 && a < 0xA4000)
		return carte->ram_son[a - 0xA0000];
	if (a >= 0xFFFF0)
		return carte->rom_son[0x1FFF0 + (a - 0xFFFF0)];
	if (a == 0xA8044)
		return carte->verrou;
	return 0;
}

uint8_t m92_son_lire8(m92_carte *carte, uint32_t a)
{
	a &= 0xFFFFF;
	if (a >= 0xA8040 && a <= 0xA8043 && !(a & 1) && carte->ym.lire)
		return carte->ym.lire(carte->ym.contexte, (a - 0xA8040) >> 1);
	if (a >= 0xA8000 && a < 0xA8040 && !(a & 1))
		return ga20_lire(carte, (a - 0xA8000) >> 1);
	return m92_son_regarder8(carte, a);
}

uint16_t m92_son_lire16(m92_carte *carte, uint32_t a)
{
	a &= 0xFFFFF;
	if (a & 1)
		return (uint16_t)(m92_son_lire8(carte, a) | m92_son_lire8(carte, a + 1) << 8);
	if (a >= 0xA8000 && a < 0xA8048)
		return m92_son_lire8(carte, a);       /* les voies hautes ne sont pas câblées */
	return (uint16_t)(m92_son_regarder8(carte, a) | m92_son_regarder8(carte, a + 1) << 8);
}

static void son_ecrire_mot(m92_carte *carte, uint32_t a, uint16_t donnee, uint16_t masque)
{
	a &= 0xFFFFE;
	if (a >= 0xA0000 && a < 0xA4000)
	{
		const uint32_t i = a - 0xA0000;
		if (masque & 0x00FF) carte->ram_son[i] = (uint8_t)donnee;
		if (masque & 0xFF00) carte->ram_son[i + 1] = (uint8_t)(donnee >> 8);
		return;
	}
	if (a >= 0xA8000 && a < 0xA8048)
	{
		if (carte->ecoutes.son && a != 0xA8044)
			carte->ecoutes.son(carte->ecoutes.contexte, carte, a, donnee, masque);
		if (!(masque & 0x00FF))
			return;
		if (a < 0xA8040)
			ga20_ecrire(carte, (a - 0xA8000) >> 1, (uint8_t)donnee);
		else if (a <= 0xA8042)
		{
			if (carte->ym.ecrire)
				carte->ym.ecrire(carte->ym.contexte, (a - 0xA8040) >> 1, (uint8_t)donnee);
		}
		else if (a == 0xA8044)
			marquer_commande(carte, 0);                           /* acknowledge_w */
		else if (a == 0xA8046)
			m92_ord_synchroniser(carte, M92_MIN_VERROU2, donnee & 0xFF);
	}
}

void m92_son_ecrire8(m92_carte *carte, uint32_t a, uint8_t v)
{
	a &= 0xFFFFF;
	if (a & 1)
		son_ecrire_mot(carte, a, (uint16_t)(v << 8), 0xFF00);
	else
		son_ecrire_mot(carte, a, v, 0x00FF);
}

void m92_son_ecrire16(m92_carte *carte, uint32_t a, uint16_t v)
{
	a &= 0xFFFFF;
	if (a & 1)
	{
		son_ecrire_mot(carte, a, (uint16_t)((v & 0xFF) << 8), 0xFF00);
		son_ecrire_mot(carte, a + 1, (uint16_t)(v >> 8), 0x00FF);
	}
	else
		son_ecrire_mot(carte, a, v, 0xFFFF);
}
