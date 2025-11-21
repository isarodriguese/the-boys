// programa principal do projeto "The Boys - 2024/2"
// Autor: xxxxx, GRR xxxxxx

// seus #includes vão aqui
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "conjunto.h"
#include "fila.h"
#include "mundo.h"

// seus #defines vão aqui

// minimize o uso de variáveis globais

void imprime_mundo (struct mundo_t *W)
{
    printf("Número de herois: %d\n Número de bases: %d\n Número de missões: %d\n Número de Habilidades: %d\n Número de compostosV: %d\n Tamanho do mundo: (%d, %d)\n Tempo: %d", W->nHerois, W->nBases, W->nMissoes, W->nHabilidades, W->nCompostosV, W->tamanho.x, W->tamanho.y, W->relogio);
}

void imprime_heroi(struct heroi_t *H)
{
    printf("ID %d\n", H->ID);
    printf("XP: %d\n", H->xp);
    printf("Paciencia: %d\n", H->paciencia);
    printf("Velocidade: %d\n", H->velocidade);
    //printf("Base ID   : %d\n", H->baseID);

    printf("  Habilidades: ");
    if (H->habilidades == NULL) {
        printf("(nenhum conjunto)\n");
    } else {
        cjto_imprime(H->habilidades);  // imprime "item item ..." sem \n
        printf("\n");
    }
}

void imprime_herois (struct mundo_t *W)
{
    int i;
    for (i = 0; i < N_HEROIS; i++)
    {
        printf("Heroi %d: \n", i);
        imprime_heroi(&W->Herois[i]);
    }
}

void imprime_base(struct base_t *B)
{
    printf("ID %d\n", B->ID);
    printf("  Lotação        : %d\n", B->lotacao);
    printf("  Local : (%d, %d)\n", B->local.x, B->local.y);

    printf("  Presentes: ");
    if (B->presentes == NULL) {
        printf("(nenhum conjunto)\n");
    } else {
        cjto_imprime(B->presentes);  // imprime "item item ..." sem \n
        printf("\n");
    }

	printf("  Fila: ");
    if (B->espera == NULL) {
        printf("(nenhuma fila)\n");
    } else {
        fila_imprime(B->espera);  // imprime "item item ..." sem \n
        printf("\n");
    }
}

void imprime_bases (struct mundo_t *W)
{
    int i;
    for (i = 0; i < N_BASES; i++)
    {
        printf("Base %d: \n", i);
        imprime_base(&W->Bases[i]);
    }		
}

void imprime_missao(struct missao_t *M)
{
    printf("ID %d\n", M->ID);
    printf("  Local : (%d, %d)\n", M->local.x, M->local.y);

    printf("  Habilidades: ");
    if (M->habilidades == NULL) {
        printf("(nenhum conjunto)\n");
    } else {
        cjto_imprime(M->habilidades);  // imprime "item item ..." sem \n
        printf("\n");
    }
}

void imprime_missoes (struct mundo_t *W)
{
    int i;
    for (i = 0; i < N_MISSOES; i++)
    {
        printf("Missão %d: \n", i);
        imprime_missao(&W->Missoes[i]);
    }		
}	


// programa principal
int main ()
{
// iniciar o mundo

// executar o laço de simulação

// destruir o mundo

//testes do mundo
    srand(time(NULL));

	struct mundo_t *W = inicia_mundo();

	inicia_herois(W);
	inicia_bases(W);
    inicia_missoes(W);

    imprime_mundo(W);
    imprime_herois(W);
    imprime_bases(W);
    imprime_missoes(W);

	return (0) ;
}