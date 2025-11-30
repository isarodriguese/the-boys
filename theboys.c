// programa principal do projeto "The Boys - 2025/2"
// Autor: ISADORA RODRIGUES ESPINHA, GRR 20252213

#include "eventos.h"
#include "mundo.h"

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