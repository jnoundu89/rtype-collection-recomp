/*
 * frontal : relancer le jeu lui-même en processus enfant, à basse priorité (refonte, sous-lot M3 : le calcul des
 * aperçus des départs), et l'arrêter ; côté enfant, sortir seul quand le jeu qui l'a lancé n'est plus là.
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 *
 * Linux : posix_spawn de /proc/self/exe ; l'enfant baisse sa priorité (nice 10) et reçoit SIGTERM à la mort du parent
 * (PR_SET_PDEATHSIG), en plus de surveiller son numéro. Windows : CreateProcessW du module, BELOW_NORMAL, sans
 * fenêtre ; l'enfant attend sur le processus du parent.
 */
#ifndef FRONTAL_PROCESSUS_H
#define FRONTAL_PROCESSUS_H

/* Lance l'exécutable courant avec ces arguments (args[0] est ignoré, terminé par NULL) ; « --parent PID » est ajouté.
 * Rend 0, ou -1. Un seul enfant à la fois. */
int processus_lancer(const char *const *args);
/* 1 si l'enfant tourne encore */
int processus_en_cours(void);
/* Arrête l'enfant s'il tourne (et attend sa fin) */
void processus_arreter(void);
/* Côté enfant : basse priorité, et la surveillance du parent dont le numéro est donné */
void processus_enfant(unsigned long parent);
/* Côté enfant : 1 si le parent est toujours là */
int processus_parent_vivant(void);

#endif
