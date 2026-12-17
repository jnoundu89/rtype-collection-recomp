/*
 * frontal : les ROM du joueur, cherchées puis demandées (voir roms_ecran.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#define _POSIX_C_SOURCE 200809L       /* stat() */

#include "frontal/roms_ecran.h"

#include "frontal/ecran.h"
#include "frontal/entrees.h"
#include "frontal/textes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifdef _WIN32
#define BARRE "\\"
#else
#define BARRE "/"
#endif

#define LIEUX_MAX 24

/* ---- la recherche ---- */

/* Copie, coupée à la place qu'il y a */
static void copier(char *vers, size_t taille, const char *texte)
{
	size_t n = strlen(texte);
	if (n >= taille)
		n = taille - 1;
	memcpy(vers, texte, n);
	vers[n] = 0;
}

static int existe(const char *chemin)
{
	struct stat s;
	return chemin[0] && stat(chemin, &s) == 0;
}

static const char *dossier_maison(void)
{
	const char *maison = getenv("HOME");
#ifdef _WIN32
	if (!maison || !*maison)
		maison = getenv("USERPROFILE");
#endif
	return maison && *maison ? maison : ".";
}

/* Le dossier du programme, avec sa barre finale (vide si SDL ne sait pas) */
static const char *dossier_programme(void)
{
	static char dossier[1024];
	static int lu;
	if (!lu)
	{
		char *base = SDL_GetBasePath();
		snprintf(dossier, sizeof(dossier), "%s", base ? base : "");
		SDL_free(base);
		lu = 1;
	}
	return dossier;
}

/* Le dossier des téléchargements : sous Linux, son nom change avec la langue (« Téléchargements ») et se lit dans
 * user-dirs.dirs ; sinon ~/Downloads */
static const char *dossier_telechargements(void)
{
	static char dossier[1024];
	if (dossier[0])
		return dossier;
#ifndef _WIN32
	char fichier[1024], ligne[1024];
	const char *xdg = getenv("XDG_CONFIG_HOME");
	if (xdg && *xdg)
		snprintf(fichier, sizeof(fichier), "%s/user-dirs.dirs", xdg);
	else
		snprintf(fichier, sizeof(fichier), "%s/.config/user-dirs.dirs", dossier_maison());
	FILE *f = fopen(fichier, "r");
	while (f && fgets(ligne, sizeof(ligne), f))
	{
		static const char CLE[] = "XDG_DOWNLOAD_DIR=\"";
		if (strncmp(ligne, CLE, sizeof(CLE) - 1))
			continue;
		char *v = ligne + sizeof(CLE) - 1, *fin = strchr(v, '"');
		if (!fin)
			continue;
		*fin = 0;
		if (!strncmp(v, "$HOME", 5))
			snprintf(dossier, sizeof(dossier), "%s%s", dossier_maison(), v + 5);
		else
			snprintf(dossier, sizeof(dossier), "%s", v);
	}
	if (f)
		fclose(f);
	if (existe(dossier))
		return dossier;
#endif
	snprintf(dossier, sizeof(dossier), "%s" BARRE "Downloads", dossier_maison());
	return dossier;
}

int roms_chercher(roms_jeu *j, int k, const char *regle, const roms_outils *o)
{
	static char lieux[LIEUX_MAX][1200];
	int n = 0;
	const char *prog = dossier_programme(), *maison = dossier_maison(), *tel = dossier_telechargements();
#define LIEU(...) do { if (n < LIEUX_MAX) snprintf(lieux[n++], sizeof(lieux[0]), __VA_ARGS__); } while (0)
	if (regle && *regle)
		LIEU("%s", regle);
	if (*prog)
	{
		LIEU("%s%s.zip", prog, j->cle);
		LIEU("%sroms" BARRE "%s.zip", prog, j->cle);
		LIEU("%sroms" BARRE "%s", prog, j->cle);
	}
	LIEU("%s" BARRE "%s.zip", tel, j->cle);
	LIEU("%s" BARRE "Downloads" BARRE "%s.zip", maison, j->cle);
#ifndef _WIN32
	/* les dossiers d'EmuDeck et de RetroDECK, sur le disque du Steam Deck */
	static const char *const SOUS[] = { "arcade", "mame", "fbneo" };
	for (size_t s = 0; s < sizeof(SOUS) / sizeof(SOUS[0]); s++)
	{
		LIEU("%s/Emulation/roms/%s/%s.zip", maison, SOUS[s], j->cle);
		LIEU("%s/retrodeck/roms/%s/%s.zip", maison, SOUS[s], j->cle);
	}
#endif
#undef LIEU
	j->present = 0;
	j->erreur[0] = 0;
	for (int i = 0; i < n; i++)
	{
		char erreur[512] = "";
		if (!existe(lieux[i]))
			continue;
		if (o->essayer(k, lieux[i], erreur, sizeof(erreur)) == 0)
		{
			j->present = 1;
			j->erreur[0] = 0;
			copier(j->chemin, sizeof(j->chemin), lieux[i]);
			return 1;
		}
		/* le premier fichier trouvé qui ne convient pas : le joueur doit savoir pourquoi */
		if (!j->erreur[0])
			copier(j->erreur, sizeof(j->erreur), erreur);
	}
	return 0;
}

/* ---- l'écran ---- */

enum { CH_JOUER, CH_CHERCHER, CH_QUITTER, CH_NOMBRE };

#define COULEUR_TEXTE 0xE8ECF4u
#define COULEUR_DISCRET 0x98A4B8u
#define COULEUR_BON 0x70E090u
#define COULEUR_MANQUE 0xFFC060u
#define COULEUR_ERREUR 0xFF8878u

static struct {
	const char *titre;
	roms_jeu *jeux;
	int n, voulu, choix, n_choix, choix_ids[CH_NOMBRE];
	SDL_Rect places[CH_NOMBRE];
	char message[600];                  /* ce qu'a donné le dernier dépôt */
	uint32_t couleur_message;
} ec;

/* Un texte sur plusieurs lignes, coupé aux espaces (un mot trop long, un chemin : n'importe où), 'lignes' au plus.
 * Rend la hauteur. */
static int paragraphe(int x, int y, int largeur, int taille, int gras, uint32_t rgb, const char *texte, int lignes)
{
	const int pas = ecran_lisse_interligne(taille);
	int n = 0;
	while (*texte && n < lignes)
	{
		char ligne[512];
		size_t bon = 0, i = 0;
		while (texte[i] && i < sizeof(ligne) - 5)
		{
			size_t suite = i + 1;
			while (((unsigned char)texte[suite] & 0xC0u) == 0x80u)   /* (UTF-8 : un signe entier) */
				suite++;
			memcpy(ligne, texte, suite);
			ligne[suite] = 0;
			if (ecran_texte_lisse_largeur(ligne, taille, gras) > largeur && i > 0)
				break;
			i = suite;
			if (texte[i] == ' ' || !texte[i])
				bon = i;
		}
		if (!bon)
			bon = i;
		memcpy(ligne, texte, bon);
		ligne[bon] = 0;
		texte += bon;
		while (*texte == ' ')
			texte++;
		if (*texte && n == lignes - 1)
			memcpy(ligne + bon, "...", 4);
		ecran_texte_lisse(x, y + n * pas, taille, gras, rgb, ligne);
		n++;
	}
	return n * pas;
}

static int nombre_presents(void)
{
	int p = 0;
	for (int k = 0; k < ec.n; k++)
		p += ec.jeux[k].present;
	return p;
}

/* Le jeu que « Jouer » ouvre : le voulu s'il est là, sinon le premier présent (-1 : aucun) */
static int jeu_a_ouvrir(void)
{
	if (ec.voulu >= 0 && ec.voulu < ec.n && ec.jeux[ec.voulu].present)
		return ec.voulu;
	for (int k = 0; k < ec.n; k++)
		if (ec.jeux[k].present)
			return k;
	return -1;
}

static void composer_choix(int premier)
{
	ec.n_choix = 0;
	if (nombre_presents())
		ec.choix_ids[ec.n_choix++] = CH_JOUER;
	ec.choix_ids[ec.n_choix++] = CH_CHERCHER;
	ec.choix_ids[ec.n_choix++] = CH_QUITTER;
	if (premier || ec.choix >= ec.n_choix)
		ec.choix = 0;
}

static const char *nom_choix(int id)
{
	static char jouer[96];
	switch (id)
	{
	case CH_JOUER:
		snprintf(jouer, sizeof(jouer), T(T_ROMS_JOUER), ec.jeux[jeu_a_ouvrir()].nom);
		return jouer;
	case CH_CHERCHER: return T(T_ROMS_CHERCHER);
	default: return T(T_QUITTER);
	}
}

static void dessiner_ecran(void)
{
	int l = 0, h = 0;
	char texte[1600];
	ecran_taille(&l, &h);
	/* tout est à l'échelle d'une fenêtre de 1024 × 768 (le Steam Deck : 1280 × 800) */
	const double e = h / 768.0 < l / 1024.0 ? h / 768.0 : l / 1024.0;
#define P(v) ((int)((v) * e + 0.5))
	const int largeur = P(900), x = (l - largeur) / 2;
	int y = P(34);
	ecran_degrade((SDL_Rect){ 0, 0, l, h }, 0xFF101828u, 0xFF05070Cu, 1);
	ecran_texte_lisse(x, y, P(38), 1, 0xFFFFFFu, ec.titre);
	y += P(56);
	y += paragraphe(x, y, largeur, P(22), 0, COULEUR_TEXTE, T(T_ROMS_INTRO), 3) + P(14);
	/* les jeux */
	const int haut_carte = P(ec.n > 3 ? 62 : 92);
	for (int k = 0; k < ec.n; k++)
	{
		const roms_jeu *j = &ec.jeux[k];
		const SDL_Rect r = { x, y, largeur, haut_carte - P(10) };
		const char *etat = T(j->present ? T_ROMS_PRET : j->erreur[0] ? T_ROMS_REFUSE : T_ROMS_MANQUE);
		const uint32_t couleur = j->present ? COULEUR_BON : j->erreur[0] ? COULEUR_ERREUR : COULEUR_MANQUE;
		ecran_panneau(r, 0xB01C2638u);
		ecran_panneau((SDL_Rect){ r.x, r.y, P(6), r.h }, 0xFF000000u | couleur);
		ecran_texte_lisse(r.x + P(22), r.y + P(8), P(24), 1, 0xFFFFFFu, j->nom);
		ecran_texte_lisse(r.x + r.w - P(18) - ecran_texte_lisse_largeur(etat, P(22), 1), r.y + P(9), P(22), 1, couleur, etat);
		if (j->present)
			snprintf(texte, sizeof(texte), "%s", j->chemin);
		else if (j->erreur[0])
			snprintf(texte, sizeof(texte), "%s", j->erreur);
		else
			snprintf(texte, sizeof(texte), T(T_ROMS_FICHIER), j->cle);
		if (ec.n <= 3)
			paragraphe(r.x + P(22), r.y + P(44), r.w - P(40), P(18), 0, COULEUR_DISCRET, texte, 1);
		y += haut_carte;
	}
	y += P(8);
	/* où les mettre */
	y += paragraphe(x, y, largeur, P(20), 0, COULEUR_TEXTE, T(entrees_sur_un_deck() ? T_ROMS_DECK : T_ROMS_DEPOSER), 3) + P(4);
	if (*dossier_programme())
		y += paragraphe(x + P(20), y, largeur - P(20), P(18), 0, COULEUR_DISCRET, dossier_programme(), 1);
	y += paragraphe(x + P(20), y, largeur - P(20), P(18), 0, COULEUR_DISCRET, dossier_telechargements(), 1) + P(8);
	if (ec.message[0])
		paragraphe(x, y, largeur, P(20), 1, ec.couleur_message, ec.message, 2);
	/* les choix, en bas */
	const int haut = P(50), ecart = P(16), large = (largeur - ecart * (ec.n_choix - 1)) / ec.n_choix;
	for (int i = 0; i < ec.n_choix; i++)
	{
		const SDL_Rect r = { x + i * (large + ecart), h - P(34) - haut, large, haut };
		const char *nom = nom_choix(ec.choix_ids[i]);
		ec.places[i] = r;
		ecran_panneau(r, i == ec.choix ? 0xFF2F6FD0u : 0xFF202A3Cu);
		if (i == ec.choix)
			ecran_cadre(r, 0xFFFFFFu, P(2) > 0 ? P(2) : 1);
		ecran_texte_lisse(r.x + (r.w - ecran_texte_lisse_largeur(nom, P(22), 1)) / 2, r.y + P(12), P(22), 1, 0xFFFFFFu, nom);
	}
#undef P
}

/* Un zip ou un dossier déposé sur la fenêtre : essayé pour chaque jeu (un zip renommé convient aussi) */
static void deposer(const char *chemin, const roms_outils *o)
{
	const char *nom = strrchr(chemin, '/');
#ifdef _WIN32
	const char *nom2 = strrchr(chemin, '\\');
	if (nom2 && (!nom || nom2 > nom))
		nom = nom2;
#endif
	nom = nom && nom[1] ? nom + 1 : chemin;
	int trouves = 0, vise = -1;
	char erreur_visee[512] = "";
	for (int k = 0; k < ec.n; k++)
	{
		roms_jeu *j = &ec.jeux[k];
		char erreur[512] = "";
		const size_t lc = strlen(j->cle);
		if (o->essayer(k, chemin, erreur, sizeof(erreur)) == 0)
		{
			j->present = 1;
			j->erreur[0] = 0;
			copier(j->chemin, sizeof(j->chemin), chemin);
			o->retenir(k, chemin);
			if (!trouves++)
			{
				snprintf(ec.message, sizeof(ec.message), T(T_ROMS_ACCEPTE), nom, j->nom);
				ec.voulu = ec.voulu >= 0 && ec.jeux[ec.voulu].present ? ec.voulu : k;
			}
		}
		else if (!j->present && !strncmp(nom, j->cle, lc) && (nom[lc] == '.' || !nom[lc]))
		{
			/* le zip porte le nom de ce jeu : c'est à lui qu'il faut dire ce qui manque */
			vise = k;
			copier(erreur_visee, sizeof(erreur_visee), erreur);
		}
	}
	ec.couleur_message = trouves ? COULEUR_BON : COULEUR_ERREUR;
	if (!trouves)
	{
		if (vise >= 0)
			copier(ec.jeux[vise].erreur, sizeof(ec.jeux[vise].erreur), erreur_visee);
		snprintf(ec.message, sizeof(ec.message), T(vise >= 0 ? T_ROMS_VERSION : T_ROMS_INCONNU), nom);
	}
	fprintf(stderr, "ROM : %s\n", ec.message);
	composer_choix(trouves > 0);
}

static void chercher_de_nouveau(const char *const *regles, const roms_outils *o)
{
	const int avant = nombre_presents();
	for (int k = 0; k < ec.n; k++)
		if (!ec.jeux[k].present)
			roms_chercher(&ec.jeux[k], k, regles[k], o);
	const int nouveaux = nombre_presents() - avant;
	snprintf(ec.message, sizeof(ec.message), "%s", T(nouveaux > 0 ? T_ROMS_TROUVE : T_ROMS_RIEN));
	ec.couleur_message = nouveaux > 0 ? COULEUR_BON : COULEUR_MANQUE;
	composer_choix(nouveaux > 0);
}

int roms_demander(const char *titre, roms_jeu *jeux, int n, int voulu, const char *const *regles, const roms_outils *o)
{
	memset(&ec, 0, sizeof(ec));
	ec.titre = titre;
	ec.jeux = jeux;
	ec.n = n < ROMS_JEUX_MAX ? n : ROMS_JEUX_MAX;
	ec.voulu = voulu;
	composer_choix(1);
	entrees_navigation_vider();
	const Uint32 debut = SDL_GetTicks();
	for (;;)
	{
		SDL_Event e;
		int valide = 0, x = 0, y = 0;
		while (SDL_PollEvent(&e))
		{
			if (e.type == SDL_QUIT)
				return -1;
			if (e.type == SDL_DROPFILE)
			{
				if (e.drop.file)
					deposer(e.drop.file, o);
				SDL_free(e.drop.file);
				continue;
			}
			if (e.type == SDL_KEYDOWN && !e.key.repeat && e.key.keysym.scancode == SDL_SCANCODE_F11)
				ecran_plein_ecran(!ecran_est_plein());
			entrees_evenement(&e);
		}
		entrees_relever();
		const int bougee = entrees_souris(&x, &y);
		const SDL_Point souris = { x, y };
		for (int i = 0; bougee && i < ec.n_choix; i++)
			if (SDL_PointInRect(&souris, &ec.places[i]))
				ec.choix = i;
		for (int nav; (nav = entrees_navigation()) != NAV_RIEN;)
			switch (nav)
			{
			case NAV_GAUCHE: case NAV_HAUT: ec.choix = (ec.choix + ec.n_choix - 1) % ec.n_choix; break;
			case NAV_DROITE: case NAV_BAS: ec.choix = (ec.choix + 1) % ec.n_choix; break;
			case NAV_VALIDER: valide = 1; break;
			case NAV_CLIC:
				for (int i = 0; i < ec.n_choix; i++)
					if (SDL_PointInRect(&souris, &ec.places[i]))
					{
						ec.choix = i;
						valide = 1;
					}
				break;
			case NAV_RETOUR:
				/* B ne ferme pas le programme par surprise : il mène à Quitter, une seconde fois le valide */
				if (ec.choix_ids[ec.choix] == CH_QUITTER)
					valide = 1;
				else
					ec.choix = ec.n_choix - 1;
				break;
			default: break;
			}
		if (valide)
			switch (ec.choix_ids[ec.choix])
			{
			case CH_JOUER: return jeu_a_ouvrir();
			case CH_CHERCHER: chercher_de_nouveau(regles, o); break;
			default: return -1;
			}
		dessiner_ecran();
		const Uint32 ms = SDL_GetTicks() - debut;
		const char *depot = o->essai ? o->essai(ms) : NULL;
		if (depot)
			deposer(depot, o);
		if (o->duree > 0 && ms >= o->duree * 1000.0)
			return -1;
		ecran_presenter();
		SDL_Delay(8);                   /* (sans synchro de l'écran, ne pas tourner à vide) */
	}
}
