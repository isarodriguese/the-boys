#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "mundo.h"
#include "conjunto.h"
#include "fila.h"

struct heroi_t
{
	int ID;
	struct cjto_t *habilidades;
	int paciencia;
	int velocidade;
	int xp;
	int baseID;
};

struct base_t
{
	int ID;
	int lotacao;
	struct cjto_t *presentes;
	struct fila_t espera;
	struct coord_t local;
};

struct missao_t
{
	int ID;
	struct cjto_t *habilidades;
	struct coord_t local;
};

struct mundo_t
{
	int nHerois;
	struct heroi_t *Herois;

	int nBases;
	struct base_t *Bases;

	int nMissoes;
	struct missao_t *Missoes;

	int nHabilidades;
	int nCompostosV;

	struct coord_t tamanho;
	int relogio;
};

struct coord_t
{
	int x;
	int y;
};

struct mundo_t *inicia_mundo ()
{
	struct mundo_t *W = malloc(sizeof(struct mundo_t));

	if (W == NULL) return NULL;

	W->nHerois = N_HEROIS; 
	W->Herois = malloc(N_HEROIS * sizeof(struct heroi_t));

	W->nBases = N_BASES;
	W->Bases = malloc(N_BASES * sizeof(struct base_t));

	W->nMissoes = N_MISSOES;
	W->Missoes = malloc(N_MISSOES * sizeof(struct missao_t);)

	W->nHabilidades = N_HABILIDADES;
	W->nCompostosV = N_COMPOSTOS_V;

	W->relogio = T_INICIO;
	W->tamanho.x = N_TAMANHO_MUNDO;
	W->tamanho.y = N_TAMANHO_MUNDO;

	return m;
}

void inicia_herois (struct mundo_t *W)
{
	int i;

	for (i = 0; i < N_HEROIS; i++)
	{
		struct heroi_t *H = &W->Herois[i];

		H->ID = i;
		H->xp = 0;
		H->paciencia = rand() % (101); //[0...100]
		H->velocidade = (rand() % (5000 - 50 + 1)) + 50; //[50...5000]

		int tam_cjto = (rand() % (3 - 1 + 1)) + 1 //[1...3]
		H->habilidades = cjto_aleat(tam_cjto, N_HABILIDADES);
	}
}

void inicia_bases (s)
{
	int i;

	for (i = 0; i < N_BASES; i++)
	{
		struct base_t *B = &W->Bases[i];

		B->ID = i;
		//a completar
	}
}