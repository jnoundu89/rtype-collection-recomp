/*
 * irem-m72 : le contrôleur d'interruptions uPD71059 (compatible 8259) des cartes M72, M84 et M92 (irem/famille.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Comportement relevé dans machine/pic8259.cpp de MAME 0.289 (décrit ici, pas recopié) :
 * - une entrée qui monte met son bit dans IRR ; une entrée qui descend l'efface, même en mode front. Sur la M72,
 *   le minuteur de balayage lève IR0 au début de la ligne 256 et le baisse au début de la ligne 257 : une demande
 *   de trame que le V30 n'a pas prise en une ligne (512 cycles) est perdue. Même chose pour IR2 et la ligne raster ;
 *   l'écriture du port 0x06 baisse aussi IR2 ;
 * - la sortie INT n'est pas recalculée tout de suite : chaque changement (entrée, écriture, acquittement) demande
 *   une réévaluation, faite par un minuteur à délai nul (m72_ord_reevaluer_pic) ;
 * - la réévaluation parcourt les entrées depuis la plus prioritaire : une entrée en service (ISR) arrête la
 *   recherche ; la première entrée demandée (IRR) et non masquée (IMR) devient le « niveau courant » et lève INT ;
 * - l'acquittement (INTA, mode 8086) rend base + niveau courant, efface le bit d'IRR (mode front) et, sans fin
 *   d'interruption automatique, met le bit d'ISR. Sans niveau courant, il rend base + 7.
 *
 * R-Type le programme au démarrage (3F00:0809) : ICW1 = 0x17 (front, seul, ICW4 attendu), ICW2 = 0x20 (INT 20h à
 * 27h), ICW4 = 0x0F (mode 8086, fin d'interruption automatique). Il n'écrit jamais le masque : IMR reste à 0, et
 * ne lit jamais le contrôleur. Non fait : les effets de la lecture en mode scrutation (poll, OCW3 bit 2), que
 * R-Type n'emploie pas.
 */
#include "irem/famille.h"

enum { PRET = 0, ATTENTE_ICW2, ATTENTE_ICW3, ATTENTE_ICW4 };

void IREM_FAMILLE(pic_initialiser)(IREM_FAMILLE(pic) *pic)
{
	pic->etat = PRET;
	pic->irr = pic->isr = pic->imr = 0;
	pic->lignes = 0;
	pic->priorite = 0;
	pic->base = 0;
	pic->ocw3 = 0;
	pic->niveau_ligne = pic->mode_x86 = pic->auto_eoi = pic->cascade = 0;
	pic->icw4_attendu = pic->imbrique = pic->adi = pic->esclaves = 0;
	pic->adresse_basse = pic->adresse_haute = 0;
	pic->niveau_courant = -1;
	pic->sequence_inta = 0;
}

int IREM_FAMILLE(pic_entree)(IREM_FAMILLE(pic) *pic, int entree, int niveau)
{
	const uint8_t bit = (uint8_t)(1u << entree);
	if (niveau && !(pic->lignes & bit))
	{
		pic->irr |= bit;
		pic->lignes |= bit;
	}
	else if (!niveau && (pic->lignes & bit))
	{
		pic->lignes &= (uint8_t)~bit;
		pic->irr &= (uint8_t)~bit;
	}
	return pic->sequence_inta == 0;
}

/* Une entrée en cascade imbriquée (mode « special fully nested ») : la carte n'a qu'un contrôleur, maître */
static int esclave_imbrique(const IREM_FAMILLE(pic) *pic, uint8_t bit)
{
	return pic->cascade && pic->imbrique && (pic->esclaves & bit);
}

int IREM_FAMILLE(pic_evaluer)(IREM_FAMILLE(pic) *pic)
{
	int entree = pic->priorite;
	for (int n = 0; n < 8; n++, entree = (entree + 1) & 7)
	{
		const uint8_t bit = (uint8_t)(1u << entree);
		if ((pic->isr & bit) && !esclave_imbrique(pic, bit))
			break;
		if (pic->etat == PRET && (pic->irr & bit) && !(pic->imr & bit))
		{
			pic->niveau_courant = (int8_t)entree;
			return 1;
		}
		if ((pic->isr & bit) && esclave_imbrique(pic, bit))
			break;
	}
	pic->niveau_courant = -1;
	return 0;
}

uint8_t IREM_FAMILLE(pic_acquitter)(IREM_FAMILLE(pic) *pic, int *reevaluer)
{
	*reevaluer = 0;
	if (pic->mode_x86)
	{
		if (pic->niveau_courant < 0)
			return (uint8_t)(pic->base + 7);   /* acquittement sans demande */
		const uint8_t bit = (uint8_t)(1u << pic->niveau_courant);
		if (!pic->niveau_ligne && !(pic->esclaves & bit))
			pic->irr &= (uint8_t)~bit;
		if (!pic->auto_eoi)
			pic->isr |= bit;
		*reevaluer = 1;
		if (pic->cascade && (pic->esclaves & bit))
			return 0;
		return (uint8_t)(pic->niveau_courant + pic->base);
	}

	/* Mode 8080 (avant ICW4) : trois octets, CALL puis l'adresse */
	if (pic->sequence_inta == 0)
	{
		if (pic->niveau_courant >= 0)
		{
			const uint8_t bit = (uint8_t)(1u << pic->niveau_courant);
			if (!pic->niveau_ligne && !(pic->esclaves & bit))
				pic->irr &= (uint8_t)~bit;
			pic->isr |= bit;
		}
		pic->sequence_inta = 1;
		return 0xCD;
	}
	if (pic->sequence_inta == 1)
	{
		pic->sequence_inta = 2;
		return (uint8_t)(pic->adresse_basse + ((pic->niveau_courant & 7) << (3 - pic->adi)));
	}
	pic->sequence_inta = 0;
	if (pic->auto_eoi && pic->niveau_courant >= 0)
		pic->isr &= (uint8_t)~(1u << pic->niveau_courant);
	*reevaluer = 1;
	return pic->adresse_haute;
}

/* Fin d'interruption « non spécifique » : le premier bit d'ISR à partir de la priorité */
static int effacer_premier_en_service(IREM_FAMILLE(pic) *pic)
{
	uint8_t bit = (uint8_t)(1u << pic->priorite);
	for (int n = 0; n < 8; n++, bit = (uint8_t)((bit << 1) | (bit >> 7)))
		if (pic->isr & bit)
		{
			pic->isr &= (uint8_t)~bit;
			return 1;
		}
	return 0;
}

void IREM_FAMILLE(pic_ecrire)(IREM_FAMILLE(pic) *pic, int a0, uint8_t valeur)
{
	if (a0 == 0)
	{
		if (valeur & 0x10)
		{
			/* ICW1 : le contrôleur repart de zéro */
			pic->imr = 0;
			pic->isr = 0;
			pic->esclaves = 0;
			pic->niveau_ligne = (valeur & 0x08) ? 1 : 0;
			pic->adi = (valeur & 0x04) ? 1 : 0;
			pic->cascade = (valeur & 0x02) ? 0 : 1;
			pic->icw4_attendu = (valeur & 0x01) ? 1 : 0;
			pic->adresse_basse = valeur & 0xE0;
			pic->etat = ATTENTE_ICW2;
			pic->niveau_courant = -1;
			pic->sequence_inta = 0;
			pic->irr = pic->niveau_ligne ? pic->lignes : 0;
		}
		else if (pic->etat == PRET)
		{
			if ((valeur & 0x98) == 0x08)
			{
				/* OCW3 */
				if (valeur & 0x02)
					pic->ocw3 = (uint8_t)((pic->ocw3 & 0xFE) | (valeur & 0x01));
				if (valeur & 0x04)
					pic->ocw3 |= 0x04;
				if (valeur & 0x40)
					pic->ocw3 = (uint8_t)((pic->ocw3 & 0xDF) | (valeur & 0x20));
			}
			else if ((valeur & 0x18) == 0x00)
			{
				/* OCW2 */
				const int n = valeur & 7;
				const uint8_t bit = (uint8_t)(1u << n);
				switch (valeur & 0xE0)
				{
				case 0x00: pic->priorite = 0; break;
				case 0x20: effacer_premier_en_service(pic); break;
				case 0x40: break;
				case 0x60: pic->isr &= (uint8_t)~bit; break;
				case 0x80: pic->priorite = (uint8_t)((pic->priorite + 1) & 7); break;
				case 0xA0:
					if (effacer_premier_en_service(pic))
						pic->priorite = (uint8_t)((pic->priorite + 1) & 7);
					break;
				case 0xC0: pic->priorite = (uint8_t)((n + 1) & 7); break;
				case 0xE0:
					if (pic->isr & bit)
					{
						pic->isr &= (uint8_t)~bit;
						pic->priorite = (uint8_t)((n + 1) & 7);
					}
					break;
				}
			}
		}
		return;
	}

	switch (pic->etat)
	{
	case ATTENTE_ICW2:
		pic->base = valeur & 0xF8;
		pic->adresse_haute = valeur;
		pic->etat = pic->cascade ? ATTENTE_ICW3 : (pic->icw4_attendu ? ATTENTE_ICW4 : PRET);
		break;
	case ATTENTE_ICW3:
		pic->esclaves = valeur;
		pic->etat = pic->icw4_attendu ? ATTENTE_ICW4 : PRET;
		break;
	case ATTENTE_ICW4:
		pic->imbrique = (valeur & 0x10) ? 1 : 0;
		pic->auto_eoi = (valeur & 0x02) ? 1 : 0;
		pic->mode_x86 = (valeur & 0x01) ? 1 : 0;
		pic->etat = PRET;
		break;
	default:
		pic->imr = valeur;   /* OCW1 */
		break;
	}
}

uint8_t IREM_FAMILLE(pic_lire)(const IREM_FAMILLE(pic) *pic, int a0)
{
	if (a0)
		return pic->imr;
	if (pic->ocw3 & 0x04)
		return pic->niveau_courant >= 0 ? (uint8_t)(0x80 | pic->niveau_courant) : 0;
	return (pic->ocw3 & 0x01) ? (uint8_t)(pic->isr & ~pic->imr) : pic->irr;
}
