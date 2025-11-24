#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "eventos.h"
#include "mundo.h"
#include

void insere_na_LEF (int tipo, int tempo, int heroiID, int baseID, int missaoID)
{
	struct evento_t *evento = malloc(sizeof(struct evento_t)); //verifica null?
	
	evento->heroiID = heroiID;
	evento->baseID = baseID;
	evento->missaoID = missaoID;

	fprio_insere(LEF, evento, tipo, tempo);
}

void eventos_iniciais (struct mundo_t *W)
{
	int i;

	struct fprio_t *LEF= *fprio_cria();

	//herois
	for (i = 0; i < N_HEROIS; i++)
	{
		H->baseID = rand() % (N_BASES); //[0...N_BASES-1]
		int T = rand() % (4320 - 0 + 1);

		struct evento_t *evento = malloc(sizeof(struct evento_t)); //verifica null?
		evento->heroiID = i;
		evento->baseID = H->baseID;
		evento->missaoID = -1;

		fprio_insere(LEF, evento, EV_CHEGA, T); //na lef chega (tempo, H, base)
	}

	//missoes
	for (i = 0; i < N_MISSOES; i++)
	{
		int T = rand() % (T_FIM_DO_MUNDO - 0 + 1);

		struct evento_t *evento = malloc(sizeof(struct evento_t)); //verifica null?
		evento->heroiID = -1;
		evento->baseID = -1;
		evento->missaoID = i;

		fprio_insere(LEF, evento, EV_MISSAO, T); //na lef missao (tempo, M)
	}

	//lef evento FIM, com T_FIM_DO_MUNDO , FIM (tempo)- tempo = T_FIM_DO_MUNDO
}

void evento_chega (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	struct base_t *B = &W->Bases[evento->baseID];
	
	H->baseID = B->ID;

	bool espera;

	if ((B->presentes->num < B->lotacao) && (fila_tamanho(B->espera) == 0)) espera = true;

	else espera = (H->paciencia) > (10 * fila_tamanho(B->espera));

	if (espera)
	{
		printf("%6d: CHEGA HEROI %2d BASE %d (%2d/%2d) ESPERA", T, H->ID, H->baseID, B->presentes->num, B->lotacao);
		insere_na_LEF(EV_ESPERA, T, H->ID, H->baseID, -1); //na lef o evento espera(agora, H, B)
	}

	else
	{
		printf("%6d: CHEGA HEROI %2d BASE %d (%2d/%2d) DESISTE", T, H->ID, H->baseID, B->presentes->num, B->lotacao);
		insere_na_LEF(EV_DESISTE, T, H->ID, H->baseID, -1); //na lef o evento desiste(agora, H, B)
	}
}

void evento_espera (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	struct base_t *B = &W->Bases[evento->baseID];

	fila_insere(B->espera, H->ID);

	printf("%6d: ESPERA HEROI %2d BASE %d (%2d)", T, H->ID, B->ID, fila_tamanho(B->espera) - 1); //antes ou depois do insere?
	insere_na_LEF(EV_AVISA, T, -1, B->ID, -1); //na lef o evento avisa(agora, B)
}

void evento_desiste (struct mundo_t *W, struct evento_t *evento, int T)
{
	int destino = rand() % (N_BASES);
	struct base_t *D = &W->Bases[destino];
	struct heroi_t *H = &W->Herois[evento->heroiID];

	printf("%6d: DESIST HEROI %2d BASE %d", T, H->ID, evento->baseID);	
	insere_na_LEF(EV_VIAJA, T, H->ID, D->ID, -1); //na lef o evento viaja(agora, H, D)
}

void evento_avisa (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct base_t *B = &W->Bases[evento->baseID];
	int heroi;

	printf("%6d: AVISA PORTEIRO BASE %d (%2d/%2d) FILA [ ", T, B->ID, B->presentes->num, B->lotacao);
	fila_imprime(B->espera);
	printf(" ]");

	while ((B->presentes->num < B->lotacao) && (fila_tamanho(B->espera) != 0))
	{
		fila_retira(B->espera, heroi);

		struct heroi_t *H = &W->Herois[heroi];
		cjto_insere(B->presentes, H->ID);

		printf("%6d: AVISA PORTEIRO BASE %d ADMITE %2d", T, B->ID, H->ID);
		insere_na_LEF(EV_ENTRA, T, H->ID, B->ID, -1); //na lef o evento ENTRA(agora, H', B)
	}
}

void evento_entra (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	struct base_t *B = &W->Bases[evento->baseID];
	int TPB = 15 + H->paciencia * ((rand() % (20)) + 1);

	printf("%6d: ENTRA HEROI %2d BASE %d (%2d/%2d) SAI %d", T, H->ID, B->ID, B->presentes->num, B->lotacao);
	insere_na_LEF(EV_SAI, T + TPB, H->ID, B->ID, -1); // na lef SAI (agora + TPB, H, B) 
}

void evento_sai (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	struct base_t *B = &W->Bases[evento->baseID];

	cjto_retira(B->presentes, H->ID);

	int destino = rand() % (N_BASES);
	struct base_t *D = &W->Bases[destino];

	insere_na_LEF(EV_VIAJA, T, H->ID, D->ID, -1); // na lef VIAJA(agora, H, D)
	insere_na_LEF(AVISA, T, -1, B->ID, -1); // na lef AVISA(agora, B)
}

void evento_viaja (int T, struct heroi_t *H, struct base_t *D)
{
	int distancia = 
}