/*
 * frontal : le menu (voir menu.h) : la navigation et les actions. Les pages viennent de menu_pages.c, leur dessin de
 * menu_dessin.c, le choix du jeu de carrousel.c.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Le menu est reconstruit à chaque image à partir des réglages ; le dessin dit où tombe chaque chose, pour la souris.
 */
#include "frontal/menu.h"

#include "frontal/boss.h"
#include "frontal/carrousel.h"
#include "frontal/couleurs.h"
#include "frontal/entrees.h"
#include "frontal/menu_dessin.h"
#include "frontal/menu_pages.h"
#include "frontal/modes.h"
#include "frontal/image.h"
#include "frontal/defis.h"
#include "frontal/galerie.h"
#include "frontal/infos.h"
#include "frontal/jukebox.h"
#include "frontal/lecteur.h"
#include "frontal/panneaux.h"
#include "frontal/recettes.h"
#include "frontal/sauvegardes.h"
#include "frontal/scores.h"
#include "frontal/textes.h"
#include "frontal/vitrine.h"

#include <SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ouvert;
static menu_navigation nav;
static menu_vue vue;
static menu_zones zones;

static void aller(int page)
{
	if ((page == MP_GALERIE || page == MP_DEFIS) && nav.page == MP_BONUS)
		nav.onglet = nav.scene = 0;
	if (page == MP_JUKEBOX)
		nav.onglet = 0;
	nav.page = page;
	nav.choisi = 0;
	nav.haut = 0;
	nav.colonne = 0;
}

void menu_ouvrir(void)
{
	ouvert = 1;
	memset(&nav, 0, sizeof(nav));
	nav.dessous = -1;
	nav.capture = -1;
	aller(MP_ACCUEIL);
	memset(&zones, 0, sizeof(zones));
	entrees_navigation_vider();
}

/* (bonus) le geste demandé au lecteur, son entrée ; ce qui jouait au tour d'avant (la ligne choisie le suit) */
static int lecteur_g, lecteur_e, jouait = -1;

/* (la collection) le jeu choisi ; le choix ouvert au lancement (B n'y mène pas à l'accueil) */
static int jeu_choisi, collection_au_lancement;

/* le bruitage que le dernier geste demande (VITRINE_..., -1 : aucun), et le jeu qui le joue */
static int son = -1, son_rang;

void menu_ouvrir_collection(int au_lancement, int choisi)
{
	menu_ouvrir();
	aller(MP_COLLECTION);
	nav.choisi = choisi;
	collection_au_lancement = au_lancement;
	carrousel_entrer(choisi, 0);
}

int menu_jeu_choisi(void)
{
	return jeu_choisi;
}

void menu_oublier(void)
{
	ouvert = 0;
	memset(&nav, 0, sizeof(nav));
	nav.dessous = -1;
	nav.capture = -1;
	memset(&zones, 0, sizeof(zones));
	jouait = -1;
	collection_au_lancement = 0;
}

int menu_lecteur(int *entree)
{
	*entree = lecteur_e;
	return lecteur_g;
}

static int partir_niveau, partir_boss;  /* (la galerie) où s'entraîner */

int menu_destination(int *boss)
{
	*boss = partir_boss;
	return partir_niveau;
}

static int geste(int g, int entree)
{
	lecteur_g = g;
	lecteur_e = entree;
	return MENU_LECTEUR;
}

void menu_ouvrir_bilan(void)
{
	menu_ouvrir();
	modes_bilan b;
	aller(modes_bilan_lire(&b) && b.mode == MODE_DEFI ? MP_DEFI_FIN : MP_BILAN);
}

void menu_ouvrir_boss(void)
{
	menu_ouvrir();
	aller(MP_BOSS);
}

void menu_ouvrir_continuer(void)
{
	menu_ouvrir();
	aller(MP_CONTINUER);
	nav.emplacement = SAUVEGARDE_CONTINUER;
}

int menu_emplacement(void)
{
	return nav.emplacement;
}

int menu_ouvert(void)
{
	return ouvert;
}

int menu_son(int *rang)
{
	const int s = son;
	*rang = son_rang;
	son = -1;
	son_rang = 0;
	return s;
}

/* ---- les actions ---- */

static int suivant(int v, int n, int sens)
{
	return ((v + sens) % n + n) % n;
}

/* Une force de 0 à 100, par pas de 10, sans faire le tour */
static int force_suivante(int force, int sens)
{
	const int f = (force + 5) / 10 * 10 + 10 * sens;
	return f < 0 ? 0 : f > 100 ? 100 : f;
}

/* Retire un lien en double dans la même portée (clavier : partout ; manette : le même joueur et le frontal) */
static void retirer_doublons(frontal_reglages *r, int action, int manette, int32_t lien)
{
	for (int a = 0; a < ACT_NOMBRE; a++)
	{
		if (a == action)
			continue;
		if (manette)
		{
			const int j = action < 2 * AJ_NOMBRE ? action / AJ_NOMBRE : -1, ja = a < 2 * AJ_NOMBRE ? a / AJ_NOMBRE : -1;
			if (j >= 0 && ja >= 0 && j != ja)
				continue;
		}
		for (int k = 0; k < LIENS; k++)
		{
			int32_t *l = manette ? &r->manette[a][k] : &r->clavier[a][k];
			if (*l == lien)
				*l = manette ? -1 : 0;
		}
	}
}

static int changer(const menu_contexte *c, const menu_element *e, int sens)
{
	frontal_reglages *r = c->reglages;
	if (e->id >= MID_BOSS_CHOIX && e->id < MID_BILAN)
	{
		boss_choix_changer(modes_boss(), e->id - MID_BOSS_CHOIX, sens);
		return 0;
	}
	switch (e->id)
	{
	case MID_QUI: nav.qui = suivant(nav.qui, 3, sens); return 0;
	case MID_APPAREIL: nav.appareil = !nav.appareil; return 0;
	case MID_ECHELLE: r->echelle = suivant(r->echelle, 3, sens); return MENU_IMAGE | MENU_ECRIRE;
	case MID_PLEIN: r->plein_ecran = !r->plein_ecran; return MENU_IMAGE | MENU_ECRIRE;
	case MID_LISSAGE: r->lissage = !r->lissage; return MENU_IMAGE | MENU_ECRIRE;
	case MID_SYNCHRO: r->synchro_ecran = !r->synchro_ecran; return MENU_IMAGE | MENU_TEMPS | MENU_ECRIRE;
	case MID_BALAYAGE: r->balayage = force_suivante(r->balayage, sens); return MENU_IMAGE | MENU_ECRIRE;
	case MID_MASQUE: r->masque = force_suivante(r->masque, sens); return MENU_IMAGE | MENU_ECRIRE;
	case MID_COURBURE: r->courbure = force_suivante(r->courbure, sens); return MENU_IMAGE | MENU_ECRIRE;
	case MID_THEME: r->theme = suivant(r->theme, THEME_NOMBRE, sens); return MENU_IMAGE | MENU_ECRIRE;
	case MID_ROTATION: r->rotation = suivant(r->rotation / 90, 4, sens) * 90; return MENU_IMAGE | MENU_ECRIRE;
	case MID_COTE_GAUCHE: r->panneau_gauche = suivant(r->panneau_gauche, PANNEAU_NOMBRE, sens); return MENU_ECRIRE;
	case MID_COTE_DROIT: r->panneau_droit = suivant(r->panneau_droit, PANNEAU_NOMBRE, sens); return MENU_ECRIRE;
	case MID_VOLUME:
		r->volume += 5 * sens;
		r->volume = r->volume < 0 ? 0 : r->volume > 100 ? 100 : r->volume;
		return MENU_SON | MENU_ECRIRE;
	case MID_LATENCE:
		r->latence_son += 10 * sens;
		r->latence_son = r->latence_son < 30 ? 30 : r->latence_son > 200 ? 200 : r->latence_son;
		return MENU_SON | MENU_ECRIRE;
	case MID_PROCESSEUR: r->sans_ralentissements = !r->sans_ralentissements; return MENU_TEMPS | MENU_ECRIRE;
	case MID_ANNONCES: r->succes_annonces = !r->succes_annonces; return MENU_ECRIRE;
	case MID_MODE_CREDITS: modes_credits_regler(suivant(modes_credits_index(), modes_n_credits(), sens)); return 0;
	case MID_VITESSE:
		r->vitesse += 25 * sens;
		r->vitesse = r->vitesse < 25 ? 25 : r->vitesse > 400 ? 400 : r->vitesse;
		return MENU_TEMPS | MENU_ECRIRE;
	case MID_VITESSE_ACCELEREE:
		r->vitesse_acceleree += 50 * sens;
		r->vitesse_acceleree = r->vitesse_acceleree < 150 ? 150 : r->vitesse_acceleree > 400 ? 400
			: r->vitesse_acceleree;
		return MENU_TEMPS | MENU_ECRIRE;
	case MID_RUN_AHEAD: r->run_ahead = suivant(r->run_ahead, 3, sens); return MENU_TEMPS | MENU_ECRIRE;
	case MID_SONS_MENU: r->sons_menu = !r->sons_menu; return MENU_ECRIRE;
	case MID_SON_CARROUSEL: r->son_carrousel = !r->son_carrousel; return MENU_ECRIRE;
	case MID_LANGUE:
		r->langue = !r->langue;
		textes_langue(r->langue);
		return MENU_ECRIRE;
	case MID_DEPART:
		r->entrainement.depart = suivant(r->entrainement.depart + 1, recettes_n_departs() + 1, sens) - 1;
		return MENU_ECRIRE;
	case MID_VIES: r->entrainement.vies_infinies = !r->entrainement.vies_infinies; return MENU_ECRIRE;
	case MID_CADENCE:
		/* plus de trames par coup, c'est moins de coups par seconde : droite accélère */
		r->tir_auto_trames -= sens;
		r->tir_auto_trames = r->tir_auto_trames < 2 ? 2 : r->tir_auto_trames > 12 ? 12 : r->tir_auto_trames;
		return MENU_ECRIRE;
	default:
		break;
	}
	if (e->id >= MID_PUCE_SON && e->id - MID_PUCE_SON < c->machine->n_puces_son
		&& e->id - MID_PUCE_SON < FRONTAL_PUCES_SON)
	{
		/* de -24 à 0 dB par pas de 1, et « muet » sous -24 */
		int *db = &r->volume_puce[e->id - MID_PUCE_SON];
		if (*db == VOLUME_MUET)
			*db = sens > 0 ? VOLUME_MIN_DB : VOLUME_MUET;
		else if (*db + sens < VOLUME_MIN_DB)
			*db = VOLUME_MUET;
		else
			*db = *db + sens > 0 ? 0 : *db + sens;
		return MENU_SON | MENU_ECRIRE;
	}
	if (e->id >= MID_TENIR && e->id < MID_PUCE_SON && e->id - MID_TENIR < c->fiche->entrainement.n_tenir)
	{
		r->entrainement.tenir[e->id - MID_TENIR] = !r->entrainement.tenir[e->id - MID_TENIR];
		return MENU_ECRIRE;
	}
	if (e->id >= MID_CHOIX && e->id < MID_TENIR && e->id - MID_CHOIX < c->fiche->entrainement.n_choix)
	{
		const int i = e->id - MID_CHOIX;
		r->entrainement.choix[i] = suivant(r->entrainement.choix[i] + 1,
			c->fiche->entrainement.choix[i].n_valeurs + 1, sens) - 1;
		return MENU_ECRIRE;
	}
	if (e->id >= MID_DIP && e->id < MID_CHOIX)
	{
		const int d = e->id - MID_DIP;
		r->dip_choix[d] = suivant(r->dip_choix[d], c->machine->dips[d].n_choix, sens);
		return MENU_DSW | MENU_ECRIRE;
	}
	return 0;
}

static void construire(const menu_contexte *c);

/* Va sur la page 'vers', l'élément d'où l'on vient choisi : celui qui mène à 'depuis', ou celui de l'identité 'id' */
static void revenir(const menu_contexte *c, int vers, int depuis, int id)
{
	aller(vers);
	construire(c);
	for (int i = 0; i < vue.n; i++)
		if ((vue.e[i].genre == ME_ACTION && vue.e[i].id == MID_PAGE && vue.e[i].cible == depuis) || vue.e[i].id == id)
			nav.choisi = i;
}

/* Une question par-dessus la page courante */
static void demander(int page)
{
	nav.dessous = nav.page;
	aller(page);
	nav.choisi = 0;                     /* « Non » d'abord */
}

/* Sauver dans l'emplacement n : tout de suite s'il est vide, sinon après confirmation */
static int sauver(int n)
{
	nav.emplacement = n;
	if (sauvegardes_entete(n))
	{
		demander(MP_REMPLACER);
		return 0;
	}
	ouvert = 0;
	return MENU_FERME | MENU_SAUVER;
}

static int retour(const menu_contexte *c);

static int valider(const menu_contexte *c)
{
	if (vue.choisi < 0 || vue.choisi >= vue.n)
		return 0;
	const menu_element *e = &vue.e[vue.choisi];
	switch (e->id)
	{
	case MID_REPRENDRE: ouvert = 0; return MENU_FERME;
	case MID_PAGE:
		aller(e->cible);
		if (e->cible == MP_COLLECTION)
		{
			nav.choisi = c->jeu_ouvert >= 0 ? c->jeu_ouvert : c->rang;
			carrousel_entrer(nav.choisi, c->jeu_ouvert >= 0);
		}
		return 0;
	case MID_FERMER: return MENU_QUITTER;
	case MID_RECOMMENCER:
		/* (rien à perdre hors d'une partie) */
		if (!infos_en_partie())
		{
			ouvert = 0;
			return MENU_FERME | MENU_REMISE;
		}
		demander(MP_RECOMMENCER);
		return 0;
	case MID_NON: return retour(c);
	case MID_OUI:
		if (nav.page == MP_EFFACER)
		{
			sauvegardes_effacer(nav.emplacement);
			aller(MP_SAUVEGARDES);
			nav.choisi = nav.emplacement - 1;
			return 0;
		}
		ouvert = 0;
		if (nav.page == MP_PARTIR)
			return MENU_FERME | MENU_PARTIR;
		/* (recommencer, pendant un défi : le même défi) */
		if (nav.page == MP_RECOMMENCER && modes_actif() == MODE_DEFI)
			modes_choisir(MODE_DEFI, modes_credits_index());
		return MENU_FERME | (nav.page == MP_REMPLACER ? MENU_SAUVER : MENU_REMISE);
	case MID_CONTINUER: ouvert = 0; return MENU_FERME | MENU_CHARGER;
	case MID_NOUVELLE: ouvert = 0; return MENU_FERME;
	case MID_MARQUER: ouvert = 0; return MENU_FERME | MENU_MARQUER;
	case MID_CAPTURE: return MENU_CAPTURE;
	case MID_MODE_ARRETER:
	{
		const int defi = modes_actif() == MODE_DEFI;
		modes_arreter();
		aller(defi ? MP_DEFI_FIN : MP_BILAN);
		return 0;
	}
	case MID_DEFI_REFAIRE:
		defis_choisir(defis_bilan()->defi, defis_bilan()->niveau);
		modes_choisir(MODE_DEFI, modes_credits_index());
		ouvert = 0;
		return MENU_FERME | MENU_REMISE;
	case MID_DEFI_AUTRE:
		aller(MP_DEFIS);
		nav.choisi = defis_bilan()->defi;
		nav.onglet = defis_bilan()->niveau ? defis_bilan()->niveau - 1 : 0;
		return 0;
	case MID_JUKEBOX_OUVRIR: aller(MP_JUKEBOX); jouait = -1; return MENU_JUKEBOX;
	case MID_MODE + MODE_BOSS:
		if (!boss_pret(0))
			return 0;                       /* (pas encore prêt : l'aide le dit) */
		/* fall through */
	case MID_MODE + MODE_ARCADE:
	case MID_MODE + MODE_TOUR:
		modes_choisir(e->id - MID_MODE, modes_credits_index());
		if (!infos_en_partie())
		{
			ouvert = 0;
			return MENU_FERME | MENU_REMISE;
		}
		demander(MP_LANCER_MODE);
		return 0;
	case MID_RETABLIR: reglages_liens_defaut(c->reglages); return MENU_ECRIRE;
	case MID_DIP_ORIGINE:
		for (int d = 0; d < MAX_DIPS; d++)
			c->reglages->dip_choix[d] = 0;
		return MENU_DSW | MENU_ECRIRE;
	default:
		break;
	}
	if (e->genre == ME_EMPLACEMENT)
	{
		/* A : charger une sauvegarde, ou sauver dans un emplacement vide */
		if (e->vide)
			return sauver(e->cible);
		nav.emplacement = e->cible;
		ouvert = 0;
		return MENU_FERME | MENU_CHARGER;
	}
	if (e->id >= MID_DEFI && e->id < MID_DEFI + DEFIS)
	{
		if (!defis_choisir(e->id - MID_DEFI, vue.niveau))
			return 0;
		modes_choisir(MODE_DEFI, modes_credits_index());
		/* (un défi s'arrête sans question : il n'y a rien à y perdre) */
		if (!infos_en_partie() || strstr(scores_marque(), "defi"))
		{
			ouvert = 0;
			return MENU_FERME | MENU_REMISE;
		}
		demander(MP_LANCER_MODE);
		return 0;
	}
	if (e->id >= MID_GALERIE && e->id < MID_GALERIE + GALERIE_ENTREES)
	{
		nav.scene = !nav.scene;
		return 0;
	}
	if (e->id >= MID_JUKEBOX && e->id < MID_JUKEBOX_OUVRIR)
	{
		/* (le morceau qui joue : la pause ; un bruitage se rejoue) */
		const int i = e->id - MID_JUKEBOX, morceau = c->jukebox->entrees[i].genre == JUKEBOX_MUSIQUE || c->jukebox->entrees[i].genre == JUKEBOX_AIR;
		return geste(morceau && i == c->jukebox_joue ? LECTEUR_PAUSE : LECTEUR_JOUER, i);
	}
	if (e->id >= MID_JEU && e->id < MID_JEU + 100)
	{
		/* (des ROM absentes : leur écran, sans ouvrir la borne) */
		jeu_choisi = e->id - MID_JEU;
		if (!(c->roms_absentes && c->roms_absentes[jeu_choisi]))
		{
			carrousel_ouvrir(jeu_choisi != c->jeu_ouvert);
			if (jeu_choisi != c->jeu_ouvert)
			{
				/* une pièce dans la borne */
				son = VITRINE_PIECE;
				son_rang = jeu_choisi;
			}
			return 0;
		}
		collection_au_lancement = 0;
		ouvert = 0;
		return MENU_FERME | MENU_JEU;
	}
	if (e->genre == ME_CHOIX)
		return changer(c, e, 1);
	if (e->genre == ME_LIEN && e->cible >= 0)
	{
		nav.capture = e->cible;
		/* (les cases des réglages : 0 et 1 au clavier, 2 et 3 à la manette) */
		entrees_capture_commencer(nav.appareil == 0);
	}
	return 0;
}

static int retour(const menu_contexte *c)
{
	const int page = nav.page, dessous = nav.dessous;
	nav.dessous = -1;
	if (MP_QUESTION(page) && page != MP_CONTINUER)
	{
		if (page == MP_LANCER_MODE)
		{
			const int mode = modes_choisi();
			modes_choisir(MODE_AUCUN, 0);
			int niveau;
			revenir(c, dessous, -1, mode == MODE_DEFI ? MID_DEFI + defis_choisi(&niveau) : MID_MODE + mode);
		}
		else
			revenir(c, dessous, -1, page == MP_RECOMMENCER ? MID_RECOMMENCER : MID_EMPLACEMENT + nav.emplacement);
		return 0;
	}
	switch (page)
	{
	case MP_ACCUEIL:
	case MP_CONTINUER:
		/* (refuser « Continuer », c'est une nouvelle partie) */
		ouvert = 0;
		return MENU_FERME;
	case MP_BOSS:
		ouvert = 0;
		return MENU_FERME;
	case MP_AVANCE:
	case MP_COMMANDES:
		revenir(c, MP_OPTIONS, page, -1);
		return 0;
	case MP_GALERIE:
		if (nav.scene)
		{
			nav.scene = 0;
			return 0;
		}
		/* fall through */
	case MP_DEFIS:
	case MP_SUCCES:
	case MP_STATISTIQUES:
	case MP_BILAN:
		revenir(c, MP_BONUS, page, -1);
		return 0;
	case MP_JUKEBOX:
		revenir(c, MP_BONUS, page, MID_JUKEBOX_OUVRIR);
		return MENU_JUKEBOX_FIN;
	case MP_COLLECTION:
		/* (au lancement, aucun jeu n'est ouvert : revenir, c'est quitter) */
		if (collection_au_lancement)
			return MENU_QUITTER;
		revenir(c, MP_QUITTER, page, -1);
		return 0;
	default:
		revenir(c, MP_ACCUEIL, page, -1);
		return 0;
	}
}

/* L'effacement (Y) : un lien de l'appareil montré, ou une sauvegarde (après confirmation) */
static int effacer(const menu_contexte *c)
{
	if (vue.choisi < 0 || vue.choisi >= vue.n)
		return 0;
	const menu_element *e = &vue.e[vue.choisi];
	if (e->genre == ME_LIEN && e->cible >= 0)
	{
		if (nav.appareil == 0)
			c->reglages->manette[e->cible][nav.colonne] = -1;
		else
			c->reglages->clavier[e->cible][nav.colonne] = 0;
		return MENU_ECRIRE;
	}
	if (e->genre == ME_EMPLACEMENT && !e->vide)
	{
		nav.emplacement = e->cible;
		demander(MP_EFFACER);
	}
	return 0;
}

static void construire(const menu_contexte *c)
{
	menu_pages_construire(&vue, &nav, c);
	nav.choisi = vue.choisi;
}

static void deplacer(int sens)
{
	if (vue.n <= 0)
		return;
	int i = nav.choisi;
	for (int essais = 0; essais < vue.n; essais++)
	{
		i = (i + sens + vue.n) % vue.n;
		if (menu_pages_choisissable(&vue.e[i]))
			break;
	}
	if (i != nav.choisi)
		son = VITRINE_DEPLACER;
	nav.choisi = i;
}

int menu_traiter(const menu_contexte *c)
{
	int drapeaux = 0;
	if (!ouvert)
		return 0;
	construire(c);
	/* (le carrousel) l'écran choisi s'ouvre et montre la démonstration ; valider la passe, retour y renonce */
	if (nav.page == MP_COLLECTION && carrousel_ouverture())
	{
		const int geste = entrees_navigation();
		if (geste == NAV_RETOUR)
			carrousel_refermer();
		if (geste == NAV_RETOUR || (carrousel_ouverture() == 1 && geste != NAV_VALIDER))
			return 0;
		collection_au_lancement = 0;
		ouvert = 0;
		return MENU_FERME | MENU_JEU;
	}
	/* (le jukebox) le morceau a changé tout seul : la ligne choisie le suit, si elle était sur lui */
	if (nav.page == MP_JUKEBOX && c->jukebox_joue != jouait)
	{
		const int suivre = nav.choisi >= 0 && nav.choisi < vue.n && vue.e[nav.choisi].id == MID_JUKEBOX + jouait;
		jouait = c->jukebox_joue;
		for (int i = 0; suivre && i < vue.n; i++)
			if (vue.e[i].id == MID_JUKEBOX + jouait)
				nav.choisi = i;
		construire(c);
	}
	/* une capture en cours : rien d'autre */
	if (nav.capture >= 0)
	{
		int32_t lien;
		nav.capture_secondes = entrees_capture_secondes();
		if (entrees_capture_en_cours(&lien))
			return 0;
		if (lien != -9)
		{
			frontal_reglages *r = c->reglages;
			const int manette = nav.appareil == 0;
			retirer_doublons(r, nav.capture, manette, lien);
			if (manette)
				r->manette[nav.capture][nav.colonne] = lien;
			else
				r->clavier[nav.capture][nav.colonne] = lien;
			drapeaux |= MENU_ECRIRE;
		}
		nav.capture = -1;
		construire(c);
		return drapeaux;
	}
	int x = 0, y = 0;
	if (entrees_souris(&x, &y))
	{
		/* la souris survole un élément : elle le choisit (pas une borne : elles tournent, une autre viendrait sous le pointeur) */
		const SDL_Point q = { x, y };
		for (int i = 0; i < vue.n && nav.page != MP_COLLECTION; i++)
			if (menu_pages_choisissable(&vue.e[i]) && SDL_PointInRect(&q, &zones.elements[i]))
			{
				nav.choisi = i;
				for (int k = 0; k < 2; k++)
					if (vue.e[i].genre == ME_LIEN && SDL_PointInRect(&q, &zones.liens[i][k]))
						nav.colonne = k;
			}
	}
	for (int n; (n = entrees_navigation()) != NAV_RIEN && ouvert && nav.capture < 0;)
	{
		const menu_element *e = nav.choisi >= 0 && nav.choisi < vue.n ? &vue.e[nav.choisi] : NULL;
		switch (n)
		{
		case NAV_HAUT:
		case NAV_MOLETTE_HAUT:
			if (nav.page != MP_COLLECTION)
				deplacer(-1);
			break;
		case NAV_BAS:
		case NAV_MOLETTE_BAS:
			if (nav.page != MP_COLLECTION)
				deplacer(1);
			break;
		case NAV_GAUCHE:
		case NAV_DROITE:
			if (nav.page == MP_COLLECTION)
			{
				/* un appui, une borne : une direction tenue ne fait pas tourner les bornes */
				if (!entrees_navigation_repetee())
					deplacer(n == NAV_DROITE ? 1 : -1);
			}
			else if (nav.page == MP_JUKEBOX && c->jukebox_joue >= 0 && c->jukebox->entrees[c->jukebox_joue].genre <= JUKEBOX_AIR)
				drapeaux |= geste(n == NAV_DROITE ? LECTEUR_AVANCER : LECTEUR_RECULER, -1);
			else if (e && e->genre == ME_CHOIX)
			{
				drapeaux |= changer(c, e, n == NAV_DROITE ? 1 : -1);
				son = VITRINE_DEPLACER;
			}
			else if (e && e->genre == ME_LIEN)
			{
				nav.colonne = !nav.colonne;
				son = VITRINE_DEPLACER;
			}
			break;
		case NAV_ONGLET_GAUCHE:
		case NAV_ONGLET_DROIT:
			if (nav.page == MP_COMMANDES)
				nav.qui = suivant(nav.qui, 3, n == NAV_ONGLET_DROIT ? 1 : -1);
			else if (nav.page == MP_DEFIS && vue.niveau)
			{
				nav.onglet = suivant(vue.niveau - 1, vue.n_niveaux, n == NAV_ONGLET_DROIT ? 1 : -1);
				son = VITRINE_DEPLACER;
			}
			else if (nav.page == MP_GALERIE)
			{
				nav.onglet = suivant(vue.niveau - 1, vue.n_niveaux, n == NAV_ONGLET_DROIT ? 1 : -1);
				nav.choisi = nav.haut = nav.scene = 0;
				son = VITRINE_DEPLACER;
			}
			else if (nav.page == MP_JUKEBOX && vue.n_onglets > 1)
			{
				nav.onglet = suivant(nav.onglet, vue.n_onglets, n == NAV_ONGLET_DROIT ? 1 : -1);
				nav.choisi = nav.haut = 0;
				son = VITRINE_DEPLACER;
			}
			break;
		case NAV_PRECEDENTE:
		case NAV_SUIVANTE:
			if (nav.page == MP_JUKEBOX)
				drapeaux |= geste(n == NAV_SUIVANTE ? LECTEUR_SUIVANTE : LECTEUR_PRECEDENTE, -1);
			break;
		case NAV_VALIDER:
			drapeaux |= valider(c);
			son = son == VITRINE_PIECE ? son : VITRINE_VALIDER;
			break;
		case NAV_X:
			if (e && e->genre == ME_EMPLACEMENT)
				drapeaux |= sauver(e->cible);
			else if (nav.page == MP_JUKEBOX)
				drapeaux |= geste(LECTEUR_REPETER, -1);
			else if (nav.page == MP_GALERIE && galerie_lire(vue.ennemi)->vus)
			{
				partir_niveau = vue.niveau - 1;
				partir_boss = galerie_lire(vue.ennemi)->boss;
				if (infos_en_partie())
					demander(MP_PARTIR);
				else
				{
					ouvert = 0;
					drapeaux |= MENU_FERME | MENU_PARTIR;
				}
			}
			break;
		case NAV_CLIC:
		{
			const SDL_Point q = { x, y };
			for (int i = 0; i < vue.n_niveaux; i++)
				if (SDL_PointInRect(&q, &zones.niveaux[i]))
				{
					nav.onglet = i;
					if (nav.page == MP_GALERIE)
						nav.choisi = nav.haut = nav.scene = 0;
				}
			for (int i = 0; i < vue.n_onglets; i++)
				if (SDL_PointInRect(&q, &zones.onglets[i]))
				{
					nav.onglet = i;
					nav.choisi = nav.haut = 0;
				}
			for (int i = 0; i < vue.n; i++)
				if (menu_pages_choisissable(&vue.e[i]) && SDL_PointInRect(&q, &zones.elements[i]))
				{
					/* une borne de côté vient devant ; un clic sur celle de devant l'ouvre */
					if (nav.page == MP_COLLECTION && i != nav.choisi)
					{
						nav.choisi = i;
						son = VITRINE_DEPLACER;
						break;
					}
					nav.choisi = i;
					for (int k = 0; k < 2; k++)
						if (vue.e[i].genre == ME_LIEN && SDL_PointInRect(&q, &zones.liens[i][k]))
							nav.colonne = k;
					construire(c);
					drapeaux |= valider(c);
					break;
				}
			break;
		}
		case NAV_RETOUR:
		case NAV_CLIC_DROIT:
			drapeaux |= retour(c);
			son = VITRINE_REVENIR;
			break;
		case NAV_EFFACER:
			drapeaux |= nav.page == MP_JUKEBOX ? geste(LECTEUR_HASARD, -1) : effacer(c);
			break;
		default:
			break;
		}
		construire(c);
	}
	return drapeaux;
}

/* ---- le dessin ---- */

/* L'image du jeu dans le sens de l'écran : une borne à écran vertical est montrée debout dans le menu */
static const uint32_t *image_droite(const frontal_machine *m, const uint32_t *image, int *l, int *h)
{
	static uint32_t *tournee;
	static size_t taille;
	const size_t n = (size_t)m->largeur * (size_t)m->hauteur;
	*l = m->largeur;
	*h = m->hauteur;
	if (!image || !m->rotation)
		return image;
	if (taille < n)
	{
		free(tournee);
		tournee = (uint32_t *)malloc(n * sizeof(uint32_t));
		taille = tournee ? n : 0;
		if (!tournee)
			return image;
	}
	image_tourner(image, m->largeur, m->hauteur, m->rotation, tournee, l, h);
	return tournee;
}

void menu_dessiner(const menu_contexte *c)
{
	menu_dessin d = { c->police, c->rang, vitrine_accent(c->rang), nav.colonne, c->reglages->theme, NULL, 0, 0 };
	d.image = image_droite(c->machine, c->image, &d.image_l, &d.image_h);
	construire(c);
	memset(&zones, 0, sizeof(zones));
	if (nav.page == MP_COLLECTION)
		carrousel_dessiner(&vue, &d, c->jeu_ouvert, &zones);
	else
	{
		menu_dessiner_page(&vue, &d, &zones);
		if (MP_QUESTION(nav.page))
			nav.haut = 0;
	}
	nav.haut = vue.haut;
}
