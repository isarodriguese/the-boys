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

struct cjto_t *uniao_cjto_habilidades (struct cjto_t *principal, struct cjto_t *inserido);

void refaz_cjto_habilidades (struct mundo_t *W, struct base_t *B);

void imprime_depuracao (struct mundo_t *W, struct base_t *B, struct missao_t *M, int distancia, int T);

void encontra_bases_missao (struct mundo_t *W, struct missao_t *M, int *BMP_apta, int *BMP_inapta, int T);

void aplica_recompensas (struct mundo_t *W, struct missao_t *M, struct base_t *B, int heroi_id, int T);

void missao_cumprida (struct missao_t *M, struct base_t *B, int T);

int heroi_maior_xp (struct mundo_t *W, struct base_t *B);

void estatisticas_herois (struct mundo_t *W, double *taxa_mortalidade);

void estatisticas_bases (struct mundo_t *W);

void estatisticas_missoes (struct mundo_t *W);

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

void evento_fim (struct mundo_t *W, int T);

void executa_simulacao (struct mundo_t *W);

#endif
