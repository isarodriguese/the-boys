#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

// descreve um nodo da fila 
struct fila_nodo_t
{
	int item;					// item associado ao nodo
	struct fila_nodo_t *prox;	// próximo nodo
};

// descreve uma fila 
struct fila_t
{
	struct fila_nodo_t *prim ;	// primeiro nodo da fila
	struct fila_nodo_t *ult ;	// último nodo da fila
	int num ;					// número de itens na fila
};

// Cria uma fila vazia.
// Retorno: ponteiro para a fila criada ou NULL se erro.
struct fila_t *fila_cria ()
{
	struct fila_t *f = malloc(sizeof(struct fila_t));

	if (f == NULL) return NULL;

	f->prim = NULL;
	f->ult = NULL;
	f->num = 0;

	return f;
}

// Libera todas as estruturas de dados da fila, inclusive os itens.
// Retorno: NULL.
struct fila_t *fila_destroi (struct fila_t *f)
{
	struct fila_nodo_t *atual, *prox;

	if (f == NULL) return NULL;

	atual = f->prim;
	while (atual != f->ult) //?
	{
		prox = atual->prox;
		free(atual->item);
		free(atual);
		atual = prox;
	}

	free(f);

	return NULL;
}

// Insere um item no final da fila (politica FIFO).
// Retorno: 1 se tiver sucesso ou 0 se falhar.
int fila_insere (struct fila_t *f, int item)
{
	struct fila_nodo_t *novo = malloc(sizeof(struct fila_nodo_t));
	struct fila_nodo_t *ultimo;

	if ((novo == NULL) || (f == NULL)) return 0;

	novo->item = item;
	novo->prox = NULL;

	if (fila_tamanho(f) == 0) f->prim = novo;

	else
	{
		ultimo = f->prim;
		while (ultimo != f->ult) ultimo = ultimo->prox;

		ultimo->prox = novo;
	}

	f->ult = novo;
	f->num++;
	return 1;
}

// Retira o primeiro item da fila e o devolve
// Retorno 1 se a operação foi bem sucedida e 0 caso contrário
int fila_retira (struct fila_t *f, int *item)
{
	if (fila_tamanho(f) == 0) return 0;

	struct fila_nodo_t *aux;

	if (fila_tamanho(f) == 1) f->ult = NULL;

	aux = f->prim;
	*item = aux->item;

	f->prim = aux->prox;
	f->num--;

	free(aux);

	return 1;
}

// Informa o número de itens na fila.
// Retorno: N >= 0 ou -1 se erro.
int fila_tamanho (struct fila_t *f)
{
	if (f == NULL) return -1;

	return f->num;
}

// Imprime o conteúdo da fila 
void fila_imprime (struct fila_t *f)
{
	aux = f->prim;
	while (aux != f->ult)
	{
		printf("%d ", aux->item);
		aux = aux->prox;
	}
	printf("%d", aux->item);
}
