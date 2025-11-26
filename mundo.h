#ifndef MUNDO
#define MUNDO

//constantes
#define T_INICIO 0
#define T_FIM_DO_MUNDO 525600
#define N_TAMANHO_MUNDO 20000
#define N_HABILIDADES 10
#define N_HEROIS (N_HABILIDADES * 5)
#define N_BASES (N_HEROIS / 5)
#define N_MISSOES (T_FIM_DO_MUNDO / 100)
#define N_COMPOSTOS_V (N_HABILIDADES * 3)

struct coord_t
{
	int x;
	int y;
};

struct heroi_t
{
	int ID;
	struct cjto_t *habilidades;
	int paciencia;
	int velocidade;
	int xp;
	int baseID;
	int vivo;
};

struct base_t
{
	int ID;
	int lotacao;
	int nMissoes;
	struct cjto_t *presentes;
	struct cjto_t *habilidades;
	struct fila_t *espera;
	int filaMAX;
	struct coord_t local;
};

struct missao_t
{
	int ID;
	int tentativas;
	int cumprida;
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

	int nEventos;
	int acabou;

	struct fprio_t *LEF;
};

struct mundo_t *inicia_mundo ();

void inicia_herois (struct mundo_t *W);

void inicia_bases (struct mundo_t *W);

void inicia_missoes (struct mundo_t *W);

void destroi_mundo (struct mundo_t *W);

void destroi_herois (struct mundo_t *W);

void destroi_bases (struct mundo_t *W);

void destroi_missoes (struct mundo_t *W);

#endif
