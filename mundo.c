#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "mundo.h"
#include "conjunto.h"
#include "fila.h"
#include "fprio.h"
#include "eventos.h"

struct mundo_t *inicia_mundo ()
{
	srand(time(NULL));

	struct mundo_t *W = malloc(sizeof(struct mundo_t));

	if (W == NULL) return NULL;

	W->nHerois = N_HEROIS; 
	W->Herois = malloc(N_HEROIS * sizeof(struct heroi_t));

	W->nBases = N_BASES;
	W->Bases = malloc(N_BASES * sizeof(struct base_t));

	W->nMissoes = N_MISSOES;
	W->Missoes = malloc(N_MISSOES * sizeof(struct missao_t));

	//verificar alocação de vetor!!!!

	W->nHabilidades = N_HABILIDADES;
	W->nCompostosV = N_COMPOSTOS_V;
	W->nEventos = 0;
	W->acabou = 0;

	W->relogio = T_INICIO;
	W->tamanho.x = N_TAMANHO_MUNDO;
	W->tamanho.y = N_TAMANHO_MUNDO;

	W->LEF = fprio_cria();

	inicia_herois(W);
	inicia_bases(W);
	inicia_missoes(W);
	eventos_iniciais(W);

	return W;
}

void inicia_herois (struct mundo_t *W)
{
	int i;

	for (i = 0; i < N_HEROIS; i++)
	{
		struct heroi_t *H = &W->Herois[i];

		H->ID = i;
		H->xp = 0;
		H->vivo = 1;
		H->paciencia = rand() % (101); //[0...100]
		H->velocidade = (rand() % (5000 - 50 + 1)) + 50; //[50...5000]

		int tam_cjto = (rand() % (3 - 1 + 1)) + 1; //[1...3]
		H->habilidades = cjto_aleat(tam_cjto, N_HABILIDADES);
	}
}

void inicia_bases (struct mundo_t *W)
{
	int i;

	for (i = 0; i < N_BASES; i++)
	{
		struct base_t *B = &W->Bases[i];

		B->ID = i;
		B->nMissoes = 0;
		B->local.x = (rand() % (N_TAMANHO_MUNDO - 1 - 0 + 1)) + 0;
		B->local.y = (rand() % (N_TAMANHO_MUNDO - 1 - 0 + 1)) + 0;
		B->lotacao = (rand() % (10 - 3 + 1)) + 3;
		B->presentes = cjto_cria(N_HEROIS);
		B->habilidades = cjto_cria(N_HABILIDADES);
		B->espera = fila_cria();
		B->filaMAX = 0;
	}
}

void inicia_missoes (struct mundo_t *W)
{
	int i;

	for (i = 0; i < N_MISSOES; i++)
	{
		struct missao_t *M = &W->Missoes[i];

		M->ID = i;
		M->tentativas = 1;
		M->cumprida = 0;
		M->local.x = (rand() % (N_TAMANHO_MUNDO - 1 - 0 + 1)) + 0;
		M->local.y = (rand() % (N_TAMANHO_MUNDO - 1 - 0 + 1)) + 0;
		int tam_cjto = (rand() % (10 - 6 + 1)) + 6; //[6...10]
		M->habilidades = cjto_aleat(tam_cjto, N_HABILIDADES);
	}
}

void destroi_mundo (struct mundo_t *W)
{
	int i;

	if (W == NULL) return;

	for (i = 0; i < W->nHerois; i++)
	{
		struct heroi_t *H = &W->Herois[i];
		H->habilidades = cjto_destroi(H->habilidades);
	}
	free(W->Herois);
	W->Herois = NULL;

	for (i = 0; i < W->nBases; i++)
	{
		struct base_t *B = &W->Bases[i];
		B->presentes = cjto_destroi(B->presentes);
		B->habilidades = cjto_destroi(B->habilidades);
		B->espera = fila_destroi(B->espera);
	}
	free(W->Bases);
	W->Bases = NULL;

	for (i = 0; i < W->nMissoes; i++)
	{
		struct missao_t *M = &W->Missoes[i];
		M->habilidades = cjto_destroi(M->habilidades);
	}
	free(W->Missoes);
	W->Missoes = NULL;

	fprio_destroi(W->LEF);

	free(W);
}