/*
 * irem-m92 : les interruptions du V35 (INTP0, INTP1) et sa tranche, sur la coroutine du frontal
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Inclus par le runtime commun (irem-m72/src/v30.c, compilé avec -DIREM_M92  et -DNEC_V35) : ce que la carte M92 a en propre.
 */
/* Le contrôleur d'interruptions du V35, réduit aux deux sources que la carte lève : INTP0 (bit 0, le YM2151) et INTP1 (bit 1, le
 * verrou de commande). m_pending_irq, m_unmasked_irq, m_priority_intp, m_ISPR et m_intp_state de v25.cpp ; v30.irq vaut
 * « une demande démasquée » (le runtime ne regarde les interruptions qu'aux frontières : les lignes ne changent qu'entre deux
 * tranches, comme pour le V33). */
/* l'état interne du V35 que le runtime tient (hors registres de v30) : copié tel quel par v30_v35_sauver */
static struct v35_interne
{
	uint32_t idb, pck, tb;
	uint8_t ramen, pend, demasque, ispr, prio, etat_intp[2];
} v35i = { 0xFFE00u, 8u, 20u, 1u, 0u, 0u, 0u, 7u, { 0u, 0u } };

static void v35_recalculer(void)
{
	v30.irq = (uint8_t)((v35i.pend & v35i.demasque) != 0);
}

/* write_irqcontrol : bit 7 la demande, bit 6 le masque (1 : masquée), bits 5 et 4 le service de macro et le changement de banque
 * (non modélisés : erreur fatale) */
static void v35_ic_ecrit(unsigned bit, uint8_t d)
{
	if (d & 0x30u)
		v30_fatal("EXIC écrit à %02X : service de macro ou changement de banque (V35), non modélisé", d);
	if (d & 0x80u)
		v35i.pend |= (uint8_t)(1u << bit);
	else
		v35i.pend &= (uint8_t)~(1u << bit);
	if (d & 0x40u)
		v35i.demasque &= (uint8_t)~(1u << bit);
	else
		v35i.demasque |= (uint8_t)(1u << bit);
	v35_recalculer();
}

/* La source prise parmi les demandes démasquées, comme external_int : on monte de la priorité 0 à 7, une interruption en cours
 * (ISPR) d'une priorité plus haute bloque les autres. Rend 0 si aucune ; sinon son vecteur et son rang. */
static int v35_choisir(unsigned *vecteur, unsigned *rang, unsigned *source)
{
	const unsigned en_attente = v35i.pend & v35i.demasque;
	for (unsigned i = 0; i < 8; i++)
	{
		if (v35i.ispr & (1u << i))
			break;
		if (v35i.prio == i)
		{
			if (en_attente & 1u)
			{
				*vecteur = 24;       /* NEC_INTP0_VECTOR */
				*source = 1u;
			}
			else if (en_attente & 2u)
			{
				*vecteur = 25;       /* NEC_INTP1_VECTOR */
				*source = 2u;
			}
			else
				continue;
			*rang = i;
			return 1;
		}
	}
	return 0;
}

void v30_fint(void)
{
	v35i.ispr &= (uint8_t)(v35i.ispr - 1u);       /* le bit le plus bas de ISPR */
}

/* la coroutine du frontal (frontal/coroutine.h : ucontext ou le changement de contexte en assembleur de Windows, déjà dans le frontal) */
static coroutine *co_v35;
static const v30_reprise *reprise_v35;      /* non nul : le programme repart de ce point de reprise au lieu du RESET */

void v30_rendre(void)
{
	/* la tranche est finie : retour à l'hôte (executer_v35) ; à la reprise, executer_v35 a posé le budget suivant */
	do
		coroutine_ceder();
	while (v30.icount <= 0);
}
