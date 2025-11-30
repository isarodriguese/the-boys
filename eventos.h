#ifndef EVENTOS
#define EVENTOS

#include "mundo.h"

// Tipos dos eventos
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

// Descreve um evento na simulação
// Cada evento guarda os IDs necessários ou -1 se não tiver
struct evento_t
{
	int heroiID;
	int baseID;
	int missaoID;
};

// Cria um novo evento com os dados informados e insere na LEF
void agenda_evento (int tipo, int tempo, int heroiID, int baseID, int missaoID, struct fprio_t *LEF);

// Faz a união de dois conjuntos de habilidades, destruindo o conjunto de habilidades antigo
struct cjto_t *uniao_cjto_habilidades (struct cjto_t *principal, struct cjto_t *inserido);

// Imprime a depuração das missões em relação à base e aos heróis presentes nela
void imprime_depuracao (struct mundo_t *W, struct base_t *B, struct missao_t *M, int distancia, int T);

// Encontra a base apta mais próxima e a base inapta mais próxima para uma missão
// BMP_apta e BMP_inapta recebem os índices das bases ou -1 se não existir
void encontra_bases_missao (struct mundo_t *W, struct missao_t *M, int *BMP_apta, int *BMP_inapta, int T);

// Aplica as recompensas de uma missão aos heróis presentes em uma base
// Se heroi_id == -1: todos os heróis presentes vivos ganham +1 de XP
// Se heroi_id >= 0: esse herói toma o Composto V, as habilidades da base são atualizadas
// e ele tem um evento de morte agendado, os outros presentes vivos ganham +1 de XP
void aplica_recompensas (struct mundo_t *W, struct missao_t *M, struct base_t *B, int heroi_id, int T);

// Marca uma missão como cumprida, incrementa o contador de missões da base e imprime que a missão foi cumprida
void missao_cumprida (struct missao_t *M, struct base_t *B, int T);

// Retorna o ID do herói vivo com maior XP entre os heróis presentes na base
int heroi_maior_xp (struct mundo_t *W, struct base_t *B);

// Imprime o estado de todos os heróis (vivos e mortos) no final da simulação e calcula a taxa de mortalidade
void estatisticas_herois (struct mundo_t *W, double *taxa_mortalidade);

// Imprime as estatísticas das bases no final da simulação
void estatisticas_bases (struct mundo_t *W);

// Calcula e imprime as estatísticas das missões no final da simulação
void estatisticas_missoes (struct mundo_t *W);

// Agenda os eventos iniciais da simulação e o evento FIM
void eventos_iniciais (struct mundo_t *W);

// Trata o evento da chegada de um herói em uma base
// Decide se ele entra na fila de espera ou desiste, agendando o evento correspondente
void evento_chega (struct mundo_t *W, struct evento_t *evento, int T);

// Trata o evento em que o herói decide esperar na fila da base
// Insere o herói na fila de espera, agendando o evento AVISA para o porteiro da base
void evento_espera (struct mundo_t *W, struct evento_t *evento, int T);

// Trata o evento em que o herói desiste da base atual e escolhe outra para viajar, agendando o evento VIAJA
void evento_desiste (struct mundo_t *W, struct evento_t *evento, int T);

// Trata o evento em que o porteiro da base verifica a fila e admite a entrada dos heróis se tiver vaga
// Move heróis da fila para o conjunto de presentes, agendando evento ENTRA para eles
void evento_avisa (struct mundo_t *W, struct evento_t *evento, int T);

// Trata o evento em que o herói entra na base e agenda o momento que ele vai sair (evento SAI)
void evento_entra (struct mundo_t *W, struct evento_t *evento, int T);

// Trata o evento em que o herói sai da base
// Remove o herói do conjunto de presentes e refaz o conjunto de habilidades da base
// Escolhe uma nova base de destino, agendando eventos VIAJA e AVISA
void evento_sai (struct mundo_t *W, struct evento_t *evento, int T);

// Trata o evento em que o herói viaja de uma base para outra
// Calcula a distância e o tempo de viagem, agendando o evento CHEGA na base de destino
void evento_viaja (struct mundo_t *W, struct evento_t *evento, int T);

// Trata o evento da morte de um herói em uma missão
// Remove o herói da base, marca como morto, refaz o conjunto de habilidades da base
// e agenda o evento AVISA para liberar vagas na base
void evento_morre (struct mundo_t *W, struct evento_t *evento, int T);

// Trata o evento de uma missão
// Decide se existe base apta, se é possível usar o Composto V ou se a missão é impossível no momento,
// aplicando recompensas, marcando como cumprida ou reagendando para o dia seguinte
void evento_missao (struct mundo_t *W, struct evento_t *evento, int T);

// Trata o evento de fim da simulação
// Imprime estatísticas finais de heróis, bases e missões e encerra o mundo
void evento_fim (struct mundo_t *W, int T);

// Executa o laço principal de simulação
void executa_simulacao (struct mundo_t *W);

#endif