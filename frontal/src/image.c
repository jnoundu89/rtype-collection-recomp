/*
 * frontal : une image dans le sens de l'écran (voir image.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#include "frontal/image.h"

#include <stddef.h>
#include <string.h>

void image_tourner(const uint32_t *source, int l, int h, int rotation, uint32_t *cible, int *tl, int *th)
{
	const int debout = rotation == 90 || rotation == 270;
	*tl = debout ? h : l;
	*th = debout ? l : h;
	if (!debout && rotation != 180)
	{
		memcpy(cible, source, (size_t)l * (size_t)h * sizeof(uint32_t));
		return;
	}
	for (int y = 0; y < *th; y++)
		for (int x = 0; x < *tl; x++)
		{
			const int sx = rotation == 90 ? y : rotation == 180 ? l - 1 - x : l - 1 - y;
			const int sy = rotation == 90 ? h - 1 - x : rotation == 180 ? h - 1 - y : x;
			*cible++ = source[(size_t)sy * (size_t)l + (size_t)sx];
		}
}
