#ifndef EVENTOS
#define EVENTOS

#include "mundo.h"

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
};

void insere_na_LEF (int tipo, int tempo, int heroiID, int baseID, int missaoID);

void imprime_depuracao (struct mundo_t *W, struct base_t *B, struct missao_t *M, int distancia, int T);

void recalcula_habilidades (struct mundo_t *W, struct base_t *B);

void eventos_iniciais (struct mundo_t *W);

void evento_chega (struct mundo_t *W, struct evento_t *evento, int T);

void evento_espera (struct mundo_t *W, struct evento_t *evento, int T);

void evento_desiste (struct mundo_t *W, struct evento_t *evento, int T);

void evento_entra (struct mundo_t *W, struct evento_t *evento, int T);

void evento_sai (struct mundo_t *W, struct evento_t *evento, int T);

void evento_viaja (struct mundo_t *W, struct evento_t *evento, int T);

void evento_morre (struct mundo_t *W, struct evento_t *evento, int T);

void evento_missao (struct mundo_t *W, struct evento_t *evento, int T);

void evento_fim (struct mundo_t *W, struct evento_t *evento, int T);

void executa_simulacao (struct mundo_t *W);

#endif