/*
 * irem-m72 : la synthèse du YM2151 (OPM), en C99, à nous (chantier S d'ArcRecomp). Elle remplace ymfm dans les jeux.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le temps de la puce (minuteurs, état, IRQ) reste à src/ym2151.c ; ici, seulement le son : les écritures du Z80
 * entrent, les échantillons sortent, un toutes les 64 périodes de l'horloge (55 930 par seconde à 3,579545 MHz).
 * Le comportement est décrit en tête de src/ym2151_fm.c ; il est celui du YM2151 de ymfm (Aaron Giles, BSD-3-Clause,
 * la copie de MAME 0.289), que MAME et nos jeux font entendre, vérifié échantillon par échantillon par
 * arcrecomp/irem/reference/banc_fm.cpp. Aucune ligne de ymfm ni de MAME n'est reprise.
 *
 * La puce est une structure simple, sans pointeur : la copier, c'est garder son état (sauvegarde en mémoire).
 */
#ifndef IREM_YM2151_FM_H
#define IREM_YM2151_FM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Les états de l'enveloppe (les numéros de ymfm, pour relire ses sauvegardes) */
enum { M72_FM_ATTAQUE = 1, M72_FM_DECLIN = 2, M72_FM_SOUTIEN = 3, M72_FM_RELACHE = 4 };

typedef struct m72_fm_operateur {
	uint32_t phase;                   /* 10.10 : les 10 bits hauts parcourent une période de la sinusoïde */
	uint16_t attenuation;             /* de l'enveloppe, 10 bits (0 : plein volume, 0x3FF : silence) */
	uint8_t etat;                     /* M72_FM_ATTAQUE à M72_FM_RELACHE */
	uint8_t touche;                   /* la touche telle que l'enveloppe l'a prise */
	uint8_t touche_ecrite;            /* le dernier key on ou key off écrit, pris à la préparation suivante */
	/* ce qui se déduit des registres, recalculé à chaque préparation (et à la relecture d'un état sur disque) */
	uint8_t taux[5];                  /* le taux effectif de chaque état, 0 à 63 (indice : l'état) */
	uint8_t dynamique;                /* 1 : le pas dépend du LFO, recalculé à chaque échantillon */
	uint16_t soutien;                 /* le niveau de soutien, à l'échelle de l'atténuation */
	uint16_t niveau;                  /* le niveau total TL × 8 */
	int8_t desaccord;                 /* DT1, en pas de phase */
	uint8_t multiple;                 /* MUL × 2, ou 1 pour MUL 0 */
	uint16_t note;                    /* octave, note et fraction du canal (13 bits) */
	uint32_t pas;                     /* le pas de phase, quand il ne dépend pas du LFO */
} m72_fm_operateur;

typedef struct m72_fm_canal {
	int16_t retour[2];                /* les deux dernières sorties de M1, pour son retour sur lui-même */
	int16_t retour_suivant;           /* la sortie de M1 de cet échantillon */
} m72_fm_canal;

typedef struct m72_fm {
	uint8_t registres[256];           /* PMD est rangé en 0x1A (la puce le reçoit en 0x19, bit 7 à 1) */
	uint8_t adresse;
	uint32_t compteur_enveloppe;      /* les 2 bits bas comptent jusqu'à 3 ; l'enveloppe marche quand ils sont nuls */
	uint32_t compteur_lfo;
	uint32_t registre_bruit;          /* le registre à décalage du bruit en bits 8 à 24, son passé en bits 0 à 7 */
	uint8_t compteur_bruit, bruit, lfo_am;
	uint8_t onde_bruit[256];          /* la forme « bruit » du LFO, remplie en marchant */
	uint8_t actifs;                   /* les canaux qui sonnent, vus à la dernière préparation */
	uint8_t a_preparer;               /* un registre a été écrit depuis la dernière préparation */
	uint32_t depuis_preparation;
	m72_fm_canal canaux[8];
	m72_fm_operateur operateurs[32];  /* rangés comme les registres : M1 0 à 7, M2 8 à 15, C1 16 à 23, C2 24 à 31 */
} m72_fm;

/* Une puce neuve, à la mise sous tension (puis remise à zéro) */
void m72_fm_initialiser(m72_fm *fm);
/* La remise à zéro (broche IC) : registres, canaux et opérateurs. Les compteurs de l'enveloppe, du LFO et du bruit
 * continuent, comme dans ymfm */
void m72_fm_reinitialiser(m72_fm *fm);
/* Une écriture du Z80 : décalage 0, l'adresse ; 1, la donnée */
void m72_fm_ecrire(m72_fm *fm, uint32_t decalage, uint8_t donnee);
/* 'n' échantillons : les deux sorties de la puce (celle du bit 6 du registre 0x20, puis celle du bit 7), entières,
 * à la suite dans 'sortie' */
void m72_fm_generer(m72_fm *fm, int32_t *sortie, size_t n);
/* La fréquence des échantillons pour cette horloge (horloge / 64, arrondie en bas) */
uint32_t m72_fm_frequence(uint32_t horloge);

/* L'état sur disque : petit-boutiste, sans ce qui se déduit des registres. 'tampon' nul : rend seulement la taille ;
 * rend 0 si 'taille' ne suffit pas */
size_t m72_fm_disque_ecrire(const m72_fm *fm, uint8_t *tampon, size_t taille);
/* 0, ou -1 si la taille ne va pas */
int m72_fm_disque_lire(m72_fm *fm, const uint8_t *octets, size_t taille);
/* Un état écrit par l'ancienne synthèse (ymfm, rtype/ports/sdl/synthese.cpp, synthese_disque_ecrire : save_restore
 * de ymfm, puis ses canaux actifs, modifiés et son compte de préparations, puis l'onde « bruit » du LFO) ; 0, ou -1
 * si la taille ne va pas */
#define M72_FM_TAILLE_YMFM 1172u
int m72_fm_lire_ymfm(m72_fm *fm, const uint8_t *octets, size_t taille);

/* Pour le banc : une valeur de nos tables. 0 : atténuation de la sinusoïde (indice 0 à 1023, bit 15 : signe) ;
 * 1 : volume d'une atténuation (0 à 0x1FFF) ; 2 : incrément de l'enveloppe (taux × 8 + pas) ; 3 : pas de phase
 * (octave, note et fraction sur 13 bits, et écart en 1/64 de demi-ton au-dessus, en bits 16 et plus, signé) ;
 * 4 : désaccord (DT1 × 32 + code de touche) */
int32_t m72_fm_table(int quelle, int32_t indice);

#ifdef __cplusplus
}
#endif

#endif
