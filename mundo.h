#ifndef MUNDO
#define MUNDO

// Constantes
#define T_INICIO 0
#define T_FIM_DO_MUNDO 525600
#define N_TAMANHO_MUNDO 20000
#define N_HABILIDADES 10
#define N_HEROIS (N_HABILIDADES * 5)
#define N_BASES (N_HEROIS / 5)
#define N_MISSOES (T_FIM_DO_MUNDO / 100)
#define N_COMPOSTOS_V (N_HABILIDADES * 3)

#include "auxiliares.h"

struct heroi_t
{
	int ID;
	struct cjto_t *habilidades;
	int paciencia;
	int velocidade;
	int xp;
	int baseID;
	int vivo; // Define se heroi está vivo (=1) ou morto (=0)
};

struct base_t
{
	int ID;
	int lotacao;
	int nMissoes; // Contador de missões que a base cumpriu
	struct cjto_t *presentes;
	struct cjto_t *habilidades; // Conjunto que reúne as habilidades dos heróis presentes na base
	struct fila_t *espera;
	int filaMAX; // Guarda o tamanho máximo que a fila de espera da base já teve
	struct coord_t local;
};

struct missao_t
{
	int ID;
	int tentativas;
	int cumprida; // Define se a missão foi cumprida (=1) ou não (=0)
	struct cjto_t *habilidades;
	struct coord_t local;
};

struct mundo_t
{
	int nHerois;
	struct heroi_t *Herois;

	int nBases;
	struct base_t *Bases;

	int nMissoes;
	struct missao_t *Missoes;

	int nHabilidades;
	int nCompostosV;

	struct coord_t tamanho;
	int relogio;

	int nEventos; // Guarda o número de eventos que o mundo teve
	int acabou; // Define se o mundo acabou (=1) ou não (=0)

	struct fprio_t *LEF; // Fila de prioridade dos eventos que acontecem no mundo
};

// Inicializa a estrutura do mundo e todos os seus componentes
// Retorno: ponteiro para o mundo criado ou NULL em caso de erro
struct mundo_t *inicia_mundo ();

// Inicializa os herois do mundo
void inicia_herois (struct mundo_t *W);

// Inicializa as bases do mundo
void inicia_bases (struct mundo_t *W);

// Inicializa as missões do mundo
void inicia_missoes (struct mundo_t *W);

// Libera toda a memória associada ao mundo
void destroi_mundo (struct mundo_t *W);

// Libera a memória associada ao vetor de heróis do mundo
void destroi_herois (struct mundo_t *W);

// Libera a memória associada ao vetor de bases do mundo
void destroi_bases (struct mundo_t *W);

// Libera a memória associada ao vetor de missões do mundo
void destroi_missoes (struct mundo_t *W);

#endif