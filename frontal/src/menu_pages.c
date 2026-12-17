/*
 * frontal : la construction des pages du menu (voir menu_pages.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/menu_pages.h"

#include "frontal/boss.h"
#include "frontal/couleurs.h"
#include "frontal/entrees.h"
#include "frontal/defis.h"
#include "frontal/galerie.h"
#include "frontal/infos.h"
#include "frontal/menu.h"
#include "frontal/panneaux.h"
#include "frontal/recettes.h"
#include "frontal/succes.h"
#include "frontal/modes.h"
#include "frontal/jukebox.h"
#include "frontal/lecteur.h"
#include "frontal/sauvegardes.h"
#include "frontal/textes.h"
#include "frontal/textes_menu.h"

#include <stdio.h>
#include <string.h>

static menu_vue *vue;
static int groupe_courant;

static menu_element *ajouter(int genre, int id, const char *libelle)
{
	if (vue->n >= MENU_ELEMENTS)
		return &vue->e[MENU_ELEMENTS - 1];
	menu_element *e = &vue->e[vue->n++];
	memset(e, 0, sizeof(*e));
	e->genre = genre;
	e->id = id;
	e->cible = -1;
	e->groupe = groupe_courant;
	snprintf(e->libelle, sizeof(e->libelle), "%s", libelle);
	return e;
}

static void section(const char *libelle)
{
	ajouter(ME_SECTION, MID_RIEN, libelle);
	groupe_courant++;
	vue->e[vue->n - 1].groupe = groupe_courant;
}

static menu_element *action(int id, int libelle, int aide, int page)
{
	menu_element *e = ajouter(ME_ACTION, id, TM(libelle));
	e->cible = page;
	if (aide >= 0)
		snprintf(e->aide, sizeof(e->aide), "%s", TM(aide));
	return e;
}

static menu_element *choix(int id, const char *libelle, const char *valeur, int aide)
{
	menu_element *e = ajouter(ME_CHOIX, id, libelle);
	snprintf(e->valeur, sizeof(e->valeur), "%.*s", (int)sizeof(e->valeur) - 1, valeur);
	if (aide >= 0)
		snprintf(e->aide, sizeof(e->aide), "%s", TM(aide));
	return e;
}

static menu_element *oui_non(int id, int libelle, int v, int aide)
{
	return choix(id, TM(libelle), v ? T(T_OUI) : T(T_NON), aide);
}

/* Une force de 0 à 100 : « non » ou « 60 % », et sa jauge */
static menu_element *force(int id, int libelle, int v, int aide)
{
	char t[32];
	if (v > 0)
		snprintf(t, sizeof(t), T(T_POUR_CENT), v);
	else
		snprintf(t, sizeof(t), "%s", T(T_NON));
	menu_element *e = choix(id, TM(libelle), t, aide);
	e->force = v + 1;
	e->change = v != 0;
	return e;
}

static void bouton(const char *b, int mot)
{
	if (vue->n_boutons < MENU_BOUTONS)
		vue->boutons[vue->n_boutons++] = (menu_bouton){ b, TM(mot) };
}

/* Un texte de la fiche en deux langues, dans la langue du menu */
static const char *T2c(const char texte[FRONTAL_LANGUES][48])
{
	return texte[textes_langue_courante()][0] ? texte[textes_langue_courante()] : texte[0];
}

/* Le premier lien d'une action, pour une aide : « F5 », « F6 ou L3 » */
static void lien_premier(const frontal_reglages *r, int action, char *texte, size_t taille)
{
	char t[40] = "", m[40] = "";
	if (r->clavier[action][0] > 0)
		lien_clavier_nom(r->clavier[action][0], t, sizeof(t));
	if (r->manette[action][0] >= 0)
		lien_manette_nom(r->manette[action][0], entrees_famille(0), m, sizeof(m));
	if (t[0] && m[0])
		snprintf(texte, taille, "%s %s %s", t, textes_langue_courante() ? "or" : "ou", m);
	else
		snprintf(texte, taille, "%s", t[0] ? t : m[0] ? m : "-");
}

/* ---- les pages ---- */

static void accueil(const menu_contexte *c)
{
	snprintf(vue->titre, sizeof(vue->titre), "%s", c->machine->nom);
	action(MID_REPRENDRE, TM_REPRENDRE, TM_AIDE_REPRENDRE, -1);
	if (c->sauvegardes)
		action(MID_PAGE, TM_SAUVEGARDES, TM_AIDE_SAUVEGARDES, MP_SAUVEGARDES);
	if (recettes_present())
		action(MID_PAGE, TM_ENTRAINEMENT, TM_AIDE_ENTRAINEMENT, MP_ENTRAINEMENT);
	if (succes_present() || modes_present())
		action(MID_PAGE, TM_BONUS, TM_AIDE_BONUS, MP_BONUS);
	action(MID_PAGE, TM_OPTIONS, TM_AIDE_OPTIONS, MP_OPTIONS);
	action(MID_PAGE, TM_QUITTER, TM_AIDE_QUITTER, MP_QUITTER);
	/* la partie, d'après la fiche ; rien d'inventé */
	int64_t score = 0;
	if (!sauvegardes_lieu(vue->lieu, sizeof(vue->lieu)))
		vue->lieu[0] = 0;
	vue->score = infos_lire("score", &score) ? (long)score : -1;
}

/* Fermer, changer de jeu ou recommencer : le choix tient lieu de confirmation */
static void quitter(const menu_contexte *c)
{
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_QUITTER));
	action(MID_FERMER, TM_FERMER, c->sauvegardes ? TM_AIDE_FERMER_GARDE : TM_AIDE_FERMER, -1);
	if (c->n_jeux > 1)
		action(MID_PAGE, TM_CHANGER_JEU, TM_AIDE_CHANGER_JEU, MP_COLLECTION);
	action(MID_RECOMMENCER, TM_RECOMMENCER, TM_AIDE_RECOMMENCER, -1);
}

/* (la collection) Le choix du jeu : un élément par jeu (le carrousel les dessine) */
static void page_collection(const menu_contexte *c)
{
	snprintf(vue->titre, sizeof(vue->titre), "%s", c->collection ? c->collection : c->machine->nom);
	for (int i = 0; i < c->n_jeux && i < 100; i++)
	{
		menu_element *e = ajouter(ME_ACTION, MID_JEU + i, c->noms_jeux[i]);
		const int absentes = c->roms_absentes && c->roms_absentes[i];
		snprintf(e->aide, sizeof(e->aide), "%s", absentes ? T(T_ROMS_ABSENTES)
			: TM(i == c->jeu_ouvert ? TM_AIDE_JEU_OUVERT : TM_AIDE_JEU));
	}
	bouton("\xe2\x80\xb9\xe2\x80\xba", TM_B_CHANGER);
	bouton("A", TM_B_JOUER);
	bouton("B", c->jeu_ouvert >= 0 ? TM_B_RETOUR : TM_QUITTER);
}

static void sauvegardes(void)
{
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_SAUVEGARDES));
	/* les 9 emplacements, puis la sauvegarde rapide (Select + RB, F2) : le rang d'un élément est son numéro moins 1 */
	for (int n = 1; n <= SAUVEGARDE_RAPIDE; n++)
	{
		const frontal_etat_entete *h = sauvegardes_entete(n);
		char nom[16];
		if (n == SAUVEGARDE_RAPIDE)
			snprintf(nom, sizeof(nom), "%s", TM(TM_RAPIDE));
		else
			snprintf(nom, sizeof(nom), "%d", n);
		menu_element *e = ajouter(ME_EMPLACEMENT, MID_EMPLACEMENT + n, nom);
		e->cible = n;
		e->image = MI_SAUVEGARDE;
		e->image_n = n;
		if (h)
		{
			char date[48];
			sauvegardes_date(h->date, date, sizeof(date));
			snprintf(e->valeur, sizeof(e->valeur), "%s", h->lieu[0] ? h->lieu : T(T_SANS_PARTIE));
			snprintf(e->aide, sizeof(e->aide), TM(TM_AIDE_SAUVEE), date);
		}
		else
		{
			e->vide = 1;
			snprintf(e->valeur, sizeof(e->valeur), "%s", TM(TM_VIDE));
			snprintf(e->aide, sizeof(e->aide), "%s", TM(TM_AIDE_VIDE));
		}
	}
}

static void entrainement(const menu_contexte *c)
{
	const frontal_reglages *r = c->reglages;
	const frontal_recettes_choix *e = &r->entrainement;
	char t[96];
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_ENTRAINEMENT));
	if (recettes_present())
	{
		if (recettes_n_departs() > 0)
		{
			recettes_nom_depart(e->depart, t, sizeof(t));
			menu_element *d = choix(MID_DEPART, TM(TM_DEPART), t, TM_AIDE_PARTIE);
			d->change = e->depart >= 0;
			d->image = e->depart >= 0 ? MI_DEPART : MI_JEU;
			d->image_n = e->depart;
		}
		for (int i = 0; i < c->fiche->entrainement.n_choix; i++)
		{
			const frontal_choix_fiche *f = &c->fiche->entrainement.choix[i];
			recettes_nom_valeur(i, e->choix[i], t, sizeof(t));
			menu_element *m = choix(MID_CHOIX + i, T2c(f->texte), t, f->en_jeu ? TM_AIDE_EN_JEU : TM_AIDE_PARTIE);
			if (i == recettes_choix_departs())
			{
				/* le choix qui tient lieu de départs (R-Type II) : l'aperçu de sa valeur, comme un départ */
				m->image = e->choix[i] >= 0 ? MI_DEPART : MI_JEU;
				m->image_n = e->choix[i];
			}
			m->change = e->choix[i] >= 0;
		}
		if (c->fiche->entrainement.vies.present)
			oui_non(MID_VIES, TM_VIES_INFINIES, e->vies_infinies, TM_AIDE_VIES)->change = e->vies_infinies;
		for (int i = 0; i < c->fiche->entrainement.n_tenir; i++)
		{
			menu_element *m = choix(MID_TENIR + i, T2c(c->fiche->entrainement.tenir[i].texte),
				e->tenir[i] ? T(T_OUI) : T(T_NON), TM_AIDE_TENIR);
			m->change = e->tenir[i];
		}
		menu_element *m = action(MID_MARQUER, TM_MARQUER, -1, -1);
		char a[48], b[48];
		lien_premier(r, ACT_MARQUER, a, sizeof(a));
		lien_premier(r, ACT_REVENIR, b, sizeof(b));
		snprintf(m->aide, sizeof(m->aide), TM(TM_AIDE_MARQUER), a, b);
	}
}

/* ---- les réglages, un par un ; Options et Avancé choisissent les leurs ---- */

static const char *nom_de(const int *textes, int n, int i)
{
	return T(textes[i >= 0 && i < n ? i : 0]);
}

static void r_image(const frontal_reglages *r)
{
	static const int ECH[3] = { T_ECHELLE_FIDELE, T_ECHELLE_ENTIERE, T_ECHELLE_ETIREE };
	static const int THEMES[THEME_NOMBRE] = { T_THEME_ORIGINE, T_THEME_DEUTERANOPIE, T_THEME_PROTANOPIE,
		T_THEME_PHOSPHORE, T_THEME_AMBRE };
	choix(MID_ECHELLE, TM(TM_ECHELLE), nom_de(ECH, 3, r->echelle), TM_AIDE_ECHELLE)->change = r->echelle != 0;
	oui_non(MID_PLEIN, TM_PLEIN_ECRAN, r->plein_ecran, TM_AIDE_PLEIN_ECRAN);
	force(MID_BALAYAGE, TM_BALAYAGE, r->balayage, TM_AIDE_BALAYAGE);
	choix(MID_THEME, TM(TM_COULEURS), nom_de(THEMES, THEME_NOMBRE, r->theme), TM_AIDE_COULEURS)->change = r->theme != 0;
}

static void r_image_avancee(const frontal_reglages *r)
{
	static const int PANNEAUX[PANNEAU_NOMBRE] = { T_PANNEAU_AUCUN, T_PANNEAU_REFLET, T_PANNEAU_CADRE, T_PANNEAU_INFOS,
		T_PANNEAU_OSCILLOSCOPE };
	char t[32];
	oui_non(MID_LISSAGE, TM_LISSAGE, r->lissage, TM_AIDE_LISSAGE);
	oui_non(MID_SYNCHRO, TM_SYNCHRO, r->synchro_ecran, TM_AIDE_SYNCHRO);
	force(MID_MASQUE, TM_MASQUE, r->masque, TM_AIDE_MASQUE);
	force(MID_COURBURE, TM_COURBURE, r->courbure, TM_AIDE_COURBURE);
	if (r->rotation)
		snprintf(t, sizeof(t), T(T_DEGRES), r->rotation);
	else
		snprintf(t, sizeof(t), "%s", T(T_NON));
	choix(MID_ROTATION, TM(TM_ROTATION), t, TM_AIDE_ROTATION)->change = r->rotation != 0;
	choix(MID_COTE_GAUCHE, TM(TM_COTE_GAUCHE), nom_de(PANNEAUX, PANNEAU_NOMBRE, r->panneau_gauche), TM_AIDE_COTES)->change =
		r->panneau_gauche != 0;
	choix(MID_COTE_DROIT, TM(TM_COTE_DROIT), nom_de(PANNEAUX, PANNEAU_NOMBRE, r->panneau_droit), TM_AIDE_COTES)->change =
		r->panneau_droit != 0;
	action(MID_CAPTURE, TM_CAPTURE, TM_AIDE_CAPTURE, -1);
}

static void r_son(const menu_contexte *c)
{
	char t[32];
	menu_element *e = force(MID_VOLUME, TM_VOLUME, c->reglages->volume, TM_AIDE_VOLUME);
	e->change = 0;
	snprintf(e->valeur, sizeof(e->valeur), T(T_POUR_CENT), c->reglages->volume);
	/* les puces du son réglables à part (la musique et les voix de R-Type II), de -24 à 0 dB, ou muettes */
	for (int i = 0; c->machine->puces_son && i < c->machine->n_puces_son && i < FRONTAL_PUCES_SON; i++)
	{
		const int db = c->reglages->volume_puce[i];
		if (db == VOLUME_MUET)
			snprintf(t, sizeof(t), "%s", T(T_MUET));
		else if (db == 0)
			snprintf(t, sizeof(t), "%s", T(T_DB_BORNE));
		else
			snprintf(t, sizeof(t), T(T_DB), db);
		menu_element *p = choix(MID_PUCE_SON + i, T2(c->machine->puces_son[i].texte), t, TM_AIDE_PUCE);
		p->change = db != c->machine->puces_son[i].defaut_db;
	}
}

static void r_temps(const menu_contexte *c)
{
	const frontal_reglages *r = c->reglages;
	char t[64];
	/* « Sans ralentissements » : le processeur de la borne plus rapide, du facteur que donne la fiche ([temps]) */
	if (c->machine->accelerer && c->fiche->temps.facteur > 1)
		oui_non(MID_PROCESSEUR, TM_PROCESSEUR, r->sans_ralentissements, TM_AIDE_PROCESSEUR)->change =
			r->sans_ralentissements;
	snprintf(t, sizeof(t), T(T_VITESSE_VALEUR), r->vitesse);
	choix(MID_VITESSE, TM(TM_VITESSE), t, TM_AIDE_VITESSE)->change = r->vitesse != 100;
}

/* L'aide des interrupteurs courants des cartes Irem, par leur clé dans le fichier de réglages */
static const struct { const char *cle; const char *aide[FRONTAL_LANGUES]; } AIDES_DIP[] = {
	{ "vies", { "Les vaisseaux au départ.", "Ships at the start." } },
	{ "difficulte", { "La difficulté de la borne.", "The machine's difficulty." } },
	{ "bonus", { "Une vie en plus à chaque palier de score.", "An extra life at each score step." } },
	{ "continuer", { "Continuer après la dernière vie, avec un crédit.", "Continue after the last life, with a credit." } },
	{ "sons_demo", { "Le son pendant la démonstration.", "Sound during the attract demo." } },
	{ "mode_pieces", { "Un réglage du prix, ou deux pièces A et B.", "One price setting, or two coins A and B." } },
	{ "pieces", { "Le prix d'une partie.", "The price of a game." } },
	{ "piece_a", { "Le prix sur la fente A.", "The price on slot A." } },
	{ "piece_b", { "Le prix sur la fente B.", "The price on slot B." } },
	{ "ecran_retourne", { "L'image à l'envers, pour un meuble monté ainsi.", "Upside-down picture, for a cabinet built so." } },
	{ "meuble", { "Debout, ou table cocktail à deux joueurs face à face.", "Upright, or cocktail table." } },
	{ "mode_arret", { "Départ 2 arrête la partie, Départ 1 la relance.", "Start 2 stops the game, Start 1 resumes." } },
	{ "invulnerable", { "Le vaisseau ne meurt plus. Records à part.", "The ship never dies. Records kept apart." } },
	{ "mode_test", { "Les écrans de test de la carte, à la mise sous tension.", "The board test screens, at power-on." } },
};

/* Les interrupteurs de la borne : les vies et la difficulté ('courants'), ou tous les autres */
static void r_borne(const menu_contexte *c, int courants)
{
	const frontal_reglages *r = c->reglages;
	for (int d = 0; d < c->machine->n_dips && d < MAX_DIPS; d++)
	{
		const frontal_dip *f = &c->machine->dips[d];
		if (!reglages_dip_actif(r, d) || courants != (!strcmp(f->cle, "vies") || !strcmp(f->cle, "difficulte")))
			continue;
		const int i = r->dip_choix[d] >= 0 && r->dip_choix[d] < f->n_choix ? r->dip_choix[d] : 0;
		menu_element *e = choix(MID_DIP + d, T2(f->texte), T2(f->choix[i].texte),
			f->lu_au_demarrage ? TM_AIDE_DEMARRAGE : f->change_le_jeu ? TM_AIDE_CHANGE_JEU : -1);
		e->change = i != 0;
		/* l'aide propre à l'interrupteur, quand ni la remise à zéro ni la marque des records ne priment */
		if (!f->lu_au_demarrage && !f->change_le_jeu)
			for (size_t k = 0; k < sizeof(AIDES_DIP) / sizeof(AIDES_DIP[0]); k++)
				if (!strcmp(AIDES_DIP[k].cle, f->cle))
					snprintf(e->aide, sizeof(e->aide), "%s", T2(AIDES_DIP[k].aide));
	}
}

/* Options : ce qui se change vraiment, sur une page */
static void options(const menu_contexte *c)
{
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_OPTIONS));
	r_image(c->reglages);
	r_son(c);
	r_temps(c);
	r_borne(c, 1);
	choix(MID_LANGUE, TM(TM_LANGUE), T(T_LANGUE_NOM), TM_AIDE_LANGUE);
	action(MID_PAGE, TM_COMMANDES, TM_AIDE_COMMANDES, MP_COMMANDES);
	action(MID_PAGE, TM_AVANCE, TM_AIDE_AVANCE, MP_AVANCE);
}

/* Avancé : tout le reste, par groupes */
static void avance(const menu_contexte *c)
{
	const frontal_reglages *r = c->reglages;
	const char *const ra[3] = { T(T_NON), "1", "2" };
	char t[64];
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_AVANCE));
	section(TM(TM_IMAGE));
	r_image_avancee(r);
	section(TM(TM_SON));
	oui_non(MID_SONS_MENU, TM_SONS_MENU, r->sons_menu, TM_AIDE_SONS_MENU);
	if (c->n_jeux > 1)
		oui_non(MID_SON_CARROUSEL, TM_SON_CARROUSEL, r->son_carrousel, TM_AIDE_SON_CARROUSEL);
	snprintf(t, sizeof(t), TM(TM_MS), r->latence_son);
	choix(MID_LATENCE, TM(TM_LATENCE), t, TM_AIDE_LATENCE);
	section(TM(TM_TEMPS));
	snprintf(t, sizeof(t), T(T_VITESSE_VALEUR), r->vitesse_acceleree);
	choix(MID_VITESSE_ACCELEREE, TM(TM_ACCELERE), t, TM_AIDE_ACCELERE);
	choix(MID_RUN_AHEAD, TM(TM_RUN_AHEAD), ra[r->run_ahead >= 0 && r->run_ahead < 3 ? r->run_ahead : 0],
		TM_AIDE_RUN_AHEAD)->change = r->run_ahead != 0;
	if (succes_present())
	{
		section(TM(TM_SUCCES));
		oui_non(MID_ANNONCES, TM_ANNONCES, r->succes_annonces, TM_AIDE_ANNONCES);
	}
	section(TM(TM_BORNE));
	r_borne(c, 0);
	action(MID_DIP_ORIGINE, TM_ORIGINE, TM_AIDE_ORIGINE, -1);
}

/* Une ligne d'action et ses liens sur l'appareil montré */
static void lien(const frontal_reglages *r, int a, int appareil)
{
	menu_element *e = ajouter(ME_LIEN, MID_LIEN + a, action_texte_court(a));
	const int famille = entrees_famille(a < 2 * AJ_NOMBRE ? a / AJ_NOMBRE : 0);
	e->cible = a;
	for (int k = 0; k < LIENS && k < 2; k++)
	{
		if (appareil && r->clavier[a][k] > 0)
			lien_clavier_nom(r->clavier[a][k], e->liens[k], sizeof(e->liens[k]));
		else if (!appareil && r->manette[a][k] >= 0)
			lien_manette_nom(r->manette[a][k], famille, e->liens[k], sizeof(e->liens[k]));
	}
	snprintf(e->valeur, sizeof(e->valeur), "%s", e->liens[0][0] ? e->liens[0] : "-");
	/* l'aide : le libellé complet quand le court en dit moins */
	if (strcmp(action_texte(a), e->libelle))
		snprintf(e->aide, sizeof(e->aide), "%s.", action_texte(a));
}

static void commandes(const menu_contexte *c, const menu_navigation *n)
{
	const frontal_reglages *r = c->reglages;
	const char *const qui[3] = { TM(TM_JOUEUR_1), TM(TM_JOUEUR_2), TM(TM_RACCOURCIS) };
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_COMMANDES));
	choix(MID_QUI, TM(TM_QUI), qui[n->qui], TM_AIDE_QUI);
	choix(MID_APPAREIL, TM(TM_APPAREIL), TM(n->appareil ? TM_CLAVIER : TM_MANETTE), TM_AIDE_APPAREIL);
	const int premier = n->qui < 2 ? n->qui * AJ_NOMBRE : ACT_MENU;
	const int dernier = n->qui < 2 ? premier + AJ_NOMBRE : ACT_NOMBRE;
	for (int a = premier; a < dernier; a++)
		if (action_existe(a) && !(n->qui < 2 && a % AJ_NOMBRE == AJ_TIR_AUTO))
			lien(r, a, n->appareil);
	if (n->qui < 2)
	{
		lien(r, premier + AJ_TIR_AUTO, n->appareil);
		char t[64];
		const double f = c->machine->frequence_trames;
		const int periode = r->tir_auto_trames >= 2 ? r->tir_auto_trames : 2;
		const int dixiemes = (int)(f * 10.0 / periode + 0.5);
		snprintf(t, sizeof(t), T(T_CADENCE_VALEUR), dixiemes / 10, textes_langue_courante() ? '.' : ',', dixiemes % 10);
		choix(MID_CADENCE, TM(TM_CADENCE), t, TM_AIDE_CADENCE);
	}
	action(MID_RETABLIR, TM_RETABLIR, TM_AIDE_RETABLIR, -1);
}

/* (bonus) Les modes, le jukebox, les succès et les statistiques */
static void bonus(const menu_contexte *c)
{
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_BONUS));
	if (modes_actif())
		action(MID_MODE_ARRETER, TM_MODE_ARRETER, TM_AIDE_MODE_ARRETER, -1);
	if (modes_disponible(MODE_ARCADE))
	{
		char t[16];
		action(MID_MODE + MODE_ARCADE, TM_MODE_ARCADE, TM_AIDE_MODE_ARCADE, -1);
		snprintf(t, sizeof(t), "%d", modes_credits(modes_credits_index()));
		choix(MID_MODE_CREDITS, TM(TM_CREDITS), t, TM_AIDE_CREDITS);
	}
	if (modes_disponible(MODE_BOSS))
		/* (ses départs se calculent au premier lancement, à côté du jeu : il attend le premier) */
		action(MID_MODE + MODE_BOSS, TM_MODE_BOSS, boss_pret(0) ? TM_AIDE_MODE_BOSS : TM_AIDE_BOSS_PREPARE, -1);
	if (modes_disponible(MODE_DEFI))
		action(MID_PAGE, TM_DEFIS, TM_AIDE_DEFIS, MP_DEFIS);
	if (modes_disponible(MODE_TOUR))
		action(MID_MODE + MODE_TOUR, TM_MODE_TOUR, TM_AIDE_MODE_TOUR, -1);
	modes_bilan b;
	if (modes_bilan_lire(&b) && b.mode != MODE_DEFI)
		action(MID_PAGE, TM_BILAN, TM_AIDE_BILAN, MP_BILAN);
	/* (le jukebox redémarre la borne : pas pendant un mode) */
	if (c->jukebox && c->jukebox->present && c->machine->son_commande && !modes_actif())
		action(MID_JUKEBOX_OUVRIR, TM_JUKEBOX, TM_AIDE_JUKEBOX, -1);
	if (galerie_nombre())
		action(MID_PAGE, TM_GALERIE, TM_AIDE_GALERIE, MP_GALERIE);
	if (succes_present())
	{
		action(MID_PAGE, TM_SUCCES, TM_AIDE_SUCCES, MP_SUCCES);
		action(MID_PAGE, TM_STATISTIQUES, TM_AIDE_STATISTIQUES, MP_STATISTIQUES);
	}
}

/* La galerie : les ennemis du niveau montré, ses boss d'abord ; un nom ne se lit qu'une fois l'ennemi rencontré */
static void page_galerie(const menu_navigation *n)
{
	const int langue = textes_langue_courante() ? 1 : 0;
	char t[64];
	int vus, vaincus;
	galerie_total(&vus, &vaincus);
	snprintf(vue->titre, sizeof(vue->titre), "%s %d %%", TM(TM_GALERIE), 50 * (vus + vaincus) / galerie_nombre());
	vue->n_niveaux = galerie_niveaux();
	vue->niveau = (n->onglet < vue->n_niveaux ? n->onglet : 0) + 1;
	snprintf(t, sizeof(t), TM(TM_NIVEAU_N), vue->niveau);
	section(t);
	snprintf(vue->e[0].valeur, sizeof(vue->e[0].valeur), "%d %%", galerie_avancement(vue->niveau));
	for (int boss = 1; boss >= 0; boss--)
		for (int i = 0; i < galerie_nombre(); i++)
		{
			const galerie_entree *e = galerie_lire(i);
			if (e->boss != boss || !(e->niveaux >> vue->niveau & 1u))
				continue;
			menu_element *m = ajouter(ME_ACTION, MID_GALERIE + i, e->vus ? e->nom[langue] : "???");
			snprintf(m->valeur, sizeof(m->valeur), "%s", e->vaincus ? TM(TM_VAINCU) : e->vus ? TM(TM_VU) : "");
			m->change = e->vaincus > 0;
		}
	/* (l'élément choisi est corrigé plus loin : le premier choisissable est le deuxième) */
	const int k = n->choisi > 0 && n->choisi < vue->n ? n->choisi : 1;
	vue->ennemi = k < vue->n ? vue->e[k].id - MID_GALERIE : 0;
	const galerie_entree *e = galerie_lire(vue->ennemi);
	vue->scene = n->scene && e->vus && e->pret;
	static char tranches[24];
	char a[12], b[12];
	const int famille = entrees_famille(0);
	lien_manette_nom(SDL_CONTROLLER_BUTTON_LEFTSHOULDER, famille, a, sizeof(a));
	lien_manette_nom(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, famille, b, sizeof(b));
	snprintf(tranches, sizeof(tranches), "%s %s", a, b);
	vue->boutons_lecteur[vue->n_boutons_lecteur++] = (menu_bouton){ tranches, TM(TM_B_NIVEAU) };
	if (e->vus)
		vue->boutons_lecteur[vue->n_boutons_lecteur++] = (menu_bouton){ "X", TM(TM_B_PARTIR) };
	if (e->vus && e->pret)
		bouton("A", vue->scene ? TM_B_FICHE : TM_B_SCENE);
	bouton("B", TM_B_RETOUR);
}

static const int MEDAILLES[4] = { 0, TM_BRONZE, TM_ARGENT, TM_OR };

/* Les défis : la liste, et la médaille de chacun au niveau montré */
static void page_defis(const menu_navigation *n)
{
	const int langue = textes_langue_courante() ? 1 : 0;
	int gagnees, toutes;
	defis_total(&gagnees, &toutes);
	snprintf(vue->titre, sizeof(vue->titre), "%s %d/%d", TM(TM_DEFIS), gagnees, toutes);
	vue->n_niveaux = boss_nombre() < MENU_NIVEAUX ? boss_nombre() : MENU_NIVEAUX;
	const int niveau = (n->onglet < vue->n_niveaux ? n->onglet : 0) + 1;
	for (int i = 0; i < defis_nombre(); i++)
	{
		const defi *d = defis_lire(i);
		const int la = !d->niveaux || d->niveaux >> niveau & 1u, m = d->gagnee[d->niveaux ? niveau : 0];
		menu_element *e = ajouter(ME_ACTION, MID_DEFI + i, d->nom[langue]);
		snprintf(e->valeur, sizeof(e->valeur), "%s", !la ? "-" : m ? TM(MEDAILLES[m]) : "");
		e->change = m == DEFI_OR;
		/* (la règle est dans la fiche, à droite) */
		if (!la)
			snprintf(e->aide, sizeof(e->aide), "%s", TM(TM_AIDE_DEFI_PAS_LA));
	}
	vue->ennemi = n->choisi >= 0 && n->choisi < vue->n ? n->choisi : 0;
	vue->niveau = defis_lire(vue->ennemi)->niveaux ? niveau : 0;
	static char tranches[24];
	char a[12], b[12];
	const int famille = entrees_famille(0);
	lien_manette_nom(SDL_CONTROLLER_BUTTON_LEFTSHOULDER, famille, a, sizeof(a));
	lien_manette_nom(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, famille, b, sizeof(b));
	snprintf(tranches, sizeof(tranches), "%s %s", a, b);
	if (vue->niveau)
		vue->boutons_lecteur[vue->n_boutons_lecteur++] = (menu_bouton){ tranches, TM(TM_B_NIVEAU) };
	bouton("A", TM_B_JOUER);
	bouton("B", TM_B_RETOUR);
}

/* Un défi vient de finir : sa médaille, ou ce qui a manqué */
static void page_defi_fin(void)
{
	static const int CAUSES[] = { TM_DEFI_FAIT, TM_DEFI_REGLE, TM_DEFI_VAISSEAUX, TM_DEFI_AIDE, TM_DEFI_ARRETE, TM_DEFI_INSUFFISANT };
	const defi_bilan *b = defis_bilan();
	const defi *d = b ? defis_lire(b->defi) : NULL;
	if (!d)
		return;
	if (b->medaille)
		snprintf(vue->titre, sizeof(vue->titre), TM(TM_MEDAILLE), TM(MEDAILLES[b->medaille]));
	else
		snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_DEFI_MANQUE));
	action(MID_DEFI_REFAIRE, TM_DEFI_REFAIRE, -1, -1);
	action(MID_DEFI_AUTRE, TM_DEFI_AUTRE, -1, -1);
	action(MID_REPRENDRE, TM_DEFI_CONTINUER, -1, -1);
	const int un_seul = b->cause == DEFI_VAISSEAUX && d->medaille >= DEFI_PAR_NIVEAU;
	for (int i = 0; i < vue->n; i++)
		snprintf(vue->e[i].aide, sizeof(vue->e[i].aide), "%s", TM(un_seul ? TM_DEFI_UN_VAISSEAU : CAUSES[b->cause]));
	vue->n_niveaux = boss_nombre() < MENU_NIVEAUX ? boss_nombre() : MENU_NIVEAUX;
	vue->niveau = b->niveau;
	vue->ennemi = b->defi;
}

/* Avant un boss du boss rush : se battre, ou changer d'équipement */
static void page_boss(void)
{
	char t[MENU_VALEUR];
	const int boss = modes_boss(), reserve = modes_reserve();
	snprintf(vue->titre, sizeof(vue->titre), "%s", boss_nom(boss, textes_langue_courante()));
	menu_element *e = action(MID_REPRENDRE, TM_COMBATTRE, -1, -1);
	snprintf(e->aide, sizeof(e->aide), TM(TM_AIDE_COMBATTRE), reserve);
	for (int k = 0, i, valeur, conseil; (i = boss_choix(boss, k, &valeur, &conseil)) >= 0; k++)
	{
		if (valeur < 0)
			snprintf(t, sizeof(t), "%s", TM(TM_SANS));
		else
			recettes_nom_valeur(i, valeur, t, sizeof(t));
		e = choix(MID_BOSS_CHOIX + k, recettes_choix(i)->texte[textes_langue_courante()], t, -1);
		e->change = valeur != conseil;
		if (conseil < 0)
			snprintf(t, sizeof(t), "%s", TM(TM_SANS));
		else
			recettes_nom_valeur(i, conseil, t, sizeof(t));
		snprintf(e->aide, sizeof(e->aide), TM(TM_CONSEIL), t);
	}
	action(MID_MODE_ARRETER, TM_MODE_ARRETER, TM_AIDE_MODE_ARRETER, -1);
}

static void page_succes(void)
{
	char t[64];
	int obtenus = 0;
	for (int i = 0; i < succes_nombre(); i++)
		obtenus += succes_debloque(i) ? 1 : 0;
	snprintf(vue->titre, sizeof(vue->titre), "%s %d/%d", TM(TM_SUCCES), obtenus, succes_nombre());
	for (int i = 0; i < succes_nombre() && i < 100; i++)
	{
		const int ok = succes_debloque(i);
		snprintf(t, sizeof(t), "%s", ok ? TM(TM_OBTENU) : "");
		menu_element *e = choix(MID_SUCCES + i, ok ? succes_nom(i, textes_langue_courante()) : TM(TM_CACHE), t,
			ok ? TM_AIDE_OBTENU : TM_AIDE_CACHE);
		e->change = ok;
	}
	bouton("B", TM_B_RETOUR);
}

static void page_statistiques(void)
{
	char t[32];
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_STATISTIQUES));
	for (int i = 0; i < statistique_nombre() && i < 100; i++)
	{
		snprintf(t, sizeof(t), "%lld", (long long)statistique_valeur(i));
		choix(MID_STAT + i, statistique_nom(i, textes_langue_courante()), t, TM_AIDE_STATISTIQUES);
	}
	bouton("B", TM_B_RETOUR);
}

/* (bonus) Le jukebox : un onglet par genre de [son], ses entrées ; la borne joue pendant que la page est ouverte */
static void page_jukebox(const menu_contexte *c, const menu_navigation *n)
{
	const int langue = textes_langue_courante();
	const jukebox_liste *j = c->jukebox;
	int genres[JUKEBOX_GENRES];
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_JUKEBOX));
	if (!j)
		return;
	for (int g = 0; g < JUKEBOX_GENRES; g++)
		for (int i = 0; i < j->n; i++)
			if (j->entrees[i].genre == g)
			{
				genres[vue->n_onglets] = g;
				vue->onglets[vue->n_onglets++] = jukebox_nom_genre(g, langue);
				break;
			}
	vue->onglet = n->onglet < vue->n_onglets ? n->onglet : 0;
	for (int i = 0; i < j->n && vue->n < MENU_ELEMENTS; i++)
	{
		const jukebox_entree *e = &j->entrees[i];
		const char *nom = e->nom[langue ? 1 : 0][0] ? e->nom[langue ? 1 : 0] : e->nom[0];
		if (i == c->jukebox_joue)
		{
			snprintf(vue->joue, sizeof(vue->joue), "%s", nom);
			vue->joue_genre = jukebox_nom_genre(e->genre, langue);
		}
		if (e->genre != genres[vue->onglet])
			continue;
		menu_element *m = ajouter(ME_ACTION, MID_JUKEBOX + i, nom);
		const int s = (int)(e->entree + e->boucle + 0.5f);
		if (s)
			snprintf(m->valeur, sizeof(m->valeur), "%d:%02d", s / 60, s % 60);
		snprintf(m->aide, sizeof(m->aide), "%s", TM(e->genre <= JUKEBOX_AIR ? TM_AIDE_JOUER : TM_AIDE_BRUITAGE));
		m->change = i == c->jukebox_joue;
	}
	if (!vue->joue_genre)
		vue->joue_genre = "";
	vue->lecteur = c->lecteur;
	/* (les noms des tranches et des gâchettes : ceux de la manette branchée) */
	static char tranches[24], gachettes[24];
	char a[12], b[12];
	const int famille = entrees_famille(0);
	lien_manette_nom(SDL_CONTROLLER_BUTTON_LEFTSHOULDER, famille, a, sizeof(a));
	lien_manette_nom(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, famille, b, sizeof(b));
	snprintf(tranches, sizeof(tranches), "%s %s", a, b);
	lien_manette_nom(LIEN_AXE(SDL_CONTROLLER_AXIS_TRIGGERLEFT, 1), famille, a, sizeof(a));
	lien_manette_nom(LIEN_AXE(SDL_CONTROLLER_AXIS_TRIGGERRIGHT, 1), famille, b, sizeof(b));
	snprintf(gachettes, sizeof(gachettes), "%s %s", a, b);
	vue->boutons_lecteur[vue->n_boutons_lecteur++] = (menu_bouton){ "\xe2\x80\xb9\xe2\x80\xba", "5 s" };
	vue->boutons_lecteur[vue->n_boutons_lecteur++] = (menu_bouton){ gachettes, TM(TM_B_PISTE) };
	vue->boutons_lecteur[vue->n_boutons_lecteur++] = (menu_bouton){ tranches, TM(TM_B_ONGLET) };
}

/* (bonus) Le bilan du dernier mode : rien que des chiffres lus dans la partie, aucun temps */
static void page_bilan(void)
{
	char t[MENU_VALEUR];
	modes_bilan b;
	const int langue = textes_langue_courante();
	if (!modes_bilan_lire(&b))
	{
		snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_BILAN));
		return;
	}
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(TM_BILAN));
	action(MID_REPRENDRE, TM_REPRENDRE, TM_AIDE_REPRENDRE, -1);
	int i = 0;
	choix(MID_BILAN + i++, TM(TM_MODE), modes_nom(b.mode, langue), TM_AIDE_BILAN);
	if (b.score >= 0)
	{
		snprintf(t, sizeof(t), "%lld", (long long)b.score);
		choix(MID_BILAN + i++, TM(TM_SCORE), t, TM_AIDE_BILAN);
	}
	if (b.mode == MODE_BOSS)
	{
		snprintf(t, sizeof(t), "%d/%d", b.boss_battus, b.n_boss);
		choix(MID_BILAN + i++, TM(TM_BOSS_BATTUS), t, b.fini ? TM_TOUS_BATTUS : TM_AIDE_BILAN);
	}
	else if (b.lieu[0])
		choix(MID_BILAN + i++, TM(TM_PLUS_LOIN), b.lieu, TM_AIDE_BILAN);
	snprintf(t, sizeof(t), "%d", b.vies_perdues);
	choix(MID_BILAN + i++, TM(TM_VIES_PERDUES), t, TM_AIDE_BILAN);
	snprintf(t, sizeof(t), "%d", b.continues);
	choix(MID_BILAN + i++, TM(TM_CONTINUES), t, TM_AIDE_BILAN);
}

static void question(int titre, int oui, int emplacement)
{
	snprintf(vue->titre, sizeof(vue->titre), "%s", TM(titre));
	action(MID_NON, TM_NON, -1, -1);
	action(MID_OUI, oui, -1, -1);
	if (emplacement >= 0)
	{
		vue->image = MI_SAUVEGARDE;
		vue->image_n = emplacement;
	}
}

int menu_pages_choisissable(const menu_element *e)
{
	return e->genre == ME_ACTION || e->genre == ME_CHOIX || e->genre == ME_LIEN || e->genre == ME_EMPLACEMENT;
}

void menu_pages_construire(menu_vue *v, const menu_navigation *n, const menu_contexte *c)
{
	memset(v, 0, sizeof(*v));
	vue = v;
	groupe_courant = -1;
	v->page = n->page;
	v->choisi = n->choisi;
	v->haut = n->haut;
	v->score = -1;
	v->capture = -1;
	switch (n->page)
	{
	case MP_ACCUEIL: accueil(c); break;
	case MP_SAUVEGARDES: sauvegardes(); break;
	case MP_ENTRAINEMENT: entrainement(c); break;
	case MP_OPTIONS: options(c); break;
	case MP_AVANCE: avance(c); break;
	case MP_COMMANDES: commandes(c, n); break;
	case MP_QUITTER: quitter(c); break;
	case MP_BONUS: bonus(c); break;
	case MP_SUCCES: page_succes(); break;
	case MP_STATISTIQUES: page_statistiques(); break;
	case MP_BILAN: page_bilan(); break;
	case MP_JUKEBOX: page_jukebox(c, n); break;
	case MP_GALERIE: page_galerie(n); break;
	case MP_DEFIS: page_defis(n); break;
	case MP_DEFI_FIN: page_defi_fin(); break;
	case MP_BOSS: page_boss(); break;
	case MP_COLLECTION: page_collection(c); break;
	case MP_LANCER_MODE: question(TM_Q_MODE, TM_OUI_MODE, -1); break;
	case MP_PARTIR: question(TM_Q_PARTIR, TM_OUI_MODE, -1); break;
	case MP_RECOMMENCER: question(TM_Q_RECOMMENCER, TM_OUI_RECOMMENCER, -1); break;
	case MP_REMPLACER: question(TM_Q_REMPLACER, TM_OUI_REMPLACER, n->emplacement); break;
	case MP_EFFACER: question(TM_Q_EFFACER, TM_OUI_EFFACER, n->emplacement); break;
	case MP_CONTINUER:
		snprintf(v->titre, sizeof(v->titre), "%s", TM(TM_Q_CONTINUER));
		action(MID_CONTINUER, TM_CONTINUER, TM_AIDE_CONTINUER, -1);
		action(MID_NOUVELLE, TM_NOUVELLE, TM_AIDE_NOUVELLE, -1);
		v->image = MI_SAUVEGARDE;
		v->image_n = SAUVEGARDE_CONTINUER;
		if (sauvegardes_entete(SAUVEGARDE_CONTINUER))
			snprintf(v->lieu, sizeof(v->lieu), "%s", sauvegardes_entete(SAUVEGARDE_CONTINUER)->lieu);
		break;
	default:
		break;
	}
	/* l'élément choisi, l'aide et les boutons */
	if (v->choisi >= v->n)
		v->choisi = v->n - 1;
	if (v->choisi < 0 || (v->choisi < v->n && !menu_pages_choisissable(&v->e[v->choisi])))
		for (int i = 0; i < v->n; i++)
			if (menu_pages_choisissable(&v->e[i]))
			{
				v->choisi = i;
				break;
			}
	if (v->choisi >= 0 && v->choisi < v->n)
	{
		const menu_element *e = &v->e[v->choisi];
		snprintf(v->aide, sizeof(v->aide), "%s", e->aide);
		if (e->image != MI_AUCUNE)
		{
			v->image = e->image;
			v->image_n = e->image_n;
		}
	}
	if (n->capture >= 0)
	{
		v->capture = n->choisi;
		v->capture_secondes = n->capture_secondes;
		snprintf(v->aide, sizeof(v->aide), TM(TM_AIDE_APPUYER), n->capture_secondes);
	}
	if (!v->n_boutons)
	{
		const menu_element *e = v->choisi >= 0 && v->choisi < v->n ? &v->e[v->choisi] : NULL;
		if (e && e->genre == ME_EMPLACEMENT && !e->vide)
		{
			bouton("A", TM_B_CHARGER);
			bouton("X", TM_B_SAUVER);
			bouton("Y", TM_B_EFFACER);
		}
		else if (e && e->genre == ME_EMPLACEMENT)
			bouton("A", TM_B_SAUVER);
		else if (e && e->genre == ME_LIEN)
		{
			bouton("A", TM_B_CHANGER);
			bouton("Y", TM_B_EFFACER);
		}
		else if (e && e->genre == ME_CHOIX)
			bouton("\xe2\x80\xb9\xe2\x80\xba", TM_B_CHANGER);
		else
			bouton("A", v->page != MP_JUKEBOX ? TM_B_CHOISIR : v->lecteur && !v->lecteur->pause && v->lecteur->piste == e->id - MID_JUKEBOX
				? TM_B_PAUSE : TM_B_ECOUTER);
		bouton("B", TM_B_RETOUR);
	}
}
