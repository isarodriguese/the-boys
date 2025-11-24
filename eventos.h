#ifndef EVENTOS
#define EVENTOS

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

struct evento_t
{
    int heroiID;
    int baseID;
    int missaoID;
}

/*
struct fpnodo_t
{
	void *item ;			// struct evento
	int   tipo ;			// tipo do evento
	int   prio ;			// TEMPO
	struct fpnodo_t *prox;	// próximo nodo
};
*/

#endif