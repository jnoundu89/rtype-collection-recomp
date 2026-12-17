/*
 * frontal : les réglages du joueur (voir reglages.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#define _POSIX_C_SOURCE 200809L       /* mkdir() */

#include "frontal/reglages.h"

#include "frontal/couleurs.h"
#include "frontal/panneaux.h"
#include "frontal/textes.h"

#include <SDL.h>

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif

static frontal_contexte_reglages jeu;

void reglages_brancher(const frontal_contexte_reglages *c)
{
	jeu = *c;
}

/* ---- les actions ---- */

int action_existe(int action)
{
	if (action < 0 || action >= ACT_NOMBRE)
		return 0;
	if (action == ACT_VITESSE_VAISSEAU)
		return jeu.fiche && jeu.fiche->equiper.vitesse.n > 0;
	if (action < 2 * AJ_NOMBRE)
	{
		const int a = action % AJ_NOMBRE;
		if (a >= AJ_BOUTON1 && a <= AJ_BOUTON4)
			return jeu.fiche && a - AJ_BOUTON1 < jeu.fiche->n_boutons;
	}
	return 1;
}

static const char *const CLES_JOUEUR[AJ_NOMBRE] = {
	"haut", "bas", "gauche", "droite", "bouton1", "bouton2", "bouton3", "bouton4", "tir_auto", "piece", "depart",
};
static const char *const CLES_FRONTAL[ACT_NOMBRE - ACT_MENU] = {
	"menu", "pause", "rembobiner", "marquer", "revenir", "plein_ecran", "debug", "reinitialiser", "echelle",
	"service", "accelerer", "image_suivante", "vitesse_plus", "vitesse_moins", "sauver_rapide", "charger_rapide",
	"equiper", "capture", "vitesse_vaisseau",
};

static const char *action_cle(int action, char *tampon, size_t taille)
{
	if (action < 2 * AJ_NOMBRE)
	{
		const int a = action % AJ_NOMBRE, joueur = action / AJ_NOMBRE + 1;
		const char *base = CLES_JOUEUR[a];
		if (a >= AJ_BOUTON1 && a <= AJ_BOUTON4 && jeu.fiche && a - AJ_BOUTON1 < jeu.fiche->n_boutons)
			base = jeu.fiche->boutons[a - AJ_BOUTON1].cle;
		snprintf(tampon, taille, "%s%d", base, joueur);
	}
	else
		snprintf(tampon, taille, "%s", CLES_FRONTAL[action - ACT_MENU]);
	return tampon;
}

const char *action_texte(int action)
{
	static const int TEXTES_JOUEUR[AJ_NOMBRE] = {
		T_ACT_HAUT, T_ACT_BAS, T_ACT_GAUCHE, T_ACT_DROITE, 0, 0, 0, 0, T_ACT_TIR_AUTO, T_ACT_PIECE, T_ACT_DEPART,
	};
	static const int TEXTES_FRONTAL[ACT_NOMBRE - ACT_MENU] = {
		T_ACT_MENU, T_ACT_PAUSE, T_ACT_REMBOBINER, T_ACT_MARQUER, T_ACT_REVENIR, T_ACT_PLEIN_ECRAN, T_ACT_DEBUG,
		T_ACT_REINITIALISER, T_ACT_ECHELLE, T_ACT_SERVICE, T_ACT_ACCELERER, T_ACT_IMAGE_SUIVANTE, T_ACT_PLUS_VITE,
		T_ACT_MOINS_VITE, T_ACT_SAUVER_RAPIDE, T_ACT_CHARGER_RAPIDE, T_ACT_EQUIPER, T_ACT_CAPTURE,
		T_ACT_VITESSE_VAISSEAU,
	};
	if (action < 2 * AJ_NOMBRE)
	{
		const int a = action % AJ_NOMBRE;
		if (a >= AJ_BOUTON1 && a <= AJ_BOUTON4)
		{
			const int b = a - AJ_BOUTON1;
			if (jeu.fiche && b < jeu.fiche->n_boutons)
				return jeu.fiche->boutons[b].texte[textes_langue_courante()];
			return "?";
		}
		return T(TEXTES_JOUEUR[a]);
	}
	return T(TEXTES_FRONTAL[action - ACT_MENU]);
}

const char *action_texte_court(int action)
{
	static char court[64];
	static const int COURTS[ACT_NOMBRE - ACT_MENU] = {
		T_ACT_MENU, T_ACT_PAUSE, T_ACT_REMBOBINER_COURT, T_ACT_MARQUER_COURT, T_ACT_REVENIR_COURT, T_ACT_PLEIN_ECRAN,
		T_ACT_DEBUG_COURT, T_ACT_REINITIALISER, T_ACT_ECHELLE_COURT, T_ACT_SERVICE_COURT, T_ACT_ACCELERER_COURT,
		T_ACT_IMAGE_SUIVANTE_COURT, T_ACT_PLUS_VITE_COURT, T_ACT_MOINS_VITE_COURT, T_ACT_SAUVER_RAPIDE_COURT,
		T_ACT_CHARGER_RAPIDE_COURT, T_ACT_EQUIPER_COURT, T_ACT_CAPTURE_COURT, T_ACT_VITESSE_VAISSEAU_COURT,
	};
	if (action >= ACT_MENU)
		return T(COURTS[action - ACT_MENU]);
	if (action % AJ_NOMBRE == AJ_TIR_AUTO)
		return T(T_ACT_TIR_AUTO_COURT);
	/* « Tir (maintenu : tir chargé) » : « Tir » */
	snprintf(court, sizeof(court), "%s", action_texte(action));
	char *parenthese = strstr(court, " (");
	if (parenthese)
		*parenthese = 0;
	return court;
}

/* ---- noms des liens ---- */

/* Les touches qui n'ont pas de signe : leur nom dans la langue du menu, le même dans les deux styles (SDL les nomme en
 * anglais, et pas toujours clairement : « Up », « Return ») ; 13 signes au plus, pour tenir dans le style borne */
static const char *nom_touche(int32_t s)
{
	static const struct { int32_t s; const char *nom[2]; } NOMS[] = {
		{ SDL_SCANCODE_UP, { "Flèche haut", "Up arrow" } },
		{ SDL_SCANCODE_DOWN, { "Flèche bas", "Down arrow" } },
		{ SDL_SCANCODE_LEFT, { "Flèche gauche", "Left arrow" } },
		{ SDL_SCANCODE_RIGHT, { "Flèche droite", "Right arrow" } },
		{ SDL_SCANCODE_RETURN, { "Entrée", "Enter" } },
		{ SDL_SCANCODE_KP_ENTER, { "Entrée pavé", "Keypad Enter" } },
		{ SDL_SCANCODE_SPACE, { "Espace", "Space" } },
		{ SDL_SCANCODE_ESCAPE, { "Échap", "Esc" } },
		{ SDL_SCANCODE_TAB, { "Tab", "Tab" } },
		{ SDL_SCANCODE_BACKSPACE, { "Ret. arrière", "Backspace" } },
		{ SDL_SCANCODE_DELETE, { "Suppr", "Delete" } },
		{ SDL_SCANCODE_INSERT, { "Inser", "Insert" } },
		{ SDL_SCANCODE_HOME, { "Début", "Home" } },
		{ SDL_SCANCODE_END, { "Fin", "End" } },
		{ SDL_SCANCODE_PAGEUP, { "Page préc.", "Page Up" } },
		{ SDL_SCANCODE_PAGEDOWN, { "Page suiv.", "Page Down" } },
		{ SDL_SCANCODE_LCTRL, { "Ctrl gauche", "Left Ctrl" } },
		{ SDL_SCANCODE_RCTRL, { "Ctrl droit", "Right Ctrl" } },
		{ SDL_SCANCODE_LSHIFT, { "Maj gauche", "Left Shift" } },
		{ SDL_SCANCODE_RSHIFT, { "Maj droite", "Right Shift" } },
		{ SDL_SCANCODE_LALT, { "Alt", "Left Alt" } },
		{ SDL_SCANCODE_RALT, { "Alt Gr", "Right Alt" } },
		{ SDL_SCANCODE_LGUI, { "Méta", "Left Meta" } },
		{ SDL_SCANCODE_RGUI, { "Méta droite", "Right Meta" } },
		{ SDL_SCANCODE_CAPSLOCK, { "Verr. maj", "Caps Lock" } },
		{ SDL_SCANCODE_PAUSE, { "Pause", "Pause" } },
		{ SDL_SCANCODE_KP_0, { "Pavé 0", "Keypad 0" } },
		{ SDL_SCANCODE_KP_1, { "Pavé 1", "Keypad 1" } },
		{ SDL_SCANCODE_KP_2, { "Pavé 2", "Keypad 2" } },
		{ SDL_SCANCODE_KP_3, { "Pavé 3", "Keypad 3" } },
		{ SDL_SCANCODE_KP_4, { "Pavé 4", "Keypad 4" } },
		{ SDL_SCANCODE_KP_5, { "Pavé 5", "Keypad 5" } },
		{ SDL_SCANCODE_KP_6, { "Pavé 6", "Keypad 6" } },
		{ SDL_SCANCODE_KP_7, { "Pavé 7", "Keypad 7" } },
		{ SDL_SCANCODE_KP_8, { "Pavé 8", "Keypad 8" } },
		{ SDL_SCANCODE_KP_9, { "Pavé 9", "Keypad 9" } },
		{ SDL_SCANCODE_KP_PERIOD, { "Pavé .", "Keypad ." } },
		{ SDL_SCANCODE_KP_PLUS, { "Pavé +", "Keypad +" } },
		{ SDL_SCANCODE_KP_MINUS, { "Pavé -", "Keypad -" } },
		{ SDL_SCANCODE_KP_MULTIPLY, { "Pavé *", "Keypad *" } },
		{ SDL_SCANCODE_KP_DIVIDE, { "Pavé /", "Keypad /" } },
	};
	for (size_t i = 0; i < sizeof(NOMS) / sizeof(NOMS[0]); i++)
		if (NOMS[i].s == s)
			return NOMS[i].nom[textes_langue_courante()];
	return NULL;
}

void lien_clavier_nom(int32_t scancode, char *texte, size_t taille)
{
	if (scancode <= 0)
	{
		snprintf(texte, taille, "-");
		return;
	}
	if (nom_touche(scancode))
	{
		snprintf(texte, taille, "%s", nom_touche(scancode));
		return;
	}
	/* le nom de la touche dans la disposition du clavier ; à défaut, celui de la position */
	const SDL_Keycode k = SDL_GetKeyFromScancode((SDL_Scancode)scancode);
	const char *nom = k != SDLK_UNKNOWN ? SDL_GetKeyName(k) : "";
	if (!nom || !*nom)
		nom = SDL_GetScancodeName((SDL_Scancode)scancode);
	snprintf(texte, taille, "%s", nom && *nom ? nom : "?");
}

/* Les noms des boutons et des axes : A, B, X, Y à leur place sur une manette Xbox (comme SDL), les boutons de tranche
 * et les gâchettes selon la famille de la manette, la croix et les leviers dans la langue du menu ; les palettes
 * arrière portent les noms du Steam Deck */
static const char *nom_bouton(int b, int famille)
{
	static const char *const NOMS[] = {
		"A", "B", "X", "Y", "Back", "Guide", "Start", "L3", "R3", "LB", "RB",
	};
	if (famille != FAMILLE_XBOX && b == SDL_CONTROLLER_BUTTON_LEFTSHOULDER)
		return "L1";
	if (famille != FAMILLE_XBOX && b == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)
		return "R1";
	static const char *const CROIX[2][4] = {
		{ "Croix haut", "Croix bas", "Croix gauche", "Croix droite" },
		{ "D-pad up", "D-pad down", "D-pad left", "D-pad right" },
	};
	static const char *const PALETTES[4] = { "R4", "L4", "R5", "L5" };
	if (b >= 0 && b < (int)(sizeof(NOMS) / sizeof(NOMS[0])))
		return NOMS[b];
	if (b >= SDL_CONTROLLER_BUTTON_DPAD_UP && b <= SDL_CONTROLLER_BUTTON_DPAD_RIGHT)
		return CROIX[textes_langue_courante()][b - SDL_CONTROLLER_BUTTON_DPAD_UP];
	if (b == SDL_CONTROLLER_BUTTON_MISC1)
		return "Share";
	if (b >= SDL_CONTROLLER_BUTTON_PADDLE1 && b <= SDL_CONTROLLER_BUTTON_PADDLE4)
		return PALETTES[b - SDL_CONTROLLER_BUTTON_PADDLE1];
	if (b == SDL_CONTROLLER_BUTTON_TOUCHPAD)
		return textes_langue_courante() ? "Touchpad" : "Pavé tactile";
	return "?";
}

void lien_manette_nom(int32_t lien, int famille, char *texte, size_t taille)
{
	if (lien < 0)
		snprintf(texte, taille, "-");
	else if (lien >= 1000)
		snprintf(texte, taille, "%s+%s", nom_bouton((lien - 1000) / 32, famille),
			nom_bouton((lien - 1000) % 32, famille));
	else if (lien >= 100)
	{
		const int axe = (lien - 100) / 2, positif = (lien - 100) % 2;
		/* le levier gauche est « le levier », comme celui de la borne ; le droit est « Lev. D » */
		static const char *const AXES[2][4][2] = {
			{ { "Levier gauche", "Levier droite" }, { "Levier haut", "Levier bas" },
				{ "Lev. D gauche", "Lev. D droite" }, { "Lev. D haut", "Lev. D bas" } },
			{ { "L stick left", "L stick right" }, { "L stick up", "L stick down" },
				{ "R stick left", "R stick right" }, { "R stick up", "R stick down" } },
		};
		if (axe < 4)
			snprintf(texte, taille, "%s", AXES[textes_langue_courante()][axe][positif]);
		else if (famille == FAMILLE_XBOX)
			snprintf(texte, taille, "%s", axe == SDL_CONTROLLER_AXIS_TRIGGERLEFT ? "LT" : "RT");
		else
			snprintf(texte, taille, "%s", axe == SDL_CONTROLLER_AXIS_TRIGGERLEFT ? "L2" : "R2");
	}
	else
		snprintf(texte, taille, "%s", nom_bouton(lien, famille));
}

/* ---- valeurs par défaut ---- */

static void lier(int32_t *l, int32_t a, int32_t b)
{
	l[0] = a;
	l[1] = b;
}

void reglages_liens_defaut(frontal_reglages *r)
{
	const int boutons = jeu.fiche ? jeu.fiche->n_boutons : 2;
	for (int a = 0; a < ACT_NOMBRE; a++)
	{
		lier(r->clavier[a], 0, 0);
		lier(r->manette[a], -1, -1);
	}
	/* joueur 1 au clavier : flèches ou ZQSD (WASD en QWERTY) ; boutons sous la main gauche (X C V B) ou la droite
	 * (J K L M, ; en QWERTY) */
	lier(r->clavier[AJ_HAUT], SDL_SCANCODE_UP, SDL_SCANCODE_W);
	lier(r->clavier[AJ_BAS], SDL_SCANCODE_DOWN, SDL_SCANCODE_S);
	lier(r->clavier[AJ_GAUCHE], SDL_SCANCODE_LEFT, SDL_SCANCODE_A);
	lier(r->clavier[AJ_DROITE], SDL_SCANCODE_RIGHT, SDL_SCANCODE_D);
	lier(r->clavier[AJ_BOUTON1], SDL_SCANCODE_X, SDL_SCANCODE_J);
	lier(r->clavier[AJ_BOUTON2], SDL_SCANCODE_C, SDL_SCANCODE_K);
	lier(r->clavier[AJ_BOUTON3], SDL_SCANCODE_V, SDL_SCANCODE_L);
	lier(r->clavier[AJ_BOUTON4], SDL_SCANCODE_B, SDL_SCANCODE_SEMICOLON);
	/* le tir automatique : la touche libre après les boutons du jeu, sous chaque main (V ou L pour deux boutons) */
	if (boutons <= 2)
		lier(r->clavier[AJ_TIR_AUTO], SDL_SCANCODE_V, SDL_SCANCODE_L);
	else if (boutons == 3)
		lier(r->clavier[AJ_TIR_AUTO], SDL_SCANCODE_B, SDL_SCANCODE_SEMICOLON);
	lier(r->clavier[AJ_PIECE], SDL_SCANCODE_5, 0);
	lier(r->clavier[AJ_DEPART], SDL_SCANCODE_1, SDL_SCANCODE_RETURN);
	/* joueur 2 au pavé numérique */
	lier(r->clavier[AJ_NOMBRE + AJ_HAUT], SDL_SCANCODE_KP_8, 0);
	lier(r->clavier[AJ_NOMBRE + AJ_BAS], SDL_SCANCODE_KP_2, SDL_SCANCODE_KP_5);
	lier(r->clavier[AJ_NOMBRE + AJ_GAUCHE], SDL_SCANCODE_KP_4, 0);
	lier(r->clavier[AJ_NOMBRE + AJ_DROITE], SDL_SCANCODE_KP_6, 0);
	lier(r->clavier[AJ_NOMBRE + AJ_BOUTON1], SDL_SCANCODE_KP_0, 0);
	lier(r->clavier[AJ_NOMBRE + AJ_BOUTON2], SDL_SCANCODE_KP_PERIOD, 0);
	lier(r->clavier[AJ_NOMBRE + AJ_BOUTON3], SDL_SCANCODE_KP_ENTER, 0);
	lier(r->clavier[AJ_NOMBRE + AJ_BOUTON4], SDL_SCANCODE_KP_PLUS, 0);
	lier(r->clavier[AJ_NOMBRE + AJ_PIECE], SDL_SCANCODE_6, 0);
	lier(r->clavier[AJ_NOMBRE + AJ_DEPART], SDL_SCANCODE_2, 0);
	/* le frontal */
	lier(r->clavier[ACT_MENU], SDL_SCANCODE_ESCAPE, SDL_SCANCODE_TAB);
	lier(r->clavier[ACT_PAUSE], SDL_SCANCODE_P, SDL_SCANCODE_PAUSE);
	lier(r->clavier[ACT_REMBOBINER], SDL_SCANCODE_BACKSPACE, 0);
	lier(r->clavier[ACT_MARQUER], SDL_SCANCODE_F5, 0);
	lier(r->clavier[ACT_REVENIR], SDL_SCANCODE_F6, 0);
	lier(r->clavier[ACT_PLEIN_ECRAN], SDL_SCANCODE_F11, 0);
	lier(r->clavier[ACT_DEBUG], SDL_SCANCODE_F1, 0);
	/* la remise à zéro n'a pas de touche : le menu la propose, avec confirmation ; le service est sur 9, comme dans
	 * MAME (F2 et F3 sont la sauvegarde et le chargement rapides) */
	lier(r->clavier[ACT_REINITIALISER], 0, 0);
	lier(r->clavier[ACT_ECHELLE], SDL_SCANCODE_F10, 0);
	lier(r->clavier[ACT_SERVICE], SDL_SCANCODE_9, 0);
	lier(r->clavier[ACT_SAUVER_RAPIDE], SDL_SCANCODE_F2, 0);
	lier(r->clavier[ACT_CHARGER_RAPIDE], SDL_SCANCODE_F3, 0);
	lier(r->clavier[ACT_EQUIPER], SDL_SCANCODE_F4, 0);
	lier(r->clavier[ACT_CAPTURE], SDL_SCANCODE_F9, 0);
	lier(r->clavier[ACT_VITESSE_VAISSEAU], SDL_SCANCODE_PAGEDOWN, 0);
	/* le temps (lot F3) : Espace accélère tant qu'il est tenu, N avance d'une image en pause, F7 et F8 changent la
	 * vitesse de 25 % */
	lier(r->clavier[ACT_ACCELERER], SDL_SCANCODE_SPACE, 0);
	lier(r->clavier[ACT_IMAGE_SUIVANTE], SDL_SCANCODE_N, 0);
	lier(r->clavier[ACT_MOINS_VITE], SDL_SCANCODE_F7, 0);
	lier(r->clavier[ACT_PLUS_VITE], SDL_SCANCODE_F8, 0);
	/* chaque manette (la première pour le joueur 1, la deuxième pour le joueur 2) : la manette Xbox que Steam Input
	 * présente sur le Steam Deck */
	for (int j = 0; j < 2; j++)
	{
		const int b = j * AJ_NOMBRE;
		lier(r->manette[b + AJ_HAUT], SDL_CONTROLLER_BUTTON_DPAD_UP, LIEN_AXE(SDL_CONTROLLER_AXIS_LEFTY, 0));
		lier(r->manette[b + AJ_BAS], SDL_CONTROLLER_BUTTON_DPAD_DOWN, LIEN_AXE(SDL_CONTROLLER_AXIS_LEFTY, 1));
		lier(r->manette[b + AJ_GAUCHE], SDL_CONTROLLER_BUTTON_DPAD_LEFT, LIEN_AXE(SDL_CONTROLLER_AXIS_LEFTX, 0));
		lier(r->manette[b + AJ_DROITE], SDL_CONTROLLER_BUTTON_DPAD_RIGHT, LIEN_AXE(SDL_CONTROLLER_AXIS_LEFTX, 1));
		if (boutons <= 2)
		{
			/* deux boutons : chacun sur deux faces (A ou X, B ou Y) */
			lier(r->manette[b + AJ_BOUTON1], SDL_CONTROLLER_BUTTON_A, SDL_CONTROLLER_BUTTON_X);
			lier(r->manette[b + AJ_BOUTON2], SDL_CONTROLLER_BUTTON_B, SDL_CONTROLLER_BUTTON_Y);
		}
		else
		{
			lier(r->manette[b + AJ_BOUTON1], SDL_CONTROLLER_BUTTON_A, -1);
			lier(r->manette[b + AJ_BOUTON2], SDL_CONTROLLER_BUTTON_B, -1);
			lier(r->manette[b + AJ_BOUTON3], SDL_CONTROLLER_BUTTON_X, -1);
			lier(r->manette[b + AJ_BOUTON4], SDL_CONTROLLER_BUTTON_Y, -1);
		}
		/* le tir automatique : RB (sans effet tant que LB + RB est tenu pour le menu) ou la gâchette droite */
		lier(r->manette[b + AJ_TIR_AUTO], SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,
			LIEN_AXE(SDL_CONTROLLER_AXIS_TRIGGERRIGHT, 1));
		lier(r->manette[b + AJ_PIECE], SDL_CONTROLLER_BUTTON_BACK, -1);
		lier(r->manette[b + AJ_DEPART], SDL_CONTROLLER_BUTTON_START, -1);
	}
	/* le menu : LB + RB ensemble (rien dans le jeu), ou le bouton Guide quand Steam ne le prend pas */
	lier(r->manette[ACT_MENU], LIEN_ACCORD(SDL_CONTROLLER_BUTTON_LEFTSHOULDER, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER),
		SDL_CONTROLLER_BUTTON_GUIDE);
	lier(r->manette[ACT_DEBUG], SDL_CONTROLLER_BUTTON_RIGHTSTICK, -1);
	/* le rembobinage : la gâchette gauche tenue */
	lier(r->manette[ACT_REMBOBINER], LIEN_AXE(SDL_CONTROLLER_AXIS_TRIGGERLEFT, 1), -1);
	/* le retour éclair : revenir par le clic du levier gauche (marquer : par le menu) */
	lier(r->manette[ACT_REVENIR], SDL_CONTROLLER_BUTTON_LEFTSTICK, -1);
	/* le temps (lot F3) : le levier droit tenu à droite accélère (en pause : une image de plus), vers le haut met en
	 * pause */
	lier(r->manette[ACT_ACCELERER], LIEN_AXE(SDL_CONTROLLER_AXIS_RIGHTX, 1), -1);
	lier(r->manette[ACT_PAUSE], LIEN_AXE(SDL_CONTROLLER_AXIS_RIGHTY, 0), -1);
	/* Select (la pièce) avec RB, LB, Y ou X : la sauvegarde rapide, le chargement rapide, l'équipement instantané, la
	 * vitesse du vaisseau. Ce sont
	 * des accords : ni pièce, ni tir, ni Force tant qu'ils sont tenus (entrees.h) */
	lier(r->manette[ACT_SAUVER_RAPIDE], LIEN_ACCORD(SDL_CONTROLLER_BUTTON_BACK, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER), -1);
	lier(r->manette[ACT_CHARGER_RAPIDE], LIEN_ACCORD(SDL_CONTROLLER_BUTTON_BACK, SDL_CONTROLLER_BUTTON_LEFTSHOULDER), -1);
	lier(r->manette[ACT_EQUIPER], LIEN_ACCORD(SDL_CONTROLLER_BUTTON_BACK, SDL_CONTROLLER_BUTTON_Y), -1);
	lier(r->manette[ACT_VITESSE_VAISSEAU], LIEN_ACCORD(SDL_CONTROLLER_BUTTON_BACK, SDL_CONTROLLER_BUTTON_X), -1);
	lier(r->manette[ACT_CAPTURE], -1, -1);
}

int langue_systeme(void)
{
	/* la première langue voulue par le joueur (SDL la lit sans être initialisée) ; sans réponse : l'anglais */
	SDL_Locale *l = SDL_GetPreferredLocales();
	const int anglais = !l || !l[0].language || strcmp(l[0].language, "fr") != 0;
	SDL_free(l);
	return anglais;
}

void reglages_defaut(frontal_reglages *r)
{
	memset(r, 0, sizeof(*r));
	const char *maison = getenv("HOME");
#ifdef _WIN32
	if (!maison)
		maison = getenv("USERPROFILE");
	snprintf(r->roms, sizeof(r->roms), "%s\\Downloads\\%s.zip", maison ? maison : ".", jeu.machine->cle);
#else
	snprintf(r->roms, sizeof(r->roms), "%s/Downloads/%s.zip", maison ? maison : ".", jeu.machine->cle);
#endif
	r->echelle = ECHELLE_FIDELE;
	r->fenetre_largeur = 1024;
	r->fenetre_hauteur = 768;
	r->lissage = 1;
	r->synchro_ecran = 1;
	r->volume = 80;
	r->succes_annonces = 1;
	r->sons_menu = 1;
	r->son_carrousel = 1;
	r->latence_son = 50;
	r->tir_auto_trames = 4;
	r->sans_ralentissements = 0;
	for (int i = 0; i < FRONTAL_PUCES_SON; i++)
		r->volume_puce[i] = i < jeu.machine->n_puces_son && jeu.machine->puces_son ? jeu.machine->puces_son[i].defaut_db
			: 0;
	r->vitesse = 100;
	r->vitesse_acceleree = 300;
	r->run_ahead = 0;
	recettes_defaut(&r->entrainement);
	r->langue = langue_systeme();
	reglages_liens_defaut(r);
}

void reglages_chemin_defaut(const char *cle, char *chemin, size_t taille)
{
#ifdef _WIN32
	const char *appdata = getenv("APPDATA");
	snprintf(chemin, taille, "%s\\ArcRecomp-%s\\reglages.txt", appdata ? appdata : ".", cle);
#else
	const char *xdg = getenv("XDG_CONFIG_HOME");
	const char *maison = getenv("HOME");
	if (xdg && *xdg)
		snprintf(chemin, taille, "%s/arcrecomp-%s/reglages.txt", xdg, cle);
	else
		snprintf(chemin, taille, "%s/.config/arcrecomp-%s/reglages.txt", maison ? maison : ".", cle);
#endif
}

void reglages_dossier_donnees(const char *cle, char *chemin, size_t taille)
{
#ifdef _WIN32
	const char *appdata = getenv("APPDATA");
	snprintf(chemin, taille, "%s\\ArcRecomp-%s", appdata ? appdata : ".", cle);
#else
	const char *xdg = getenv("XDG_DATA_HOME");
	const char *maison = getenv("HOME");
	if (xdg && *xdg)
		snprintf(chemin, taille, "%s/arcrecomp-%s", xdg, cle);
	else
		snprintf(chemin, taille, "%s/.local/share/arcrecomp-%s", maison ? maison : ".", cle);
#endif
}

/* ---- interrupteurs DIP ---- */

static uint32_t composer(const frontal_reglages *r, int conditionnels)
{
	uint32_t dsw = jeu.machine->dsw_repos;
	for (int c = 0; c < jeu.machine->n_dips && c < MAX_DIPS; c++)
	{
		const frontal_dip *d = &jeu.machine->dips[c];
		if ((d->condition_masque != 0) != conditionnels)
			continue;
		if (conditionnels && (dsw & d->condition_masque) != d->condition_valeur)
			continue;
		const int i = r->dip_choix[c] >= 0 && r->dip_choix[c] < d->n_choix ? r->dip_choix[c] : 0;
		dsw = (dsw & ~d->masque) | (d->choix[i].valeur & d->masque);
	}
	return dsw;
}

uint32_t reglages_dsw(const frontal_reglages *r)
{
	/* d'abord les champs sans condition (dont celui qui décide des autres, comme le mode du monnayeur) */
	frontal_reglages copie = *r;
	const uint32_t base = composer(&copie, 0);
	uint32_t dsw = base;
	for (int c = 0; c < jeu.machine->n_dips && c < MAX_DIPS; c++)
	{
		const frontal_dip *d = &jeu.machine->dips[c];
		if (!d->condition_masque || (base & d->condition_masque) != d->condition_valeur)
			continue;
		const int i = r->dip_choix[c] >= 0 && r->dip_choix[c] < d->n_choix ? r->dip_choix[c] : 0;
		dsw = (dsw & ~d->masque) | (d->choix[i].valeur & d->masque);
	}
	return dsw;
}

int reglages_dip_actif(const frontal_reglages *r, int champ)
{
	const frontal_dip *d = &jeu.machine->dips[champ];
	if (!d->condition_masque)
		return 1;
	frontal_reglages copie = *r;
	return (composer(&copie, 0) & d->condition_masque) == d->condition_valeur;
}

/* ---- lecture ---- */

static char *rogner(char *s)
{
	while (isspace((unsigned char)*s))
		s++;
	size_t n = strlen(s);
	while (n > 0 && isspace((unsigned char)s[n - 1]))
		s[--n] = 0;
	return s;
}

static int egal(const char *a, const char *b)
{
	for (; *a && *b; a++, b++)
		if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
			return 0;
	return *a == *b;
}

/* La version du fichier de réglages, pour une prochaine conversion (la 3 depuis le 2026-12-14) */
#define VERSION_REGLAGES 3

static int oui_non(const char *v, int *sortie)
{
	if (egal(v, "oui") || egal(v, "1") || egal(v, "yes"))
		*sortie = 1;
	else if (egal(v, "non") || egal(v, "0") || egal(v, "no"))
		*sortie = 0;
	else
		return 1;
	return 0;
}

static int entier(const char *v, int min, int max, int *sortie)
{
	char *fin = NULL;
	const long n = strtol(v, &fin, 10);
	if (!fin || fin == v || *rogner(fin) || n < min || n > max)
		return 1;
	*sortie = (int)n;
	return 0;
}

static int32_t manette_depuis_nom(const char *nom)
{
	char a[64];
	const char *plus = strchr(nom, '+');
	const size_t n = strlen(nom);
	if (plus && plus != nom && plus[1] && (size_t)(plus - nom) < sizeof(a))
	{
		/* « leftshoulder+rightshoulder » : deux boutons ensemble */
		memcpy(a, nom, (size_t)(plus - nom));
		a[plus - nom] = 0;
		const SDL_GameControllerButton b1 = SDL_GameControllerGetButtonFromString(rogner(a));
		char b[64];
		snprintf(b, sizeof(b), "%s", plus + 1);
		const SDL_GameControllerButton b2 = SDL_GameControllerGetButtonFromString(rogner(b));
		if (b1 != SDL_CONTROLLER_BUTTON_INVALID && b2 != SDL_CONTROLLER_BUTTON_INVALID)
			return LIEN_ACCORD(b1, b2);
		if (nom[n - 1] != '+')
			return -2;
	}
	const SDL_GameControllerButton b = SDL_GameControllerGetButtonFromString(nom);
	if (b != SDL_CONTROLLER_BUTTON_INVALID)
		return (int32_t)b;
	if (n > 0 && n < sizeof(a) && (nom[n - 1] == '+' || nom[n - 1] == '-'))
	{
		memcpy(a, nom, n - 1);
		a[n - 1] = 0;
		const SDL_GameControllerAxis x = SDL_GameControllerGetAxisFromString(a);
		if (x != SDL_CONTROLLER_AXIS_INVALID)
			return LIEN_AXE(x, nom[n - 1] == '+');
	}
	const SDL_GameControllerAxis x = SDL_GameControllerGetAxisFromString(nom);
	if (x == SDL_CONTROLLER_AXIS_TRIGGERLEFT || x == SDL_CONTROLLER_AXIS_TRIGGERRIGHT)
		return LIEN_AXE(x, 1);
	return -2;
}

static void manette_nom_fichier(int32_t lien, char *texte, size_t taille)
{
	if (lien >= 1000)
		snprintf(texte, taille, "%s+%s", SDL_GameControllerGetStringForButton((SDL_GameControllerButton)((lien - 1000) / 32)),
			SDL_GameControllerGetStringForButton((SDL_GameControllerButton)((lien - 1000) % 32)));
	else if (lien >= 100)
	{
		const int axe = (lien - 100) / 2, positif = (lien - 100) % 2;
		const char *nom = SDL_GameControllerGetStringForAxis((SDL_GameControllerAxis)axe);
		if (axe == SDL_CONTROLLER_AXIS_TRIGGERLEFT || axe == SDL_CONTROLLER_AXIS_TRIGGERRIGHT)
			snprintf(texte, taille, "%s", nom ? nom : "?");
		else
			snprintf(texte, taille, "%s%c", nom ? nom : "?", positif ? '+' : '-');
	}
	else
	{
		const char *nom = SDL_GameControllerGetStringForButton((SDL_GameControllerButton)lien);
		snprintf(texte, taille, "%s", nom ? nom : "?");
	}
}

/* « a, b » : au plus LIENS noms ; « aucun » ou rien : aucun lien ; une valeur refusée laisse les liens d'avant */
static int lire_liens(char *v, int32_t *liens, int manette)
{
	int32_t lus[LIENS];
	int n = 0;
	for (int k = 0; k < LIENS; k++)
		lus[k] = manette ? -1 : 0;
	if (*v && !egal(v, "aucun") && !egal(v, "none"))
		for (char *morceau = v; morceau;)
		{
			char *virgule = strchr(morceau, ',');
			if (virgule)
				*virgule = 0;
			const char *nom = rogner(morceau);
			const int32_t lien = manette ? manette_depuis_nom(nom)
				: (int32_t)SDL_GetScancodeFromName(nom);
			if (manette ? lien < 0 : lien <= 0)
				return 1;
			if (n < LIENS)
				lus[n++] = lien;
			else
				fprintf(stderr, "réglages : plus de %d liens pour une action, « %s » ignoré\n", LIENS, nom);
			morceau = virgule ? virgule + 1 : NULL;
		}
	memcpy(liens, lus, sizeof(lus));
	return 0;
}

/* « entrainement.depart = 7 » (l'entrée de la table, à partir de 1), « entrainement.force = 2 » (la valeur),
 * « entrainement.vies_infinies = oui », « entrainement.CLÉ = oui » pour une valeur « tenir » de la fiche ;
 * « origine » : rien n'est posé */
static int lire_entrainement(frontal_reglages *r, const char *quoi, const char *v)
{
	const frontal_fiche *f = jeu.fiche;
	if (egal(quoi, "vies_infinies"))
		return oui_non(v, &r->entrainement.vies_infinies);
	for (int i = 0; i < f->entrainement.n_tenir; i++)
		if (egal(quoi, f->entrainement.tenir[i].cle))
			return oui_non(v, &r->entrainement.tenir[i]);
	if (egal(quoi, "depart"))
	{
		if (egal(v, "origine"))
		{
			r->entrainement.depart = -1;
			return 0;
		}
		int n = 0;
		if (entier(v, 1, 64, &n) != 0)
			return 1;
		r->entrainement.depart = n - 1;
		return 0;
	}
	for (int i = 0; i < f->entrainement.n_choix; i++)
		if (egal(quoi, f->entrainement.choix[i].cle))
		{
			if (egal(v, "origine"))
			{
				r->entrainement.choix[i] = -1;
				return 0;
			}
			char *fin = NULL;
			const unsigned long n = strtoul(v, &fin, 0);
			if (!fin || fin == v || *rogner(fin))
				return 1;
			for (int k = 0; k < f->entrainement.choix[i].n_valeurs; k++)
				if (f->entrainement.choix[i].valeurs[k] == n)
				{
					r->entrainement.choix[i] = k;
					return 0;
				}
			return 1;
		}
	return 2;
}

int reglages_lire_entrainement(frontal_reglages *r, const char *quoi, const char *valeur)
{
	return jeu.fiche ? lire_entrainement(r, quoi, valeur) : 2;
}

/* (la collection) La portée d'une clé : propre à la borne du jeu (ses ROM, le volume de ses puces, son entraînement,
 * ses interrupteurs) ou commune (le reste) ; la version, des deux */
static int portee_lecture = REGLAGES_TOUT;

/* L'affichage d'entraînement de R-Type d'avant la barre de debug (2026-12-17) : ses lignes sont lues et oubliées */
static int ancien_greffon(const char *cle)
{
	return egal(cle, "entrainement") || egal(cle, "touche.entrainement") || egal(cle, "manette.entrainement");
}

static int portee_cle(const char *cle)
{
	if (egal(cle, "version_reglages"))
		return REGLAGES_TOUT;
	if (egal(cle, "roms") || !strncmp(cle, "volume.", 7) || !strncmp(cle, "entrainement.", 13))
		return REGLAGES_BORNE;
	if (ancien_greffon(cle))
		return REGLAGES_BORNE;
	for (int c = 0; c < jeu.machine->n_dips && c < MAX_DIPS; c++)
		if (egal(cle, jeu.machine->dips[c].cle))
			return REGLAGES_BORNE;
	return REGLAGES_COMMUNS;
}

static int lire_ligne(frontal_reglages *r, const char *cle, char *v)
{
	char nom[48];
	if (!(portee_cle(cle) & portee_lecture))
		return 0;                         /* (la collection) dans l'autre fichier */
	if (egal(cle, "jeu"))
	{
		snprintf(r->jeu, sizeof(r->jeu), "%s", v);
		return 0;
	}
	if (egal(cle, "roms"))
	{
		snprintf(r->roms, sizeof(r->roms), "%s", v);
		return 0;
	}
	if (egal(cle, "echelle"))
	{
		if (egal(v, "fidele") || egal(v, "fidèle")) r->echelle = ECHELLE_FIDELE;
		else if (egal(v, "entiere") || egal(v, "entière")) r->echelle = ECHELLE_ENTIERE;
		else if (egal(v, "etiree") || egal(v, "étirée")) r->echelle = ECHELLE_ETIREE;
		else return 1;
		return 0;
	}
	if (egal(cle, "plein_ecran")) return oui_non(v, &r->plein_ecran);
	if (egal(cle, "lissage")) return oui_non(v, &r->lissage);
	if (egal(cle, "synchro_ecran")) return oui_non(v, &r->synchro_ecran);
	if (egal(cle, "volume")) return entier(v, 0, 100, &r->volume);
	if (egal(cle, "latence_son")) return entier(v, 20, 500, &r->latence_son);
	if (egal(cle, "tir_auto_trames")) return entier(v, 2, 12, &r->tir_auto_trames);
	/* « processeur = N » (avant le 2026-12-11) : plus rapide que 1, c'est « sans ralentissements » */
	if (egal(cle, "processeur"))
	{
		int n = 1;
		if (entier(v, 1, 4, &n) != 0)
			return 1;
		r->sans_ralentissements = n > 1;
		return 0;
	}
	if (egal(cle, "sans_ralentissements")) return oui_non(v, &r->sans_ralentissements);
	/* (style_menu : les trois styles d'avant le 2026-12-17) */
	if (egal(cle, "version_reglages") || egal(cle, "style_menu"))
		return 0;
	/* le volume d'une puce du son de la machine (« volume.voix = -3 », ou « muet ») */
	if (!strncmp(cle, "volume.", 7) && jeu.machine->puces_son)
		for (int i = 0; i < jeu.machine->n_puces_son && i < FRONTAL_PUCES_SON; i++)
			if (egal(cle + 7, jeu.machine->puces_son[i].cle))
			{
				if (egal(v, "muet"))
				{
					r->volume_puce[i] = VOLUME_MUET;
					return 0;
				}
				return entier(v, VOLUME_MIN_DB, 0, &r->volume_puce[i]);
			}
	if (egal(cle, "vitesse") || egal(cle, "vitesse_acceleree"))
	{
		/* (par pas de 25, et de 50 pour l'accéléré) */
		const int acceleree = egal(cle, "vitesse_acceleree");
		int p = 0;
		if (entier(v, acceleree ? 150 : 25, 400, &p) || p % (acceleree ? 50 : 25))
			return 1;
		*(acceleree ? &r->vitesse_acceleree : &r->vitesse) = p;
		return 0;
	}
	if (egal(cle, "run_ahead"))
	{
		if (egal(v, "non")) { r->run_ahead = 0; return 0; }
		return entier(v, 0, 2, &r->run_ahead);
	}
	/* lot F4, la présentation */
	if (egal(cle, "balayage")) return entier(v, 0, 100, &r->balayage);
	if (egal(cle, "masque")) return entier(v, 0, 100, &r->masque);
	if (egal(cle, "courbure")) return entier(v, 0, 100, &r->courbure);
	if (egal(cle, "theme"))
	{
		const int t = couleurs_theme(v);
		if (t < 0)
			return 1;
		r->theme = t;
		return 0;
	}
	if (egal(cle, "rotation"))
	{
		int n = 0;
		if (entier(v, 0, 270, &n) || n % 90)
			return 1;
		r->rotation = n;
		return 0;
	}
	if (egal(cle, "panneau_gauche") || egal(cle, "panneau_droit"))
	{
		const int p = panneaux_contenu(v);
		if (p < 0)
			return 1;
		*(egal(cle, "panneau_gauche") ? &r->panneau_gauche : &r->panneau_droit) = p;
		return 0;
	}
	/* l'entraînement de la fiche (« entrainement.depart »...) ; une clé qu'il ne connaît pas vient d'une version d'avant */
	if (!strncmp(cle, "entrainement.", 13) && jeu.fiche)
	{
		const int code = lire_entrainement(r, cle + 13, v);
		return code != 2 ? code : 0;
	}
	if (ancien_greffon(cle))
		return 0;
	if (egal(cle, "fenetre"))
	{
		int l = 0, h = 0;
		if (sscanf(v, "%dx%d", &l, &h) != 2 || l < 320 || h < 200 || l > 16384 || h > 16384)
			return 1;
		r->fenetre_largeur = l;
		r->fenetre_hauteur = h;
		return 0;
	}
	/* « frequence = 55 ou 60 » (avant le 2026-12-11) : le mode 60 Hz est retiré, la vitesse d'origine reste */
	if (egal(cle, "frequence"))
		return egal(v, "55") || egal(v, "origine") || egal(v, "60") ? 0 : 1;
	if (egal(cle, "langue"))
	{
		if (egal(v, "fr") || egal(v, "français")) r->langue = 0;
		else if (egal(v, "en") || egal(v, "english")) r->langue = 1;
		else return 1;
		return 0;
	}
	if (egal(cle, "sons_menu"))
		return oui_non(v, &r->sons_menu);
	if (egal(cle, "son_carrousel"))
		return oui_non(v, &r->son_carrousel);
	if (egal(cle, "succes_annonces"))
		return oui_non(v, &r->succes_annonces);
	for (int c = 0; c < jeu.machine->n_dips && c < MAX_DIPS; c++)
		if (egal(cle, jeu.machine->dips[c].cle))
		{
			for (int i = 0; i < jeu.machine->dips[c].n_choix; i++)
				if (egal(v, jeu.machine->dips[c].choix[i].nom))
				{
					r->dip_choix[c] = i;
					return 0;
				}
			return 1;
		}
	if (!strncmp(cle, "touche.", 7) || !strncmp(cle, "manette.", 8))
	{
		const int manette = cle[0] == 'm';
		const char *quoi = cle + (manette ? 8 : 7);
		for (int a = 0; a < ACT_NOMBRE; a++)
			if (action_existe(a) && egal(quoi, action_cle(a, nom, sizeof(nom))))
				return lire_liens(v, manette ? r->manette[a] : r->clavier[a], manette);
	}
	return 2;
}

/* Lit le fichier dans la portée donnée ; rend -1 s'il n'existe pas. */
static int lire_fichier(frontal_reglages *r, const char *chemin, int portee)
{
	FILE *f = fopen(chemin, "r");
	if (!f)
		return -1;
	char ligne[2048];
	int numero = 0;
	portee_lecture = portee;
	while (fgets(ligne, sizeof(ligne), f))
	{
		numero++;
		char *l = rogner(ligne);
		if (!*l || *l == '#')
			continue;
		char *e = strchr(l, '=');
		if (!e)
		{
			fprintf(stderr, TX("%s:%d : ligne sans « = », ignorée\n", "%s:%d: line without \"=\", ignored\n"), chemin, numero);
			continue;
		}
		*e = 0;
		char *cle = rogner(l), *valeur = rogner(e + 1);
		const int code = lire_ligne(r, cle, valeur);
		if (code == 1)
			fprintf(stderr, TX("%s:%d : valeur « %s » refusée pour « %s », ignorée\n", "%s:%d: value \"%s\" not allowed for \"%s\", ignored\n"), chemin, numero, valeur, cle);
		else if (code == 2)
			fprintf(stderr, TX("%s:%d : clé « %s » inconnue, ignorée\n", "%s:%d: unknown key \"%s\", ignored\n"), chemin, numero, cle);
	}
	fclose(f);
	portee_lecture = REGLAGES_TOUT;
	return 0;
}

int reglages_lire(frontal_reglages *r, const char *chemin)
{
	snprintf(r->chemin, sizeof(r->chemin), "%s", chemin);
	const int lu = lire_fichier(r, chemin, REGLAGES_TOUT);
	if (lu < 0)
	{
		if (reglages_ecrire(r) != 0)
		{
			fprintf(stderr, TX("réglages : impossible d'écrire %s ; les valeurs par défaut restent\n", "settings: can't write %s; using the defaults\n"), chemin);
			return 1;
		}
		fprintf(stderr, TX("réglages : %s écrit avec les valeurs par défaut\n", "settings: %s written with the defaults\n"), chemin);
		return 0;
	}
	return 0;
}

int reglages_lire_portee(frontal_reglages *r, const char *chemin, int portee)
{
	return lire_fichier(r, chemin, portee) < 0 ? -1 : 0;
}

/* ---- écriture ---- */

int creer_dossiers(const char *chemin)
{
	char d[1024];
	snprintf(d, sizeof(d), "%s", chemin);
	for (char *p = d + 1; *p; p++)
		if (*p == '/' || *p == '\\')
		{
			const char c = *p;
			*p = 0;
#ifdef _WIN32
			const int r = _mkdir(d);
#else
			const int r = mkdir(d, 0755);
#endif
			if (r != 0 && errno != EEXIST && !(d[1] == ':' && d[2] == 0))
				return 1;
			*p = c;
		}
	return 0;
}

static void ecrire_liens(FILE *f, int a, const frontal_reglages *r)
{
	char cle[48], texte[160], nom[64];
	for (int manette = 0; manette < 2; manette++)
	{
		texte[0] = 0;
		for (int k = 0; k < LIENS; k++)
		{
			const int32_t l = manette ? r->manette[a][k] : r->clavier[a][k];
			if (manette ? l < 0 : l <= 0)
				continue;
			if (manette)
				manette_nom_fichier(l, nom, sizeof(nom));
			else
				snprintf(nom, sizeof(nom), "%s", SDL_GetScancodeName((SDL_Scancode)l));
			snprintf(texte + strlen(texte), sizeof(texte) - strlen(texte), "%s%s", texte[0] ? ", " : "", nom);
		}
		fprintf(f, "%s.%s = %s\n", manette ? "manette" : "touche", action_cle(a, cle, sizeof(cle)),
			texte[0] ? texte : "aucun");
	}
}

/* Écrit les réglages de la portée donnée dans 'chemin' (REGLAGES_TOUT : le fichier d'un jeu seul, tel qu'avant la
 * collection) */
static int ecrire_dans(const frontal_reglages *r, const char *chemin, int portee)
{
	static const char *const ECHELLES[3] = { "fidele", "entiere", "etiree" };
	const int communs = portee & REGLAGES_COMMUNS, borne = portee & REGLAGES_BORNE;
	if (!chemin[0] || creer_dossiers(chemin) != 0)
		return 1;
	FILE *f = fopen(chemin, "w");
	if (!f)
		return 1;
	if (portee == REGLAGES_COMMUNS)
		fprintf(f, "# Réglages communs de %s (ArcRecomp) : ceux de chaque borne sont à côté, borne-JEU.txt. Une ligne\n"
			"# « clé = valeur » ; une ligne qui commence par # est un commentaire. Le menu du jeu (Échap, ou LB + RB à la\n"
			"# manette) change tout ceci et réécrit ce fichier.\n\n", jeu.collection ? jeu.collection : jeu.machine->nom);
	else if (portee == REGLAGES_BORNE)
		fprintf(f, "# Réglages de la borne de %s (ArcRecomp) : ROM, entraînement, volume de chaque puce, interrupteurs.\n"
			"# Une ligne « clé = valeur » ; une ligne qui commence par # est un commentaire. Le menu du jeu change tout\n"
			"# ceci et réécrit ce fichier.\n\n", jeu.machine->nom);
	else
		fprintf(f, "# Réglages de %s (ArcRecomp). Une ligne « clé = valeur » ; une ligne qui commence par # est un\n"
			"# commentaire. Le menu du jeu (Échap, ou LB + RB à la manette) change tout ceci et réécrit ce fichier.\n\n",
			jeu.machine->nom);
	fprintf(f, "# La version de ce fichier (le jeu met à jour un fichier plus ancien).\nversion_reglages = %d\n\n",
		VERSION_REGLAGES);
	if (communs && r->jeu[0])
		fprintf(f, "# Le jeu ouvert en dernier.\njeu = %s\n\n", r->jeu);
	if (borne)
		fprintf(f, "# Les ROM : un zip ou un dossier qui contient leurs fichiers.\nroms = %s\n\n", r->roms);
	if (communs)
	fprintf(f, "# Image : echelle = fidele (l'écran de la borne, 4:3), entiere (pixels carrés) ou etiree.\n"
		"echelle = %s\nlissage = %s\nplein_ecran = %s\nfenetre = %dx%d\nsynchro_ecran = %s\n\n",
		ECHELLES[r->echelle], r->lissage ? "oui" : "non", r->plein_ecran ? "oui" : "non", r->fenetre_largeur,
		r->fenetre_hauteur, r->synchro_ecran ? "oui" : "non");
	if (communs)
	fprintf(f, "# Présentation : balayage (lignes sombres), masque (RVB) et courbure, de 0 (coupés) à 100 ; theme = origine,\n"
		"# deuteranopie, protanopie (corrigés pour les daltoniens), phosphore ou ambre ; rotation = 0, 90, 180 ou 270\n"
		"# (degrés, ajoutés à ceux de la borne) ; panneau_gauche et panneau_droit = aucun, reflet, cadre, infos ou\n"
		"# oscilloscope (dans les bandes libres de l'écran large).\nbalayage = %d\nmasque = %d\ncourbure = %d\n"
		"theme = %s\nrotation = %d\npanneau_gauche = %s\npanneau_droit = %s\n\n", r->balayage, r->masque, r->courbure,
		couleurs_cle(r->theme) ? couleurs_cle(r->theme) : "origine", r->rotation,
		panneaux_cle(r->panneau_gauche) ? panneaux_cle(r->panneau_gauche) : "aucun",
		panneaux_cle(r->panneau_droit) ? panneaux_cle(r->panneau_droit) : "aucun");
	if (communs)
		fprintf(f, "# Son : volume de 0 à 100 ; latence en millisecondes.\nvolume = %d\nlatence_son = %d\n", r->volume,
			r->latence_son);
	if (borne && jeu.machine->puces_son && jeu.machine->n_puces_son > 0)
	{
		fprintf(f, "# Chaque puce du son de la borne, en dB : de %d à 0 (la borne), ou muet.\n", VOLUME_MIN_DB);
		for (int i = 0; i < jeu.machine->n_puces_son && i < FRONTAL_PUCES_SON; i++)
		{
			if (r->volume_puce[i] == VOLUME_MUET)
				fprintf(f, "volume.%s = muet\n", jeu.machine->puces_son[i].cle);
			else
				fprintf(f, "volume.%s = %d\n", jeu.machine->puces_son[i].cle, r->volume_puce[i]);
		}
	}
	if (portee == REGLAGES_TOUT || communs || (jeu.machine->puces_son && jeu.machine->n_puces_son > 0))
		fprintf(f, "\n");
	if (communs && jeu.machine->accelerer && jeu.fiche && jeu.fiche->temps.facteur > 1)
		fprintf(f, "# Sans ralentissements : oui (le processeur de la borne %d fois plus rapide, le reste garde son temps ;\n"
			"# records à part) ou non (la borne d'origine).\nsans_ralentissements = %s\n\n", (int)jeu.fiche->temps.facteur,
			r->sans_ralentissements ? "oui" : "non");
	if (communs)
	fprintf(f, "# Vitesse du jeu en %% (25 à 400, par 25 ; au-dessous de 100, records à part) ; vitesse de l'accéléré\n"
		"# tenu (150 à 400, par 50) ; le son suit jusqu'à 200 %%. run_ahead = non, 1 ou 2 : images calculées d'avance\n"
		"# (moins de latence ; records à part).\nvitesse = %d\nvitesse_acceleree = %d\nrun_ahead = %s\n\n", r->vitesse,
		r->vitesse_acceleree, r->run_ahead == 0 ? "non" : r->run_ahead == 1 ? "1" : "2");
	if (communs)
	fprintf(f, "# Menu : langue = fr ou en ; sons_menu : de petits bruitages du jeu ; son_carrousel : la démonstration s'entend dans\n"
		"# le choix du jeu d'une collection (oui ou non).\nlangue = %s\nsons_menu = %s\nson_carrousel = %s\n\n",
		r->langue ? "en" : "fr", r->sons_menu ? "oui" : "non", r->son_carrousel ? "oui" : "non");
	if (communs)
	fprintf(f, "# Tir automatique : un coup toutes les N trames du jeu (2 à 12 ; 4 vaut %.1f coups par seconde à 55 Hz).\n"
		"tir_auto_trames = %d\n\n", jeu.machine->frequence_trames / 4.0, r->tir_auto_trames);
	if (borne && jeu.fiche && jeu.fiche->entrainement.present)
	{
		const frontal_fiche *fi = jeu.fiche;
		fprintf(f, "# Entraînement : « origine » ne pose rien ; depart = le point de départ (1, 2... dans l'ordre du menu) ;\n"
			"# chaque choix prend une des valeurs de la fiche ; la partie est alors marquée, ses scores à part.\n");
		if (r->entrainement.depart >= 0)
			fprintf(f, "entrainement.depart = %d\n", r->entrainement.depart + 1);
		else
			fprintf(f, "entrainement.depart = origine\n");
		for (int i = 0; i < fi->entrainement.n_choix; i++)
		{
			const int k = r->entrainement.choix[i];
			if (k >= 0 && k < fi->entrainement.choix[i].n_valeurs)
				fprintf(f, "entrainement.%s = %u\n", fi->entrainement.choix[i].cle,
					(unsigned)fi->entrainement.choix[i].valeurs[k]);
			else
				fprintf(f, "entrainement.%s = origine\n", fi->entrainement.choix[i].cle);
		}
		fprintf(f, "entrainement.vies_infinies = %s\n", r->entrainement.vies_infinies ? "oui" : "non");
		for (int i = 0; i < fi->entrainement.n_tenir; i++)
			fprintf(f, "entrainement.%s = %s\n", fi->entrainement.tenir[i].cle, r->entrainement.tenir[i] ? "oui" : "non");
		fprintf(f, "\n");
	}
	if (communs)
	fprintf(f, "# Bonus : un succès débloqué s'annonce en bas de l'écran (oui ou non).\nsucces_annonces = %s\n\n",
		r->succes_annonces ? "oui" : "non");
	if (borne)
		fprintf(f, "# Interrupteurs DIP de la borne (le premier choix de chaque liste est celui de la borne d'origine).\n");
	for (int c = 0; borne && c < jeu.machine->n_dips && c < MAX_DIPS; c++)
	{
		const frontal_dip *d = &jeu.machine->dips[c];
		fprintf(f, "# %s (%s) :", d->texte[0], d->emplacement);
		for (int i = 0; i < d->n_choix; i++)
			fprintf(f, "%s %s", i ? "," : "", d->choix[i].nom);
		fprintf(f, "\n%s = %s\n", d->cle, d->choix[r->dip_choix[c] >= 0 && r->dip_choix[c] < d->n_choix
			? r->dip_choix[c] : 0].nom);
	}
	if (communs)
	fprintf(f, "\n# Commandes. Clavier : par position, nommée comme sur un clavier QWERTY américain (« W » est la\n"
		"# touche Z d'un clavier AZERTY, « A » la touche Q) ; le menu montre le nom de votre clavier. Manette : a, b,\n"
		"# x, y, back, start, guide, leftshoulder, rightshoulder, leftstick, rightstick, dpup, dpdown, dpleft,\n"
		"# dpright, leftx-, leftx+, lefty-, lefty+, rightx-..., lefttrigger, righttrigger ; deux boutons ensemble\n"
		"# s'écrivent « leftshoulder+rightshoulder ». Deux liens au plus par action, « aucun » pour aucun.\n");
	for (int a = 0; a < ACT_NOMBRE; a++)
		if (action_existe(a) && communs)
			ecrire_liens(f, a, r);
	const int erreur = ferror(f);
	return (fclose(f) != 0 || erreur) ? 1 : 0;
}

int reglages_ecrire(const frontal_reglages *r)
{
	if (!r->chemin_borne[0])
		return ecrire_dans(r, r->chemin, REGLAGES_TOUT);
	const int a = ecrire_dans(r, r->chemin, REGLAGES_COMMUNS);
	const int b = ecrire_dans(r, r->chemin_borne, REGLAGES_BORNE);
	return a || b;
}
