/*
 * rtypeleo/ports/sdl : R-Type Leo pour le main de la collection R-Type, sans aucun en-tête de la carte M92 : le runtime porte les
 * mêmes noms dans les deux familles (irem/v30.h), leurs en-têtes ne vont pas dans la même unité de compilation.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef RTYPELEO_COLLECTION_RTYPELEO_H
#define RTYPELEO_COLLECTION_RTYPELEO_H

#include "frontal/frontal.h"

frontal_collection_jeu collection_rtypeleo(void);

#endif
