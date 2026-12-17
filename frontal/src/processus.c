/*
 * frontal : le processus enfant (voir processus.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef _WIN32
#define _GNU_SOURCE                      /* prctl, posix_spawn */
#endif

#include "frontal/processus.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARGS_MAX 24

#ifdef _WIN32

#include <windows.h>

static PROCESS_INFORMATION enfant;
static int lance;
static HANDLE parent;

/* Ajoute un argument à la ligne de commande, entre guillemets (les règles de CommandLineToArgvW) */
static void ajouter(wchar_t *ligne, size_t taille, const char *arg)
{
	wchar_t large[2048];
	if (!MultiByteToWideChar(CP_UTF8, 0, arg, -1, large, 2048))
		large[0] = 0;
	size_t n = wcslen(ligne);
	if (n + 4 >= taille)
		return;
	if (n)
		ligne[n++] = L' ';
	ligne[n++] = L'"';
	for (const wchar_t *p = large; *p && n + 4 < taille; p++)
	{
		size_t barres = 0;
		while (p[0] == L'\\')
		{
			barres++;
			p++;
		}
		if (!*p || *p == L'"')
		{
			/* les barres avant un guillemet ou la fin : doublées */
			for (size_t i = 0; i < barres * 2 && n + 4 < taille; i++)
				ligne[n++] = L'\\';
			if (!*p)
				break;
			ligne[n++] = L'\\';
			ligne[n++] = L'"';
			continue;
		}
		for (size_t i = 0; i < barres && n + 4 < taille; i++)
			ligne[n++] = L'\\';
		ligne[n++] = *p;
	}
	ligne[n++] = L'"';
	ligne[n] = 0;
}

int processus_lancer(const char *const *args)
{
	if (processus_en_cours())
		return -1;
	wchar_t exe[MAX_PATH], ligne[8192] = L"";
	if (!GetModuleFileNameW(NULL, exe, MAX_PATH))
		return -1;
	char exe8[MAX_PATH * 3];
	WideCharToMultiByte(CP_UTF8, 0, exe, -1, exe8, (int)sizeof(exe8), NULL, NULL);
	ajouter(ligne, 8192, exe8);
	for (int i = 1; args[i] && i < ARGS_MAX; i++)
		ajouter(ligne, 8192, args[i]);
	char pid[32];
	snprintf(pid, sizeof(pid), "%lu", (unsigned long)GetCurrentProcessId());
	ajouter(ligne, 8192, "--parent");
	ajouter(ligne, 8192, pid);
	STARTUPINFOW si;
	memset(&si, 0, sizeof(si));
	si.cb = sizeof(si);
	if (!CreateProcessW(exe, ligne, NULL, NULL, FALSE, BELOW_NORMAL_PRIORITY_CLASS | CREATE_NO_WINDOW, NULL, NULL, &si,
		&enfant))
		return -1;
	lance = 1;
	return 0;
}

int processus_en_cours(void)
{
	if (!lance)
		return 0;
	if (WaitForSingleObject(enfant.hProcess, 0) == WAIT_OBJECT_0)
	{
		CloseHandle(enfant.hProcess);
		CloseHandle(enfant.hThread);
		lance = 0;
	}
	return lance;
}

void processus_arreter(void)
{
	if (!processus_en_cours())
		return;
	TerminateProcess(enfant.hProcess, 0);
	WaitForSingleObject(enfant.hProcess, 2000);
	CloseHandle(enfant.hProcess);
	CloseHandle(enfant.hThread);
	lance = 0;
}

void processus_enfant(unsigned long pid)
{
	SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
	parent = OpenProcess(SYNCHRONIZE, FALSE, (DWORD)pid);
}

int processus_parent_vivant(void)
{
	return !parent || WaitForSingleObject(parent, 0) != WAIT_OBJECT_0;
}

#else

#include <signal.h>
#include <spawn.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

static pid_t enfant;
static unsigned long parent;

int processus_lancer(const char *const *args)
{
	if (processus_en_cours())
		return -1;
	char *argv[ARGS_MAX + 3];
	char pid[32];
	int n = 0;
	argv[n++] = (char *)"/proc/self/exe";
	for (int i = 1; args[i] && n < ARGS_MAX; i++)
		argv[n++] = (char *)args[i];
	snprintf(pid, sizeof(pid), "%lu", (unsigned long)getpid());
	argv[n++] = (char *)"--parent";
	argv[n++] = pid;
	argv[n] = NULL;
	pid_t p;
	if (posix_spawn(&p, "/proc/self/exe", NULL, NULL, argv, environ) != 0)
		return -1;
	enfant = p;
	return 0;
}

int processus_en_cours(void)
{
	if (enfant <= 0)
		return 0;
	int statut;
	if (waitpid(enfant, &statut, WNOHANG) == enfant)
		enfant = 0;
	return enfant > 0;
}

void processus_arreter(void)
{
	if (!processus_en_cours())
		return;
	kill(enfant, SIGTERM);
	int statut;
	waitpid(enfant, &statut, 0);
	enfant = 0;
}

void processus_enfant(unsigned long pid)
{
	parent = pid;
	if (setpriority(PRIO_PROCESS, 0, 10) != 0)
		fprintf(stderr, "aperçus : priorité inchangée\n");
	prctl(PR_SET_PDEATHSIG, SIGTERM);
	/* (le parent a pu mourir avant le prctl) */
	if (parent && (unsigned long)getppid() != parent)
		_exit(0);
}

int processus_parent_vivant(void)
{
	return !parent || (unsigned long)getppid() == parent;
}

#endif
