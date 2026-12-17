/*
 * irem-m72 : la carte principale M72 de R-Type (bus du V30, ports, balayage, DMA des sprites, palettes, verrou).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Faits relevés dans irem/m72.cpp et m72_v.cpp de MAME 0.289 (lus, pas recopiés) :
 *
 * Mémoire (rtype_map) : ROM 0x00000-0x3FFFF ; RAM de travail 0x40000-0x43FFF ; sprites 0xC0000-0xC03FF ;
 * palettes 0xC8000-0xC8BFF (sprites) et 0xCC000-0xCCBFF (tuiles) ; plans 0xD0000-0xD3FFF (A) et 0xD8000-0xDBFFF
 * (B) ; RAM du Z80 0xE0000-0xEFFFF ; 0xFFFF0-0xFFFFF lit la ROM : la région du programme recopie 0x20000-0x3FFFF en
 * 0xE0000, et le vecteur de RESET du V30 (FFFF:0000) tombe donc sur 0x3FFF0. Le reste ne répond pas : une lecture
 * rend 0, une écriture est perdue.
 *
 * Palettes : 0x600 mots par palette, rouge, vert et bleu en trois tables de 0x200 mots. A9 n'est pas câblé :
 * l'indice de mot perd son bit 0x100, et les mots 0x100-0x1FF, 0x300-0x3FF, 0x500-0x5FF relisent les précédents.
 * Seuls D0-D4 existent : une lecture rend le mot | 0xFFE0. Chaque écriture recalcule la couleur du stylo (indice du
 * mot & 0xFF, plus 256 pour la palette des tuiles) ; un stylo jamais écrit garde la couleur de départ de MAME
 * (stylo_ecrit, voir video.h).
 *
 * Bus de 16 bits, petit-boutiste. Un accès de mot à une adresse impaire fait deux accès alignés (l'octet bas
 * d'abord), comme le bus de MAME ; les écoutes (taps) voient les mots alignés.
 *
 * Ports (m72_portmap) :
 * - lecture : 0x00 IN0, 0x02 IN1, 0x04 DSW (mots), 0x40 et 0x42 le uPD71059 (octet bas) ; le reste rend 0 ;
 * - écriture : 0x00 verrou du son (octet bas), 0x02 port02 (octet bas), 0x04 DMA des sprites (octet bas, la
 *   donnée ne compte pas), 0x06-0x07 ligne de l'interruption raster (mot : (donnée & 0x1FF) - 128, et IR2
 *   baisse), 0x40 et 0x42 le uPD71059 (octet bas), 0x80/0x82 défilement Y/X du plan A, 0x84/0x86 du plan B (mots).
 * - port02 : bits 0-1 compteurs de pièces, bit 2 écran retourné (xor l'interrupteur SW2:1), bit 3 image coupée,
 *   bit 4 RESET du Z80 (actif bas).
 *
 * Balayage : au début de la ligne L, IR2 monte si L est la ligne raster, sinon descend ; IR0 monte si L = 256,
 * sinon descend.
 *
 * Entrées : MAME ne recalcule ses ports qu'au début de chaque VBLANK, avant d'appeler les scripts de trame. Ce que
 * le scénario pose au VBLANK N n'est donc lu qu'à partir du VBLANK N + 1 (entrees_posees -> entrees).
 *
 * Le son de R-Type (m72_audio_chips et rtype dans m72.cpp ; machine/gen_latch.cpp, machine/rstbuf.cpp ;
 * sound/ymfm_mame.h) :
 * - le Z80 (3,579545 MHz) n'a pas de ROM : il exécute la RAM son, que le V30 remplit en 0xE0000-0xEFFFF pendant
 *   que le Z80 est tenu en RESET (machine_reset le met en RESET ; le bit 4 du port 0x02 l'y garde ou l'en sort) ;
 * - le verrou du son (generic_latch_8, acquittement séparé) : l'écriture du V30 au port 0x00 passe par une
 *   synchronisation, qui range la valeur et, si le verrou n'était pas déjà « écrit », lève sa sortie « donnée en
 *   attente ». Le Z80 lit la valeur au port 0x02 sans effet, et l'acquitte en écrivant au port 0x06 (la sortie
 *   redescend si elle était levée) ;
 * - le tampon RST (rst_neg_buffer) : la sortie du verrou est son entrée RST 18h (bit 0x20), l'IRQ du YM2151 son
 *   entrée RST 28h (bit 0x10). Chaque changement d'entrée passe par une synchronisation ; la première entrée qui
 *   monte lève la ligne INT du Z80, la dernière qui descend la baisse. À l'acquittement, le Z80 (en mode IM 0) lit
 *   0xFF ^ entrées actives, une instruction RST ;
 * - le YM2151 (3,579545 MHz) aux ports 0x00-0x01 du Z80 ; sa sortie IRQ va au tampon. Pas de DAC sur R-Type
 *   (rtype retire « m72 » et « dac » de la configuration), et pas de NMI périodique.
 *
 * La carte M84 de R-Type II (P8b, voir m72.h) : mêmes processeurs, même uPD71059, même verrou, même tampon RST,
 * même YM2151 ; ce qui change est écrit à côté de la M72, choisi par carte->modele :
 * - le bus du V30 (m84_cpu1_common_map et rtype2_map) : les registres de la carte écrits en mémoire passent par
 *   controle_m84, avec la largeur que MAME leur donne : irq_line_w est un gestionnaire de mot qui ignore le masque
 *   (un octet écrit en 0xB0001 arrive comme octet haut du mot), dmaon_w un gestionnaire d'octet sur l'octet bas
 *   (0xBC001 ne déclenche rien). Un mot écrit à une adresse paire fait un seul accès, comme le bus de 16 bits de
 *   MAME ; à une adresse impaire, deux ;
 * - le port 0x02 (rtype2_port02_w) n'a pas de RESET du Z80 ; les ports 0x04 et 0x06 n'existent pas ;
 * - le bus du Z80 (sound_rom_map, rtype2_sound_portmap) : ROM jusqu'à 0xEFFF, que les écritures ne changent pas ;
 *   les voix (m72_audio_device : rtype2_sample_addr_w, sample_r, sample_w) : l'adresse est écrite par mots de 32
 *   octets aux ports 0x80 (octet bas) et 0x81 (octet haut) ; 0x84 lit la ROM des voix (en miroir sur 128 Ko) ;
 *   0x82 écrit le DAC et avance l'adresse ; le verrou se lit en 0x80 et s'acquitte en 0x83.
 */
/*
 * La M72 avec un i8751 (I3, Image Fight ; voir m72.h) : la mémoire du V30 de R-Type, avec la ROM de 512 Ko, la RAM en
 * 0xA0000 et la DPRAM en 0xB0000 ; les ports et le son de R-Type, plus les deux verrous et le bus du MCU. Ce qui
 * change est écrit à côté de la M72, choisi par carte->modele :
 * - la DPRAM (mb8421_mb8431_16_device) : 2 K mots. Le V30 la lit tout de suite (left_r : lire le mot 0x7FE acquitte
 *   INTL, que rien n'écoute) et y écrit par une synchronisation (main_mcu_w : décalage << 16 | donnée | les bits 7
 *   et 8 du masque en bits 27 et 28) ; delayed_ram16_w combine le mot sous son masque, puis, si c'est le mot 0x7FF,
 *   lève INTR (INT0 du MCU). Un mot écrit à une adresse paire fait un seul accès, comme le bus de 16 bits de MAME.
 *   Le MCU la lit tout de suite (mcu_data_r : l'octet pair ou impair du mot ; lire le mot 0x7FF baisse INTR) et y
 *   écrit par une synchronisation (mcu_data_w : décalage << 8 | donnée), où delayed_ram8_w combine l'octet ;
 * - les verrous (generic_latch_8) : l'écriture passe par une synchronisation, qui range la valeur puis lève « donnée
 *   en attente » si elle ne l'était pas. Le second verrou (soundlatch2) : écrit par le V30 au port 0xC0, lu par le
 *   Z80 au port 0x84, ce qui l'acquitte ; sa sortie est la NMI du Z80. Le verrou du MCU (mculatch, acquittement à
 *   part) : écrit par le Z80 au port 0x82, lu par le MCU en 0x0002 sans effet, acquitté par une écriture en
 *   0x0002 ; sa sortie est INT1 du MCU ;
 * - les voix : mcu_sample_r lit la ROM des voix à l'adresse et l'avance ; mcu_low_w et mcu_high_w posent l'adresse.
 *   MAME lit sans masque ; ici, au-delà de 128 Ko, la lecture rend 0 et se compte (lectures_voix_hors).
 */
#include "irem/m72.h"

#include <string.h>

void m72_initialiser(m72_carte *carte)
{
	m72_initialiser_modele(carte, M72_MODELE_M72);
}

void m72_initialiser_modele(m72_carte *carte, int modele)
{
	memset(carte, 0, sizeof(*carte));
	carte->modele = modele;
	carte->ligne_raster = -1;
	carte->entrees[0] = carte->entrees_posees[0] = M72_IN0_REPOS;
	carte->entrees[1] = carte->entrees_posees[1] = M72_IN1_REPOS;
	carte->entrees[2] = carte->entrees_posees[2] = modele == M72_MODELE_M84 ? M84_DSW_REPOS
		: modele == M72_MODELE_M72_8751 ? M72_8751_DSW_REPOS : M72_DSW_REPOS;
	m72_pic_initialiser(&carte->pic);
	m72_ord_initialiser(carte);
}

void m72_charger_programme(m72_carte *carte, const uint8_t *h0, const uint8_t *l0, const uint8_t *h1,
	const uint8_t *l1)
{
	for (uint32_t i = 0; i < 0x10000u; i++)
	{
		carte->rom[2 * i] = l0[i];
		carte->rom[2 * i + 1] = h0[i];
		carte->rom[0x20000u + 2 * i] = l1[i];
		carte->rom[0x20000u + 2 * i + 1] = h1[i];
	}
}

void m72_charger_image(m72_carte *carte, const uint8_t *image, size_t taille)
{
	memcpy(carte->rom, image, taille < M72_TAILLE_ROM ? taille : M72_TAILLE_ROM);
}

void m72_charger_m84(m72_carte *carte, const uint8_t *programme, const uint8_t *son, const uint8_t *voix)
{
	memcpy(carte->rom, programme, M84_TAILLE_ROM);
	memcpy(carte->ram_son, son, M84_TAILLE_ROM_Z80);
	memcpy(carte->voix, voix, M84_TAILLE_VOIX);
}

void m72_charger_8751(m72_carte *carte, const uint8_t *programme, const uint8_t *mcu, const uint8_t *voix)
{
	memcpy(carte->rom, programme, M72_8751_TAILLE_ROM);
	memcpy(carte->rom_mcu, mcu, M72_8751_TAILLE_ROM_MCU);
	memcpy(carte->voix, voix, M72_8751_TAILLE_VOIX);
}

void m72_brancher_mcu(m72_carte *carte, const m72_processeur *mcu)
{
	carte->mcu = *mcu;
	carte->ord.mcu.cpu = &carte->mcu;
}

void m72_brancher(m72_carte *carte, const m72_processeur *cpu, const m72_ecoutes *ecoutes)
{
	carte->cpu = *cpu;
	carte->ord.v30.cpu = &carte->cpu;
	if (ecoutes)
		carte->ecoutes = *ecoutes;
}

void m72_brancher_son(m72_carte *carte, const m72_processeur *z80, const m72_puce_son *ym)
{
	if (z80)
	{
		carte->z80 = *z80;
		carte->ord.z80.cpu = &carte->z80;
	}
	if (ym)
		carte->ym = *ym;
}

void m72_brancher_ecran(m72_carte *carte, const m72_ecran *ecran)
{
	carte->ecran = *ecran;
}

/* ---- mémoire ---- */

void (*m72_sprite_ecrit)(uint32_t adresse);

static int dans(uint32_t adresse, uint32_t debut, uint32_t taille)
{
	return adresse - debut < taille;
}

static uint16_t palette_lire(const m72_carte *carte, int n, uint32_t decalage)
{
	return (uint16_t)(carte->palette[n][(decalage >> 1) & ~0x100u] | 0xFFE0u);
}

/* m84_cpu1_common_map et rtype2_map */
static uint8_t regarder8_m84(const m72_carte *carte, uint32_t adresse)
{
	if (adresse < M84_TAILLE_ROM)
		return carte->rom[adresse];
	if (dans(adresse, M84_RAM_DEBUT, M72_TAILLE_RAM))
		return carte->ram[adresse - M84_RAM_DEBUT];
	if (dans(adresse, M72_SPRITES_DEBUT, M72_TAILLE_SPRITES))
		return carte->sprites[adresse - M72_SPRITES_DEBUT];
	if (dans(adresse, M72_PALETTE1_DEBUT, M72_TAILLE_PALETTE) || dans(adresse, M84_PALETTE2_DEBUT, M72_TAILLE_PALETTE))
	{
		const int n = adresse >= M84_PALETTE2_DEBUT;
		const uint16_t mot = palette_lire(carte, n, adresse - (n ? M84_PALETTE2_DEBUT : M72_PALETTE1_DEBUT));
		return (uint8_t)((adresse & 1) ? mot >> 8 : mot);
	}
	if (dans(adresse, M72_PLAN_A_DEBUT, M72_TAILLE_PLAN))
		return carte->plan[0][adresse - M72_PLAN_A_DEBUT];
	if (dans(adresse, M84_PLAN_B_DEBUT, M72_TAILLE_PLAN))
		return carte->plan[1][adresse - M84_PLAN_B_DEBUT];
	if (adresse >= 0xFFFF0u)
		return carte->rom[0x7FFF0u + (adresse & 0xFu)];
	return 0;
}

/* m72_protected_map (I3) : la mémoire de R-Type, ROM de 512 Ko, RAM en 0xA0000, DPRAM en 0xB0000 */
static uint8_t regarder8_8751(const m72_carte *carte, uint32_t adresse)
{
	if (adresse < M72_8751_TAILLE_ROM)
		return carte->rom[adresse];
	if (dans(adresse, M72_8751_RAM_DEBUT, M72_TAILLE_RAM))
		return carte->ram[adresse - M72_8751_RAM_DEBUT];
	if (dans(adresse, M72_8751_DPRAM_DEBUT, M72_8751_TAILLE_DPRAM))
	{
		const uint16_t mot = carte->dpram[(adresse - M72_8751_DPRAM_DEBUT) >> 1];
		return (uint8_t)((adresse & 1) ? mot >> 8 : mot);
	}
	if (dans(adresse, M72_SPRITES_DEBUT, M72_TAILLE_SPRITES))
		return carte->sprites[adresse - M72_SPRITES_DEBUT];
	if (dans(adresse, M72_PALETTE1_DEBUT, M72_TAILLE_PALETTE) || dans(adresse, M72_PALETTE2_DEBUT, M72_TAILLE_PALETTE))
	{
		const int n = adresse >= M72_PALETTE2_DEBUT;
		const uint16_t mot = palette_lire(carte, n, adresse - (n ? M72_PALETTE2_DEBUT : M72_PALETTE1_DEBUT));
		return (uint8_t)((adresse & 1) ? mot >> 8 : mot);
	}
	if (dans(adresse, M72_PLAN_A_DEBUT, M72_TAILLE_PLAN))
		return carte->plan[0][adresse - M72_PLAN_A_DEBUT];
	if (dans(adresse, M72_PLAN_B_DEBUT, M72_TAILLE_PLAN))
		return carte->plan[1][adresse - M72_PLAN_B_DEBUT];
	if (dans(adresse, M72_SON_DEBUT, M72_TAILLE_SON))
		return carte->ram_son[adresse - M72_SON_DEBUT];
	if (adresse >= 0xFFFF0u)
		return carte->rom[0x7FFF0u + (adresse & 0xFu)];
	return 0;
}

uint8_t m72_regarder8(const m72_carte *carte, uint32_t adresse)
{
	adresse &= 0xFFFFFu;
	if (carte->modele == M72_MODELE_M84)
		return regarder8_m84(carte, adresse);
	if (carte->modele == M72_MODELE_M72_8751)
		return regarder8_8751(carte, adresse);
	if (adresse < M72_TAILLE_ROM)
		return carte->rom[adresse];
	if (dans(adresse, M72_RAM_DEBUT, M72_TAILLE_RAM))
		return carte->ram[adresse - M72_RAM_DEBUT];
	if (dans(adresse, M72_SPRITES_DEBUT, M72_TAILLE_SPRITES))
		return carte->sprites[adresse - M72_SPRITES_DEBUT];
	if (dans(adresse, M72_PALETTE1_DEBUT, M72_TAILLE_PALETTE) || dans(adresse, M72_PALETTE2_DEBUT, M72_TAILLE_PALETTE))
	{
		const int n = adresse >= M72_PALETTE2_DEBUT;
		const uint16_t mot = palette_lire(carte, n, adresse - (n ? M72_PALETTE2_DEBUT : M72_PALETTE1_DEBUT));
		return (uint8_t)((adresse & 1) ? mot >> 8 : mot);
	}
	if (dans(adresse, M72_PLAN_A_DEBUT, M72_TAILLE_PLAN))
		return carte->plan[0][adresse - M72_PLAN_A_DEBUT];
	if (dans(adresse, M72_PLAN_B_DEBUT, M72_TAILLE_PLAN))
		return carte->plan[1][adresse - M72_PLAN_B_DEBUT];
	if (dans(adresse, M72_SON_DEBUT, M72_TAILLE_SON))
		return carte->ram_son[adresse - M72_SON_DEBUT];
	if (adresse >= 0xFFFF0u)
		return carte->rom[0x3FFF0u + (adresse & 0xFu)];
	return 0;
}

uint8_t m72_lire_instruction(const m72_carte *carte, uint32_t adresse)
{
	return m72_regarder8(carte, adresse);
}

static void ecouter_lecture(m72_carte *carte, uint32_t mot)
{
	if (carte->ecoutes.lecture && mot + 1 >= carte->ecoutes.lecture_debut && mot <= carte->ecoutes.lecture_fin)
		carte->ecoutes.lecture(carte->ecoutes.contexte, carte, mot);
}

static void noter_lecture_son(m72_carte *carte, uint32_t adresse)
{
	if (carte->modele != M72_MODELE_M72 || !dans(adresse, M72_SON_DEBUT, M72_TAILLE_SON))
		return;
	carte->lectures_son++;
	if (carte->z80_parti)
	{
		if (carte->lectures_son_apres_depart++ == 0)
			carte->lecture_son_premiere_trame = carte->vblanks;
		carte->lecture_son_derniere_trame = carte->vblanks;
		carte->lecture_son_derniere_adresse = adresse;
	}
}

uint8_t m72_lire8(m72_carte *carte, uint32_t adresse)
{
	adresse &= 0xFFFFFu;
	ecouter_lecture(carte, adresse & ~1u);
	noter_lecture_son(carte, adresse);
	return m72_regarder8(carte, adresse);
}

uint16_t m72_lire16(m72_carte *carte, uint32_t adresse)
{
	adresse &= 0xFFFFFu;
	const uint32_t suivante = (adresse + 1) & 0xFFFFFu;
	if (adresse & 1)
	{
		ecouter_lecture(carte, adresse - 1);
		ecouter_lecture(carte, suivante);
	}
	else
		ecouter_lecture(carte, adresse);
	noter_lecture_son(carte, adresse);
	noter_lecture_son(carte, suivante);
	return (uint16_t)(m72_regarder8(carte, adresse) | (m72_regarder8(carte, suivante) << 8));
}

/* irq_line_w (le port 0x06 de la M72, 0xB0000 de la M84) : la donnée telle qu'elle est placée dans le mot, sans
 * tenir compte du masque */
static void ligne_irq_ecrire(m72_carte *carte, uint16_t donnee)
{
	carte->ligne_raster = (int32_t)(donnee & 0x1FFu) - 128;
	if (m72_pic_entree(&carte->pic, 2, 0))
		m72_ord_reevaluer_pic(carte);
}

/* dmaon_w (le port 0x04 de la M72, 0xBC000 de la M84) : la liste des sprites est copiée */
static void dma_copier(m72_carte *carte)
{
	for (uint32_t i = 0; i < M72_TAILLE_SPRITES / 2; i++)
		carte->sprites_copie[i] = (uint16_t)(carte->sprites[2 * i] | (carte->sprites[2 * i + 1] << 8));
	carte->copies_dma++;
}

static void palette_ecrire(m72_carte *carte, int n, uint32_t decalage, uint8_t valeur)
{
	const uint32_t mot = (decalage >> 1) & ~0x100u;
	uint16_t *cible = &carte->palette[n][mot];
	*cible = (decalage & 1) ? (uint16_t)((*cible & 0x00FFu) | (valeur << 8)) : (uint16_t)((*cible & 0xFF00u) | valeur);
	carte->stylo_ecrit[(n << 8) | (mot & 0xFFu)] = 1;   /* palette_w recalcule la couleur du stylo */
}

/* M84 : un registre de la carte écrit en mémoire, par mot aligné (adresse paire), donnée placée dans le mot */
static void controle_m84(m72_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	if (carte->ecoutes.port)
		carte->ecoutes.port(carte->ecoutes.contexte, carte, mot, donnee, masque);
	if (mot == M84_LIGNE_IRQ)
		ligne_irq_ecrire(carte, donnee);
	else if (mot == M84_DMA && (masque & 0x00FFu))
		dma_copier(carte);
}

static int est_controle_m84(uint32_t mot)
{
	return mot == M84_LIGNE_IRQ || mot == M84_DMA;
}

static void ecrire8_m84(m72_carte *carte, uint32_t adresse, uint8_t valeur)
{
	if (dans(adresse, M84_RAM_DEBUT, M72_TAILLE_RAM))
		carte->ram[adresse - M84_RAM_DEBUT] = valeur;
	else if (dans(adresse, M72_SPRITES_DEBUT, M72_TAILLE_SPRITES))
	{
		carte->sprites[adresse - M72_SPRITES_DEBUT] = valeur;
		if (m72_sprite_ecrit)
			m72_sprite_ecrit(adresse);
	}
	else if (dans(adresse, M72_PALETTE1_DEBUT, M72_TAILLE_PALETTE))
		palette_ecrire(carte, 0, adresse - M72_PALETTE1_DEBUT, valeur);
	else if (dans(adresse, M84_PALETTE2_DEBUT, M72_TAILLE_PALETTE))
		palette_ecrire(carte, 1, adresse - M84_PALETTE2_DEBUT, valeur);
	else if (dans(adresse, M72_PLAN_A_DEBUT, M72_TAILLE_PLAN))
		carte->plan[0][adresse - M72_PLAN_A_DEBUT] = valeur;
	else if (dans(adresse, M84_PLAN_B_DEBUT, M72_TAILLE_PLAN))
		carte->plan[1][adresse - M84_PLAN_B_DEBUT] = valeur;
	else if (est_controle_m84(adresse & ~1u))
	{
		if (adresse & 1)
			controle_m84(carte, adresse - 1, (uint16_t)(valeur << 8), 0xFF00u);
		else
			controle_m84(carte, adresse, valeur, 0x00FFu);
	}
}

/* main_mcu_w : l'écriture du V30 dans la DPRAM attend une synchronisation ; le masque est réduit à ses bits 7 et 8,
 * rangés en bits 27 et 28 du paramètre, comme MAME le fait */
static void dpram_v30_ecrire(m72_carte *carte, uint32_t adresse, uint16_t donnee, uint16_t masque)
{
	const uint32_t mot = (adresse - M72_8751_DPRAM_DEBUT) >> 1;
	const uint32_t param = (mot << 16) | donnee | ((uint32_t)(masque & 0x0180u) << 20);
	m72_ord_synchroniser(carte, M72_MIN_DPRAM_V30, (int32_t)param);
}

static void ecrire8_8751(m72_carte *carte, uint32_t adresse, uint8_t valeur)
{
	if (dans(adresse, M72_8751_RAM_DEBUT, M72_TAILLE_RAM))
		carte->ram[adresse - M72_8751_RAM_DEBUT] = valeur;
	else if (dans(adresse, M72_8751_DPRAM_DEBUT, M72_8751_TAILLE_DPRAM))
	{
		if (adresse & 1)
			dpram_v30_ecrire(carte, adresse, (uint16_t)(valeur << 8), 0xFF00u);
		else
			dpram_v30_ecrire(carte, adresse, valeur, 0x00FFu);
	}
	else if (dans(adresse, M72_SPRITES_DEBUT, M72_TAILLE_SPRITES))
	{
		carte->sprites[adresse - M72_SPRITES_DEBUT] = valeur;
		if (m72_sprite_ecrit)
			m72_sprite_ecrit(adresse);
	}
	else if (dans(adresse, M72_PALETTE1_DEBUT, M72_TAILLE_PALETTE) || dans(adresse, M72_PALETTE2_DEBUT, M72_TAILLE_PALETTE))
	{
		const int n = adresse >= M72_PALETTE2_DEBUT;
		palette_ecrire(carte, n, adresse - (n ? M72_PALETTE2_DEBUT : M72_PALETTE1_DEBUT), valeur);
	}
	else if (dans(adresse, M72_PLAN_A_DEBUT, M72_TAILLE_PLAN))
		carte->plan[0][adresse - M72_PLAN_A_DEBUT] = valeur;
	else if (dans(adresse, M72_PLAN_B_DEBUT, M72_TAILLE_PLAN))
		carte->plan[1][adresse - M72_PLAN_B_DEBUT] = valeur;
	else if (dans(adresse, M72_SON_DEBUT, M72_TAILLE_SON))
		carte->ram_son[adresse - M72_SON_DEBUT] = valeur;
}

void m72_ecrire8(m72_carte *carte, uint32_t adresse, uint8_t valeur)
{
	adresse &= 0xFFFFFu;
	if (carte->modele == M72_MODELE_M84)
	{
		ecrire8_m84(carte, adresse, valeur);
		return;
	}
	if (carte->modele == M72_MODELE_M72_8751)
	{
		ecrire8_8751(carte, adresse, valeur);
		return;
	}
	if (dans(adresse, M72_RAM_DEBUT, M72_TAILLE_RAM))
		carte->ram[adresse - M72_RAM_DEBUT] = valeur;
	else if (dans(adresse, M72_SPRITES_DEBUT, M72_TAILLE_SPRITES))
	{
		carte->sprites[adresse - M72_SPRITES_DEBUT] = valeur;
		if (m72_sprite_ecrit)
			m72_sprite_ecrit(adresse);
	}
	else if (dans(adresse, M72_PALETTE1_DEBUT, M72_TAILLE_PALETTE) || dans(adresse, M72_PALETTE2_DEBUT, M72_TAILLE_PALETTE))
	{
		const int n = adresse >= M72_PALETTE2_DEBUT;
		palette_ecrire(carte, n, adresse - (n ? M72_PALETTE2_DEBUT : M72_PALETTE1_DEBUT), valeur);
	}
	else if (dans(adresse, M72_PLAN_A_DEBUT, M72_TAILLE_PLAN))
		carte->plan[0][adresse - M72_PLAN_A_DEBUT] = valeur;
	else if (dans(adresse, M72_PLAN_B_DEBUT, M72_TAILLE_PLAN))
		carte->plan[1][adresse - M72_PLAN_B_DEBUT] = valeur;
	else if (dans(adresse, M72_SON_DEBUT, M72_TAILLE_SON))
		carte->ram_son[adresse - M72_SON_DEBUT] = valeur;
}

void m72_ecrire16(m72_carte *carte, uint32_t adresse, uint16_t valeur)
{
	/* M84 : un registre de mot (irq_line_w) reçoit le mot en un seul accès */
	if (carte->modele == M72_MODELE_M84 && !(adresse & 1) && est_controle_m84(adresse & 0xFFFFFu))
	{
		controle_m84(carte, adresse & 0xFFFFFu, valeur, 0xFFFFu);
		return;
	}
	/* 8751 : un mot écrit à une adresse paire de la DPRAM fait un seul accès, donc une seule synchronisation */
	if (carte->modele == M72_MODELE_M72_8751 && !(adresse & 1)
		&& dans(adresse & 0xFFFFFu, M72_8751_DPRAM_DEBUT, M72_8751_TAILLE_DPRAM))
	{
		dpram_v30_ecrire(carte, adresse & 0xFFFFFu, valeur, 0xFFFFu);
		return;
	}
	m72_ecrire8(carte, adresse, (uint8_t)valeur);
	m72_ecrire8(carte, adresse + 1, (uint8_t)(valeur >> 8));
}

/* ---- ports ---- */

static uint16_t port_lire_mot(m72_carte *carte, uint32_t mot, uint16_t masque)
{
	switch (mot)
	{
	case 0x00: return carte->entrees[0];
	case 0x02: return carte->entrees[1];
	case 0x04: return carte->entrees[2];
	case 0x40: return (masque & 0x00FFu) ? m72_pic_lire(&carte->pic, 0) : 0;
	case 0x42: return (masque & 0x00FFu) ? m72_pic_lire(&carte->pic, 1) : 0;
	default: return 0;
	}
}

uint8_t m72_port_lire8(m72_carte *carte, uint32_t port)
{
	port &= 0xFFFFu;
	if (port & 1)
		return (uint8_t)(port_lire_mot(carte, port - 1, 0xFF00u) >> 8);
	return (uint8_t)port_lire_mot(carte, port, 0x00FFu);
}

uint16_t m72_port_lire16(m72_carte *carte, uint32_t port)
{
	port &= 0xFFFFu;
	if (!(port & 1))
		return port_lire_mot(carte, port, 0xFFFFu);
	const uint16_t bas = (uint16_t)(port_lire_mot(carte, port - 1, 0xFF00u) >> 8);
	const uint16_t haut = (uint16_t)(port_lire_mot(carte, (port + 1) & 0xFFFFu, 0x00FFu) & 0xFFu);
	return (uint16_t)(bas | (haut << 8));
}

static void port02_ecrire(m72_carte *carte, uint8_t valeur)
{
	carte->port02 = valeur;
	carte->ecran_retourne = ((valeur >> 2) & 1) ^ ((~carte->entrees[2] >> 8) & 1);
	carte->video_coupee = (valeur >> 3) & 1;
	if (carte->modele == M72_MODELE_M84)
		return;   /* rtype2_port02_w : pas de RESET du Z80 */
	/* banc de P4a : la carte reçoit le bit 4 à 0 (comme l'écoute de oracle_z80_bloque.lua), les écoutes la donnée
	 * vraiment écrite */
	if (carte->z80_bloque)
		valeur &= (uint8_t)~0x10u;
	m72_ord_ligne_reset_z80(carte, (valeur & 0x10) ? 0 : 1);
}

static void pic_ecrire(m72_carte *carte, int a0, uint8_t valeur)
{
	m72_pic_ecrire(&carte->pic, a0, valeur);
	if (a0 == 0 && (valeur & 0x10))
		m72_ord_ligne_int_v30(carte, 0);   /* ICW1 baisse INT tout de suite */
	m72_ord_reevaluer_pic(carte);
}

static void combiner(uint16_t *cible, uint16_t donnee, uint16_t masque)
{
	*cible = (uint16_t)((*cible & ~masque) | (donnee & masque));
}

static void port_ecrire_mot(m72_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	if (carte->ecoutes.port && mot <= 0xFFu)
		carte->ecoutes.port(carte->ecoutes.contexte, carte, mot, donnee, masque);
	const int octet_bas = (masque & 0x00FFu) != 0;
	switch (mot)
	{
	case 0x00:
		if (octet_bas)
			m72_ord_synchroniser(carte, M72_MIN_VERROU, donnee & 0xFF);
		break;
	case 0x02:
		if (octet_bas)
			port02_ecrire(carte, (uint8_t)donnee);
		break;
	case 0x04:
		if (octet_bas && carte->modele != M72_MODELE_M84)
			dma_copier(carte);
		break;
	case 0x06:
		if (carte->modele != M72_MODELE_M84)
			ligne_irq_ecrire(carte, donnee);
		break;
	case M72_8751_PORT_VERROU2:
		if (octet_bas && carte->modele == M72_MODELE_M72_8751)
			m72_ord_synchroniser(carte, M72_MIN_VERROU2, donnee & 0xFF);
		break;
	case 0x40:
		if (octet_bas)
			pic_ecrire(carte, 0, (uint8_t)donnee);
		break;
	case 0x42:
		if (octet_bas)
			pic_ecrire(carte, 1, (uint8_t)donnee);
		break;
	case 0x80: combiner(&carte->defilement_y[0], donnee, masque); break;
	case 0x82: combiner(&carte->defilement_x[0], donnee, masque); break;
	case 0x84: combiner(&carte->defilement_y[1], donnee, masque); break;
	case 0x86: combiner(&carte->defilement_x[1], donnee, masque); break;
	default: break;
	}
}

void m72_port_ecrire8(m72_carte *carte, uint32_t port, uint8_t valeur)
{
	port &= 0xFFFFu;
	if (port & 1)
		port_ecrire_mot(carte, port - 1, (uint16_t)(valeur << 8), 0xFF00u);
	else
		port_ecrire_mot(carte, port, valeur, 0x00FFu);
}

void m72_port_ecrire16(m72_carte *carte, uint32_t port, uint16_t valeur)
{
	port &= 0xFFFFu;
	if (!(port & 1))
	{
		port_ecrire_mot(carte, port, valeur, 0xFFFFu);
		return;
	}
	port_ecrire_mot(carte, port - 1, (uint16_t)(valeur << 8), 0xFF00u);
	port_ecrire_mot(carte, (port + 1) & 0xFFFFu, (uint16_t)(valeur >> 8), 0x00FFu);
}

/* ---- son : verrou, tampon RST, bus du Z80 ---- */

/* sync_input du tampon RST : chaque changement d'entrée attend une synchronisation */
static void rst_entree(m72_carte *carte, int etat, uint8_t bit)
{
	m72_ord_synchroniser(carte, etat ? M72_MIN_RST_MONTE : M72_MIN_RST_DESCEND, bit);
}

void m72_rst_monte(m72_carte *carte, uint8_t bit)
{
	if (carte->rst == 0)
	{
		carte->rst = bit;
		m72_ord_ligne_int_z80(carte, 1);
	}
	else
		carte->rst |= bit;
}

void m72_rst_descend(m72_carte *carte, uint8_t bit)
{
	if (carte->rst == bit)
	{
		carte->rst = 0;
		m72_ord_ligne_int_z80(carte, 0);
	}
	else
		carte->rst &= (uint8_t)~bit;
}

/* set_latch_written : la sortie « donnée en attente » ne change qu'avec l'état */
static void verrou_marquer(m72_carte *carte, int ecrit)
{
	if (carte->verrou_ecrit != ecrit)
	{
		carte->verrou_ecrit = ecrit;
		rst_entree(carte, ecrit, 0x20);
	}
}

void m72_verrou_ecrit(m72_carte *carte, uint8_t valeur)
{
	carte->verrou_son = valeur;
	verrou_marquer(carte, 1);
}

void m72_ym_irq(m72_carte *carte, int etat)
{
	rst_entree(carte, etat, 0x10);
}

uint8_t m72_z80_acquitter(m72_carte *carte)
{
	return (uint8_t)(0xFFu ^ carte->rst);
}

uint8_t m72_z80_lire8(m72_carte *carte, uint32_t adresse)
{
	return carte->ram_son[adresse & 0xFFFFu];
}

uint8_t m72_z80_regarder8(const m72_carte *carte, uint32_t adresse)
{
	return carte->ram_son[adresse & 0xFFFFu];
}

void m72_z80_ecrire8(m72_carte *carte, uint32_t adresse, uint8_t valeur)
{
	adresse &= 0xFFFFu;
	if (carte->modele == M72_MODELE_M84 && adresse < M84_Z80_RAM_DEBUT)
		return;   /* la ROM du son */
	carte->ram_son[adresse] = valeur;
}

/* rtype2_sound_portmap : 0x80 lit le verrou, 0x84 la ROM des voix ; le reste lit 0 */
static uint8_t z80_port_lire8_m84(m72_carte *carte, uint32_t port)
{
	switch (port)
	{
	case 0x00:
	case 0x01:
		return carte->ym.lire ? carte->ym.lire(carte->ym.contexte, port & 1u) : 0xFFu;
	case 0x80:
		return carte->verrou_son;
	case 0x84:
		return carte->voix[carte->voix_adresse & (M84_TAILLE_VOIX - 1u)];
	default:
		return 0;
	}
}

/* rtype2_sample_addr_w : l'adresse de la voix, par mots de 32 octets ; sample_w : le DAC, et l'adresse avance */
static void z80_port_ecrire8_m84(m72_carte *carte, uint32_t port, uint8_t valeur)
{
	switch (port)
	{
	case 0x00:
	case 0x01:
		if (carte->ym.ecrire)
			carte->ym.ecrire(carte->ym.contexte, port, valeur);
		break;
	case 0x80:
	case 0x81:
	{
		uint32_t a = carte->voix_adresse >> 5;
		a = port == 0x81 ? ((a & 0x00FFu) | ((uint32_t)valeur << 8)) : ((a & 0xFF00u) | valeur);
		carte->voix_adresse = a << 5;
		break;
	}
	case 0x82:
		carte->dac = valeur;
		carte->ecritures_dac++;
		carte->voix_adresse++;
		break;
	case 0x83:
		verrou_marquer(carte, 0);
		break;
	default:
		break;
	}
}

/* ---- I3 : les verrous et la DPRAM de la M72 avec un i8751 ---- */

/* set_latch_written du second verrou : sa sortie est la NMI du Z80, par sa file */
static void verrou2_marquer(m72_carte *carte, int ecrit)
{
	if (carte->verrou2_ecrit != ecrit)
	{
		carte->verrou2_ecrit = ecrit;
		m72_ord_ligne_nmi_z80(carte, ecrit);
	}
}

/* set_latch_written du verrou du MCU : sa sortie est INT1 du MCU, par sa file */
static void verrou_mcu_marquer(m72_carte *carte, int ecrit)
{
	if (carte->verrou_mcu_ecrit != ecrit)
	{
		carte->verrou_mcu_ecrit = ecrit;
		m72_ord_ligne_mcu(carte, 1, ecrit);
	}
}

void m72_verrou2_ecrit(m72_carte *carte, uint8_t valeur)
{
	carte->verrou2 = valeur;
	verrou2_marquer(carte, 1);
}

void m72_verrou_mcu_ecrit(m72_carte *carte, uint8_t valeur)
{
	carte->verrou_mcu = valeur;
	verrou_mcu_marquer(carte, 1);
}

static void combiner_dpram(m72_carte *carte, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	carte->dpram[mot] = (uint16_t)((carte->dpram[mot] & ~masque) | (donnee & masque));
}

/* delayed_ram16_w, puis left_w : écrire le mot 0x7FF lève INTR, l'INT0 du MCU */
void m72_dpram_v30_ecrit(m72_carte *carte, int32_t param)
{
	const uint32_t p = (uint32_t)param;
	const uint32_t mot = (p >> 16) & 0x7FFu;
	const uint16_t masque = (uint16_t)(((p >> 28) & 1u ? 0xFF00u : 0u) | ((p >> 27) & 1u ? 0x00FFu : 0u));
	combiner_dpram(carte, mot, (uint16_t)p, masque);
	if (mot == 0x7FFu)
		m72_ord_ligne_mcu(carte, 0, 1);
}

/* delayed_ram8_w, puis right_w : écrire le mot 0x7FE lèverait INTL, que rien n'écoute */
void m72_dpram_mcu_ecrit(m72_carte *carte, int32_t param)
{
	const uint32_t p = (uint32_t)param;
	const uint32_t mot = (p >> 9) & 0x7FFu;
	const uint8_t valeur = (uint8_t)p;
	if ((p >> 8) & 1u)
		combiner_dpram(carte, mot, (uint16_t)(valeur << 8), 0xFF00u);
	else
		combiner_dpram(carte, mot, valeur, 0x00FFu);
}

uint8_t m72_mcu_programme(const m72_carte *carte, uint32_t adresse)
{
	adresse &= 0xFFFFu;
	return adresse < M72_8751_TAILLE_ROM_MCU ? carte->rom_mcu[adresse] : 0;
}

uint8_t m72_mcu_lire(m72_carte *carte, uint32_t adresse)
{
	adresse &= 0xFFFFu;
	if (adresse == 0x0000u)
	{
		/* mcu_sample_r : la voix, et l'adresse avance */
		uint8_t v = 0;
		if (carte->voix_adresse < M72_8751_TAILLE_VOIX)
			v = carte->voix[carte->voix_adresse];
		else
			carte->lectures_voix_hors++;
		carte->voix_adresse++;
		return v;
	}
	if (adresse == 0x0002u)
		return carte->verrou_mcu;                       /* acquittement à part : la lecture n'acquitte pas */
	if (adresse >= 0xC000u && adresse <= 0xCFFFu)
	{
		const uint32_t decalage = adresse - 0xC000u;
		const uint32_t mot = decalage >> 1;
		if (mot == 0x7FFu)
			m72_ord_ligne_mcu(carte, 0, 0);             /* right_r du mot 0x7FF : INTR baisse */
		return (uint8_t)(carte->dpram[mot] >> ((decalage & 1u) ? 8 : 0));
	}
	return 0;
}

void m72_mcu_ecrire(m72_carte *carte, uint32_t adresse, uint8_t valeur)
{
	adresse &= 0xFFFFu;
	if (adresse == 0x0000u)
	{
		carte->voix_adresse = (carte->voix_adresse & 0xFFE000u) | ((uint32_t)valeur << 5);      /* mcu_low_w */
		if (carte->ecoutes.mcu)
			carte->ecoutes.mcu(carte->ecoutes.contexte, carte, 0x00u, valeur);
	}
	else if (adresse == 0x0001u)
	{
		carte->voix_adresse = (carte->voix_adresse & 0x1FFFu) | ((uint32_t)valeur << 13);       /* mcu_high_w */
		if (carte->ecoutes.mcu)
			carte->ecoutes.mcu(carte->ecoutes.contexte, carte, 0x01u, valeur);
	}
	else if (adresse == 0x0002u)
		verrou_mcu_marquer(carte, 0);                   /* acknowledge_w */
	else if (adresse >= 0xC000u && adresse <= 0xCFFFu)
		m72_ord_synchroniser(carte, M72_MIN_DPRAM_MCU, (int32_t)(((adresse - 0xC000u) << 8) | valeur));
}

uint8_t m72_mcu_port_lire(m72_carte *carte, int port)
{
	(void)carte;
	(void)port;
	return 0xFF;                                        /* port_default_r : rien n'est branché */
}

void m72_mcu_port_ecrire(m72_carte *carte, int port, uint8_t valeur)
{
	if (port != 1)
		return;
	carte->dac = valeur;                                /* port_out_cb<1> : le DAC */
	carte->ecritures_dac++;
	if (carte->ecoutes.mcu)
		carte->ecoutes.mcu(carte->ecoutes.contexte, carte, 0x90u, valeur);
}

uint8_t m72_z80_port_lire8(m72_carte *carte, uint32_t port)
{
	if (carte->modele == M72_MODELE_M84)
		return z80_port_lire8_m84(carte, port & 0xFFu);
	if (carte->modele == M72_MODELE_M72_8751 && (port & 0xFFu) == 0x84u)
	{
		/* soundlatch2 : sans acquittement à part, la lecture l'acquitte */
		const uint8_t v = carte->verrou2;
		verrou2_marquer(carte, 0);
		return v;
	}
	switch (port & 0xFFu)
	{
	case 0x00:
	case 0x01:
		return carte->ym.lire ? carte->ym.lire(carte->ym.contexte, port & 1u) : 0xFFu;
	case 0x02:
		return carte->verrou_son;
	default:
		return 0;
	}
}

void m72_z80_port_ecrire8(m72_carte *carte, uint32_t port, uint8_t valeur)
{
	port &= 0xFFu;
	if (carte->ecoutes.port_z80)
		carte->ecoutes.port_z80(carte->ecoutes.contexte, carte, port, valeur);
	if (carte->modele == M72_MODELE_M84)
	{
		z80_port_ecrire8_m84(carte, port, valeur);
		return;
	}
	switch (port)
	{
	case 0x00:
	case 0x01:
		if (carte->ym.ecrire)
			carte->ym.ecrire(carte->ym.contexte, port, valeur);
		break;
	case 0x06:
		verrou_marquer(carte, 0);
		break;
	case 0x82:
		if (carte->modele == M72_MODELE_M72_8751)
			m72_ord_synchroniser(carte, M72_MIN_VERROU_MCU, valeur);     /* mculatch */
		break;
	default:
		break;
	}
}

uint8_t m72_acquitter(m72_carte *carte)
{
	int reevaluer = 0;
	const uint8_t vecteur = m72_pic_acquitter(&carte->pic, &reevaluer);
	if (reevaluer)
		m72_ord_reevaluer_pic(carte);
	return vecteur;
}

/* ---- balayage ---- */

void m72_debut_ligne(m72_carte *carte, int ligne)
{
	/* L'écran : le minuteur de la ligne 0 de l'écran de MAME passe avant celui du pilote (posé une trame plus tôt) ;
	 * à la ligne raster, le pilote fait dessiner l'image jusque-là (update_partial) avant de lever IR2. */
	if (ligne == 0 && carte->ecran.debut_image)
		carte->ecran.debut_image(carte->ecran.contexte, carte);
	if (ligne == carte->ligne_raster && carte->ecran.ligne_raster)
		carte->ecran.ligne_raster(carte->ecran.contexte, carte, ligne);
	if (m72_pic_entree(&carte->pic, 2, ligne == carte->ligne_raster))
		m72_ord_reevaluer_pic(carte);
	if (m72_pic_entree(&carte->pic, 0, ligne == M72_LIGNE_VBLANK))
		m72_ord_reevaluer_pic(carte);
}

void m72_debut_vblank(m72_carte *carte)
{
	carte->vblanks++;
	/* frame_update de MAME : l'image est finie et présentée avant les scripts de trame */
	if (carte->ecran.fin_image)
		carte->ecran.fin_image(carte->ecran.contexte, carte, carte->vblanks);
	memcpy(carte->entrees, carte->entrees_posees, sizeof(carte->entrees));
	if (carte->ecoutes.vblank && !carte->ecoutes.vblank(carte->ecoutes.contexte, carte, carte->vblanks))
		carte->arret = 1;
}
