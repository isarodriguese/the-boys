// Programa principal do projeto "The Boys - 2025/2"
// Autor: ISADORA RODRIGUES ESPINHA, GRR 20252213

#include "eventos.h"
#include "mundo.h"

int main ()
{
	// Iniciar o mundo
	struct mundo_t *W = inicia_mundo();

	// Executar o laço de simulação
	executa_simulacao(W);

	// Destruir o mundo
	destroi_mundo(W);

	return (0) ;
}