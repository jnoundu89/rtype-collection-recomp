/*
 * frontal : une coroutine (voir coroutine.h).
 * Copyright (c) 2026, ArcRecomp. BSD 3-Clause License.
 */
#ifndef _WIN32
#define _XOPEN_SOURCE 600            /* ucontext.h */
#endif

#include "frontal/coroutine.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* marge sous l'adresse la plus basse vue dans la pile en usage : la zone rouge de x86-64 (128 octets) et le cadre de
 * la fonction qui change de contexte */
#define MARGE_PILE 1024

#ifdef _WIN32
/* Windows x86-64 : un changement de contexte à nous (les fibres du système ne montrent ni leur contexte ni les bornes de
 * leur pile, et l'état en mémoire en a besoin). coroutine_bascule pousse sur la pile en cours les registres que l'ABI
 * de Windows garde (RBX, RBP, RDI, RSI, R12 à R15, XMM6 à XMM15) et les bornes de la pile du TEB (StackBase en gs:8,
 * StackLimit en gs:16, que longjmp et le déroulement vérifient), range RSP, prend celui de l'autre côté et dépile les
 * siens. Le contexte d'une coroutine qui a cédé est donc son seul RSP : tout le reste est sur sa pile. */
#include <windows.h>

struct coroutine {
	void *rsp;                       /* le RSP de la coroutine quand elle ne tourne pas */
	void *rsp_appelante;
	void (*fonction)(void *);
	void *argument;
	int finie;
	char *pile;
	size_t taille;
};

static coroutine *en_cours;

void coroutine_bascule(void **sauve, void *prend);
__asm__(
	".text\n"
	".p2align 4\n"
	".globl coroutine_bascule\n"
	"coroutine_bascule:\n"
	"	pushq %rbp\n"
	"	pushq %rbx\n"
	"	pushq %rdi\n"
	"	pushq %rsi\n"
	"	pushq %r12\n"
	"	pushq %r13\n"
	"	pushq %r14\n"
	"	pushq %r15\n"
	"	subq $168, %rsp\n"
	"	movdqu %xmm6, 0(%rsp)\n"
	"	movdqu %xmm7, 16(%rsp)\n"
	"	movdqu %xmm8, 32(%rsp)\n"
	"	movdqu %xmm9, 48(%rsp)\n"
	"	movdqu %xmm10, 64(%rsp)\n"
	"	movdqu %xmm11, 80(%rsp)\n"
	"	movdqu %xmm12, 96(%rsp)\n"
	"	movdqu %xmm13, 112(%rsp)\n"
	"	movdqu %xmm14, 128(%rsp)\n"
	"	movdqu %xmm15, 144(%rsp)\n"
	"	movq %gs:8, %rax\n"
	"	pushq %rax\n"
	"	movq %gs:16, %rax\n"
	"	pushq %rax\n"
	"	movq %rsp, (%rcx)\n"
	"	movq %rdx, %rsp\n"
	"	popq %rax\n"
	"	movq %rax, %gs:16\n"
	"	popq %rax\n"
	"	movq %rax, %gs:8\n"
	"	movdqu 0(%rsp), %xmm6\n"
	"	movdqu 16(%rsp), %xmm7\n"
	"	movdqu 32(%rsp), %xmm8\n"
	"	movdqu 48(%rsp), %xmm9\n"
	"	movdqu 64(%rsp), %xmm10\n"
	"	movdqu 80(%rsp), %xmm11\n"
	"	movdqu 96(%rsp), %xmm12\n"
	"	movdqu 112(%rsp), %xmm13\n"
	"	movdqu 128(%rsp), %xmm14\n"
	"	movdqu 144(%rsp), %xmm15\n"
	"	addq $168, %rsp\n"
	"	popq %r15\n"
	"	popq %r14\n"
	"	popq %r13\n"
	"	popq %r12\n"
	"	popq %rsi\n"
	"	popq %rdi\n"
	"	popq %rbx\n"
	"	popq %rbp\n"
	"	ret\n");

/* Le premier retour de coroutine_bascule sur une pile neuve arrive ici, comme un appel : la coroutine en cours est
 * celle qui démarre */
static void depart(void)
{
	coroutine *c = en_cours;
	c->fonction(c->argument);
	c->finie = 1;
	coroutine_bascule(&c->rsp, c->rsp_appelante);
}

coroutine *coroutine_creer(void (*fonction)(void *), void *argument, size_t taille)
{
	coroutine *c = (coroutine *)calloc(1, sizeof(coroutine));
	if (!c)
		return NULL;
	c->pile = (char *)malloc(taille);
	if (!c->pile)
	{
		free(c);
		return NULL;
	}
	c->fonction = fonction;
	c->argument = argument;
	c->taille = taille;
	/* La pile neuve, du haut vers le bas : 48 octets libres (dont l'espace d'ombre que l'appelant d'une fonction lui
	 * réserve), l'adresse de « depart » à une adresse multiple de 16 (après le « ret », RSP vaut 8 modulo 16, comme à
	 * l'entrée d'une fonction appelée), puis ce que coroutine_bascule dépile : 8 registres à zéro, la zone des XMM,
	 * StackBase et StackLimit. */
	uint64_t *p = (uint64_t *)(((uintptr_t)(c->pile + taille) & ~(uintptr_t)15) - 48);
	*p = (uint64_t)(uintptr_t)depart;
	for (int i = 0; i < 8; i++)
		*--p = 0;
	p -= 168 / 8;
	memset(p, 0, 168);
	*--p = (uint64_t)(uintptr_t)(c->pile + taille);   /* StackBase */
	*--p = (uint64_t)(uintptr_t)c->pile;              /* StackLimit */
	c->rsp = p;
	return c;
}

int coroutine_reprendre(coroutine *c)
{
	if (c->finie)
		return 0;
	coroutine *avant = en_cours;
	en_cours = c;
	coroutine_bascule(&c->rsp_appelante, c->rsp);
	en_cours = avant;
	return !c->finie;
}

void coroutine_ceder(void)
{
	coroutine *c = en_cours;
	coroutine_bascule(&c->rsp, c->rsp_appelante);
}

void coroutine_detruire(coroutine *c)
{
	if (!c)
		return;
	free(c->pile);
	free(c);
}

void coroutine_pile_en_usage(const coroutine *c, void **debut, size_t *taille)
{
	/* exactement : du RSP rangé (les registres poussés par coroutine_bascule compris) au sommet */
	*debut = c->rsp;
	*taille = (size_t)(c->pile + c->taille - (char *)c->rsp);
}

void coroutine_contexte(coroutine *c, void **contexte, size_t *taille)
{
	*contexte = &c->rsp;
	*taille = sizeof(c->rsp);
}

#else
#include <ucontext.h>

struct coroutine {
	ucontext_t contexte, appelante;
	void (*fonction)(void *);
	void *argument;
	int finie;
	char *pile;
	size_t taille;
	char *bas_vu;
};

static coroutine *en_cours, *a_demarrer;

static void depart(void)
{
	coroutine *c = a_demarrer;
	c->fonction(c->argument);
	c->finie = 1;
	/* uc_link ramène à l'appelante */
}

coroutine *coroutine_creer(void (*fonction)(void *), void *argument, size_t taille)
{
	/* volatile : getcontext peut revenir deux fois */
	coroutine *volatile c = (coroutine *)calloc(1, sizeof(coroutine));
	if (!c)
		return NULL;
	c->pile = (char *)malloc(taille);
	if (!c->pile || getcontext(&c->contexte) != 0)
	{
		free(c->pile);
		free(c);
		return NULL;
	}
	c->fonction = fonction;
	c->argument = argument;
	c->taille = taille;
	c->contexte.uc_stack.ss_sp = c->pile;
	c->contexte.uc_stack.ss_size = taille;
	c->contexte.uc_link = &c->appelante;
	a_demarrer = c;
	makecontext(&c->contexte, depart, 0);
	return c;
}

int coroutine_reprendre(coroutine *c)
{
	if (c->finie)
		return 0;
	coroutine *avant = en_cours;
	en_cours = c;
	a_demarrer = c;
	swapcontext(&c->appelante, &c->contexte);
	en_cours = avant;
	return !c->finie;
}

void coroutine_ceder(void)
{
	coroutine *c = en_cours;
	volatile char repere = 0;
	c->bas_vu = (char *)&repere;
	swapcontext(&c->contexte, &c->appelante);
}

void coroutine_detruire(coroutine *c)
{
	if (!c)
		return;
	free(c->pile);
	free(c);
}

void coroutine_pile_en_usage(const coroutine *c, void **debut, size_t *taille)
{
	char *bas = c->bas_vu ? c->bas_vu - MARGE_PILE : c->pile;
	if (bas < c->pile)
		bas = c->pile;
	*debut = bas;
	*taille = (size_t)(c->pile + c->taille - bas);
}

void coroutine_contexte(coroutine *c, void **contexte, size_t *taille)
{
	*contexte = &c->contexte;
	*taille = sizeof(c->contexte);
}
#endif

