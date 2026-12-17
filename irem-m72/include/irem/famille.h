/*
 * irem-m72 : la famille de la carte, pour le code commun aux familles Irem (v30.c, ym2151.c, pic.c ; 2026-12-16).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Sans option, la famille M72 (et M84) : irem-m72/include/irem/m72.h, les noms m72_*. Avec -DIREM_M92, la M92 :
 * irem-m92/include/irem/m92.h, les noms m92_*. Les deux cartes offrent les mêmes fonctions sous leur préfixe ;
 * IREM_FAMILLE(nom) le donne. Compilé pour la M72, ce code donne les mêmes octets qu'avant la mise en commun.
 */
#ifndef IREM_FAMILLE_H
#define IREM_FAMILLE_H

#ifdef IREM_M92
#include "irem/m92.h"
#define IREM_FAMILLE(nom) m92_##nom
#else
#include "irem/m72.h"
#define IREM_FAMILLE(nom) m72_##nom
#endif

#endif
