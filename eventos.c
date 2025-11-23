#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "eventos.h"
#include "mundo.h"
#include 

void eventos_iniciais (struct mundo_t *W)
{
	int i;

	struct fprio_t *LEF= *fprio_cria();

	//herois
	for (i = 0; i < N_HEROIS; i++)
	{
		H->base = rand() % (N_BASES); //[0...N_BASES-1]
		int tempo = rand() % (4320 - 0 + 1);
		fprio_insere(LEF, ); //na lef chega (tempo, H, base)
	}

	//missoes
	for (i = 0; i < N_MISSOES; i++)
	{
		int tempo = rand() % (T_FIM_DO_MUNDO - 0 + 1);
		fprio_insere(LEF, ); //na lef missao (tempo, M)
	}

	//lef evento FIM, com T_FIM_DO_MUNDO , FIM (tempo)- tempo = T_FIM_DO_MUNDO
}

void evento_chega (int T, struct heroi_t *H, struct base_t *B)
{
	H->baseID = B->ID;

	bool espera;

	if ((B->presentes->num < B->lotacao) && (fila_tamanho(B->espera) == 0)) espera = true;

	else espera = (H->paciencia) > (10 * fila_tamanho(B->espera));

	if (espera) //na lef o evento espera(agora, H, B)

	else //na lef o evento desiste(agora, H, B)
}

void evento_espera (int T, struct heroi_t *H, struct base_t *B)
{
	fila_insere(B->espera, H->ID);
	//na lef o evento avisa(agora, B)
}

void evento_desiste (int T, struct heroi_t *H, struct base_t *B)
{
	int D = rand() % (N_BASES);
	//na lef o evento viaja(agora, H, D)
}

void evento_avisa (int T, struct base_t *B)
{
	while ((B->presentes->num < B->lotacao) && (fila_tamanho(B->espera) != 0))
	{
		fila_retira(B->espera, H->ID); //?
		cjto_insere(B->presentes, H->ID);
		//na lef o evento ENTRA(agora, H', B)
	}
}

void evento_entra (int T, struct heroi_t *H, struct base_t *B)
{
	int TPB = 15 + H->paciencia * ((rand() % (20)) + 1);
	// na lef SAI (agora + TPB, H, B) 
}

void evento_sai (int T, struct heroi_t *H, struct base_t *B)
{
	cjto_retira(B->presentes, H->ID);
	int D = rand() % (N_BASES);
	// na lef VIAJA(agora, H, D)
	// na lef AVISA(agora, B)
}

void evento_viaja (int T, struct heroi_t *H, int D)
{
	
}