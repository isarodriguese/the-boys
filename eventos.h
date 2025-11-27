#ifndef EVENTOS
#define EVENTOS

#include "mundo.h"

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

void agenda_evento (int tipo, int tempo, int heroiID, int baseID, int missaoID, struct fprio_t *LEF);

void imprime_depuracao (struct mundo_t *W, struct base_t *B, struct missao_t *M, int distancia, int T);

void recalcula_habilidades (struct mundo_t *W, struct base_t *B);

struct cjto_t *cjto_uniao_atualiza (struct cjto_t *principal, struct cjto_t *inserido);

void eventos_iniciais (struct mundo_t *W);

void evento_chega (struct mundo_t *W, struct evento_t *evento, int T);

void evento_espera (struct mundo_t *W, struct evento_t *evento, int T);

void evento_desiste (struct mundo_t *W, struct evento_t *evento, int T);

void evento_avisa (struct mundo_t *W, struct evento_t *evento, int T);

void evento_entra (struct mundo_t *W, struct evento_t *evento, int T);

void evento_sai (struct mundo_t *W, struct evento_t *evento, int T);

void evento_viaja (struct mundo_t *W, struct evento_t *evento, int T);

void evento_morre (struct mundo_t *W, struct evento_t *evento, int T);

void evento_missao (struct mundo_t *W, struct evento_t *evento, int T);

void evento_fim (struct mundo_t *W, struct evento_t *evento, int T);

void executa_simulacao (struct mundo_t *W);

#endif
