/*
 * irem-m72 : empreinte de l'état de la carte, au format de l'oracle MAME (voir include/irem/empreinte.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "irem/empreinte.h"

#include <stdlib.h>
#include <string.h>

const m72_zone M72_ZONES_RTYPE[7] = {
	{ "ram", 0x40000, 0x43FFF, 0 },
	{ "sprites", 0xC0000, 0xC03FF, 0 },
	{ "palette1", 0xC8000, 0xC8BFF, 0 },
	{ "palette2", 0xCC000, 0xCCBFF, 0 },
	{ "plan_a", 0xD0000, 0xD3FFF, 0 },
	{ "plan_b", 0xD8000, 0xDBFFF, 0 },
	{ "z80", 0xE0000, 0xEFFFF, 0 },
};

const m72_zone M72_ZONES_RTYPE2[7] = {
	{ "ram", 0xE0000, 0xE3FFF, 0 },
	{ "sprites", 0xC0000, 0xC03FF, 0 },
	{ "palette1", 0xC8000, 0xC8BFF, 0 },
	{ "palette2", 0xD8000, 0xD8BFF, 0 },
	{ "plan_a", 0xD0000, 0xD3FFF, 0 },
	{ "plan_b", 0xD4000, 0xD7FFF, 0 },
	{ "z80", 0xF000, 0xFFFF, 1 },
};

/* imgfight/tools/game_profile.py (I1) */
const m72_zone M72_ZONES_IMGFIGHT[9] = {
	{ "ram", 0xA0000, 0xA3FFF, 0 },
	{ "sprites", 0xC0000, 0xC03FF, 0 },
	{ "palette1", 0xC8000, 0xC8BFF, 0 },
	{ "palette2", 0xCC000, 0xCCBFF, 0 },
	{ "plan_a", 0xD0000, 0xD3FFF, 0 },
	{ "plan_b", 0xD8000, 0xDBFFF, 0 },
	{ "z80", 0xE0000, 0xEFFFF, 0 },
	{ "dpram", 0xB0000, 0xB0FFF, 0 },
	{ "mcu_ram", 0x00, 0x7F, 2 },
};

uint64_t m72_fnv(const void *donnees, size_t taille, uint64_t h)
{
	const uint8_t *p = (const uint8_t *)donnees;
	size_t i = 0;
	for (; i + 64 <= taille; i += 64)
		for (int k = 0; k < 8; k++)
		{
			uint64_t mot = 0;
			for (int b = 7; b >= 0; b--)
				mot = (mot << 8) | p[i + 8 * k + b];
			h = (h ^ mot) * M72_FNV_PREMIER;
		}
	for (; i < taille; i++)
		h = (h ^ p[i]) * M72_FNV_PREMIER;
	return h;
}

void m72_empreinte_initialiser(m72_empreinte *e, const m72_zone *zones, int n_zones, const m72_temoin *temoins,
	int n_temoins)
{
	memset(e, 0, sizeof(*e));
	e->zones = zones;
	e->n_zones = n_zones > 16 ? 16 : n_zones;
	e->temoins = temoins;
	e->n_temoins = n_temoins;
	e->port_son = 0x00;
	e->port_dma = 0x04;
	e->ym_h = M72_FNV_BASE;
	e->dac_h = M72_FNV_BASE;
	e->port_son2 = 0x100;   /* aucun port */
	e->dac_debut = 0x80;
	e->dac_fin = 0x82;
}

void m72_empreinte_m84(m72_empreinte *e)
{
	e->port_dma = 0x100;   /* aucun port */
	e->dma_memoire = M84_DMA;
	e->controle_memoire = M84_LIGNE_IRQ;
	e->dac = 1;
}

void m72_empreinte_8751(m72_empreinte *e)
{
	e->port_son2 = M72_8751_PORT_VERROU2;
	e->dac = 1;
	e->dac_debut = 0x82;
	e->dac_fin = 0x82;
	e->mcu = 1;
}

void m72_empreinte_mcu(m72_empreinte *e, uint32_t adresse, uint8_t donnee)
{
	e->dac_h = (e->dac_h ^ (uint64_t)(adresse * 256u + donnee)) * M72_FNV_PREMIER;
}

void m72_empreinte_liberer(m72_empreinte *e)
{
	free(e->commandes);
	e->commandes = NULL;
	e->long_commandes = e->capacite_commandes = 0;
}

static void ajouter_commande_texte(m72_empreinte *e, const char *format, uint8_t octet)
{
	if (e->long_commandes + 8 > e->capacite_commandes)
	{
		const size_t capacite = e->capacite_commandes ? 2 * e->capacite_commandes : 256;
		char *plus = realloc(e->commandes, capacite);
		if (!plus)
			return;
		e->commandes = plus;
		e->capacite_commandes = capacite;
	}
	if (e->long_commandes)
		e->commandes[e->long_commandes++] = ',';
	e->long_commandes += (size_t)sprintf(e->commandes + e->long_commandes, format, octet);
}

static void ajouter_commande(m72_empreinte *e, uint8_t octet)
{
	if (e->long_commandes + 4 > e->capacite_commandes)
	{
		const size_t capacite = e->capacite_commandes ? 2 * e->capacite_commandes : 256;
		char *plus = realloc(e->commandes, capacite);
		if (!plus)
			return;
		e->commandes = plus;
		e->capacite_commandes = capacite;
	}
	e->long_commandes += (size_t)sprintf(e->commandes + e->long_commandes, e->long_commandes ? ",%02x" : "%02x", octet);
}

void m72_empreinte_port(m72_empreinte *e, uint32_t mot, uint16_t donnee, uint16_t masque)
{
	if (mot == e->port_son)
		ajouter_commande(e, (uint8_t)donnee);
	else if (mot == e->port_son2)
		ajouter_commande_texte(e, "s2=%02x", (uint8_t)donnee);
	else if (mot == e->port_dma)
		e->dma++;
	else if (e->dma_memoire && mot == e->dma_memoire)
	{
		if (masque & 0x00FFu)
			e->dma++;
	}
	else if (e->controle_memoire && mot == e->controle_memoire)
	{
		e->controle_ecrit = 1;
		e->controle_valeur = (uint16_t)(donnee & masque);
	}
	else if (mot < 256)
	{
		e->port_ecrit[mot] = 1;
		e->port_valeur[mot] = (uint16_t)(donnee & masque);
	}
}

void m72_empreinte_ym(m72_empreinte *e, uint32_t port, uint8_t donnee)
{
	if (port <= 0x01u)
		e->ym_h = (e->ym_h ^ (uint64_t)(port * 256u + donnee)) * M72_FNV_PREMIER;
	else if (e->dac && port >= e->dac_debut && port <= e->dac_fin)
		e->dac_h = (e->dac_h ^ (uint64_t)(port * 256u + donnee)) * M72_FNV_PREMIER;
}

size_t m72_empreinte_texte_ports(const m72_empreinte *e, char *texte, size_t taille)
{
	size_t n = 0;
	texte[0] = '\0';
	for (int p = 0; p < 256 && n + 16 < taille; p++)
		if (e->port_ecrit[p])
			n += (size_t)snprintf(texte + n, taille - n, n ? ",%02x=%04x" : "%02x=%04x", p, e->port_valeur[p]);
	if (e->controle_ecrit && n + 16 < taille)
		n += (size_t)snprintf(texte + n, taille - n, n ? ",%05x=%04x" : "%05x=%04x", (unsigned)e->controle_memoire,
			e->controle_valeur);
	if (n + 16 < taille)
		n += (size_t)snprintf(texte + n, taille - n, ";dma=%u", e->dma);
	return n;
}

void m72_empreinte_entete(const m72_empreinte *e, FILE *details)
{
	fputs("# vblank int total | ", details);
	for (int i = 0; i < e->n_zones; i++)
		fprintf(details, "%s ", e->zones[i].nom);
	fputs(e->dac ? (e->mcu ? "registres ports son dac mcu | commandes | temoins(" : "registres ports son dac | commandes | temoins(")
		: "registres ports son | commandes | temoins(", details);
	for (int i = 0; i < e->n_temoins; i++)
		fprintf(details, i ? ",%s" : "%s", e->temoins[i].nom);
	fputs(")\n", details);
}

void m72_empreinte_prendre(m72_empreinte *e, const m72_carte *carte, const char *registres, uint32_t vblank,
	FILE *hashes, FILE *details)
{
	static uint8_t tampon[0x10000];
	e->interruptions++;
	uint64_t total = M72_FNV_BASE;
	for (int z = 0; z < e->n_zones; z++)
	{
		uint64_t h = M72_FNV_BASE;
		const uint32_t debut = e->zones[z].debut, fin = e->zones[z].fin;
		for (uint32_t a = debut; a <= fin; a += sizeof(tampon))
		{
			const uint32_t n = (fin - a + 1) < sizeof(tampon) ? fin - a + 1 : (uint32_t)sizeof(tampon);
			for (uint32_t i = 0; i < n; i++)
				tampon[i] = e->zones[z].espace == 2 ? (carte->mcu.regarder ? carte->mcu.regarder(carte->mcu.contexte, a + i) : 0)
					: e->zones[z].espace ? m72_z80_regarder8(carte, a + i) : m72_regarder8(carte, a + i);
			/* les zones font un multiple de 64 octets : enchaîner les morceaux revient au même */
			h = m72_fnv(tampon, n, h);
		}
		e->h_zones[z] = h;
		total = (total ^ h) * M72_FNV_PREMIER;
	}

	char ports[256 * 8 + 32];
	const size_t n = m72_empreinte_texte_ports(e, ports, sizeof(ports));

	e->h_registres = m72_fnv(registres, strlen(registres), M72_FNV_BASE);
	e->h_ports = m72_fnv(ports, n, M72_FNV_BASE);
	const char *commandes = e->long_commandes ? e->commandes : "";
	e->h_son = (m72_fnv(commandes, e->long_commandes, M72_FNV_BASE) ^ e->ym_h) * M72_FNV_PREMIER;
	total = (((total ^ e->h_registres) * M72_FNV_PREMIER ^ e->h_ports) * M72_FNV_PREMIER ^ e->h_son) * M72_FNV_PREMIER;
	e->h_dac = e->dac_h;
	if (e->dac)
		total = (total ^ e->h_dac) * M72_FNV_PREMIER;
	if (e->mcu)
	{
		const char *texte = e->registres_mcu ? e->registres_mcu : "";
		e->h_mcu = m72_fnv(texte, strlen(texte), M72_FNV_BASE);
		total = (total ^ e->h_mcu) * M72_FNV_PREMIER;
	}
	e->total = total;

	if (hashes)
		fprintf(hashes, "%u %016llx\n", vblank, (unsigned long long)total);
	if (details)
	{
		fprintf(details, "%u %u %016llx |", vblank, e->interruptions, (unsigned long long)total);
		for (int z = 0; z < e->n_zones; z++)
			fprintf(details, " %016llx", (unsigned long long)e->h_zones[z]);
		fprintf(details, " %016llx %016llx %016llx", (unsigned long long)e->h_registres,
			(unsigned long long)e->h_ports, (unsigned long long)e->h_son);
		if (e->dac)
			fprintf(details, " %016llx", (unsigned long long)e->h_dac);
		if (e->mcu)
			fprintf(details, " %016llx", (unsigned long long)e->h_mcu);
		fprintf(details, " | %s | ", commandes);
		for (int t = 0; t < e->n_temoins; t++)
			fprintf(details, t ? ",%02x" : "%02x", m72_regarder8(carte, e->temoins[t].adresse));
		fputc('\n', details);
	}

	e->long_commandes = 0;
	e->ym_h = M72_FNV_BASE;
	e->dac_h = M72_FNV_BASE;
	e->dma = 0;
}
