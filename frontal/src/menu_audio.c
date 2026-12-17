/*
 * frontal : les sons du menu (voir menu_audio.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/menu_audio.h"

#include "frontal/vitrine.h"

#include <SDL.h>
#include <math.h>
#include <string.h>

#define FONDU 0.35                      /* secondes, d'un niveau à l'autre */
#define OUBLI 0.12                      /* une scène plus demandée depuis ce temps s'éteint */
#define NIVEAU 0.11                     /* le niveau moyen d'une scène que « en fond » met à la moitié ; les plus fortes baissent plus */
#define BRUIT VITRINES_MAX              /* une scène par jeu, puis un bruitage, et la scène de la galerie */
#define GALERIE (VITRINES_MAX + 1)
#define VOIX (VITRINES_MAX + 2)

typedef struct voix {
	const int16_t *son;                 /* NULL : libre */
	size_t n;
	double place, pas;                  /* en échantillons du son, et par échantillon de la sortie */
	double gain, cible;
	double depuis;                      /* secondes depuis la dernière demande */
} voix;

static SDL_AudioDeviceID sortie;
static int frequence, refuse;
static double volume;
static int bruits_oui, scenes_oui;
static voix v[VOIX];                    /* (le fil du son les lit : sous verrou) */

static void SDLCALL meler(void *rien, Uint8 *flux, int octets)
{
	static float somme[2048];
	int16_t *s = (int16_t *)(void *)flux;
	int n = octets / 2;
	(void)rien;
	while (n > 0)
	{
		const int m = n < 2048 ? n : 2048;
		memset(somme, 0, (size_t)m * sizeof(float));
		for (int k = 0; k < VOIX; k++)
		{
			voix *x = &v[k];
			if (!x->son)
				continue;
			const int scene = k != BRUIT;
			x->depuis += (double)m / frequence;
			const double cible = scene && x->depuis > OUBLI ? 0 : x->cible;
			const double marche = 1.0 / ((scene && x->depuis > OUBLI ? 0.05 : FONDU) * frequence);
			for (int i = 0; i < m; i++)
			{
				const size_t p = (size_t)x->place;
				const double f = x->place - (double)p;
				if (scene)
					x->gain += x->gain < cible ? fmin(marche, cible - x->gain) : -fmin(marche, x->gain - cible);
				somme[i] += (float)((x->son[p] * (1 - f) + x->son[p + 1 < x->n ? p + 1 : scene ? 0 : p] * f) * x->gain);
				x->place += x->pas;
				if (x->place >= (double)x->n)
				{
					if (!scene)
					{
						x->son = NULL;
						break;
					}
					x->place -= (double)x->n;
				}
			}
			if (scene && x->gain <= 0 && cible <= 0)
				x->son = NULL;
		}
		for (int i = 0; i < m; i++)
			s[i] = (int16_t)(somme[i] > 32767 ? 32767 : somme[i] < -32768 ? -32768 : somme[i]);
		s += m;
		n -= m;
	}
}

static int ouvrir(int f)
{
	SDL_AudioSpec voulu;
	if (sortie || refuse)
		return sortie != 0;
	SDL_zero(voulu);
	voulu.freq = frequence = f;
	voulu.format = AUDIO_S16SYS;
	voulu.channels = 1;
	voulu.samples = 512;
	voulu.callback = meler;
	sortie = SDL_OpenAudioDevice(NULL, 0, &voulu, NULL, 0);
	refuse = !sortie;
	if (sortie)
		SDL_PauseAudioDevice(sortie, 0);
	return sortie != 0;
}

void menu_audio_regler(double vol, int bruits, int scenes)
{
	volume = vol;
	bruits_oui = bruits && vol > 0;
	scenes_oui = scenes && vol > 0;
}

void menu_audio_bruit(int rang, int son)
{
	size_t n = 0;
	int f = 0;
	const int16_t *s = bruits_oui ? vitrine_son(rang, son, &n, &f) : NULL;
	if (!s || !n || f <= 0 || !ouvrir(f))
		return;
	/* (les gestes plus doux quand une démonstration s'entend) */
	double g = volume * 0.5;
	SDL_LockAudioDevice(sortie);
	for (int k = 0; k < VITRINES_MAX && son != VITRINE_PIECE; k++)
		if (v[k].son)
			g = volume * 0.25;
	v[BRUIT] = (voix){ s, n, 0, (double)f / frequence, g, g, 0 };
	SDL_UnlockAudioDevice(sortie);
}

/* La voix k suit ces échantillons, à la place demandée, vers le niveau 'cible' */
static void suivre(int k, const int16_t *son, size_t n, int f, double s, double cible)
{
	const double place = fmod(s * f, (double)n);
	SDL_LockAudioDevice(sortie);
	voix *x = &v[k];
	const double ecart = fabs(x->place - place);
	if (x->son != son)
		*x = (voix){ son, n, place, (double)f / frequence, 0, 0, 0 };
	else if (x->gain <= 0 || (ecart > 0.08 * f && ecart < (double)n - 0.08 * f))
		x->place = place;
	x->cible = cible;
	x->depuis = 0;
	SDL_UnlockAudioDevice(sortie);
}

void menu_audio_scene(int rang, double s, double plein, double part)
{
	size_t n = 0;
	int f = 0;
	double niveau = 0;
	const int16_t *son = scenes_oui && rang >= 0 && rang < VITRINES_MAX ? vitrine_demo_son(rang, &n, &f, &niveau) : NULL;
	if (!son || !n || f <= 0 || !ouvrir(f))
		return;
	const double fond = niveau > 0 ? fmin(0.8, 0.5 * pow(NIVEAU / niveau, 0.75)) : 0.5;
	suivre(rang, son, n, f, s, volume * (fond + (1 - fond) * plein) * part);
}

void menu_audio_film(const int16_t *son, size_t n, int f, double s)
{
	if (son && n && f > 0 && volume > 0 && ouvrir(f))
		suivre(GALERIE, son, n, f, s, volume);
}

void menu_audio_oublier(const void *debut, const void *fin)
{
	if (!sortie || !debut)
		return;
	SDL_LockAudioDevice(sortie);
	for (int k = 0; k < VOIX; k++)
		if ((const uint8_t *)v[k].son >= (const uint8_t *)debut && (const uint8_t *)v[k].son < (const uint8_t *)fin)
			v[k].son = NULL;
	SDL_UnlockAudioDevice(sortie);
}

void menu_audio_fermer(void)
{
	if (sortie)
		SDL_CloseAudioDevice(sortie);
	sortie = 0;
	refuse = 0;
	memset(v, 0, sizeof(v));
}
