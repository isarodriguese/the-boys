// programa principal do projeto "The Boys - 2024/2"
// Autor: ISADORA RODRIGUES ESPINHA, GRR 20252213

// seus #includes vão aqui
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "conjunto.h"
#include "eventos.h"
#include "fila.h"
#include "fprio.h"
#include "mundo.h"

// seus #defines vão aqui
//constantes
#define T_INICIO 0
#define T_FIM_DO_MUNDO 525600
#define N_TAMANHO_MUNDO 20000
#define N_HABILIDADES 10
#define N_HEROIS (N_HABILIDADES * 5)
#define N_BASES (N_HEROIS / 5)
#define N_MISSOES (T_FIM_DO_MUNDO / 100)
#define N_COMPOSTOS_V (N_HABILIDADES * 3)

//tipos dos eventos
#define EV_CHEGA 0
#define EV_ESPERA 1
#define EV_DESISTE 2
#define EV_AVISA 3
#define EV_ENTRA 4
#define EV_SAI 5
#define EV_VIAJA 6
#define EV_MORRE 7
#define EV_MISSAO 8
#define EV_FIM 9

// minimize o uso de variáveis globais
struct fprio_t *LEF;

// programa principal
int main ()
{
	srand(time(0));
	
	// iniciar o mundo
	struct mundo_t *W = inicia_mundo();

	// executar o laço de simulação
	LEF = *fprio_cria();
	eventos_iniciais(W);
	executa_simulacao(W);

	// destruir o mundo
	destroi_mundo(W);

	return (0) ;
}