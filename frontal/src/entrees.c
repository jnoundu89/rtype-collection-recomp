/*
 * frontal : clavier, manettes et souris (voir entrees.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/entrees.h"

#include <string.h>

#define MANETTES 2
#define SEUIL_AXE 16384
#define SEUIL_CAPTURE 24000
#define SEUIL_RELACHE 12000           /* (le menu) le levier revenu vers le centre */
#define REPETITION_PREMIERE 400       /* millisecondes */
#define REPETITION_SUIVANTE 80

#define BOUTONS SDL_CONTROLLER_BUTTON_MAX
#define DELAI_ACCORD 3                /* trames : un bouton d'accord n'agit seul qu'après ce délai (voir plus bas) */

static const frontal_reglages *liens;
static SDL_GameController *manettes[MANETTES];
static SDL_JoystickID ids[MANETTES];
static int appuye[ACT_NOMBRE], avant[ACT_NOMBRE];
static int retenu;                      /* les touches de la barre de debug ne vont pas au jeu */
static int ignorer;                   /* tout ignorer jusqu'à ce que plus rien ne soit appuyé */
/* Les accords (LB + RB ouvre le menu) : un bouton d'un accord vu reste verrouillé, sans effet pour le jeu, jusqu'à ce
 * qu'on le relâche ; et un bouton qui fait partie d'un accord n'agit seul qu'après DELAI_ACCORD trames tenues, le temps
 * de voir si l'autre suit (deux boutons « ensemble » partent à quelques dizaines de millisecondes l'un de l'autre). */
static uint32_t verrou[MANETTES];
static uint8_t tenu[MANETTES][BOUTONS];
/* Départ qui met en pause : permis en ce moment (dit par le frontal), et l'appui de chaque joueur pris pour la pause
 * (avalé jusqu'au relâchement) */
static int depart_pause_permis;
static int depart_avale[2], depart_avant[2];
/* Le tir automatique : trames écoulées depuis l'appui, par joueur */
static uint32_t auto_trames[2];
/* La manette d'essai (--essai) : elle remplace la première manette, en amont de la lecture de SDL */
static int essai, essai_famille = FAMILLE_XBOX;
static uint8_t essai_boutons[BOUTONS];
static int16_t essai_axes[SDL_CONTROLLER_AXIS_MAX];
static uint8_t essai_touches[SDL_NUM_SCANCODES];

void entrees_initialiser(const frontal_reglages *r)
{
	liens = r;
	memset(appuye, 0, sizeof(appuye));
	memset(avant, 0, sizeof(avant));
}

/* ---- manettes ---- */

static void ouvrir(int indice)
{
	if (!SDL_IsGameController(indice))
		return;
	const SDL_JoystickID id = SDL_JoystickGetDeviceInstanceID(indice);
	for (int j = 0; j < MANETTES; j++)
		if (manettes[j] && ids[j] == id)
			return;
	for (int j = 0; j < MANETTES; j++)
		if (!manettes[j])
		{
			manettes[j] = SDL_GameControllerOpen(indice);
			if (manettes[j])
			{
				ids[j] = id;
				SDL_Log("manette du joueur %d : %s (identifiant %d, type SDL %d, fabricant %04x)", j + 1,
					SDL_GameControllerName(manettes[j]), (int)id, (int)SDL_GameControllerGetType(manettes[j]),
					(unsigned)SDL_GameControllerGetVendor(manettes[j]));
			}
			return;
		}
}

static int presente(int j)
{
	return essai ? j == 0 : manettes[j] != NULL;
}

/* L'état brut d'un bouton et d'un axe de la manette j */
static int bouton(int j, int b)
{
	if (b < 0 || b >= BOUTONS)
		return 0;
	if (essai)
		return j == 0 && essai_boutons[b];
	return manettes[j] && SDL_GameControllerGetButton(manettes[j], (SDL_GameControllerButton)b) != 0;
}

static Sint16 axe(int j, int a)
{
	if (a < 0 || a >= SDL_CONTROLLER_AXIS_MAX)
		return 0;
	if (essai)
		return j == 0 ? essai_axes[a] : 0;
	return manettes[j] ? SDL_GameControllerGetAxis(manettes[j], (SDL_GameControllerAxis)a) : 0;
}

/* Les boutons qui font partie d'un accord lié à une action */
static uint32_t membres_d_accords(void)
{
	uint32_t m = 0;
	for (int a = 0; a < ACT_NOMBRE; a++)
		for (int k = 0; k < LIENS; k++)
		{
			const int32_t l = liens->manette[a][k];
			if (l >= 1000)
				m |= 1u << ((l - 1000) / 32) | 1u << ((l - 1000) % 32);
		}
	return m;
}

static int lien_manette(int j, int32_t lien, uint32_t membres)
{
	if (!presente(j) || lien < 0)
		return 0;
	if (lien >= 1000)
		return bouton(j, (lien - 1000) / 32) && bouton(j, (lien - 1000) % 32);
	if (lien >= 100)
	{
		const int a = (lien - 100) / 2, positif = (lien - 100) % 2;
		const Sint16 v = axe(j, a);
		return positif ? v > SEUIL_AXE : v < -SEUIL_AXE;
	}
	if (lien >= BOUTONS || !bouton(j, lien) || (verrou[j] >> lien & 1u))
		return 0;
	return !(membres >> lien & 1u) || tenu[j][lien] > DELAI_ACCORD;
}

/* Une trame de plus pour chaque bouton tenu ; un accord vu verrouille ses deux boutons */
static void suivre_accords(uint32_t membres)
{
	for (int j = 0; j < MANETTES; j++)
	{
		for (int b = 0; b < BOUTONS; b++)
			if (bouton(j, b))
				tenu[j][b] = (uint8_t)(tenu[j][b] < 255 ? tenu[j][b] + 1 : 255);
			else
			{
				tenu[j][b] = 0;
				verrou[j] &= ~(1u << b);
			}
		if (!membres)
			continue;
		for (int a = 0; a < ACT_NOMBRE; a++)
			for (int k = 0; k < LIENS; k++)
			{
				const int32_t l = liens->manette[a][k];
				if (l >= 1000 && lien_manette(j, l, membres))
					verrou[j] |= 1u << ((l - 1000) / 32) | 1u << ((l - 1000) % 32);
			}
	}
}

/* ---- la famille d'une manette ---- */

/* 1 si le jeu tourne sur un Steam Deck : Steam y pose SteamDeck=1 ; à défaut, le nom de la carte mère (Jupiter pour le
 * Deck LCD, Galileo pour l'OLED ; pas Fremont, la Steam Machine) */
int entrees_sur_un_deck(void)
{
	static int connu = -1;
	if (connu >= 0)
		return connu;
	const char *e = SDL_getenv("SteamDeck");
	connu = e && !strcmp(e, "1");
#ifdef __linux__
	if (!connu)
	{
		char nom[64] = { 0 };
		SDL_RWops *f = SDL_RWFromFile("/sys/devices/virtual/dmi/id/product_name", "r");
		if (f)
		{
			SDL_RWread(f, nom, 1, sizeof(nom) - 1);
			SDL_RWclose(f);
			connu = !strncmp(nom, "Jupiter", 7) || !strncmp(nom, "Galileo", 7);
		}
	}
#endif
	return connu;
}

int entrees_famille(int joueur)
{
	if (essai)
		return essai_famille;
	SDL_GameController *m = joueur >= 0 && joueur < MANETTES ? manettes[joueur] : NULL;
	if (!m)
		return entrees_sur_un_deck() ? FAMILLE_DECK : FAMILLE_XBOX;
	const SDL_GameControllerType t = SDL_GameControllerGetType(m);
	if (t == SDL_CONTROLLER_TYPE_PS3 || t == SDL_CONTROLLER_TYPE_PS4 || t == SDL_CONTROLLER_TYPE_PS5)
		return FAMILLE_PLAYSTATION;
	const char *nom = SDL_GameControllerName(m);
	if (nom && strstr(nom, "Steam Deck"))
		return FAMILLE_DECK;
	/* la manette de Steam Input (Valve, 0x28DE) sur un Deck : ce sont les boutons du Deck */
	if (SDL_GameControllerGetVendor(m) == 0x28DE && entrees_sur_un_deck())
		return FAMILLE_DECK;
	return FAMILLE_XBOX;
}

/* ---- relevé ---- */

void entrees_retenir(int oui)
{
	retenu = oui;
	/* (une touche tenue en fermant la barre ne doit pas partir au jeu) */
	ignorer = !oui;
}

int entrees_gachettes(void)
{
	int g = 0;
	for (int j = 0; j < MANETTES; j++)
		if (presente(j))
			g += (axe(j, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > SEUIL_AXE) - (axe(j, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > SEUIL_AXE);
	return g;
}

/* Les liens que la barre de debug garde pour elle */
static int touche_retenue(int32_t s)
{
	static const uint16_t TOUCHES[] = { SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_RETURN,
		SDL_SCANCODE_KP_ENTER, SDL_SCANCODE_SPACE, SDL_SCANCODE_ESCAPE, SDL_SCANCODE_BACKSPACE, SDL_SCANCODE_DELETE, SDL_SCANCODE_INSERT,
		SDL_SCANCODE_PAGEUP, SDL_SCANCODE_PAGEDOWN, SDL_SCANCODE_HOME, SDL_SCANCODE_END };
	for (size_t i = 0; retenu && i < sizeof(TOUCHES) / sizeof(TOUCHES[0]); i++)
		if (s == TOUCHES[i])
			return 1;
	return 0;
}

static int bouton_retenu(int32_t l)
{
	return retenu && ((l >= SDL_CONTROLLER_BUTTON_A && l <= SDL_CONTROLLER_BUTTON_Y) || (l >= SDL_CONTROLLER_BUTTON_LEFTSHOULDER
		&& l <= SDL_CONTROLLER_BUTTON_DPAD_RIGHT) || l == LIEN_AXE(SDL_CONTROLLER_AXIS_TRIGGERLEFT, 1)
		|| l == LIEN_AXE(SDL_CONTROLLER_AXIS_TRIGGERRIGHT, 1));
}

void entrees_relever(void)
{
	int n_touches = 0;
	const Uint8 *clavier = SDL_GetKeyboardState(&n_touches);
	const uint32_t membres = membres_d_accords();
	suivre_accords(membres);
	memcpy(avant, appuye, sizeof(avant));
	int quelque_chose = 0;
	for (int a = 0; a < ACT_NOMBRE; a++)
	{
		int v = 0;
		if (!action_existe(a))
		{
			appuye[a] = 0;
			continue;
		}
		for (int k = 0; k < LIENS && !v; k++)
		{
			const int32_t s = liens->clavier[a][k];
			v = s > 0 && !touche_retenue(s) && ((s < n_touches && clavier[s]) || (s < SDL_NUM_SCANCODES && essai_touches[s]));
		}
		/* les actions d'un joueur : sa manette ; celles du frontal : toutes */
		const int j0 = a < 2 * AJ_NOMBRE ? a / AJ_NOMBRE : 0, j1 = a < 2 * AJ_NOMBRE ? j0 + 1 : MANETTES;
		for (int j = j0; j < j1 && !v; j++)
			for (int k = 0; k < LIENS && !v; k++)
			{
				const int32_t l = liens->manette[a][k];
				v = !bouton_retenu(l) && lien_manette(j, l, membres);
			}
		appuye[a] = v;
		quelque_chose |= v;
	}
	if (ignorer)
	{
		if (!quelque_chose)
			ignorer = 0;
		memset(appuye, 0, sizeof(appuye));
		memcpy(avant, appuye, sizeof(avant));
	}
	/* Départ qui met en pause : décidé au front d'appui, puis tenu jusqu'au relâchement */
	for (int j = 0; j < 2; j++)
	{
		const int a = j * AJ_NOMBRE + AJ_DEPART;
		const int tenu_ici = appuye[a], front = tenu_ici && !depart_avant[j];
		depart_avant[j] = tenu_ici;
		if (!tenu_ici)
			depart_avale[j] = 0;
		else if (front && (depart_pause_permis >> j & 1))
		{
			depart_avale[j] = 1;
			appuye[ACT_PAUSE] = 1;            /* un front de Pause (la trame d'après, il retombe) */
		}
		if (depart_avale[j])
			appuye[a] = 0;                    /* Départ ne va pas au jeu jusqu'au relâchement */
	}
}

void entrees_depart_pause(int joueurs)
{
	depart_pause_permis = joueurs;
}

void entrees_ignorer_jusqu_au_relachement(void)
{
	ignorer = 1;
	memset(appuye, 0, sizeof(appuye));
	memset(avant, 0, sizeof(avant));
}

void entrees_joueurs(uint32_t joueurs[2], uint32_t *carte)
{
	static const uint32_t BITS[AJ_NOMBRE] = {
		FRONTAL_HAUT, FRONTAL_BAS, FRONTAL_GAUCHE, FRONTAL_DROITE, FRONTAL_BOUTON1, FRONTAL_BOUTON2, FRONTAL_BOUTON3,
		FRONTAL_BOUTON4, 0, FRONTAL_PIECE, FRONTAL_DEPART,
	};
	const uint32_t periode = (uint32_t)(liens->tir_auto_trames >= 2 ? liens->tir_auto_trames : 2);
	for (int j = 0; j < 2; j++)
	{
		const int *p = appuye + j * AJ_NOMBRE;
		uint32_t b = 0;
		for (int a = 0; a < AJ_NOMBRE; a++)
			if (p[a])
				b |= BITS[a];
		/* le tir automatique : le bouton 1 appuyé pendant la première moitié de chaque période, dès la première trame */
		if (p[AJ_TIR_AUTO])
		{
			if (auto_trames[j] % periode < (periode + 1) / 2)
				b |= FRONTAL_BOUTON1;
			auto_trames[j]++;
		}
		else
			auto_trames[j] = 0;
		/* deux directions contraires s'annulent */
		if ((b & (FRONTAL_HAUT | FRONTAL_BAS)) == (FRONTAL_HAUT | FRONTAL_BAS))
			b &= ~(FRONTAL_HAUT | FRONTAL_BAS);
		if ((b & (FRONTAL_GAUCHE | FRONTAL_DROITE)) == (FRONTAL_GAUCHE | FRONTAL_DROITE))
			b &= ~(FRONTAL_GAUCHE | FRONTAL_DROITE);
		joueurs[j] = b;
	}
	*carte = appuye[ACT_SERVICE] ? FRONTAL_SERVICE : 0;
}

int entrees_tenue(int action)
{
	return action >= 0 && action < ACT_NOMBRE && appuye[action];
}

int entrees_vient_d_appuyer(int action)
{
	return action >= 0 && action < ACT_NOMBRE && appuye[action] && !avant[action];
}

/* ---- navigation du menu ---- */

#define FILE_NAV 32
static int file_nav[FILE_NAV], debut_nav, n_nav;
static int direction_tenue;           /* NAV_HAUT... tenue à la manette (croix ou levier) */
static Uint32 prochaine_repetition;
static int souris_x, souris_y, souris_bougee, derniere_manette;
static int capture, capture_manette, capture_premier = -1;
static int epaule_seule = -1;          /* (refonte du menu) le bouton de tranche appuyé seul, -2 : les deux */
static int32_t capture_lien;
static Uint32 capture_fin;

/* Gauche ou droite, déjà comptée et pas encore relâchée : la suivante du même côté est une répétition (ou un rebond du levier) */
#define REPETEE 0x100
static int sens_tenu, nav_repetee;

static void pousser(int nav)
{
	const int cote = nav == NAV_GAUCHE || nav == NAV_DROITE, repetee = cote && nav == sens_tenu;
	if (cote)
		sens_tenu = nav;
	if (n_nav < FILE_NAV)
		file_nav[(debut_nav + n_nav++) % FILE_NAV] = nav | (repetee ? REPETEE : 0);
}

/* La croix relâchée et le levier revenu nettement vers le centre, à toutes les manettes : le coup suivant est un nouveau */
static void relacher_sens(void)
{
	for (int j = 0; j < MANETTES; j++)
	{
		if (!presente(j))
			continue;
		const Sint16 x = axe(j, SDL_CONTROLLER_AXIS_LEFTX);
		if (x > SEUIL_RELACHE || x < -SEUIL_RELACHE || bouton(j, SDL_CONTROLLER_BUTTON_DPAD_LEFT)
			|| bouton(j, SDL_CONTROLLER_BUTTON_DPAD_RIGHT))
			return;
	}
	sens_tenu = NAV_RIEN;
}

static int direction_manette(void)
{
	for (int j = 0; j < MANETTES; j++)
	{
		if (!presente(j))
			continue;
		const Sint16 x = axe(j, SDL_CONTROLLER_AXIS_LEFTX), y = axe(j, SDL_CONTROLLER_AXIS_LEFTY);
		if (bouton(j, SDL_CONTROLLER_BUTTON_DPAD_UP) || y < -SEUIL_CAPTURE) return NAV_HAUT;
		if (bouton(j, SDL_CONTROLLER_BUTTON_DPAD_DOWN) || y > SEUIL_CAPTURE) return NAV_BAS;
		if (bouton(j, SDL_CONTROLLER_BUTTON_DPAD_LEFT) || x < -SEUIL_CAPTURE) return NAV_GAUCHE;
		if (bouton(j, SDL_CONTROLLER_BUTTON_DPAD_RIGHT) || x > SEUIL_CAPTURE) return NAV_DROITE;
	}
	return NAV_RIEN;
}

static void fin_capture(int32_t lien)
{
	capture = 0;
	capture_lien = lien;
}

void entrees_evenement(const SDL_Event *e)
{
	/* pendant un essai, la vraie souris ne compte pas : le pointeur posé sur la fenêtre choisirait une ligne */
	if (essai && (e->type == SDL_MOUSEMOTION || e->type == SDL_MOUSEBUTTONDOWN || e->type == SDL_MOUSEWHEEL))
		return;
	switch (e->type)
	{
	case SDL_CONTROLLERDEVICEADDED:
		if (!essai)
			ouvrir(e->cdevice.which);
		break;
	case SDL_CONTROLLERDEVICEREMOVED:
		for (int j = 0; j < MANETTES; j++)
			if (manettes[j] && ids[j] == e->cdevice.which)
			{
				SDL_GameControllerClose(manettes[j]);
				manettes[j] = NULL;
			}
		if (!manettes[0] && manettes[1])
		{
			manettes[0] = manettes[1];
			ids[0] = ids[1];
			manettes[1] = NULL;
		}
		break;
	case SDL_KEYDOWN:
		derniere_manette = 0;
		if (capture)
		{
			if (!capture_manette && !e->key.repeat)
				fin_capture(e->key.keysym.scancode);
			break;
		}
		switch (e->key.keysym.scancode)
		{
		case SDL_SCANCODE_UP: pousser(NAV_HAUT); break;
		case SDL_SCANCODE_DOWN: pousser(NAV_BAS); break;
		case SDL_SCANCODE_LEFT: sens_tenu = e->key.repeat ? NAV_GAUCHE : NAV_RIEN; pousser(NAV_GAUCHE); break;
		case SDL_SCANCODE_RIGHT: sens_tenu = e->key.repeat ? NAV_DROITE : NAV_RIEN; pousser(NAV_DROITE); break;
		case SDL_SCANCODE_RETURN: case SDL_SCANCODE_KP_ENTER: case SDL_SCANCODE_SPACE:
			if (!e->key.repeat) pousser(NAV_VALIDER);
			break;
		case SDL_SCANCODE_ESCAPE: case SDL_SCANCODE_BACKSPACE:
			if (!e->key.repeat) pousser(NAV_RETOUR);
			break;
		case SDL_SCANCODE_DELETE:
			if (!e->key.repeat) pousser(NAV_EFFACER);
			break;
		case SDL_SCANCODE_INSERT:
			if (!e->key.repeat) pousser(NAV_X);
			break;
		case SDL_SCANCODE_HOME: case SDL_SCANCODE_AUDIOPREV:
			if (!e->key.repeat) pousser(NAV_PRECEDENTE);
			break;
		case SDL_SCANCODE_END: case SDL_SCANCODE_AUDIONEXT:
			if (!e->key.repeat) pousser(NAV_SUIVANTE);
			break;
		case SDL_SCANCODE_PAGEUP:
			if (!e->key.repeat) pousser(NAV_ONGLET_GAUCHE);
			break;
		case SDL_SCANCODE_PAGEDOWN:
			if (!e->key.repeat) pousser(NAV_ONGLET_DROIT);
			break;
		default:
			break;
		}
		break;
	case SDL_CONTROLLERBUTTONDOWN:
		derniere_manette = 1;
		if (capture)
		{
			if (capture_manette)
			{
				if (capture_premier < 0)
					capture_premier = e->cbutton.button;
				else if (e->cbutton.button != capture_premier)
				{
					/* un second bouton pendant que le premier est tenu : les deux ensemble */
					fin_capture(LIEN_ACCORD(capture_premier, e->cbutton.button));
					capture_premier = -1;
				}
			}
			break;
		}
		switch (e->cbutton.button)
		{
		case SDL_CONTROLLER_BUTTON_A: pousser(NAV_VALIDER); break;
		case SDL_CONTROLLER_BUTTON_B: pousser(NAV_RETOUR); break;
		case SDL_CONTROLLER_BUTTON_Y: pousser(NAV_EFFACER); break;
		case SDL_CONTROLLER_BUTTON_X: pousser(NAV_X); break;
		case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
		case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
			/* un bouton de tranche seul change d'onglet à son relâchement ; les deux ensemble (le menu) : rien */
			epaule_seule = epaule_seule == -1 ? e->cbutton.button : -2;
			break;
		default: break;
		}
		break;
	case SDL_CONTROLLERBUTTONUP:
		if (!capture && (e->cbutton.button == SDL_CONTROLLER_BUTTON_LEFTSHOULDER
			|| e->cbutton.button == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER))
		{
			if (epaule_seule == e->cbutton.button)
				pousser(e->cbutton.button == SDL_CONTROLLER_BUTTON_LEFTSHOULDER ? NAV_ONGLET_GAUCHE : NAV_ONGLET_DROIT);
			epaule_seule = -1;
		}
		if (capture && capture_manette && capture_premier >= 0 && e->cbutton.button == capture_premier)
		{
			/* relâché seul : ce bouton */
			fin_capture(capture_premier);
			capture_premier = -1;
		}
		break;
	case SDL_CONTROLLERAXISMOTION:
		/* (le menu) une gâchette enfoncée : une fois par appui */
		if (!capture && (e->caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT || e->caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT))
		{
			static int enfoncee[2];
			const int i = e->caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT, oui = e->caxis.value > SEUIL_CAPTURE;
			if (oui && !enfoncee[i])
				pousser(i ? NAV_SUIVANTE : NAV_PRECEDENTE);
			enfoncee[i] = oui;
		}
		if (capture && capture_manette && capture_premier < 0
			&& (e->caxis.value > SEUIL_CAPTURE || e->caxis.value < -SEUIL_CAPTURE))
		{
			const int axe = e->caxis.axis;
			if (axe == SDL_CONTROLLER_AXIS_TRIGGERLEFT || axe == SDL_CONTROLLER_AXIS_TRIGGERRIGHT)
				fin_capture(LIEN_AXE(axe, 1));
			else
				fin_capture(LIEN_AXE(axe, e->caxis.value > 0));
		}
		break;
	case SDL_MOUSEMOTION:
		souris_x = e->motion.x;
		souris_y = e->motion.y;
		souris_bougee = 1;
		break;
	case SDL_MOUSEBUTTONDOWN:
		souris_x = e->button.x;
		souris_y = e->button.y;
		derniere_manette = 0;
		if (capture)
			break;
		if (e->button.button == SDL_BUTTON_LEFT)
			pousser(NAV_CLIC);
		else if (e->button.button == SDL_BUTTON_RIGHT)
			pousser(NAV_CLIC_DROIT);
		break;
	case SDL_MOUSEWHEEL:
		if (!capture)
			pousser(e->wheel.y > 0 ? NAV_MOLETTE_HAUT : NAV_MOLETTE_BAS);
		break;
	default:
		break;
	}
}

void entrees_navigation_vider(void)
{
	n_nav = 0;
	souris_bougee = 0;                /* seul un mouvement de la souris après l'ouverture choisit une ligne */
	/* une direction déjà tenue ne compte qu'une fois relâchée puis reprise */
	direction_tenue = direction_manette();
	sens_tenu = direction_tenue;
	prochaine_repetition = SDL_GetTicks() + REPETITION_PREMIERE;
}

int entrees_navigation_repetee(void)
{
	return nav_repetee;
}

int entrees_navigation(void)
{
	relacher_sens();
	/* les directions tenues à la manette, avec répétition */
	const int d = capture ? NAV_RIEN : direction_manette();
	const Uint32 maintenant = SDL_GetTicks();
	if (d != direction_tenue)
	{
		direction_tenue = d;
		if (d != NAV_RIEN)
		{
			derniere_manette = 1;
			pousser(d);
			prochaine_repetition = maintenant + REPETITION_PREMIERE;
		}
	}
	else if (d != NAV_RIEN && (Sint32)(maintenant - prochaine_repetition) >= 0)
	{
		pousser(d);
		prochaine_repetition = maintenant + REPETITION_SUIVANTE;
	}
	if (!n_nav)
		return NAV_RIEN;
	const int nav = file_nav[debut_nav] & ~REPETEE;
	nav_repetee = (file_nav[debut_nav] & REPETEE) != 0;
	debut_nav = (debut_nav + 1) % FILE_NAV;
	n_nav--;
	return nav;
}

int entrees_souris(int *x, int *y)
{
	const int bougee = souris_bougee;
	*x = souris_x;
	*y = souris_y;
	souris_bougee = 0;
	return bougee;
}

/* ---- capture ---- */

void entrees_capture_commencer(int manette)
{
	capture = 1;
	capture_manette = manette;
	capture_premier = -1;
	capture_lien = -9;
	capture_fin = SDL_GetTicks() + 5000;
	n_nav = 0;
}

int entrees_capture_en_cours(int32_t *lien)
{
	if (capture && (Sint32)(SDL_GetTicks() - capture_fin) >= 0)
	{
		/* rien en 5 s : annulé (ou, pour la manette, le premier bouton s'il est encore tenu) */
		fin_capture(capture_premier >= 0 ? capture_premier : -9);
		capture_premier = -1;
	}
	if (capture)
		return 1;
	*lien = capture_lien;
	return 0;
}

int entrees_capture_secondes(void)
{
	const Sint32 reste = (Sint32)(capture_fin - SDL_GetTicks());
	return reste > 0 ? (reste + 999) / 1000 : 0;
}

/* ---- la manette et le clavier d'essai ---- */

void entrees_essai_commencer(void)
{
	essai = 1;
	for (int j = 0; j < MANETTES; j++)
		if (manettes[j])
		{
			SDL_GameControllerClose(manettes[j]);
			manettes[j] = NULL;
		}
	SDL_Log("manette d'essai : elle remplace les manettes branchées");
}

void entrees_essai_famille(int famille)
{
	essai_famille = famille;
}

void entrees_essai_poser(const uint8_t boutons[SDL_CONTROLLER_BUTTON_MAX], const int16_t axes[SDL_CONTROLLER_AXIS_MAX],
	const uint8_t touches[SDL_NUM_SCANCODES])
{
	/* les changements arrivent au menu comme les évènements d'une vraie manette et d'un vrai clavier */
	for (int b = 0; b < BOUTONS; b++)
		if (boutons[b] != essai_boutons[b])
		{
			SDL_Event e;
			memset(&e, 0, sizeof(e));
			e.type = boutons[b] ? SDL_CONTROLLERBUTTONDOWN : SDL_CONTROLLERBUTTONUP;
			e.cbutton.which = -2;
			e.cbutton.button = (Uint8)b;
			e.cbutton.state = boutons[b] ? SDL_PRESSED : SDL_RELEASED;
			essai_boutons[b] = boutons[b];
			entrees_evenement(&e);
		}
	for (int a = 0; a < SDL_CONTROLLER_AXIS_MAX; a++)
		if (axes[a] != essai_axes[a])
		{
			SDL_Event e;
			memset(&e, 0, sizeof(e));
			e.type = SDL_CONTROLLERAXISMOTION;
			e.caxis.which = -2;
			e.caxis.axis = (Uint8)a;
			e.caxis.value = axes[a];
			essai_axes[a] = axes[a];
			entrees_evenement(&e);
		}
	for (int s = 0; s < SDL_NUM_SCANCODES; s++)
		if (touches[s] != essai_touches[s])
		{
			SDL_Event e;
			memset(&e, 0, sizeof(e));
			e.type = touches[s] ? SDL_KEYDOWN : SDL_KEYUP;
			e.key.state = touches[s] ? SDL_PRESSED : SDL_RELEASED;
			e.key.keysym.scancode = (SDL_Scancode)s;
			e.key.keysym.sym = SDL_GetKeyFromScancode((SDL_Scancode)s);
			essai_touches[s] = touches[s];
			entrees_evenement(&e);
		}
}

void entrees_fermer(void)
{
	for (int j = 0; j < MANETTES; j++)
		if (manettes[j])
		{
			SDL_GameControllerClose(manettes[j]);
			manettes[j] = NULL;
		}
}
