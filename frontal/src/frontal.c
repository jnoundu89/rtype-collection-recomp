/*
 * frontal : la boucle du jeu (voir frontal.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * À chaque trame : la borne avance jusqu'au début du VBLANK (coeur.h) ; le frontal prend le son et l'image, fait suivre
 * le tableau des scores et le greffon, tient le rythme, présente l'image, lit les entrées et les pose pour la trame
 * suivante (le jeu les lit au VBLANK suivant, comme MAME).
 *
 * Le rythme. Deux façons, choisies seules :
 * - calé sur l'écran, quand la synchro est mise et que l'écran tourne à la fréquence du jeu ou à un multiple entier, à 0,5 %
 *   près (le jeu demande lui-même cette fréquence à l'écran quand c'est possible : cadence.h) : chaque trame reste le même
 *   nombre de balayages, l'image est régulière ; le son suit le débit mesuré de l'écran, avec une correction de quelques dixièmes de pour
 *   mille qui garde la file à sa latence. C'est le cas par défaut dès que l'écran le permet ;
 * - calé sur le son, sinon (P7) : le jeu attend que la file du son redescende à la latence, donc il tourne à la
 *   fréquence voulue à la précision de la carte son ; sur un écran plus rapide ou plus lent, une image est parfois
 *   doublée ou sautée.
 * (Le mode 60 Hz, qui accélérait R-Type de 9 %, est retiré depuis le 2026-12-11.)
 *
 * Le script d'essai (--essai FICHIER) : une ligne par geste, MS en millisecondes depuis la première trame montrée
 * (après --depuis) :
 *   MS appuyer BOUTON DURÉE   un bouton ou un axe de manette nommé comme SDL_GameController (a, rightshoulder,
 *                             righttrigger, leftx-...), ou deux réunis par « + » ;
 *   MS touche NOM DURÉE       une touche, nommée comme les scancodes de SDL (V, Left, Escape) ;
 *   0 manette FAMILLE         la famille de la manette d'essai, pour les noms de ses boutons : xbox (par défaut),
 *                             playstation ou deck ;
 *   MS capture FICHIER.bmp    une capture de la fenêtre.
 * Les gestes passent par une manette et un clavier d'essai posés dans entrees.c, juste en amont de la lecture de SDL :
 * tout le reste du chemin est celui des vraies entrées. (La manette virtuelle de SDL perdait parfois tous ses appuis
 * sous sdl2-compat, une partie sur trois environ : mesuré le 2026-12-10.)
 */
#define _POSIX_C_SOURCE 200809L

#include "frontal/frontal.h"

#include "frontal/apercus.h"
#include "frontal/defis.h"
#include "frontal/galerie.h"
#include "frontal/cadence.h"
#include "frontal/coeur.h"
#include "frontal/debug.h"
#include "frontal/ecran.h"
#include "frontal/entrees.h"
#include "frontal/fiche_f4.h"
#include "frontal/equiper.h"
#include "frontal/boss.h"
#include "frontal/capture.h"
#include "frontal/succes.h"
#include "frontal/modes.h"
#include "frontal/jukebox.h"
#include "frontal/lecteur.h"
#include "frontal/etat.h"
#include "frontal/hors_partie.h"
#include "frontal/infos.h"
#include "frontal/menu.h"
#include "frontal/menu_audio.h"
#include "frontal/menu_images.h"
#include "frontal/panneaux.h"
#include "frontal/presentation.h"
#include "frontal/processus.h"
#include "frontal/recettes.h"
#include "frontal/reglages.h"
#include "frontal/roms_ecran.h"
#include "frontal/rembobinage.h"
#include "frontal/sauvegardes.h"
#include "frontal/scores.h"
#include "frontal/son.h"
#include "frontal/temps.h"
#include "frontal/textes.h"
#include "frontal/vitrine.h"

#include <SDL.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

static int hors_partie_possible(void);

/* Calé sur l'écran : l'écran doit tourner à 1 % au plus de la fréquence voulue (il annonce un entier : « 55 » vaut de 54,5 à
 * 55,5 ; celui du Steam Deck OLED tourne à 55,38, soit 0,7 % et un neuvième de demi-ton) ; le son suit le débit mesuré de
 * l'écran, corrigé de quelques dixièmes de pour mille au plus pour garder la file à sa latence (au-delà de la moitié
 * de la latence d'écart, la correction monte jusqu'à 0,5 %, pour rattraper une mesure de l'écran un peu fausse) */
#define TOLERANCE_ECRAN 0.010
#define DRC_FIN 0.0005
#define DRC_MAX 0.005
/* L'essai d'un écran : après quelques images (la file de la carte graphique se remplit), la durée médiane des suivantes doit
 * être à 4 % au plus de celle attendue ; sinon l'écran ne tourne pas à ce qu'il annonce. Un écran bien plus rapide (90 Hz au
 * lieu de 55) se voit dès la troisième mesure : le jeu ne s'emballe qu'un dixième de seconde. On mesure des images entières :
 * sur un écran plus rapide que le jeu, les présentations d'une même image ne sont pas régulières entre elles. */
#define ESSAI_ATTENTE 4
#define ESSAI_MESURES 11
#define ESSAI_TROP_VITE 0.8
/* Les essais de suite sans succès avant d'en rester au rythme du son, et l'attente avant chacun (1,5 s, 3 s, 6 s, 12 s) */
#define ESSAIS_MAX 4
#define ATTENTE_ESSAI(n) (1500u << ((n) < 3 ? (n) : 3))
/* La période d'un balayage ne se mesure que sur les images à leur heure : une image restée un balayage de trop dit que la
 * machine a eu un accroc, pas que l'écran est plus lent */
#define PERIODE_TOLERANCE 0.10
#define ESSAI_TOLERANCE 0.04

static const frontal_jeu *jeu;
static const frontal_machine *machine;
static frontal_fiche fiche;
static frontal_reglages regl;

typedef struct essai_geste {
	Uint32 ms, duree;
	int boutons[2];                       /* boutons de manette (0 à 99), axes (100 + axe), -1 : rien */
	int touche;                           /* scancode, 0 : rien */
	char capture[512];
} essai_geste;

/* Les gestes d'essai de l'écran des ROM (roms_depot, roms_touche, roms_capture), joués avant la borne */
static struct { Uint32 ms; int quoi, touche, fait; char chemin[512]; } gestes_roms[32];
static int n_gestes_roms;

static struct {
	SDL_AudioDeviceID audio;
	uint32_t frequence;
	int quitter, remise, pause;
	/* (debug) la pause d'avant la barre, une image à reculer, le boss où partir (-1) */
	int debug_pause, debug_recule, debug_boss;
	double duree;
	const char *capture;
	int mesure;
	uint32_t depuis;
	int affichage;
	Uint64 depart;
	/* le rythme */
	int rythme_ecran, ecran_refuse, frequence_choisie;          /* l'écran dont le rythme mesuré a été refusé (sa fréquence) */
	double periode_ecran;                 /* secondes, moyenne glissante des intervalles de présentation (un balayage) */
	int balayages;                        /* calé sur l'écran : les balayages que chaque trame reste à l'écran (1 et plus) */
	double hz_suppose;                    /* calé sur l'écran : la fréquence de l'écran, telle qu'on la croit au départ */
	Uint64 derniere_image;                /* la fin de la dernière image montrée en jeu (0 : pas de suite) */
	int debit_note;                       /* la fréquence mesurée est notée dans le journal, une fois par calage */
	int balayages_en_trop;                /* (écran plus rapide que le jeu) ratés par la dernière image, rendus à la suivante */
	int essai_ecran;                      /* l'essai en cours : images vues (-1 : fini) */
	double essai_ecarts[ESSAI_MESURES];
	/* le prochain essai de se caler : la fréquence à essayer (0 : aucune), son heure, les échecs de suite */
	int hz_essai, echecs;
	Uint32 prochain_essai;
	/* gamescope (cadence.h) : la fréquence demandée (0 : aucune), et l'heure depuis laquelle Steam peut encore avoir réécrit la
	 * sienne (le lancement du jeu, la fenêtre reprise) */
	int hz_demande;
	Uint32 demande_depuis;
	Uint64 derniere_presentation, prochaine;
	int sautees;
	/* mesures */
	uint64_t trames, presentations, emulation_ticks, emulation_max;
	uint64_t dessins, dessin_ticks, dessin_max;
	Uint64 dernier_dessin;   /* (lot F4) le dessin d'une image : image, panneaux, menu */
	uint64_t run_ahead_n, run_ahead_ticks, run_ahead_max;        /* (lot F3) les avances et leur coût */
	uint64_t intervalles[5];                 /* en jeu : intervalles entre deux présentations, en balayages (0 à 4+) */
	int trop_rapides;                     /* présentations de suite bien plus courtes qu'un balayage */
	Uint64 fenetre_t0;                    /* le débit réel des présentations, en jeu, depuis la dernière vérification */
	uint32_t fenetre_n;
	Uint64 depart_regime, fin_emulation;
	/* script d'essai */
	int essai;
	Uint64 depart_essai;
	essai_geste *gestes;
	int n_gestes, prochain_capture;
	/* le temps (lot F3) : la partie déjà marquée ralentie, avancée image par image, en run-ahead ; une sauvegarde
	 * cherchée en quittant ; la taille d'un tampon de la carte son */
	int marque_ralenti, marque_pas, marque_run_ahead, quitte_en_cours, pas_en_cours, son_suspendu;
	uint32_t tampon_son;
	/* le rembobinage : disponible, en cours à cette image, la partie déjà marquée */
	int rembobinage, rembobine, marque_rembobinage;
	/* l'entraînement : la partie déjà marquée ; le retour éclair (l'état du passage marqué, en mémoire) */
	int marque_entrainement;
	int marque_equipement;                /* l'équipement instantané a servi dans cette partie */
	void *eclair;
	size_t eclair_taille;
	int eclair_present, eclair_a_marquer, essais, reussis, suivi;
	uint32_t suivi_depuis;
	/* un message court en haut de l'image, jusqu'à cette trame */
	char message[96];
	Uint32 message_fin;                  /* (SDL_GetTicks, 0 : aucun message) en vraies secondes : il se voit aussi en pause */
	/* les sauvegardes : l'emplacement à écrire au prochain point de reprise (-1 : rien), à charger (-1 : rien) */
	int sauver_vers, charger_depuis;
	/* (bonus) les modes : la trame d'arrivée donnée par --depuis ; le carton (préparation, « Boss suivant ») et sa fin ;
	 * le bilan à montrer après la trame ; l'état du lancement gardé (boss rush, second tour) */
	uint32_t depuis_ligne;
	int carton, bilan_a_ouvrir;
	int boss_a_choisir, boss_a_equiper; /* le départ d'un boss est repris : son équipement se choisit, puis se pose */
	Uint64 carton_fin;
	char carton_texte[128];
	/* (bonus) le jukebox : la séance en cours, l'état de la partie gardé au point de reprise (sections), l'entrée
	 * jouée */
	int jukebox;
	uint8_t *jukebox_bloc;
	int apercus_lances;                 /* le calcul des aperçus du jeu ouvert a été demandé */
	size_t jukebox_taille;
} etat;

/* (bonus) la liste du jukebox, lue dans [son] */
static jukebox_liste juke;

/* ---- les options et le jeu ouvert (un jeu seul, ou l'un de la collection) ---- */

static struct {
	const char *roms, *reglages, *donnees;
	int plein;
} options;

static const frontal_collection *collection;   /* NULL : un jeu seul */
static int rang_jeu;                           /* le jeu ouvert (0 pour un jeu seul) */
static int changer_vers = -1;                  /* (la collection) le jeu à ouvrir en quittant celui-ci */
static int choix_au_lancement;                 /* (la collection) ouvrir sur le choix du jeu */
static const char *noms_jeux[8], *cles_jeux[8];
static int roms_absentes[8];                   /* (la collection) 1 : les ROM du jeu n'ont pas été trouvées */
static char dossiers_jeux[8][1024];
static uint64_t trames_ouverture;              /* etat.trames à l'ouverture du jeu (la borne a-t-elle tourné ?) */


/* ---- utilitaires ---- */

static double frequence_cible(void)
{
	return machine->frequence_trames;
}

static uint32_t octets_latence(void)
{
	return (uint32_t)((uint64_t)etat.frequence * (uint32_t)regl.latence_son / 1000u) * 4u;
}

/* Se cale sur un écran supposé à 'hz' (0 : non, le rythme du son). La mesure commence : elle peut le refuser. */
static void caler(int hz)
{
	const double cible = frequence_cible();
	const int n = regl.synchro_ecran && etat.audio ? cadence_balayages(hz, cible) : 0;
	etat.rythme_ecran = n > 0;
	etat.balayages = n > 0 ? n : 1;
	etat.hz_suppose = hz;
	/* (l'écran annonce un entier, 59 pour 59,94 : la période part de celle du jeu, la mesure la corrige) */
	etat.periode_ecran = 1.0 / (cible * etat.balayages);
	etat.essai_ecran = 0;
	etat.trop_rapides = 0;
	etat.derniere_image = 0;
	etat.balayages_en_trop = 0;
	etat.debit_note = 0;
	if (n > 0)
		SDL_Log("rythme : calé sur l'écran, jeu à %.4f trames par seconde (écran %d Hz, %d balayage%s par image)", cible, hz, n,
			n > 1 ? "s" : "");
	else if (hz == 0)
		SDL_Log("rythme : calé sur le son, jeu à %.4f trames par seconde, en attendant l'écran", cible);
	else
		SDL_Log("rythme : calé sur le son, jeu à %.4f trames par seconde (écran %d Hz)", cible, hz);
}

static void choisir_rythme(void)
{
	etat.frequence_choisie = ecran_frequence();
	etat.echecs = 0;
	if (!etat.hz_demande)
	{
		etat.hz_essai = 0;
		caler(etat.frequence_choisie);
	}
	else if (!etat.rythme_ecran || !regl.synchro_ecran)
		caler(0);                         /* gamescope change l'écran : l'essai vient ensuite (suivre_essai) */
}

/* gamescope : la fréquence qui convient au jeu ouvert. Il lui faut un peu plus d'une demi-seconde pour changer l'écran. */
static void demander_ecran(void)
{
	etat.hz_demande = regl.synchro_ecran ? cadence_gamescope_demander(frequence_cible()) : 0;
	etat.hz_essai = etat.hz_demande;
	etat.prochain_essai = SDL_GetTicks() + ATTENTE_ESSAI(etat.echecs);
	if (etat.hz_demande)
		SDL_Log("écran : %d Hz demandés à gamescope pour un jeu à %.2f images par seconde", etat.hz_demande, frequence_cible());
}

static void amorcer_son(void);

/* Repasse au rythme du son ; 'mesure' : les balayages par seconde mesurés (0 : sans chiffre) ; 'autre_frequence' : l'écran tourne
 * vraiment à une autre fréquence (sinon, il a seulement raté des balayages) */
static void refuser_ecran(const char *pourquoi, double mesure, int autre_frequence)
{
	const int hz = (int)(etat.hz_suppose + 0.5);
	if (mesure > 0)
		SDL_Log("rythme : %s (%.2f par seconde mesurées, %.2f voulues) : rythme du son", pourquoi, mesure,
			frequence_cible() * etat.balayages);
	else
		SDL_Log("rythme : %s : rythme du son", pourquoi);
	etat.rythme_ecran = 0;
	etat.balayages = 1;
	etat.ecran_refuse = ecran_frequence();
	etat.trop_rapides = 0;
	etat.hz_essai = 0;
	amorcer_son();
	if (++etat.echecs >= ESSAIS_MAX)
	{
		SDL_Log("rythme : %d essais sans succès, celui du son est gardé", etat.echecs);
		etat.hz_demande = 0;
		return;
	}
	if (!etat.hz_demande || !autre_frequence)
	{
		/* un accroc, ou un bureau qui finit d'installer la fenêtre : un autre essai, un peu plus tard */
		etat.hz_essai = hz;
		etat.prochain_essai = SDL_GetTicks() + ATTENTE_ESSAI(etat.echecs);
		return;
	}
	/* gamescope : Steam a pu réécrire sa fréquence en lançant le jeu ou en rendant la fenêtre : on redemande, dans les 30
	 * secondes. Plus tard, c'est le joueur qui en a choisi une dans le menu Performance : elle reste. */
	if (SDL_GetTicks() - etat.demande_depuis < 30000u)
		demander_ecran();
	else
	{
		SDL_Log("écran : une autre fréquence a été choisie, elle est gardée");
		etat.hz_demande = 0;
	}
}

/* À chaque trame jouée : l'essai de se caler sur l'écran, quand son heure est venue */
static void suivre_essai(void)
{
	if (etat.hz_essai && !etat.rythme_ecran && regl.synchro_ecran && etat.audio && !temps_hors_origine()
		&& (Sint32)(SDL_GetTicks() - etat.prochain_essai) >= 0)
	{
		caler(etat.hz_essai);
		amorcer_son();
	}
}

static int comparer_ecarts(const void *a, const void *b)
{
	const double x = *(const double *)a, y = *(const double *)b;
	return x < y ? -1 : x > y;
}

/* L'essai d'un écran : une image de plus, restée 'ecart' secondes ; rend 1 si l'écran ne tourne pas à ce qu'on croit ('mesure' :
 * en Hz) */
static int essai_refuse(double ecart, double *mesure)
{
	const double attendu = 1.0 / frequence_cible();
	if (etat.essai_ecran < 0)
		return 0;
	if (etat.essai_ecran++ < ESSAI_ATTENTE)
		return 0;
	const int n = etat.essai_ecran - ESSAI_ATTENTE;
	etat.essai_ecarts[n - 1] = ecart;
	if (n != 3 && n < ESSAI_MESURES)
		return 0;
	/* (triées sur place : à la troisième mesure, l'ordre de ces trois-là n'importe plus) */
	qsort(etat.essai_ecarts, (size_t)n, sizeof(etat.essai_ecarts[0]), comparer_ecarts);
	const double mediane = etat.essai_ecarts[n / 2];
	*mesure = mediane > 0 ? etat.balayages / mediane : 0.0;
	if (n == 3)
		return etat.essai_ecarts[2] < ESSAI_TROP_VITE * attendu;       /* toutes trop courtes */
	etat.essai_ecran = -1;
	return fabs(mediane - attendu) > ESSAI_TOLERANCE * attendu;
}

static void verifier_rythme(void)
{
	const int avant = etat.rythme_ecran;
	const double cible = frequence_cible() * etat.balayages;    /* en balayages par seconde */
	if (cadence_gamescope_relever())
	{
		/* un écran branché ou débranché : la demande est refaite pour lui */
		etat.demande_depuis = SDL_GetTicks();
		etat.echecs = 0;
		demander_ecran();
		caler(etat.hz_demande ? 0 : ecran_frequence());
		amorcer_son();
		return;
	}
	/* le débit réel des présentations : il attrape aussi un écran qui ne fait plus attendre (éteint, en veille, ou une
	 * synchro que le compositeur ignore), que la moyenne des intervalles ne voit pas */
	if (etat.rythme_ecran && etat.fenetre_t0 && etat.fenetre_n >= 100)
	{
		const double duree = (double)(SDL_GetPerformanceCounter() - etat.fenetre_t0) / SDL_GetPerformanceFrequency();
		const double debit = duree > 0 ? etat.fenetre_n / duree : 0;
		etat.fenetre_t0 = 0;
		if (fabs(debit - cible) / cible > 0.03)
		{
			refuser_ecran("l'écran ne tient pas le rythme", debit, 0);
			return;
		}
		if (!etat.debit_note && fabs(debit - cible) / cible <= TOLERANCE_ECRAN)
		{
			etat.debit_note = 1;
			SDL_Log("rythme : l'écran tient le rythme (%.2f par seconde mesurées, jeu à %+.2f %% de sa vitesse d'origine)", debit,
				100.0 * (debit - cible) / cible);
		}
		etat.echecs = 0;                  /* (deux secondes régulières : un accroc plus tard aura tous ses essais) */
	}
	if (etat.rythme_ecran && fabs(1.0 / etat.periode_ecran - cible) / cible > TOLERANCE_ECRAN)
	{
		refuser_ecran("l'écran tourne loin de la fréquence voulue", 1.0 / etat.periode_ecran, 1);
		return;
	}
	if (!etat.hz_demande && !etat.hz_essai && !etat.rythme_ecran && ecran_frequence() != etat.ecran_refuse
		&& ecran_frequence() != etat.frequence_choisie)
	{
		etat.ecran_refuse = 0;
		choisir_rythme();
		if (etat.rythme_ecran != avant)
			amorcer_son();
	}
}

/* La file du son : de la place jusqu'à la latence (au départ et après une pause) */
static void amorcer_son(void)
{
	etat.fenetre_t0 = 0;                  /* (au départ, après le menu ou une pause : une nouvelle fenêtre de mesure) */
	etat.derniere_image = 0;
	if (!etat.audio)
		return;
	SDL_ClearQueuedAudio(etat.audio);
	son_sortie_vider();
	const uint32_t octets = octets_latence();
	void *silence = calloc(1, octets);
	if (silence)
	{
		SDL_QueueAudio(etat.audio, silence, octets);
		free(silence);
	}
	temps_son_reprendre();                /* (lot F3) la suite remonte par un fondu */
	etat.son_suspendu = 0;
}

/* (lot F3) Pause et menu : la file finit par une descente de 20 ms vers le silence, au lieu de s'arrêter net */
static void suspendre_son(void)
{
	if (etat.son_suspendu)
		return;
	etat.son_suspendu = 1;
	if (!etat.audio)
		return;
	int16_t descente[2 * 4096];
	const size_t n = temps_son_eteindre(descente, 4096);
	if (n)
		SDL_QueueAudio(etat.audio, descente, (Uint32)(n * 4));
}

static void ouvrir_son(void)
{
	SDL_AudioSpec voulu, obtenu;
	SDL_zero(voulu);
	voulu.freq = 48000;
	voulu.format = AUDIO_S16SYS;
	voulu.channels = 2;
	voulu.samples = 512;
	etat.audio = SDL_OpenAudioDevice(NULL, 0, &voulu, &obtenu, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
	if (!etat.audio)
	{
		SDL_Log(TX("son : %s ; le jeu tourne sans son, au rythme de l'horloge du système", "sound: %s; the game runs without sound, timed by the system clock"), SDL_GetError());
		return;
	}
	etat.frequence = (uint32_t)obtenu.freq;
	etat.tampon_son = (uint32_t)obtenu.samples * 4u;
	son_sortie_preparer(machine->frequence_son, etat.frequence);
	SDL_Log("son : %d Hz, tampon de %d échantillons, latence visée %d ms", obtenu.freq, obtenu.samples,
		regl.latence_son);
	SDL_PauseAudioDevice(etat.audio, 0);
}

/* Le son de la trame : pris à la borne, rééchantillonné à la vitesse du jeu, mis dans la file */
static void file_son(void)
{
	float natif[8192];
	int16_t sortie[4096 * 2];
	size_t n;
	const int oscilloscope = regl.panneau_gauche == PANNEAU_OSCILLOSCOPE || regl.panneau_droit == PANNEAU_OSCILLOSCOPE;
	while ((n = machine->son(machine->contexte, natif, 8192)) > 0)
	{
		if (etat.jukebox)
			lecteur_son(natif, n);
		son_sortie_ajouter(natif, n);
		/* (lot F4) l'oscilloscope des panneaux : le flot natif, avant la vitesse et la sortie */
		if (oscilloscope)
			panneaux_son(natif, n);
	}
	if (!etat.audio)
		return;
	double vitesse = frequence_cible() / machine->frequence_trames;
	if (etat.rythme_ecran && !temps_hors_origine())
	{
		const double e_brut = ((double)SDL_GetQueuedAudioSize(etat.audio) - (double)octets_latence())
			/ (double)octets_latence();
		const double e = e_brut > 1.0 ? 1.0 : e_brut < -1.0 ? -1.0 : e_brut, a = fabs(e);
		const double correction = a <= 0.5 ? DRC_FIN * e
			: (e > 0 ? 1.0 : -1.0) * (DRC_FIN * 0.5 + (DRC_MAX - DRC_FIN * 0.5) * (a - 0.5) * 2.0);
		vitesse = 1.0 / (etat.periode_ecran * etat.balayages) / machine->frequence_trames * (1.0 + correction);
	}
	/* (lot F3) la vitesse, multipliée au mode : le son suit le jeu, ou s'efface par un fondu quand il est coupé */
	vitesse *= temps_facteur();
	son_sortie_produire(vitesse, (float)regl.volume / 100.0f);
	while ((n = son_sortie_prendre(sortie, 4096)) > 0)
	{
		temps_son_filtrer(sortie, n, SDL_GetQueuedAudioSize(etat.audio), etat.tampon_son);
		SDL_QueueAudio(etat.audio, sortie, (Uint32)(n * 4));
	}
}

static const frontal_police *police_borne(void)
{
	return machine->police ? machine->police(machine->contexte) : NULL;
}

/* La borne sait sauver sur disque et reprendre (lot F2a) */
static int sauvegardes_possibles(void)
{
	return machine->disque_ecrire && machine->disque_lire && machine->reprise_demander && machine->reprendre;
}

static menu_contexte contexte_menu(void)
{
	menu_contexte c;
	c.reglages = &regl;
	c.machine = machine;
	/* (une collection : la police de son premier jeu, dans tous les menus ; celle du jeu ouvert en attendant) */
	c.police = collection && vitrine_police(0) ? vitrine_police(0) : police_borne();
	c.rang = collection ? rang_jeu : 0;
	c.marque = 0;
	c.fiche = &fiche;
	c.sauvegardes = sauvegardes_possibles();
	c.image = temps_image() ? temps_image() : machine->image(machine->contexte);
	c.jukebox = juke.present ? &juke : NULL;
	c.jukebox_joue = etat.jukebox ? lecteur_joue() : -1;
	c.lecteur = NULL;
	c.n_jeux = collection ? collection->n : 0;
	/* (le jeu ouvert n'est « ouvert » qu'une fois sa borne lancée : au lancement, chaque jeu est à jouer) */
	c.jeu_ouvert = etat.trames != trames_ouverture ? rang_jeu : -1;
	c.noms_jeux = noms_jeux;
	c.roms_absentes = roms_absentes;
	c.collection = collection ? collection->nom : NULL;
	return c;
}

static int message_visible(void)
{
	return etat.message_fin && (Sint32)(etat.message_fin - SDL_GetTicks()) > 0;
}

/* L'image, le greffon, le menu, et la présentation */
static void dessiner(void)
{
	const Uint64 debut_dessin = SDL_GetPerformanceCounter();
	/* (lot F3) l'image d'avance du run-ahead, s'il en a préparé une pour cette trame */
	const uint32_t *pixels = temps_image() ? temps_image() : machine->image(machine->contexte);
	menu_contexte c = contexte_menu();
	if (etat.jukebox)
		c.lecteur = lecteur_voir();
	ecran_dessiner(pixels, machine->largeur, machine->hauteur, machine->aspect_l, machine->aspect_h);
	/* (lot F4) les panneaux de l'écran large ; les infos de la partie, seulement celles que la fiche sait lire */
	const panneaux_reglages cotes = { regl.panneau_gauche, regl.panneau_droit };
	if (panneaux_actifs(&cotes))
	{
		char lieu[64] = "";
		panneaux_infos infos = { lieu, -1, -1, -1, regl.langue };
		if (cotes.gauche == PANNEAU_INFOS || cotes.droite == PANNEAU_INFOS)
		{
			int64_t v = 0;
			if (!sauvegardes_lieu(lieu, sizeof(lieu)))
				lieu[0] = 0;
			if (infos_lire("score", &v))
				infos.score = (long)v;
			if (infos_lire("vies", &v))
				infos.vies = (int)v;
			if (infos_lire("ralenti", &v))
				infos.ralentissement = v != 0;
		}
		ecran_cotes(&cotes, &infos);
	}
	if (jeu->greffon && !menu_ouvert() && debug_montre())
		ecran_surcouche(jeu->greffon->surcouche(jeu->greffon->contexte));
	if ((etat.rembobine || temps_accelere_tenu() || message_visible()) && !menu_ouvert())
	{
		/* ce qui reste à rembobiner, l'accéléré (lot F3), ou le message du retour éclair, en haut à gauche de l'image */
		char texte[96];
		const SDL_Rect img = ecran_rectangle_image();
		const int dixiemes = (int)(rembobinage_trames() * 10.0 / frequence_cible());
		const int k = img.h >= 600 ? 3 : 2;
		if (etat.rembobine)
			snprintf(texte, sizeof(texte), T(T_REMBOBINAGE), dixiemes / 10, dixiemes % 10);
		else if (temps_accelere_tenu())
			snprintf(texte, sizeof(texte), T(T_ACCELERE_MESSAGE), temps_pourcent());
		else
			snprintf(texte, sizeof(texte), "%s", etat.message);
		const int l = ecran_texte_largeur(texte, k);
		ecran_panneau((SDL_Rect){ img.x + 8 * k, img.y + 8 * k, l + 8 * k, 12 * k }, 0xC0000000u);
		ecran_texte(img.x + 12 * k, img.y + 10 * k, k, 0xFFE040u, texte);
	}
	if (modes_actif() == MODE_DEFI && !menu_ouvert())
	{
		/* (les défis) ce qui se compte, en haut à droite de l'image */
		char texte[96];
		if (defis_ligne(texte, sizeof(texte)))
		{
			const SDL_Rect img = ecran_rectangle_image();
			const int k = img.h >= 900 ? 3 : 2, l = ecran_texte_largeur(texte, k);
			ecran_panneau((SDL_Rect){ img.x + img.w - l - 16 * k, img.y + 8 * k, l + 8 * k, 12 * k }, 0xA0000000u);
			ecran_texte(img.x + img.w - l - 12 * k, img.y + 10 * k, k, vitrine_accent(c.rang), texte);
		}
	}
	if (etat.carton_texte[0] && !menu_ouvert())
	{
		/* (bonus) le carton d'un mode : l'image assombrie, le texte au milieu */
		const SDL_Rect img = ecran_rectangle_image();
		const int k = img.h >= 900 ? 4 : img.h >= 600 ? 3 : 2;
		const int l = ecran_texte_largeur(etat.carton_texte, k);
		ecran_panneau(img, 0xC8000000u);
		ecran_texte(img.x + (img.w - l) / 2, img.y + img.h / 2 - 4 * k, k, 0xFFE040u, etat.carton_texte);
	}
	if (!menu_ouvert())
		debug_dessiner(c.police, vitrine_accent(c.rang), ecran_rectangle_image());
	if (etat.pause && !menu_ouvert() && !debug_ouvert())
	{
		const SDL_Rect img = ecran_rectangle_image();
		const int k = img.h / 320 > 1 ? img.h / 320 : 2, l = 8 * k * (int)strlen(T(T_PAUSE));
		ecran_panneau((SDL_Rect){ img.x + (img.w - l) / 2 - 5 * k, img.y + img.h / 2 - 5 * k, l + 10 * k, 18 * k }, 0xB0000000u);
		ecran_texte_borne(img.x + (img.w - l) / 2, img.y + img.h / 2, k, vitrine_accent(c.rang), 0, c.police, T(T_PAUSE));
	}
	if (menu_ouvert())
		menu_dessiner(&c);
	const Uint64 duree_dessin = SDL_GetPerformanceCounter() - debut_dessin;
	etat.dessins++;
	etat.dessin_ticks += duree_dessin;
	etat.dernier_dessin = duree_dessin;
	if (duree_dessin > etat.dessin_max)
		etat.dessin_max = duree_dessin;
}

static void presenter(void)
{
	ecran_presenter();
	const Uint64 t = SDL_GetPerformanceCounter();
	const double f = (double)SDL_GetPerformanceFrequency();
	if (etat.derniere_presentation)
	{
		const double ecart = (double)(t - etat.derniere_presentation) / f;
		const double balayage = etat.rythme_ecran ? 1.0 / (frequence_cible() * etat.balayages)
			: 1.0 / (ecran_frequence() > 0 ? ecran_frequence() : 60);
		/* calé sur l'écran, la présentation attend le balayage : huit de suite bien plus courtes, l'écran ne fait
		 * plus attendre (une_trame repasse alors au rythme du son sans attendre la vérification suivante) */
		if (etat.rythme_ecran && !menu_ouvert() && !etat.pause)
			etat.trop_rapides = ecart < 0.25 * balayage ? etat.trop_rapides + 1 : 0;
		/* en jeu : combien de balayages chaque image est restée à l'écran (0 : moins d'un demi) */
		if (!menu_ouvert() && !etat.pause && etat.trames > 110)
		{
			int n = (int)(ecart / balayage + 0.5);
			n = n < 0 ? 0 : n > 4 ? 4 : n;
			etat.intervalles[n]++;
		}
	}
	if (!menu_ouvert() && !etat.pause)
	{
		if (!etat.fenetre_t0)
		{
			etat.fenetre_t0 = t;
			etat.fenetre_n = 0;
		}
		else
			etat.fenetre_n++;
	}
	etat.presentations++;
	/* (refonte) les aperçus des départs : calculés à côté, une fois le jeu à l'écran */
	/* (les vitrines d'abord, courtes, puis les aperçus du jeu ouvert ; un seul calcul à la fois) */
	if (etat.presentations >= 30 && !vitrines_suivre() && !etat.apercus_lances && etat.trames != trames_ouverture)
	{
		etat.apercus_lances = 1;
		apercus_lancer(regl.roms);
	}
	etat.derniere_presentation = t;
}

/* ---- le script d'essai ---- */

static int essai_nom(const char *nom)
{
	const SDL_GameControllerButton b = SDL_GameControllerGetButtonFromString(nom);
	if (b != SDL_CONTROLLER_BUTTON_INVALID)
		return (int)b;
	char axe[64];
	snprintf(axe, sizeof(axe), "%s", nom);
	const size_t n = strlen(axe);
	const int signe = n > 0 && (axe[n - 1] == '-' || axe[n - 1] == '+') ? axe[n - 1] : 0;
	if (signe)
		axe[n - 1] = 0;
	const SDL_GameControllerAxis x = SDL_GameControllerGetAxisFromString(axe);
	if (x == SDL_CONTROLLER_AXIS_INVALID)
	{
		fprintf(stderr, "essai : « %s » n'est ni un bouton ni un axe\n", nom);
		exit(2);
	}
	/* 100 + 2 × axe, + 1 pour le sens négatif */
	return 100 + 2 * (int)x + (signe == '-' ? 1 : 0);
}

static void lire_essai(const char *chemin)
{
	FILE *f = fopen(chemin, "r");
	char ligne[600];
	if (!f)
	{
		fprintf(stderr, "essai : %s introuvable\n", chemin);
		exit(2);
	}
	while (fgets(ligne, sizeof(ligne), f))
	{
		essai_geste g;
		char quoi[32], arg[500];
		unsigned ms = 0, duree = 100;
		memset(&g, 0, sizeof(g));
		g.boutons[0] = g.boutons[1] = -1;
		if (ligne[0] == '#' || sscanf(ligne, "%u %31s %499s %u", &ms, quoi, arg, &duree) < 3)
			continue;
		g.ms = ms;
		g.duree = duree;
		if (!strncmp(quoi, "roms_", 5))
		{
			if (n_gestes_roms < 32)
			{
				gestes_roms[n_gestes_roms].ms = ms;
				gestes_roms[n_gestes_roms].quoi = quoi[5];
				gestes_roms[n_gestes_roms].touche = quoi[5] == 't' ? (int)SDL_GetScancodeFromName(arg) : 0;
				snprintf(gestes_roms[n_gestes_roms++].chemin, sizeof(gestes_roms[0].chemin), "%s", arg);
			}
			continue;
		}
		if (!strcmp(quoi, "capture"))
			snprintf(g.capture, sizeof(g.capture), "%s", arg);
		else if (!strcmp(quoi, "manette"))
		{
			if (!strcmp(arg, "xbox")) entrees_essai_famille(FAMILLE_XBOX);
			else if (!strcmp(arg, "playstation")) entrees_essai_famille(FAMILLE_PLAYSTATION);
			else if (!strcmp(arg, "deck")) entrees_essai_famille(FAMILLE_DECK);
			else
			{
				fprintf(stderr, "essai : famille de manette « %s » inconnue (xbox, playstation, deck)\n", arg);
				exit(2);
			}
			continue;
		}
		else if (!strcmp(quoi, "touche"))
		{
			g.touche = (int)SDL_GetScancodeFromName(arg);
			if (g.touche <= 0)
			{
				fprintf(stderr, "essai : touche « %s » inconnue\n", arg);
				exit(2);
			}
		}
		else if (!strcmp(quoi, "appuyer"))
		{
			char *plus = strchr(arg, '+');
			if (plus && plus[1])
				*plus = 0;
			else
				plus = NULL;
			g.boutons[0] = essai_nom(arg);
			if (plus)
				g.boutons[1] = essai_nom(plus + 1);
		}
		else
		{
			fprintf(stderr, "essai : geste « %s » inconnu\n", quoi);
			exit(2);
		}
		etat.gestes = (essai_geste *)realloc(etat.gestes, (size_t)(etat.n_gestes + 1) * sizeof(essai_geste));
		etat.gestes[etat.n_gestes++] = g;
	}
	fclose(f);
}


/* Les millisecondes depuis la première trame montrée (le temps du script d'essai) */
static unsigned essai_ms(void)
{
	return etat.depart_essai ? (unsigned)((SDL_GetPerformanceCounter() - etat.depart_essai) * 1000
		/ SDL_GetPerformanceFrequency()) : 0u;
}

static void jouer_essai(void)
{
	if (!etat.essai)
		return;
	if (!etat.depart_essai)
		etat.depart_essai = SDL_GetPerformanceCounter();
	const Uint32 ms = essai_ms();
	uint8_t boutons[SDL_CONTROLLER_BUTTON_MAX] = { 0 }, touches[SDL_NUM_SCANCODES] = { 0 };
	int16_t axes[SDL_CONTROLLER_AXIS_MAX] = { 0 };
	for (int i = 0; i < etat.n_gestes; i++)
	{
		const essai_geste *g = &etat.gestes[i];
		if (g->capture[0])
		{
			if (i >= etat.prochain_capture && ms >= g->ms)
			{
				dessiner();
				if (ecran_capture(g->capture) == 0)
					fprintf(stderr, "essai : capture %s (%u ms)\n", g->capture, ms);
				etat.prochain_capture = i + 1;
			}
			continue;
		}
		if (ms < g->ms || ms >= g->ms + g->duree)
			continue;
		if (g->touche > 0)
			touches[g->touche] = 1;
		for (int k = 0; k < 2; k++)
		{
			const int b = g->boutons[k];
			if (b >= 0 && b < 100)
				boutons[b] = 1;
			else if (b >= 100)
				axes[(b - 100) / 2] = (b - 100) % 2 ? -32768 : 32767;
		}
	}
	entrees_essai_poser(boutons, axes, touches);
}

/* ---- évènements et menu ---- */

/* Le processeur de la borne, plus rapide (du facteur de la fiche, [temps]) ou d'origine ; une partie sans
 * ralentissements a ses records à part */
static void appliquer_processeur(void)
{
	if (!machine->accelerer)
		return;
	const int facteur = regl.sans_ralentissements && fiche.temps.facteur > 1 ? (int)fiche.temps.facteur : 1;
	machine->accelerer(machine->contexte, facteur);
	if (facteur > 1)
		scores_marquer("sans-ralentissements");
}

/* Les gains des puces du son réglables à part (en dB dans les réglages, linéaires pour la machine) */
static void appliquer_gains(void)
{
	float gains[FRONTAL_PUCES_SON];
	const int n = machine->n_puces_son < FRONTAL_PUCES_SON ? machine->n_puces_son : FRONTAL_PUCES_SON;
	if (!machine->gains_son || !machine->puces_son || n <= 0)
		return;
	for (int i = 0; i < n; i++)
		gains[i] = regl.volume_puce[i] == VOLUME_MUET ? 0.0f : powf(10.0f, (float)regl.volume_puce[i] / 20.0f);
	machine->gains_son(machine->contexte, gains, n);
}

/* Un message court en haut de l'image, pendant deux secondes */
/* (bonus) le dossier des données du joueur, pour les captures */
static char dossier_donnees[1024];

static void message(const char *texte);

/* La capture d'écran (F9, ou la ligne du menu Image) : l'image exacte de la borne, en PNG, dans DONNÉES/captures/ */
static void prendre_capture(void)
{
	char chemin[1200], erreur[200], texte[256];
	if (capture_prendre(machine, dossier_donnees, 2, chemin, sizeof(chemin), erreur, sizeof(erreur)) == 0)
	{
		const char *nom = strrchr(chemin, '/');
		snprintf(texte, sizeof(texte), T(T_CAPTURE_FAITE), nom ? nom + 1 : chemin);
		message(texte);
	}
	else
	{
		fprintf(stderr, "capture : %s\n", erreur);
		message(T(T_CAPTURE_RATEE));
	}
}

static void message(const char *texte)
{
	snprintf(etat.message, sizeof(etat.message), "%.95s", texte);
	etat.message_fin = (SDL_GetTicks() + 2000u) | 1u;
}

/* L'équipement instantané et la vitesse demandés (Select + Y, Select + X), posés quand c'est possible : après la trame,
 * ou tout de suite en pause (la borne attend au même point), avec leur message */
static void poser_equipement(void)
{
	uint32_t vitesse = 0;
	const int fait = equiper_trame(&vitesse);
	if (!fait)
		return;
	if (!etat.marque_equipement)
	{
		etat.marque_equipement = 1;
		scores_marquer("equipement");
	}
	if (fait & EQUIPE_VITESSE)
	{
		char nom[32], texte[64];
		recettes_nom_vitesse(vitesse, nom, sizeof(nom));
		snprintf(texte, sizeof(texte), T(T_VITESSE_VAISSEAU), nom);
		message(texte);
	}
	else
		message(T(fait & EQUIPE_LASER ? T_LASER_SUIVANT : T_EQUIPE));
}

/* (lot F4) La présentation de l'image d'après les réglages ; la rotation du joueur s'ajoute à celle de la borne */
static void regler_presentation(void)
{
	const presentation_reglages p = { (machine->rotation + regl.rotation) % 360, regl.balayage, regl.masque,
		regl.courbure, regl.theme, regl.lissage };
	presentation_regler(&p);
}

/* ---- (bonus) le jukebox ----
 * La partie est gardée comme pour Continuer (son état au point de reprise, dans la mémoire), la borne redémarre dans le
 * lieu calme de [son] (ses interrupteurs, le départ du joueur 2 qui fige l'attente), et les commandes vont droit au
 * verrou du son. En sortant, la partie reprend de son point de reprise, comme un chargement. */

static void jukebox_ouvrir(void)
{
	char erreur[256];
	if (etat.jukebox || !juke.present || !machine->son_commande || !machine->disque_ecrire || !machine->reprendre
		|| etat.sauver_vers >= 0 || etat.quitte_en_cours || rembobinage_en_cours() || modes_actif())
		return;
	/* l'état de la partie au prochain point de reprise (quelques trames, sans image ni son) */
	if (!frontal_coeur_demander_reprise())
		return;
	int pris = 0;
	for (int k = 0; k < 600 && !pris; k++)
	{
		int code = 0;
		float perdu[8192];
		if (!frontal_coeur_trame(&code))
			break;
		while (machine->son(machine->contexte, perdu, 8192) > 0)
			continue;
		if (frontal_coeur_au_point_de_reprise())
		{
			frontal_sections s;
			sections_ouvrir(&s);
			machine->disque_ecrire(machine->contexte, &s);
			free(etat.jukebox_bloc);
			etat.jukebox_bloc = sections_prendre(&s, &etat.jukebox_taille);
			pris = etat.jukebox_bloc != NULL;
		}
	}
	if (!pris)
	{
		fprintf(stderr, "jukebox : pas de point de reprise en 600 trames\n");
		return;
	}
	/* la borne du jukebox : hors partie (rien du suivi de la partie), au plus vite jusqu'à ce qu'elle soit prête */
	frontal_hors_partie(1);
	if (frontal_coeur_ouvrir(machine, juke.dsw_calme) != 0)
	{
		frontal_hors_partie(0);
		if (frontal_coeur_ouvrir_reprise(machine, reglages_dsw(&regl), etat.jukebox_bloc, etat.jukebox_taille, erreur,
			sizeof(erreur)) != 0)
			etat.remise = 1;
		return;
	}
	const uint32_t zero[FRONTAL_JOUEURS] = { 0, 0 };
	machine->entrees(machine->contexte, zero, 0);
	appliquer_gains();
	etat.depuis = juke.pret;
	etat.jukebox = 1;
	lecteur_ouvrir(&juke, machine);
	fprintf(stderr, "jukebox : ouvert (état de la partie gardé, %zu octets)\n", etat.jukebox_taille);
}

/* Repart d'un départ de l'entraînement, ou (depart < 0) juste avant un boss ; rend 0 s'il est refusé */
static int partir(int depart, int boss)
{
	frontal_recettes_choix c;
	recettes_defaut(&c);
	c.depart = depart;
	if (depart < 0)
		etat.debug_boss = boss;
	else if (!modes_choisir_depart(&c))
		return 0;
	etat.remise = 1;
	return 1;
}

static void jukebox_fermer(void)
{
	char erreur[256];
	if (!etat.jukebox)
		return;
	etat.jukebox = 0;
	lecteur_fermer();
	etat.depuis = etat.depuis_ligne;
	frontal_hors_partie(0);
	if (frontal_coeur_ouvrir_reprise(machine, reglages_dsw(&regl), etat.jukebox_bloc, etat.jukebox_taille, erreur,
		sizeof(erreur)) != 0)
	{
		/* (ne devrait pas arriver : l'état vient d'être pris) la borne repart de zéro */
		fprintf(stderr, "jukebox : la partie ne revient pas : %s\n", erreur);
		etat.remise = 1;
	}
	free(etat.jukebox_bloc);
	etat.jukebox_bloc = NULL;
	/* les états en mémoire d'avant ne valent plus (la pile de la borne a changé de place) */
	rembobinage_oublier();
	etat.eclair_present = 0;
	temps_image_oublier();
	appliquer_processeur();
	appliquer_gains();
	amorcer_son();
	fprintf(stderr, "jukebox : fermé, la partie reprend (depuis la trame %u)\n", frontal_coeur_numero());
}

static void appliquer(int drapeaux)
{
	if (drapeaux & MENU_IMAGE)
	{
		regler_presentation();
		if (ecran_est_plein() != regl.plein_ecran)
		{
			ecran_plein_ecran(regl.plein_ecran);
			etat.ecran_refuse = 0;
			choisir_rythme();             /* (le plein écran a pu prendre un mode à lui) */
		}
		ecran_echelle(regl.echelle);
		ecran_lissage(regl.lissage);
		ecran_synchro(regl.synchro_ecran);
	}
	if (drapeaux & MENU_TEMPS)
	{
		temps_regler(regl.vitesse, regl.vitesse_acceleree, regl.run_ahead);
		choisir_rythme();
		appliquer_processeur();
	}
	if (drapeaux & MENU_DSW)
	{
		const uint32_t dsw = reglages_dsw(&regl);
		machine->poser_dsw(machine->contexte, dsw);
		for (int d = 0; d < machine->n_dips; d++)
			if (machine->dips[d].change_le_jeu && regl.dip_choix[d] != 0)
				scores_marquer(machine->dips[d].cle);
	}
	if (drapeaux & MENU_SON)
	{
		appliquer_gains();
		amorcer_son();
	}
	if (drapeaux & MENU_ECRIRE)
		reglages_ecrire(&regl);
	if (drapeaux & MENU_REMISE)
		etat.remise = 1;
	if (drapeaux & MENU_QUITTER)
		etat.quitter = 1;
	if (drapeaux & MENU_MARQUER)
		etat.eclair_a_marquer = 1;
	if (drapeaux & MENU_CAPTURE)
		prendre_capture();
	if (drapeaux & MENU_JUKEBOX)
		jukebox_ouvrir();
	if ((drapeaux & MENU_LECTEUR) && etat.jukebox)
	{
		int entree;
		const int geste = menu_lecteur(&entree);
		lecteur_geste(geste, entree);
	}
	if ((drapeaux & MENU_JUKEBOX_FIN) && etat.jukebox)
		jukebox_fermer();
	if (drapeaux & MENU_PARTIR)
	{
		/* (un boss dont le départ n'est pas encore prêt : le début de son niveau) */
		int boss = 0;
		const int niveau = menu_destination(&boss);
		partir(boss && boss_pret(niveau) ? -1 : boss_niveau(niveau), niveau);
	}
	if (drapeaux & MENU_JEU)
	{
		/* (la collection) le même jeu : au lancement, sa partie gardée est proposée ; sinon la partie reprend. Un autre :
		 * on quitte celui-ci comme en quittant (sa partie gardée), puis l'autre s'ouvre */
		const int vers = menu_jeu_choisi();
		if (vers == rang_jeu)
		{
			if (etat.trames == trames_ouverture && sauvegardes_possibles() && sauvegardes_entete(SAUVEGARDE_CONTINUER))
				menu_ouvrir_continuer();
		}
		else if (collection && vers >= 0 && vers < collection->n)
		{
			changer_vers = vers;
			etat.quitter = 1;
		}
	}
	if ((drapeaux & MENU_SAUVER) && sauvegardes_possibles() && frontal_coeur_demander_reprise())
	{
		/* l'état s'écrira au prochain point de reprise (quelques trames au plus) */
		etat.sauver_vers = menu_emplacement();
		message(T(T_SAUVEGARDE_ATTENTE));
	}
	if ((drapeaux & MENU_CHARGER) && sauvegardes_possibles())
	{
		etat.charger_depuis = menu_emplacement();
		etat.remise = 1;
	}
	if (drapeaux & MENU_FERME)
	{
		entrees_ignorer_jusqu_au_relachement();
		amorcer_son();
		fprintf(stderr, "menu fermé (%u ms)\n", essai_ms());
	}
}

/* ---- la barre de debug ---- */

static void marquer_entrainement(void);

static const char *destination_nom(int i, int langue)
{
	static char t[96];
	const int departs = recettes_n_departs();
	if (i < departs)
		recettes_nom_depart(i, t, sizeof(t));
	else if (boss_pret(i - departs))
		snprintf(t, sizeof(t), "%s %s", langue ? "boss," : "boss,", boss_nom(i - departs, langue));
	else
		return NULL;
	return t;
}

static void basculer_debug(void)
{
	if (debug_ouvert())
	{
		debug_fermer();
		etat.pause = etat.debug_pause;
		return;
	}
	etat.debug_pause = etat.pause;
	etat.pause = 1;
	debug_ouvrir();
}

static void traiter_debug(void)
{
	const int d = debug_traiter();
	if (d & DEBUG_FERMER)
	{
		basculer_debug();
		return;
	}
	if (d & DEBUG_COURIR)
		etat.pause = !debug_court();
	if (d & DEBUG_IMAGE)
		temps_pas_demander();
	if (d & DEBUG_RECULER)
		etat.debug_recule = 1;
	if (d & DEBUG_VITESSE)
		temps_regler(debug_vitesse() ? debug_vitesse() : regl.vitesse, regl.vitesse_acceleree, regl.run_ahead);
	if (d & DEBUG_INVULNERABLE)
	{
		uint32_t dsw = reglages_dsw(&regl);
		char oui[] = "invulnerable=oui";
		if (debug_invulnerable())
			fiche_f4_interrupteurs_sur(machine, oui, &dsw);
		machine->poser_dsw(machine->contexte, dsw);
	}
	if (d & DEBUG_CHANGE)
		marquer_entrainement();
	if (d & DEBUG_ALLER)
	{
		const int i = debug_destination(), departs = recettes_n_departs();
		if (!partir(i < departs ? i : -1, i - departs))
			return;
		basculer_debug();
		etat.pause = 0;
	}
}

static void evenements(void)
{
	SDL_Event e;
	while (SDL_PollEvent(&e))
	{
		if (e.type == SDL_QUIT)
			etat.quitter = 1;
		else if (e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_DISPLAY_CHANGED)
			choisir_rythme();
		else if (e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_FOCUS_GAINED)
		{
			etat.demande_depuis = SDL_GetTicks();       /* (Steam réécrit parfois sa fréquence à ce moment) */
		}
		else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_RIGHT && !menu_ouvert() && !etat.essai)
		{
			if (debug_ouvert())
				basculer_debug();
			menu_ouvrir();
			fprintf(stderr, "menu ouvert (souris)\n");
			continue;
		}
		entrees_evenement(&e);
	}
	if (menu_ouvert())
	{
		const menu_contexte c = contexte_menu();
		const int drapeaux = menu_traiter(&c);
		int rang;
		const int son = menu_son(&rang);
		menu_audio_regler(etat.audio ? regl.volume / 100.0 : 0, regl.sons_menu, regl.son_carrousel);
		if (son >= 0)
			menu_audio_bruit(rang, son);
		appliquer(drapeaux);
		return;
	}
	/* Départ met en pause en pleine partie, sauf là où le jeu l'attend (pause_depart de la fiche) */
	entrees_depart_pause(infos_depart_met_en_pause());
	entrees_relever();
	if (entrees_vient_d_appuyer(ACT_MENU))
	{
		if (debug_ouvert())
			basculer_debug();
		menu_ouvrir();
		fprintf(stderr, "menu ouvert (%u ms)\n", essai_ms());
		return;
	}
	if (entrees_vient_d_appuyer(ACT_PAUSE))
		etat.pause = !etat.pause;
	/* (lot F3) le temps : en pause, l'accéléré ou « image suivante » avance d'une image ; en jeu, l'accéléré tenu */
	if (etat.pause && (entrees_vient_d_appuyer(ACT_IMAGE_SUIVANTE) || entrees_vient_d_appuyer(ACT_ACCELERER)))
		temps_pas_demander();
	temps_accelerer(!etat.pause && entrees_tenue(ACT_ACCELERER));
	const int plus = entrees_vient_d_appuyer(ACT_PLUS_VITE), moins = entrees_vient_d_appuyer(ACT_MOINS_VITE);
	if (plus != moins)
	{
		char texte[64];
		regl.vitesse += plus ? 25 : -25;
		regl.vitesse = regl.vitesse < TEMPS_VITESSE_MIN ? TEMPS_VITESSE_MIN : regl.vitesse > TEMPS_VITESSE_MAX
			? TEMPS_VITESSE_MAX : regl.vitesse;
		temps_regler(regl.vitesse, regl.vitesse_acceleree, regl.run_ahead);
		reglages_ecrire(&regl);
		snprintf(texte, sizeof(texte), T(T_VITESSE_MESSAGE), regl.vitesse);
		message(texte);
	}
	if (entrees_vient_d_appuyer(ACT_REINITIALISER))
		etat.remise = 1;
	/* la sauvegarde rapide : en partie seulement, au prochain point de reprise */
	if (entrees_vient_d_appuyer(ACT_SAUVER_RAPIDE) && sauvegardes_possibles())
	{
		if (!infos_en_partie())
			message(T(T_PAS_DE_PARTIE));
		else if (hors_partie_possible() && frontal_coeur_demander_reprise())
		{
			etat.sauver_vers = SAUVEGARDE_RAPIDE;
			message(T(T_SAUVEGARDE_ATTENTE));
		}
	}
	/* le chargement rapide : comme un emplacement du menu */
	if (entrees_vient_d_appuyer(ACT_CHARGER_RAPIDE) && sauvegardes_possibles())
	{
		if (!sauvegardes_entete(SAUVEGARDE_RAPIDE))
			message(T(T_RAPIDE_VIDE));
		else if (hors_partie_possible())
		{
			etat.charger_depuis = SAUVEGARDE_RAPIDE;
			etat.remise = 1;
		}
	}
	/* l'équipement instantané et la vitesse du vaisseau : posés à la trame, ou dès que le vaisseau est prêt */
	const int equipe = entrees_vient_d_appuyer(ACT_EQUIPER) ? equiper_demander() : EQUIPER_ABSENT;
	const int vaisseau = entrees_vient_d_appuyer(ACT_VITESSE_VAISSEAU) ? equiper_demander_vitesse() : EQUIPER_ABSENT;
	if (equipe == EQUIPER_HORS_PARTIE || vaisseau == EQUIPER_HORS_PARTIE)
		message(T(T_PAS_DE_PARTIE));
	else if ((equipe == EQUIPER_EN_ATTENTE || vaisseau == EQUIPER_EN_ATTENTE) && !infos_condition(&fiche.equiper.si, 1))
		message(T(T_EQUIPE_ATTENTE));
	if (etat.pause)
		poser_equipement();
	if (entrees_vient_d_appuyer(ACT_CAPTURE))
		prendre_capture();
	if (debug_ouvert())
		traiter_debug();
	if (entrees_vient_d_appuyer(ACT_DEBUG))
		basculer_debug();
	if (entrees_vient_d_appuyer(ACT_PLEIN_ECRAN))
	{
		regl.plein_ecran = !regl.plein_ecran;
		appliquer(MENU_IMAGE | MENU_ECRIRE);
	}
	if (entrees_vient_d_appuyer(ACT_ECHELLE))
	{
		regl.echelle = (regl.echelle + 1) % 3;
		appliquer(MENU_IMAGE | MENU_ECRIRE);
	}
}

static void verifier_duree(void)
{
	if (etat.duree > 0 && (double)(SDL_GetPerformanceCounter() - etat.depart) / SDL_GetPerformanceFrequency()
		>= etat.duree)
		etat.quitter = 1;
}

/* ---- une trame ---- */

static void attendre_rythme(int *en_retard)
{
	*en_retard = 0;
	if (etat.rythme_ecran && !temps_hors_origine())
	{
		/* la présentation attend le balayage. Après des balayages ratés que la correction du son ne rattrape pas, la file est
		 * presque vide : l'image suivante est sautée, pour que le son ne manque pas (la précédente est restée deux fois) */
		*en_retard = etat.audio && SDL_GetQueuedAudioSize(etat.audio) < octets_latence() / 5;
		return;
	}
	if (etat.audio)
	{
		Uint32 file = SDL_GetQueuedAudioSize(etat.audio);
		if (file < octets_latence() / 2)
			*en_retard = 1;
		while (file > octets_latence() && !etat.quitter)
		{
			SDL_Delay(1);
			file = SDL_GetQueuedAudioSize(etat.audio);
		}
		return;
	}
	const Uint64 periode = (Uint64)(SDL_GetPerformanceFrequency() / (frequence_cible() * temps_facteur()));
	etat.prochaine += periode;
	Uint64 maintenant = SDL_GetPerformanceCounter();
	if (maintenant > etat.prochaine + 4 * periode)
		etat.prochaine = maintenant;
	else if (maintenant > etat.prochaine)
		*en_retard = 1;
	while (maintenant < etat.prochaine)
	{
		const Uint64 reste_ms = (etat.prochaine - maintenant) * 1000 / SDL_GetPerformanceFrequency();
		if (reste_ms > 1)
			SDL_Delay((Uint32)(reste_ms - 1));
		maintenant = SDL_GetPerformanceCounter();
	}
}

/* ---- l'entraînement ---- */

static void marquer_entrainement(void)
{
	if (!etat.marque_entrainement)
	{
		etat.marque_entrainement = 1;
		scores_marquer("entrainement");
	}
}

/* Le retour éclair : le passage marqué est l'état en mémoire de cette trame (entrées posées) */
static void eclair_marquer(void)
{
	const size_t n = frontal_coeur_etat_taille();
	if (!n)
		return;
	if (n > etat.eclair_taille)
	{
		void *p = realloc(etat.eclair, n);
		if (!p)
			return;
		etat.eclair = p;
		etat.eclair_taille = n;
	}
	if (frontal_coeur_etat_sauver(etat.eclair, etat.eclair_taille) == 0)
	{
		etat.eclair_present = 1;
		etat.essais = etat.reussis = 0;
		etat.suivi = 0;
		message(T(T_PASSAGE_MARQUE));
	}
}

static void eclair_revenir(uint32_t numero)
{
	char texte[96];
	if (!etat.eclair_present || frontal_coeur_etat_restaurer(etat.eclair, etat.eclair_taille) != 0)
		return;
	rembobinage_oublier();                /* l'historique d'après n'a plus cours */
	marquer_entrainement();
	etat.essais++;
	etat.suivi = 1;
	etat.suivi_depuis = numero;
	snprintf(texte, sizeof(texte), T(T_ESSAI_N), etat.essais, etat.reussis);
	message(texte);
}

/* Un essai est réussi quand le joueur reste en jeu 10 secondes après le retour (le moment « en_jeu » de la fiche) */
static void eclair_suivre(uint32_t numero)
{
	const frontal_moment *m = fiche.entrainement.en_vie.present ? &fiche.entrainement.en_vie : &fiche.entrainement.en_jeu;
	if (!etat.suivi || !m->present)
		return;
	const uint32_t v = fiche_lire_memoire(machine, m->adresse, m->taille);
	if (v != m->valeur && numero > etat.suivi_depuis + 2)
		etat.suivi = 0;                   /* perdu : l'essai ne compte pas */
	else if (numero >= etat.suivi_depuis + (uint32_t)(10.0 * machine->frequence_trames))
	{
		char texte[96];
		etat.suivi = 0;
		etat.reussis++;
		snprintf(texte, sizeof(texte), T(T_ESSAI_N), etat.essais, etat.reussis);
		message(texte);
	}
}

/* La borne s'est arrêtée à son point de reprise, à notre demande : l'état est écrit (rien de la pile C n'en fait
 * partie), puis la trame continue */
static void sauver_au_point_de_reprise(void)
{
	char erreur[256], texte[96];
	if (etat.sauver_vers < 0)
		return;
	const int n = etat.sauver_vers;
	etat.sauver_vers = -1;
	if (sauvegardes_ecrire(n, machine->image(machine->contexte), frontal_coeur_numero(), scores_marque(), erreur,
		sizeof(erreur)) != 0)
	{
		fprintf(stderr, "sauvegarde : %s\n", erreur);
		snprintf(texte, sizeof(texte), "%.95s", erreur);
	}
	else if (n == SAUVEGARDE_RAPIDE)
		snprintf(texte, sizeof(texte), "%s", T(T_RAPIDE_SAUVE));
	else
		snprintf(texte, sizeof(texte), T(T_SAUVEGARDE_FAITE), n);
	if (n != SAUVEGARDE_CONTINUER)
		message(texte);
}

/* ---- le temps (lot F3) ---- */

static int hors_partie_possible(void)
{
	/* ni une sauvegarde qui attend son point de reprise (ou le cherche en quittant), ni le rembobinage, ni le menu */
	return etat.sauver_vers < 0 && !etat.quitte_en_cours && !rembobinage_en_cours() && !menu_ouvert();
}

/* La partie ralentie est marquée (ses records à part), une fois par partie */
static void marquer_temps(void)
{
	if (temps_facteur() < 1.0 && !etat.marque_ralenti)
	{
		etat.marque_ralenti = 1;
		scores_marquer("ralenti");
	}
}

static void montrer_image(void)
{
	/* calé sur un écran plus rapide que le jeu : la même image, le nombre de balayages qu'il faut */
	const int cale = etat.rythme_ecran && !temps_hors_origine() && !etat.pause, n = cale ? etat.balayages : 1;
	/* une image restée un balayage de trop : la suivante en reste un de moins, et le jeu garde sa vitesse */
	const int rendus = cale && n > 1 && etat.essai_ecran < 0 ? (etat.balayages_en_trop < n - 1 ? etat.balayages_en_trop : n - 1) : 0;
	for (int i = 0; i < n - rendus; i++)
	{
		dessiner();
		presenter();
	}
	etat.sautees = 0;
	if (!cale)
	{
		etat.derniere_image = 0;
		return;
	}
	const Uint64 t = etat.derniere_presentation;
	const double ecart = etat.derniere_image ? (double)(t - etat.derniere_image) / (double)SDL_GetPerformanceFrequency() : 0.0;
	double hz = 0;
	etat.derniere_image = t;
	/* (compté depuis ce que cette image devait durer, balayages rendus compris) */
	etat.balayages_en_trop = ecart > 0 && ecart < 8 * etat.periode_ecran * n
		? (int)(ecart / etat.periode_ecran + 0.5) - (n - rendus) : 0;
	if (etat.balayages_en_trop < 0)
		etat.balayages_en_trop = 0;
	if (!rendus && fabs(ecart - etat.periode_ecran * n) < PERIODE_TOLERANCE * etat.periode_ecran * n)
		etat.periode_ecran += 0.02 * (ecart / n - etat.periode_ecran);
	if (ecart > 0 && essai_refuse(ecart, &hz))
		refuser_ecran("l'écran ne tourne pas à la fréquence attendue", hz, 1);
	else if (etat.trop_rapides >= 8 * n)
		refuser_ecran("huit images de suite en moins d'un quart de balayage, l'écran ne fait plus attendre", 0, 0);
}

/* Une trame de la borne ; si elle s'arrête en route à son point de reprise (une sauvegarde demandée), l'état y est
 * écrit et la trame va au bout */
static uint32_t trame_de_la_borne(int *code)
{
	uint32_t numero = frontal_coeur_trame(code);
	while (numero && frontal_coeur_au_point_de_reprise())
	{
		sauver_au_point_de_reprise();
		numero = frontal_coeur_trame(code);
	}
	return numero;
}

/* (bonus) Boss rush : la borne repart de l'état gardé juste avant le boss en cours (boss.h). Rend 0, ou -1. */
static int reprendre_boss(int i)
{
	char erreur[300] = "";
	size_t taille = 0;
	uint8_t *bloc = boss_etat(i, &taille, erreur, sizeof(erreur));
	const int code = bloc ? frontal_coeur_ouvrir_reprise(machine, reglages_dsw(&regl), bloc, taille, erreur, sizeof(erreur))
		: -1;
	free(bloc);
	if (code != 0)
	{
		fprintf(stderr, "boss rush : %s\n", erreur);
		message(erreur);
		return -1;
	}
	fprintf(stderr, "mode : boss %d, repris au VBLANK %u\n", i + 1, frontal_coeur_numero());
	/* l'état rapporte les interrupteurs du calcul : ceux du joueur reviennent */
	machine->poser_dsw(machine->contexte, reglages_dsw(&regl));
	if (modes_actif())
		modes_boss_repris();
	etat.boss_a_choisir = modes_actif() == MODE_BOSS;
	recettes_mise_sous_tension();
	recettes_partie_commencee();
	succes_mise_sous_tension();
	equiper_oublier();
	/* les états en mémoire d'avant ne valent plus (la pile de la borne a changé de place) */
	rembobinage_oublier();
	etat.eclair_present = 0;
	temps_image_oublier();
	return 0;
}

/* (bonus) Le boss rush entre deux départs : le carton « Boss suivant » quelques secondes sur l'image figée (ou rien,
 * après une mort), puis le départ suivant */
static void attendre_carton(void)
{
	suspendre_son();
	if (modes_actif())
	{
		jouer_essai();
		evenements();
		montrer_image();
		if (!regl.synchro_ecran)
			SDL_Delay(15);
		verifier_duree();
		if (SDL_GetPerformanceCounter() < etat.carton_fin)
			return;
		/* (au tout premier boss rush, le départ suivant peut se calculer encore : le carton l'attend) */
		if (modes_actif() && !boss_pret(modes_boss()) && processus_en_cours())
			return;
	}
	etat.carton = 0;
	etat.carton_texte[0] = 0;
	if (!modes_actif())
		return;
	if (reprendre_boss(modes_boss()) != 0)
	{
		/* (la borne est fermée : elle repart de zéro, derrière le bilan) */
		modes_arreter();
		menu_ouvrir_bilan();
		etat.remise = 1;
		return;
	}
	appliquer_processeur();
	appliquer_gains();
	amorcer_son();
}

/* (bonus) Le mode en cours, après la trame : un boss battu (carton), une mort à reprendre, la fin de la partie (bilan) */
static void suivre_mode(uint32_t numero)
{
	const int m = modes_trame(succes_evenement("mort"), succes_evenement("continuation"));
	if (m == MODES_CARTON || m == MODES_REPRENDRE)
	{
		etat.carton = 1;
		etat.carton_fin = SDL_GetPerformanceCounter();
		/* (le boss rush montre l'équipement du suivant : son carton ne reste que si le départ se calcule encore) */
		if (modes_carton(etat.carton_texte, sizeof(etat.carton_texte), textes_langue_courante()) && modes_actif() != MODE_BOSS)
			etat.carton_fin += 5 * SDL_GetPerformanceFrequency() / 2;
		fprintf(stderr, "mode : %s au VBLANK %u\n", m == MODES_CARTON ? "boss battu" : "boss repris", numero);
	}
	else if (m == MODES_BILAN)
	{
		etat.bilan_a_ouvrir = 1;
		fprintf(stderr, "mode : fini au VBLANK %u, bilan\n", numero);
	}
}

/* Ce qui suit la partie après chaque trame (pas le jukebox) : scores, greffon, debug, entraînement, succès, galerie, mode, équipement */
static void suivre_partie(uint32_t numero, double ticks_borne)
{
	scores_trame(numero);
	if (jeu->greffon)
		jeu->greffon->trame(jeu->greffon->contexte, numero);
	{
		int64_t ralenti = -1;
		const double ms = 1000.0 / (double)SDL_GetPerformanceFrequency();
		const debug_mesures m = { (float)(ticks_borne * ms), (float)((double)etat.dernier_dessin * ms),
			etat.audio ? (float)(SDL_GetQueuedAudioSize(etat.audio) * 250.0 / etat.frequence) : 0, (float)(1000.0 / machine->frequence_trames),
			infos_lire("ralenti", &ralenti) ? ralenti != 0 : -1, etat.sautees > 0 };
		debug_apres(&m);
	}
	/* l'entraînement posé dans la mémoire du jeu, aux moments de la fiche */
	{
		/* (bonus) un mode a ses recettes (sa partie est marquée du nom du mode, pas d'entraînement) */
		const frontal_recettes_choix *rc = modes_recettes();
		if (recettes_trame(rc ? rc : &regl.entrainement, numero) && !rc)
			marquer_entrainement();
	}
	/* (bonus) les succès et les statistiques : lus dans la mémoire, rien n'y est écrit */
	if (succes_trame(numero, recettes_partie_commence(), reglages_dsw(&regl)) > 0 && regl.succes_annonces)
	{
		char texte[220];
		if (succes_annonce(numero, textes_langue_courante(), texte, sizeof(texte)))
			message(texte);
	}
	/* la galerie : qui est rencontré, qui est vaincu (une partie marquée ne compte pas de victoire) */
	{
		int64_t score = -1;
		if (infos_en_partie() && infos_lire("score", &score) && galerie_trame(score, succes_evenement("mort"), scores_marque()[0] != 0) && regl.succes_annonces)
		{
			char texte[220];
			snprintf(texte, sizeof(texte), T(T_GALERIE_VAINCU), galerie_lire(galerie_nouveau())->nom[textes_langue_courante() ? 1 : 0]);
			message(texte);
		}
	}
	suivre_mode(numero);
	poser_equipement();
	eclair_suivre(numero);
	marquer_temps();
}

static int une_trame(void)
{
	int code = 0;
	/* (lot F3) une trame hors partie (le jukebox) ne fait rien suivre de la partie : ni entrées, ni recettes, ni
	 * scores, ni rembobinage, ni retour éclair, ni greffon */
	const int suivi = !frontal_est_hors_partie();
	temps_image_oublier();
	/* (debug) les valeurs tenues par ses outils, et la mémoire d'avant */
	if (suivi && debug_avant())
		marquer_entrainement();
	const Uint64 avant = SDL_GetPerformanceCounter();
	const uint32_t numero = trame_de_la_borne(&code);
	const Uint64 apres = SDL_GetPerformanceCounter();
	if (!numero)
		return code ? code : -1;
	etat.trames++;
	if (etat.trames == 110)
		etat.depart_regime = apres;
	etat.emulation_ticks += apres - avant;
	if (apres - avant > etat.emulation_max)
		etat.emulation_max = apres - avant;
	etat.fin_emulation = apres;
	/* toutes les deux secondes : l'écran a pu changer (fenêtre déplacée, plein écran) ; calé sur l'écran, le rythme
	 * mesuré doit rester à 0,5 % de celui visé, sinon on repasse au rythme du son */
	if (etat.trames % 110 == 0 && !temps_hors_origine())
		verifier_rythme();
	suivre_essai();
	if (temps_hors_origine())
		etat.fenetre_t0 = 0;              /* (une nouvelle fenêtre de mesure au retour à la vitesse d'origine) */
	if (suivi)
		suivre_partie(numero, (double)(apres - avant));
	if (numero < etat.depuis)
	{
		/* au plus vite, sans image ni son */
		float perdu[8192];
		while (machine->son(machine->contexte, perdu, 8192) > 0)
			continue;
		if (numero % 64 == 0)
			evenements();
		if (etat.carton_texte[0] && numero % 128 == 0)
			montrer_image();
		return 0;
	}
	int en_retard = 0;
	if (etat.pas_en_cours)
	{
		/* (lot F3) l'image suivante en pause : muette, sans attendre */
		float perdu[8192];
		while (machine->son(machine->contexte, perdu, 8192) > 0)
			continue;
	}
	else
	{
		file_son();
		/* (le jukebox) le temps libre de la trame, pour l'éclaireur du lecteur */
		if (etat.jukebox)
			lecteur_eclairer(0.006);
		attendre_rythme(&en_retard);
	}
	jouer_essai();
	evenements();
	int montrer = !en_retard || etat.sautees >= 3 || etat.pas_en_cours;
	if (!montrer)
		etat.sautees++;
	/* (lot F3) au-dessus de 100 %, une image au plus par balayage ; avec le run-ahead, l'image se dessine après la pose
	 * des entrées, sur la trame prévue */
	else if (!etat.pas_en_cours
		&& !temps_montrer((double)SDL_GetPerformanceCounter() / SDL_GetPerformanceFrequency(), ecran_frequence()))
		montrer = 0;
	const int avance = suivi && temps_run_ahead_trames() > 0;
	if (montrer && !avance)
		montrer_image();
	uint32_t joueurs[2] = { 0, 0 }, carte = 0;
	if (suivi)
	{
		/* (bonus) le second tour : la borne est arrivée à la trame du lancement, avant d'y poser les entrées */
		if (modes_preparation() && numero >= modes_preparation())
		{
			modes_lancer();
			etat.carton_texte[0] = 0;
		}
		/* posées maintenant, lues par le jeu à partir du VBLANK suivant */
		entrees_joueurs(joueurs, &carte);
		modes_entrees(numero, joueurs);
		machine->entrees(machine->contexte, joueurs, carte);
		/* la trame retenue pour le rembobinage, entrées posées */
		etat.rembobine = 0;
		if (etat.rembobinage)
			rembobinage_retenir();
	}
	if (!suivi)
	{
		verifier_duree();
		return 0;
	}
	/* le retour éclair, après la trame et ses entrées */
	if (etat.eclair_a_marquer || entrees_vient_d_appuyer(ACT_MARQUER))
	{
		etat.eclair_a_marquer = 0;
		eclair_marquer();
	}
	else if (entrees_vient_d_appuyer(ACT_REVENIR))
		eclair_revenir(numero);
	/* (lot F3) le run-ahead : entrées posées et retour éclair fait, l'avance part de l'état réel de cette trame */
	if (montrer && avance)
	{
		const Uint64 t0 = SDL_GetPerformanceCounter();
		if (hors_partie_possible() && temps_run_ahead(frontal_coeur_trame) > 0)
		{
			const Uint64 duree = SDL_GetPerformanceCounter() - t0;
			etat.run_ahead_n++;
			etat.run_ahead_ticks += duree;
			if (duree > etat.run_ahead_max)
				etat.run_ahead_max = duree;
			if (!etat.marque_run_ahead)
			{
				etat.marque_run_ahead = 1;
				scores_marquer("run_ahead");
			}
		}
		montrer_image();
	}
	if (etat.essai)
	{
		/* le journal des entrées posées, à chaque changement : ce que le jeu lira à la trame suivante */
		static uint32_t avant[3] = { ~0u, ~0u, ~0u };
		if (joueurs[0] != avant[0] || joueurs[1] != avant[1] || carte != avant[2])
			fprintf(stderr, "essai : trame %u (%u ms) : entrées %04x %04x %04x\n", numero, essai_ms(), joueurs[0],
				joueurs[1], carte);
		avant[0] = joueurs[0];
		avant[1] = joueurs[1];
		avant[2] = carte;
	}
	if (etat.bilan_a_ouvrir)
	{
		etat.bilan_a_ouvrir = 0;
		menu_ouvrir_bilan();
	}
	if (etat.boss_a_choisir)
	{
		/* (après une trame : l'image du départ est là, derrière le menu) */
		etat.boss_a_choisir = 0;
		etat.boss_a_equiper = 1;
		menu_ouvrir_boss();
	}
	verifier_duree();
	return 0;
}

/* (bonus) Une trame de la borne du jukebox, ou une image de plus pendant la pause du lecteur */
static int jukebox_trame(void)
{
	if (lecteur_en_pause())
	{
		suspendre_son();
		jouer_essai();
		evenements();
		montrer_image();
		if (!regl.synchro_ecran)
			SDL_Delay(15);
		verifier_duree();
		return 0;
	}
	if (etat.son_suspendu)
		amorcer_son();
	const int code = une_trame();
	if (code != 0 || !etat.jukebox)
		return code;
	/* le départ du joueur 2, 3 trames : le mode arrêt fige l'attente */
	const uint32_t n = frontal_coeur_numero();
	uint32_t joueurs[FRONTAL_JOUEURS] = { 0, 0 };
	if (n >= juke.depart2 && n < juke.depart2 + 3)
	{
		if (juke.piece)
			joueurs[0] = FRONTAL_PIECE;
		else
			joueurs[1] = FRONTAL_DEPART;
	}
	machine->entrees(machine->contexte, joueurs, 0);
	if (lecteur_trame())
	{
		/* (le son saute ailleurs dans le morceau : il descend, puis remonte) */
		suspendre_son();
		temps_son_reprendre();
		etat.son_suspendu = 0;
	}
	return 0;
}

/* En pause ou dans le menu : la borne attend, l'image et le menu se dessinent */
/* En quittant, une partie en cours est gardée pour « Continuer » : la borne va jusqu'à son prochain point de reprise
 * (quelques trames, sans image ni son) et l'état y est écrit. Sans partie en cours, il n'y a rien à continuer. */
static void sauver_en_quittant(void)
{
	char lieu[64];
	if (!sauvegardes_lieu(lieu, sizeof(lieu)) || !lieu[0])
	{
		sauvegardes_effacer(SAUVEGARDE_CONTINUER);
		return;
	}
	if (!frontal_coeur_demander_reprise())
		return;
	etat.quitte_en_cours = 1;
	etat.sauver_vers = SAUVEGARDE_CONTINUER;
	for (int k = 0; k < 600 && etat.sauver_vers >= 0; k++)
	{
		int code = 0;
		float perdu[8192];
		if (!trame_de_la_borne(&code))
			break;
		while (machine->son(machine->contexte, perdu, 8192) > 0)
			continue;
	}
	if (etat.sauver_vers >= 0)
		fprintf(stderr, "continuer : pas de point de reprise en 600 trames, rien n'est gardé\n");
	etat.sauver_vers = -1;
	etat.quitte_en_cours = 0;
}

/* Une trame jouée par le rembobinage pour refaire une image : son jeté, rien ne suit */
static int rejouer(void)
{
	int code = 0;
	float perdu[8192];
	trame_de_la_borne(&code);
	while (machine->son(machine->contexte, perdu, 8192) > 0)
		continue;
	return code;
}

/* Le rembobinage tenu : une trame en arrière par image, montrée sans son, au rythme du jeu */
static void reculer(void)
{
	temps_image_oublier();
	if (!etat.marque_rembobinage)
	{
		etat.marque_rembobinage = 1;
		scores_marquer("rembobinage");
	}
	etat.rembobine = rembobinage_reculer(rejouer) == 0 || rembobinage_trames() == 0;
	/* une trame de silence : la file du son garde son niveau, donc le rythme du son reste juste */
	static float silence[2048];
	const size_t n = (size_t)(machine->frequence_son / machine->frequence_trames);
	son_sortie_ajouter(silence, n < 2048 ? n : 2048);
	file_son();
	int en_retard = 0;
	attendre_rythme(&en_retard);
	jouer_essai();
	evenements();
	dessiner();
	presenter();
	verifier_duree();
}

/* (debug) Une image en arrière, en pause : la borne remonte d'une trame, le greffon la suit */
static void reculer_une(void)
{
	etat.debug_recule = 0;
	suspendre_son();
	temps_image_oublier();
	if (!etat.marque_rembobinage)
	{
		etat.marque_rembobinage = 1;
		scores_marquer("rembobinage");
	}
	if (rembobinage_reculer(rejouer) == 0 && jeu->greffon)
		jeu->greffon->trame(jeu->greffon->contexte, frontal_coeur_numero());
	jouer_essai();
	evenements();
	dessiner();
	presenter();
	verifier_duree();
}

static void attendre_menu(void)
{
	jouer_essai();
	evenements();
	dessiner();
	presenter();
	if (!regl.synchro_ecran)
		SDL_Delay(15);
	verifier_duree();
}

/* ---- le lancement ---- */

static void marque_partie(char *marque, size_t taille)
{
	marque[0] = 0;
	for (int d = 0; d < machine->n_dips && d < MAX_DIPS; d++)
		if (machine->dips[d].change_le_jeu && regl.dip_choix[d] != 0)
			snprintf(marque + strlen(marque), taille - strlen(marque), "%s%s", marque[0] ? "-" : "",
				machine->dips[d].cle);
}

static void usage(void)
{
	fprintf(stderr, "Usage : %s [--roms CHEMIN] [--reglages FICHIER] [--plein-ecran | --fenetre]\n"
		"        [--ecran N] [--donnees DOSSIER] [--duree S] [--capture F.bmp] [--mesure] [--depuis N]\n"
		"        [--essai F]\n",
		machine ? machine->cle : "jeu");
	exit(2);
}

/* La ligne « roms = » d'un fichier de réglages, sans rien lire d'autre ; rend 1 si le fichier existe */
static int ligne_roms(const char *fichier, char *chemin, size_t taille)
{
	char ligne[2048];
	FILE *f = fopen(fichier, "r");
	if (!f)
		return 0;
	while (fgets(ligne, sizeof(ligne), f))
	{
		char *p = ligne;
		while (*p == ' ' || *p == '\t')
			p++;
		if (strncmp(p, "roms", 4))
			continue;
		p += 4;
		while (*p == ' ' || *p == '\t')
			p++;
		if (*p != '=')
			continue;
		p++;
		while (*p == ' ' || *p == '\t')
			p++;
		size_t n = strlen(p);
		while (n > 0 && (p[n - 1] == '\n' || p[n - 1] == '\r' || p[n - 1] == ' '))
			p[--n] = 0;
		snprintf(chemin, taille, "%s", p);
	}
	fclose(f);
	return 1;
}

void frontal_chemin_roms(const frontal_machine *m, const char *reglages, char *chemin, size_t taille)
{
	char fichier[1024];
	const char *maison = getenv("HOME");
	snprintf(chemin, taille, "%s/Downloads/%s.zip", maison ? maison : ".", m->cle);
	if (reglages)
		snprintf(fichier, sizeof(fichier), "%s", reglages);
	else
		reglages_chemin_defaut(m->cle, fichier, sizeof(fichier));
	ligne_roms(fichier, chemin, taille);
}

/* (la collection) Le fichier commun et celui de la borne du jeu (à côté du commun) */
static void chemins_collection(const char *cle_jeu, char *commun, size_t tc, char *borne, size_t tb)
{
	if (options.reglages)
		snprintf(commun, tc, "%s", options.reglages);
	else
		reglages_chemin_defaut(collection->cle, commun, tc);
	char dossier[1024];
	snprintf(dossier, sizeof(dossier), "%s", commun);
	char *fin = strrchr(dossier, '/');
#ifdef _WIN32
	char *fin2 = strrchr(dossier, '\\');
	if (fin2 && (!fin || fin2 > fin))
		fin = fin2;
#endif
	if (fin)
		fin[1] = 0;
	else
		dossier[0] = 0;
	snprintf(borne, tb, "%sborne-%s.txt", dossier, cle_jeu);
}

static void dossier_jeu(int i, char *dossier, size_t taille)
{
	if (collection && options.donnees)
		snprintf(dossier, taille, "%s/%s", options.donnees, cles_jeux[i]);
	else if (options.donnees)
		snprintf(dossier, taille, "%s", options.donnees);
	else
		reglages_dossier_donnees(collection ? cles_jeux[i] : machine->cle, dossier, taille);
}

/* (la collection) La première fois : les réglages communs repris du jeu seul joué en dernier (son fichier de réglages le
 * plus récent) ; rend son rang et le chemin, ou -1 */
static int ancien_plus_recent(char *chemin, size_t taille)
{
	long long meilleur = -1;
	int rang = -1;
	for (int k = 0; k < collection->n; k++)
	{
		char c[1024];
		struct stat st;
		reglages_chemin_defaut(cles_jeux[k], c, sizeof(c));
		if (stat(c, &st) == 0 && (long long)st.st_mtime > meilleur)
		{
			meilleur = (long long)st.st_mtime;
			rang = k;
			snprintf(chemin, taille, "%s", c);
		}
	}
	return rang;
}

/* Les réglages du jeu ouvert : un fichier pour un jeu seul ; dans la collection, le fichier commun puis celui de la
 * borne (repris une fois des fichiers des jeux seuls) */
static void lire_reglages(void)
{
	reglages_defaut(&regl);
	if (!collection)
	{
		char chemin[1024];
		if (options.reglages)
			snprintf(chemin, sizeof(chemin), "%s", options.reglages);
		else
			reglages_chemin_defaut(machine->cle, chemin, sizeof(chemin));
		reglages_lire(&regl, chemin);
	}
	else
	{
		char commun[1024], borne[1024], ancien[1024];
		int ecrire = 0;
		chemins_collection(machine->cle, commun, sizeof(commun), borne, sizeof(borne));
		if (reglages_lire_portee(&regl, commun, REGLAGES_COMMUNS) != 0)
		{
			/* (pas avec --reglages : un fichier imposé, les essais, ne reprend rien des réglages du joueur) */
			if (!options.reglages && ancien_plus_recent(ancien, sizeof(ancien)) >= 0)
			{
				reglages_lire_portee(&regl, ancien, REGLAGES_COMMUNS);
				fprintf(stderr, "réglages : les réglages communs repris de %s\n", ancien);
			}
			ecrire = 1;
		}
		if (reglages_lire_portee(&regl, borne, REGLAGES_BORNE) != 0)
		{
			reglages_chemin_defaut(machine->cle, ancien, sizeof(ancien));
			if (!options.reglages && reglages_lire_portee(&regl, ancien, REGLAGES_BORNE) == 0)
				fprintf(stderr, "réglages : la borne de %s reprise de %s\n", machine->nom, ancien);
			ecrire = 1;
		}
		snprintf(regl.chemin, sizeof(regl.chemin), "%s", commun);
		snprintf(regl.chemin_borne, sizeof(regl.chemin_borne), "%s", borne);
		if (strcmp(regl.jeu, machine->cle))
		{
			snprintf(regl.jeu, sizeof(regl.jeu), "%s", machine->cle);
			ecrire = 1;
		}
		if (ecrire && reglages_ecrire(&regl) != 0)
			fprintf(stderr, TX("réglages : impossible d'écrire %s ou %s\n", "settings: can't write %s or %s\n"), commun, borne);
	}
	if (options.roms)
		snprintf(regl.roms, sizeof(regl.roms), "%s", options.roms);
	if (options.plein >= 0)
		regl.plein_ecran = options.plein;
}

/* La fiche et les réglages du jeu 'rang' ; rend 0 */
static int preparer_jeu(int rang)
{
	char erreur[1024];
	rang_jeu = rang;
	if (collection)
	{
		collection->choisir(rang);
		jeu = &collection->jeux[rang];
	}
	machine = jeu->machine;
	if (fiche_lire(&fiche, jeu->fiche, erreur, sizeof(erreur)) != 0)
	{
		fprintf(stderr, "%s\n", erreur);
		return 1;
	}
	frontal_contexte_reglages cr = { machine, &fiche, collection ? collection->nom : NULL };
	reglages_brancher(&cr);
	lire_reglages();
	textes_langue(regl.langue);
	return 0;
}

/* ---- les ROM : les trouver, ou les demander (roms_ecran.h) ---- */

static roms_jeu roms_jeux[8];
static const char *nom_fenetre;
static int fenetre_ouverte;

/* La fenêtre et les manettes, ouvertes une fois (par l'écran des ROM s'il vient avant le jeu) ; rend 0 */
static int ouvrir_fenetre(void)
{
	char titre[128];
	if (fenetre_ouverte)
		return 0;
	if (cadence_gamescope_ouvrir())       /* (avant SDL : elle crée un petit processus gardien) */
		fprintf(stderr, "écran : gamescope accepte les demandes de fréquence\n");
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) != 0)
	{
		fprintf(stderr, "SDL : %s\n", SDL_GetError());
		return 1;
	}
	snprintf(titre, sizeof(titre), "%s (ArcRecomp)", nom_fenetre);
	if (ecran_ouvrir(&regl, titre, etat.affichage) != 0)
	{
		SDL_Quit();
		cadence_gamescope_fermer();
		return 1;
	}
	entrees_initialiser(&regl);
	fenetre_ouverte = 1;
	return 0;
}

static int roms_essayer(int k, const char *chemin, char *erreur, size_t taille)
{
	/* (au lancement d'une collection, aucun jeu n'est encore ouvert : jeu est NULL) */
	if (collection)
		collection->choisir(k);
	const frontal_machine *m = collection ? collection->jeux[k].machine : jeu->machine;
	return m->charger(m->contexte, chemin, erreur, taille);
}

static void roms_retenir(int k, const char *chemin)
{
	if (preparer_jeu(k) != 0)
		return;
	options.roms = NULL;                  /* (--roms n'a pas convenu : le choix du joueur le remplace) */
	snprintf(regl.roms, sizeof(regl.roms), "%s", chemin);
	if (reglages_ecrire(&regl) != 0)
		fprintf(stderr, TX("réglages : impossible d'écrire %s\n", "settings: can't write %s\n"), regl.chemin);
}

static const char *roms_essai(Uint32 ms)
{
	for (int i = 0; i < n_gestes_roms; i++)
	{
		SDL_Event e;
		if (gestes_roms[i].fait || ms < gestes_roms[i].ms)
			continue;
		gestes_roms[i].fait = 1;
		memset(&e, 0, sizeof(e));
		if (gestes_roms[i].quoi == 'd')
			return gestes_roms[i].chemin;
		else if (gestes_roms[i].quoi == 't')
		{
			e.type = SDL_KEYDOWN;
			e.key.keysym.scancode = (SDL_Scancode)gestes_roms[i].touche;
			SDL_PushEvent(&e);
		}
		else if (ecran_capture(gestes_roms[i].chemin) == 0)
			fprintf(stderr, "essai : capture %s (%u ms)\n", gestes_roms[i].chemin, ms);
	}
	return NULL;
}

static const roms_outils OUTILS_ROMS = { roms_essayer, roms_retenir, roms_essai, 0 };

/* Le chemin des ROM du jeu k dans ses réglages (vide s'il n'en a pas) */
static const char *regle_roms(int k)
{
	static char regles[8][1024];
	char commun[1024], borne[1024];
	regles[k][0] = 0;
	if (options.roms)
		snprintf(regles[k], sizeof(regles[k]), "%s", options.roms);
	else if (collection)
	{
		chemins_collection(cles_jeux[k], commun, sizeof(commun), borne, sizeof(borne));
		if (!ligne_roms(borne, regles[k], sizeof(regles[k])) && !options.reglages)
		{
			reglages_chemin_defaut(cles_jeux[k], commun, sizeof(commun));
			ligne_roms(commun, regles[k], sizeof(regles[k]));
		}
	}
	else
		snprintf(regles[k], sizeof(regles[k]), "%s", regl.roms);
	return regles[k];
}

static int chercher_roms(int k)
{
	roms_jeux[k].nom = collection ? noms_jeux[k] : jeu->machine->nom;
	roms_jeux[k].cle = collection ? cles_jeux[k] : jeu->machine->cle;
	roms_absentes[k] = !roms_chercher(&roms_jeux[k], k, regle_roms(k), &OUTILS_ROMS);
	return !roms_absentes[k];
}

/* Les ROM du jeu préparé, chargées ; elles manquent : l'écran qui les demande, et le jeu que le joueur y choisit.
 * Rend 0, 1 (erreur) ou -1 (le joueur quitte) ; *rang : le jeu chargé. */
static int charger_roms(int *rang)
{
	const int n = collection ? (collection->n < 8 ? collection->n : 8) : 1;
	if (!chercher_roms(*rang))
	{
		const char *regles[8];
		fprintf(stderr, "ROM : %s : %s\n", roms_jeux[*rang].nom, roms_jeux[*rang].erreur[0] ? roms_jeux[*rang].erreur
			: TX("introuvables", "not found"));
		/* (un essai ou une mesure sans personne devant : une erreur, comme avant) */
		if ((etat.duree > 0 || etat.capture || etat.essai) && !n_gestes_roms)
			return 1;
		if (ouvrir_fenetre() != 0)
			return 1;
		for (int k = 0; k < n; k++)
		{
			if (k != *rang)
				chercher_roms(k);
			regles[k] = regle_roms(k);
		}
		const int vers = roms_demander(nom_fenetre, roms_jeux, n, *rang, regles, &OUTILS_ROMS);
		for (int k = 0; k < n; k++)
			roms_absentes[k] = !roms_jeux[k].present;
		if (vers < 0)
			return -1;
		*rang = vers;
		choix_au_lancement = 0;               /* (il vient de le choisir) */
		entrees_ignorer_jusqu_au_relachement();
		if (preparer_jeu(vers) != 0 || !chercher_roms(vers))
			return 1;
	}
	/* (là où elles ont été trouvées : les aperçus les relisent) */
	snprintf(regl.roms, sizeof(regl.roms), "%s", roms_jeux[*rang].chemin);
	return 0;
}

/* Ouvre le jeu 'rang' (sans fenêtre) : sa fiche, ses réglages, ses ROM, ses données ; rend 0, 1 (erreur) ou -1 (ses ROM
 * manquent, et le joueur quitte) */
static int ouvrir_jeu(int rang)
{
	if (preparer_jeu(rang) != 0)
		return 1;
	const int roms = charger_roms(&rang);
	if (roms != 0)
		return roms;
	char dossier[1024];
	dossier_jeu(rang, dossier, sizeof(dossier));
	scores_brancher(machine, &fiche, dossier);
	recettes_brancher(machine, &fiche);
	sauvegardes_brancher(machine, &fiche, dossier);
	equiper_brancher(machine, &fiche);
	snprintf(dossier_donnees, sizeof(dossier_donnees), "%s", dossier);
	{
		char erreur_son[300];
		if (jukebox_lire(&juke, jeu->fiche, machine, erreur_son, sizeof(erreur_son)) != 0)
		{
			fprintf(stderr, "jukebox : %s\n", erreur_son);
			juke.present = 0;
		}
	}
	{
		char erreur_modes[300];
		if (modes_brancher(machine, jeu->fiche, erreur_modes, sizeof(erreur_modes)) != 0)
			fprintf(stderr, "modes : %s\n", erreur_modes);
	}
	{
		char erreur_succes[300];
		if (succes_brancher(machine, jeu->fiche, dossier, erreur_succes, sizeof(erreur_succes)) != 0)
			fprintf(stderr, "succès : %s\n", erreur_succes);
	}
	{
		apercus_fiche a;
		apercus_lire_fiche(jeu->fiche, &a);
		apercus_jeu(collection ? machine->cle : NULL);
		apercus_brancher(dossier, regl.roms, &a);
		boss_brancher(dossier, regl.roms);
		char erreur_galerie[300];
		if (galerie_brancher(machine, jeu->fiche, jeu->greffon, dossier, erreur_galerie, sizeof(erreur_galerie)) != 0)
			fprintf(stderr, "galerie : %s\n", erreur_galerie);
		if (defis_brancher(machine, jeu->fiche, dossier, erreur_galerie, sizeof(erreur_galerie)) != 0)
			fprintf(stderr, "défis : %s\n", erreur_galerie);
	}
	return 0;
}

/* Ce qui dépend de la borne une fois la fenêtre et le son ouverts : présentation, temps, rembobinage, rythme */
static void installer_jeu(void)
{
	regler_presentation();
	etat.apercus_lances = 0;
	if (temps_ouvrir(machine, etat.audio ? etat.frequence : 0) != 0)
		fprintf(stderr, "temps : plus de mémoire, ni vitesse ni run-ahead\n");
	temps_regler(regl.vitesse, regl.vitesse_acceleree, regl.run_ahead);
	/* le rembobinage : 30 secondes à 60 trames par seconde au plus */
	etat.rembobinage = rembobinage_ouvrir(machine, 30 * 60, (size_t)256 << 20) == 0;
	/* l'écran à la cadence du jeu (cadence.h) : demandé à gamescope, ou un mode du plein écran */
	etat.rythme_ecran = 0;
	etat.demande_depuis = SDL_GetTicks();
	etat.echecs = 0;
	demander_ecran();
	ecran_choisir_mode(frequence_cible());
	if (!etat.hz_demande && cadence_balayages(ecran_frequence(), frequence_cible()))
	{
		/* l'essai attend que la fenêtre soit en place : le temps qu'elle s'ouvre, l'écran ne fait pas attendre */
		etat.frequence_choisie = etat.hz_essai = ecran_frequence();
		etat.prochain_essai = SDL_GetTicks() + 1000u;
		caler(0);
	}
	else
		choisir_rythme();
}

/* (la collection) Ferme le jeu ouvert (sa partie déjà gardée), avant d'en ouvrir un autre : la fenêtre, le son et les
 * manettes restent */
static void fermer_jeu(void)
{
	rembobinage_fermer();
	temps_fermer();
	apercus_oublier();
	galerie_garder();
	galerie_liberer();
	ecran_oublier_police();
	menu_images_liberer();
	menu_oublier();
	son_sortie_vider();
	free(etat.eclair);
	etat.eclair = NULL;
	etat.eclair_taille = 0;
	etat.eclair_present = etat.eclair_a_marquer = etat.suivi = 0;
	free(etat.jukebox_bloc);
	etat.jukebox_bloc = NULL;
	etat.jukebox_taille = 0;
	etat.jukebox = 0;
	lecteur_fermer();
	etat.quitter = etat.remise = etat.pause = etat.rembobine = 0;
	etat.debug_recule = 0;
	etat.debug_boss = -1;
	etat.carton = etat.bilan_a_ouvrir = etat.boss_a_choisir = etat.boss_a_equiper = 0;
	etat.carton_texte[0] = 0;
	etat.message_fin = 0;
}

/* Les vitrines de tous les jeux (vitrine.h), avec leurs ROM quand elles sont connues */
static void brancher_vitrines(void)
{
	vitrine_jeu v[VITRINES_MAX];
	const int n = collection ? (collection->n < VITRINES_MAX ? collection->n : VITRINES_MAX) : 1;
	for (int k = 0; k < n; k++)
	{
		const frontal_jeu *j = collection ? &collection->jeux[k] : jeu;
		/* (sans les charger : elles prendraient la place de celles du jeu ouvert) */
		v[k] = (vitrine_jeu){ collection ? cles_jeux[k] : NULL, j->fiche, collection ? dossiers_jeux[k] : dossier_donnees,
			k == rang_jeu ? regl.roms : roms_jeux[k].present ? roms_jeux[k].chemin : regle_roms(k), j->borne };
	}
	vitrines_brancher(n, v);
}

/* Les options de la ligne de commande qui ne sont pas des réglages */
typedef struct lancement {
	const char *essai, *apercus, *vitrine;
	unsigned long parent;
} lancement;

static void lire_options(int argc, char **argv, lancement *l)
{
	for (int i = 1; i < argc; i++)
	{
		const char *a = argv[i];
#define SUIVANT() (i + 1 < argc ? argv[++i] : (usage(), (char *)NULL))
		if (!strcmp(a, "--roms")) options.roms = SUIVANT();
		else if (!strcmp(a, "--reglages")) options.reglages = SUIVANT();
		else if (!strcmp(a, "--plein-ecran")) options.plein = 1;
		else if (!strcmp(a, "--fenetre")) options.plein = 0;
		/* (le mode 60 Hz est retiré le 2026-12-11 : ces options ne font plus rien) */
		else if (!strcmp(a, "--60hz") || !strcmp(a, "--55hz"))
			fprintf(stderr, "%s : le mode 60 Hz est retiré, la vitesse d'origine reste (voir la vitesse du menu Temps)\n",
				a);
		else if (!strcmp(a, "--ecran")) etat.affichage = atoi(SUIVANT());
		else if (!strcmp(a, "--duree")) etat.duree = atof(SUIVANT());
		else if (!strcmp(a, "--capture")) etat.capture = SUIVANT();
		else if (!strcmp(a, "--mesure")) etat.mesure = 1;
		else if (!strcmp(a, "--depuis")) etat.depuis = etat.depuis_ligne = (uint32_t)strtoul(SUIVANT(), NULL, 10);
		else if (!strcmp(a, "--essai")) l->essai = SUIVANT();
		else if (!strcmp(a, "--donnees")) options.donnees = SUIVANT();
		else if (!strcmp(a, "--apercus")) l->apercus = SUIVANT();
		else if (!strcmp(a, "--vitrine")) l->vitrine = SUIVANT();
		else if (!strcmp(a, "--parent")) l->parent = strtoul(SUIVANT(), NULL, 10);
		else usage();
#undef SUIVANT
	}
}

/* (la collection) Le jeu ouvert au lancement : le dernier joué, s'il a encore ses ROM ; 'enfant' : le processus des aperçus */
static int jeu_au_lancement(const frontal_collection *col, int premier, int enfant)
{
	char erreur[1024];
	/* les noms et les clés des jeux (des chaînes de leurs descriptions : elles restent quand la machine change) */
	for (int k = 0; k < col->n && k < 8; k++)
	{
		col->choisir(k);
		noms_jeux[k] = col->jeux[k].machine->nom;
		cles_jeux[k] = col->jeux[k].machine->cle;
	}
	int rang = premier >= 0 && premier < col->n ? premier : 0;
	if (premier < 0 && !enfant)
	{
		/* le choix au lancement, sur le jeu ouvert en dernier (le fichier commun, lu dans le contexte du premier jeu) */
		frontal_reglages r;
		char commun[1024], borne[1024];
		col->choisir(0);
		if (fiche_lire(&fiche, col->jeux[0].fiche, erreur, sizeof(erreur)) == 0)
		{
			const frontal_contexte_reglages cr = { col->jeux[0].machine, &fiche, col->nom };
			reglages_brancher(&cr);
			reglages_defaut(&r);
			chemins_collection(cles_jeux[0], commun, sizeof(commun), borne, sizeof(borne));
			if (reglages_lire_portee(&r, commun, REGLAGES_COMMUNS) == 0)
			{
				for (int k = 0; k < col->n && k < 8; k++)
					if (!strcmp(r.jeu, cles_jeux[k]))
						rang = k;
			}
			else if (!options.reglages)
			{
				/* la première fois : le jeu seul joué en dernier */
				char ancien[1024];
				const int k = ancien_plus_recent(ancien, sizeof(ancien));
				if (k >= 0)
					rang = k;
			}
		}
		choix_au_lancement = 1;
	}
	if (!enfant)
	{
		/* les jeux dont les ROM manquent (le menu le dit) ; au choix du lancement, si le jeu joué en dernier ne les a plus :
		 * un autre */
		for (int k = 0; k < col->n && k < 8; k++)
			chercher_roms(k);
		for (int k = 0; k < col->n && k < 8 && choix_au_lancement && roms_absentes[rang]; k++)
			if (!roms_absentes[k])
				rang = k;
	}
	for (int k = 0; k < col->n && k < 8; k++)
		dossier_jeu(k, dossiers_jeux[k], sizeof(dossiers_jeux[k]));
	return rang;
}

/* Le processus enfant des vitrines et des aperçus : la borne seule, sans fenêtre ni son ni réglages */
static int calculer_a_cote(const frontal_collection *col, int rang, const lancement *l)
{
	char erreur[1024];
	apercus_fiche a;
	processus_enfant(l->parent);
	if (col)
	{
		col->choisir(rang);
		jeu = &col->jeux[rang];
	}
	machine = jeu->machine;
	if (fiche_lire(&fiche, jeu->fiche, erreur, sizeof(erreur)) != 0)
	{
		fprintf(stderr, "%s\n", erreur);
		return 1;
	}
	frontal_contexte_reglages cr = { machine, &fiche, col ? col->nom : NULL };
	reglages_brancher(&cr);
	/* (le chemin donné, sinon là où les ROM se trouvent d'habitude : elles sont alors chargées) */
	if (options.roms ? machine->charger(machine->contexte, options.roms, erreur, sizeof(erreur)) != 0 : !chercher_roms(rang))
		return 1;
	if (l->vitrine)
		return vitrine_calculer(machine, jeu->fiche, l->vitrine);
	if (!options.roms || !apercus_lire_fiche(jeu->fiche, &a))
		return 1;
	recettes_brancher(machine, &fiche);
	if (modes_brancher(machine, jeu->fiche, erreur, sizeof(erreur)) != 0)
		fprintf(stderr, "modes : %s\n", erreur);
	boss_brancher(l->apercus, options.roms);
	const int rate = apercus_calculer(machine, &fiche, &a, l->apercus);
	int code = boss_calculer(&fiche) || rate;
	if (galerie_brancher(machine, jeu->fiche, jeu->greffon, l->apercus, erreur, sizeof(erreur)) != 0)
		fprintf(stderr, "galerie : %s\n", erreur);
	return galerie_calculer() || code;
}

/* Une mise sous tension de la borne : la partie repart de zéro, d'une sauvegarde, d'un départ de boss ou d'un lancement.
 * Rend 0, ou 1 si la borne ne s'ouvre pas. */
static int mettre_sous_tension(void)
{
	char marque[128];
	marque_partie(marque, sizeof(marque));
	etat.marque_rembobinage = 0;
	etat.marque_ralenti = etat.marque_pas = etat.marque_run_ahead = 0;
	temps_image_oublier();
	etat.marque_entrainement = 0;
	etat.eclair_present = 0;
	scores_mise_sous_tension(marque);
	rembobinage_oublier();
	recettes_mise_sous_tension();
	succes_mise_sous_tension();
	modes_mise_sous_tension();
	etat.carton = etat.boss_a_choisir = etat.boss_a_equiper = 0;
	etat.carton_texte[0] = 0;
	equiper_oublier();
	etat.marque_equipement = 0;
	int repris = 0;
	if (etat.charger_depuis >= 0)
	{
		/* un état sur disque : la borne repart de son point de reprise */
		char erreur[300], texte[96];
		frontal_etat_entete e;
		size_t taille = 0;
		const int n = etat.charger_depuis;
		uint8_t *bloc = sauvegardes_lire(n, &e, &taille, erreur, sizeof(erreur));
		etat.charger_depuis = -1;
		if (bloc && frontal_coeur_ouvrir_reprise(machine, reglages_dsw(&regl), bloc, taille, erreur,
			sizeof(erreur)) == 0)
		{
			repris = 1;
			scores_reprise(e.marque);
			recettes_partie_commencee();
			/* un emplacement ou la sauvegarde rapide rechargés : la partie a ses records à part (pas Continuer,
			 * qui reprend la même partie) */
			if (n != SAUVEGARDE_CONTINUER)
				scores_marquer("chargement");
			if (n == SAUVEGARDE_RAPIDE)
				snprintf(texte, sizeof(texte), "%s", T(T_RAPIDE_CHARGE));
			else
				snprintf(texte, sizeof(texte), T(T_CHARGEMENT_FAIT), n);
			if (n != SAUVEGARDE_CONTINUER)
				message(texte);
		}
		else
		{
			fprintf(stderr, "chargement : %s\n", erreur);
			message(erreur);
		}
		free(bloc);
	}
	/* (bonus) le boss rush repart juste avant son premier boss */
	if (!repris && modes_boss() >= 0)
	{
		repris = reprendre_boss(modes_boss()) == 0;
		if (!repris)
			modes_arreter();
	}
	/* (debug) « Aller à » un boss : le même départ, hors du boss rush */
	if (!repris && etat.debug_boss >= 0)
	{
		repris = reprendre_boss(etat.debug_boss) == 0;
		marquer_entrainement();
	}
	etat.debug_boss = -1;
	if (!repris && frontal_coeur_ouvrir(machine, reglages_dsw(&regl)) != 0)
	{
		fprintf(stderr, "coeur : impossible de créer la pile de la borne\n");
		return 1;
	}
	/* (bonus) un mode qui part d'un lancement : la borne y arrive sans image, entrées relâchées */
	etat.depuis = etat.depuis_ligne;
	if (modes_preparation())
	{
		const uint32_t zero[FRONTAL_JOUEURS] = { 0, 0 };
		machine->entrees(machine->contexte, zero, 0);
		etat.depuis = modes_preparation();
		snprintf(etat.carton_texte, sizeof(etat.carton_texte), "%s", T(T_MODE_PREPARATION));
		montrer_image();
	}
	appliquer_processeur();
	appliquer_gains();
	if (jeu->greffon && jeu->greffon->brancher)
		jeu->greffon->brancher(jeu->greffon->contexte);
	galerie_oublier();
	{
		uint32_t dsw = 0;
		char oui[] = "invulnerable=oui";
		const debug_destinations ou = { recettes_n_departs() + boss_nombre(), destination_nom };
		debug_brancher(machine, jeu->greffon, ou, fiche_f4_interrupteurs_sur(machine, oui, &dsw) == 0);
		temps_regler(regl.vitesse, regl.vitesse_acceleree, regl.run_ahead);
	}
	etat.remise = 0;
	amorcer_son();
	return 0;
}

/* La partie, jusqu'à quitter ou remettre la borne sous tension : rend 0, ou le code d'erreur de la borne */
static int jouer(void)
{
	int code = 0;
	while (!etat.quitter && !etat.remise)
	{
		if (etat.jukebox)
		{
			/* (bonus) la borne du jukebox joue, le menu ouvert sur sa page ; le menu fermé, la partie reprend */
			if (!menu_ouvert())
			{
				jukebox_fermer();
				continue;
			}
			code = jukebox_trame();
			if (code != 0)
				break;
			continue;
		}
		if (menu_ouvert() || etat.pause)
			suspendre_son();
		if (etat.pause && !menu_ouvert() && etat.debug_recule)
		{
			reculer_une();
			continue;
		}
		if (etat.pause && !menu_ouvert() && temps_pas_prendre())
		{
			/* (lot F3) une image de plus, en pause : une vraie trame, son coupé */
			if (!etat.marque_pas)
			{
				etat.marque_pas = 1;
				scores_marquer("pas_a_pas");
			}
			etat.pas_en_cours = 1;
			code = une_trame();
			etat.pas_en_cours = 0;
			if (code != 0)
				break;
			continue;
		}
		if (menu_ouvert() || etat.pause)
		{
			attendre_menu();
			if (!menu_ouvert() && !etat.pause)
				amorcer_son();
			continue;
		}
		if (etat.carton)
		{
			attendre_carton();
			continue;
		}
		if (etat.boss_a_equiper)
		{
			etat.boss_a_equiper = 0;
			if (modes_actif() == MODE_BOSS)
				boss_equiper(modes_boss());
		}
		if (etat.rembobinage && entrees_tenue(ACT_REMBOBINER))
		{
			reculer();
			continue;
		}
		code = une_trame();
		if (code != 0)
			break;
	}
	return code;
}

/* La borne s'arrête : la partie gardée en quittant, l'erreur dite */
static void arreter(int code)
{
	/* (bonus) quitter pendant le jukebox : la partie revient d'abord, c'est elle que Continuer garde */
	if (etat.jukebox && code == 0)
		jukebox_fermer();
	scores_garder();
	/* (la borne qui n'a pas tourné depuis l'ouverture du jeu : sa partie gardée reste telle quelle) */
	if (etat.quitter && code == 0 && sauvegardes_possibles() && etat.trames != trames_ouverture)
		sauver_en_quittant();
	frontal_coeur_fermer();
	if (code != 0)
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, machine->nom, TX("La borne traduite s'est arrêtée sur une "
			"erreur (le message est sur la sortie d'erreur).", "The translated machine stopped on an error (see the "
			"message on the error output)."), NULL);
}

/* (la collection) Un autre jeu : celui-ci fermé, l'autre ouvert. Rend 0, 1 (erreur) ou -1 (le joueur quitte). */
static int changer_de_jeu(void)
{
	const int vers = changer_vers;
	fprintf(stderr, "collection : %s -> %s\n", noms_jeux[rang_jeu], noms_jeux[vers]);
	fermer_jeu();
	const int ouvert = ouvrir_jeu(vers);
	if (ouvert != 0)
		return ouvert > 0 ? 1 : -1;     /* (-1 : le joueur quitte depuis l'écran des ROM) */
	for (int k = 0; k < collection->n && k < 8; k++)
		if (roms_jeux[k].present)
			vitrine_retenter(k, roms_jeux[k].chemin);
	installer_jeu();
	entrees_ignorer_jusqu_au_relachement();
	return 0;
}

/* --mesure : le rythme, le processeur, les temps */
static void dire_mesures(double mur, clock_t cpu_depart)
{
	const double cpu = (double)(clock() - cpu_depart) / CLOCKS_PER_SEC, f = (double)SDL_GetPerformanceFrequency();
	int l = 0, h = 0;
	ecran_taille(&l, &h);
	fprintf(stderr, "mesure : %llu trames en %.2f s ; %s, sortie %d x %d, écran %d Hz ; mode %s, rythme %s\n",
		(unsigned long long)etat.trames, mur, ecran_est_plein() ? "plein écran" : "fenêtre", l, h,
		etat.rythme_ecran ? (int)(etat.hz_suppose + 0.5) : ecran_frequence(), "d'origine",
		etat.rythme_ecran ? "calé sur l'écran" : "calé sur le son");
	if (etat.trames > 110 && etat.depart_regime)
		fprintf(stderr, "mesure : rythme après les deux premières secondes : %.4f trames par seconde (visé : %.4f)\n",
			(double)(etat.trames - 110) / ((double)(etat.fin_emulation - etat.depart_regime) / f),
			etat.rythme_ecran ? 1.0 / (etat.periode_ecran * etat.balayages) : frequence_cible());
	if (etat.rythme_ecran)
		fprintf(stderr, "mesure : calé sur l'écran, %d balayage(s) voulu(s) par image ; entre deux présentations, 1 balayage %llu "
			"fois, 2 balayages %llu fois, 3 : %llu, 4 ou plus : %llu, moins d'un demi : %llu (%llu présentations en tout)\n",
			etat.balayages, (unsigned long long)etat.intervalles[1], (unsigned long long)etat.intervalles[2],
			(unsigned long long)etat.intervalles[3], (unsigned long long)etat.intervalles[4],
			(unsigned long long)etat.intervalles[0], (unsigned long long)etat.presentations);
	else if (ecran_frequence() > 0)
		fprintf(stderr, "mesure : calé sur le son ; sur un écran à %d Hz, environ %.1f images par seconde restent plus "
			"d'un balayage (%d - %.2f)\n", ecran_frequence(), (double)ecran_frequence() - frequence_cible(),
			ecran_frequence(), frequence_cible());
#ifndef _WIN32
	fprintf(stderr, "mesure : processeur %.2f s, soit %.1f %% d'un cœur\n", cpu, 100.0 * cpu / mur);
#else
	(void)cpu;
#endif
	fprintf(stderr, "mesure : émulation d'une trame %.3f ms en moyenne, %.3f ms au plus (budget %.3f ms)\n",
		etat.trames ? 1000.0 * (double)etat.emulation_ticks / f / (double)etat.trames : 0.0,
		1000.0 * (double)etat.emulation_max / f, 1000.0 / frequence_cible());
	fprintf(stderr, "mesure : dessin d'une image (image, panneaux, menu ; envoi à la carte graphique) %.3f ms en "
		"moyenne, %.3f ms au plus, %llu dessins\n", etat.dessins ? 1000.0 * (double)etat.dessin_ticks / f
		/ (double)etat.dessins : 0.0, 1000.0 * (double)etat.dessin_max / f, (unsigned long long)etat.dessins);
	/* (lot F3) le son : trous de la file et sauts, aux changements et en régime */
	temps_bilan_son b;
	temps_son_bilan(&b);
	fprintf(stderr, "mesure : son, %llu paires envoyées ; %llu ajouts avec moins d'un tampon dans la file, %llu avec "
		"la file vide ; plus grand saut %d en régime, %d dans les 40 ms d'un changement (%llu changements)\n",
		(unsigned long long)b.paires, (unsigned long long)b.trous, (unsigned long long)b.vides, b.saut_regime,
		b.saut_changement, (unsigned long long)b.changements);
	if (etat.run_ahead_n)
		fprintf(stderr, "mesure : run-ahead, %llu trames d'avance en %.3f ms en moyenne (état compris), %.3f ms au "
			"plus\n", (unsigned long long)etat.run_ahead_n,
			1000.0 * (double)etat.run_ahead_ticks / f / (double)etat.run_ahead_n,
			1000.0 * (double)etat.run_ahead_max / f);
}

static void tout_fermer(void)
{
	if (etat.audio)
		SDL_CloseAudioDevice(etat.audio);
	rembobinage_fermer();
	temps_fermer();
	free(etat.eclair);
	free(etat.jukebox_bloc);
	entrees_fermer();
	galerie_garder();
	galerie_liberer();
	apercus_arreter();
	ecran_fermer();
	SDL_Quit();
	cadence_gamescope_fermer();
	menu_audio_fermer();
	vitrines_fermer();
}

static int lancer(const frontal_jeu *seul, const frontal_collection *col, int premier, int argc, char **argv)
{
	lancement l = { NULL, NULL, NULL, 0 };
	jeu = seul;
	collection = col;
	memset(&etat, 0, sizeof(etat));
	etat.debug_boss = -1;
	memset(&options, 0, sizeof(options));
	options.plein = -1;
	etat.affichage = -1;
	textes_langue(langue_systeme());      /* (jusqu'aux réglages du joueur) */
	lire_options(argc, argv, &l);
	const int rang = col ? jeu_au_lancement(col, premier, l.apercus != NULL) : 0;
	if (l.apercus || l.vitrine)
		return calculer_a_cote(col, rang, &l);
	if (l.essai)
	{
		lire_essai(l.essai);
		etat.essai = 1;
	}
	nom_fenetre = col ? col->nom : seul->machine->nom;
	const int ouvert = ouvrir_jeu(rang);
	if (ouvert != 0)
	{
		if (fenetre_ouverte)
		{
			entrees_fermer();
			ecran_fermer();
			SDL_Quit();
			cadence_gamescope_fermer();
		}
		return ouvert > 0;
	}
	if (ouvrir_fenetre() != 0)
		return 1;
	if (l.essai)
		entrees_essai_commencer();
	ouvrir_son();
	brancher_vitrines();
	installer_jeu();
	etat.depart = SDL_GetPerformanceCounter();
	etat.prochaine = etat.depart;
	const clock_t cpu_depart = clock();

	int code = 0;
	for (;;)
	{
		etat.sauver_vers = etat.charger_depuis = -1;
		changer_vers = -1;
		trames_ouverture = etat.trames;
		if (choix_au_lancement)
			menu_ouvrir_collection(1, rang_jeu);
		/* une partie gardée en quittant : le menu s'ouvre sur « Continuer la partie ? » */
		else if (sauvegardes_possibles() && sauvegardes_entete(SAUVEGARDE_CONTINUER))
			menu_ouvrir_continuer();
		choix_au_lancement = 0;
		while (!etat.quitter)
		{
			if (mettre_sous_tension() != 0)
			{
				code = 1;
				break;
			}
			code = jouer();
			arreter(code);
			if (code != 0)
				break;
		}
		if (code != 0 || changer_vers < 0)
			break;
		const int change = changer_de_jeu();
		if (change != 0)
		{
			code = change > 0;
			break;
		}
	}
	const double mur = (double)(SDL_GetPerformanceCounter() - etat.depart) / SDL_GetPerformanceFrequency();
	if (etat.capture)
	{
		dessiner();
		if (ecran_capture(etat.capture) != 0)
			fprintf(stderr, "capture : %s\n", SDL_GetError());
		else
			fprintf(stderr, "capture : %s\n", etat.capture);
	}
	if (etat.mesure)
		dire_mesures(mur, cpu_depart);
	tout_fermer();
	return code;
}

int frontal_lancer(const frontal_jeu *j, int argc, char **argv)
{
	return lancer(j, NULL, 0, argc, argv);
}

int frontal_lancer_collection(const frontal_collection *c, int premier, int argc, char **argv)
{
	if (!c || c->n < 1)
		return 1;
	return lancer(NULL, c, premier, argc, argv);
}
