#include <stdio.h>
#include <stdlib>
#include "fprio.h"

// descreve um nodo da fila de prioridades
struct fpnodo_t
{
	void *item ;			// item associado ao nodo
	int   tipo ;			// tipo do item
	int   prio ;			// prioridade do item
	struct fpnodo_t *prox;	// próximo nodo
};

// descreve uma fila de prioridades
struct fprio_t
{
	struct fpnodo_t *prim ;	// primeiro nodo da fila
	struct fpnodo_t *fim;		// último nodo da fila
	int num ;			// número de itens na fila
};

// Cria uma fila vazia.
// Retorno: ponteiro para a fila criada ou NULL se erro.
struct fprio_t *fprio_cria ()
{
	struct fprio_t *f = malloc(sizeof(struct fprio_t));

	if (f == NULL) return NULL;

	f->prim = NULL;
	f->fim = NULL;
	f->num = 0;

	return f;
}

// Libera todas as estruturas de dados da fila, inclusive os itens.
// Retorno: NULL.
struct fprio_t *fprio_destroi (struct fprio_t *f)
{
	struct fpnodo_t *atual, *prox;

	if (f == NULL) return NULL;

	atual = f->prim;
	while (atual != f->fim)
	{
		prox = atual->prox;
		free(atual->item);
		free(atual);
		atual = prox;
	}

	free(atual->item); //libera o último nodo que não entra no laço
	free(atual);

	free(f);

	return NULL;
}

// Insere o item na fila, mantendo-a ordenada por prioridades crescentes.
// Itens com a mesma prioridade devem respeitar a politica FIFO (retirar
// na ordem em que inseriu).
// Inserir duas vezes o mesmo item (o mesmo ponteiro) é um erro.
// Retorno: número de itens na fila após a operação ou -1 se erro.
int fprio_insere (struct fprio_t *f, void *item, int tipo, int prio)//conferir
{
	if ((f == NULL) || (item == NULL)) return -1;
	
	struct fpnodo_t *novo = malloc(sizeof(struct fpnodo_t));
	struct fpnodo_t *aux, *ant;

	if (novo == NULL) return -1;

	novo->item = item;
	novo->tipo = tipo;
	novo->prio = prio;

	if (fprio_tamanho(f) == 0)
	{
		novo->prox = NULL;
		f->prim = novo;
		f->fim = novo;
	}

	else
	{
		aux = f->prim;
		ant = NULL;

		while ((aux != f->fim) && (aux->prio <= prio)) //f->fim?
		{
			if (aux->item == item) //se o item já está na fila, ele não é inserido
			{
				free(novo);
				return -1;
			}
			ant = aux;
			aux = aux->prox;
		}

		novo->prox = aux; 

		if (ant == NULL) f->prim = novo;
		else ant->prox = novo;
	}

	f->num++;

	return f->num;
}

// Retira o primeiro item da fila e o devolve; o tipo e a prioridade
// do item são devolvidos nos parâmetros "tipo" e "prio".
// Retorno: ponteiro para o item retirado ou NULL se fila vazia ou erro.
void *fprio_retira (struct fprio_t *f, int *tipo, int *prio)
{
	struct fpnodo_t *primeiro;
	void *item;

	if ((f == NULL) || (tipo == NULL) || (prio == NULL) || (fprio_tamanho(f) == 0)) return NULL;

	if (fprio_tamanho(f) == 1) f->fim = NULL;

	primeiro = f->prim;

	*tipo = primeiro->tipo;
	*prio = primeiro->prio;
	item = primeiro->item;

	f->prim = primeiro->prox;
	f->num--;

	free(primeiro);

	return item;
}

// Informa o número de itens na fila.
// Retorno: N >= 0 ou -1 se erro.
int fprio_tamanho (struct fprio_t *f)
{
	if (f == NULL) return -1;

	return f->num;
}

// Imprime o conteúdo da fila no formato "(tipo prio) (tipo prio) ..."
// Para cada item deve ser impresso seu tipo e sua prioridade, com um
// espaço entre valores, sem espaços antes ou depois e sem nova linha.
void fprio_imprime (struct fprio_t *f)
{
	//if ((f == NULL) || (f->prim == NULL)) return; 

	struct fpnodo_t *aux;

	aux = f->prim;
	while (aux != f->fim)
	{
		printf("(%d %d) ", aux->tipo, aux->prio);
		aux = aux->prox;
	}
	printf("(%d %d)", aux->tipo, aux->prio);
}