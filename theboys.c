// programa principal do projeto "The Boys - 2025/2"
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

// programa principal
int main ()
{
	// iniciar o mundo
	struct mundo_t *W = inicia_mundo();

	// executar o laço de simulação
	executa_simulacao(W);

	// destruir o mundo
	destroi_mundo(W);

	return (0) ;
}