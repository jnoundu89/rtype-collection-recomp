/*
 * irem-m92 : le bus du V33, la carte principale
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Inclus par le runtime commun (irem-m72/src/v30.c, compilé avec -DIREM_M92) : ce que la carte M92 a en propre.
 */
/* ---- le bus de la carte principale ---- */

static uint8_t b_lire8(m92_carte *c, uint32_t a) { return m92_lire8(c, a); }
static uint16_t b_lire16(m92_carte *c, uint32_t a) { return m92_lire16(c, a); }
static void b_ecrire8(m92_carte *c, uint32_t a, uint8_t v) { m92_ecrire8(c, a, v); }
static void b_ecrire16(m92_carte *c, uint32_t a, uint16_t v) { m92_ecrire16(c, a, v); }
static uint8_t b_regarder8(const m92_carte *c, uint32_t a) { return m92_regarder8(c, a); }
static uint8_t b_port_lire8(m92_carte *c, uint32_t p) { return m92_port_lire8(c, p); }
static uint16_t b_port_lire16(m92_carte *c, uint32_t p) { return m92_port_lire16(c, p); }
static void b_port_ecrire8(m92_carte *c, uint32_t p, uint8_t v) { m92_port_ecrire8(c, p, v); }
static void b_port_ecrire16(m92_carte *c, uint32_t p, uint16_t v) { m92_port_ecrire16(c, p, v); }
static uint8_t b_acquitter(m92_carte *c) { return m92_acquitter(c); }

static const nec_bus bus_v33 = { b_lire8, b_lire16, b_ecrire8, b_ecrire16, b_regarder8, b_port_lire8, b_port_lire16,
	b_port_ecrire8, b_port_ecrire16, b_acquitter, m92_v33_rendre };
