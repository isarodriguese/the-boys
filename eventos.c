#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "eventos.h"
#include "mundo.h"
#include "conjunto.h"
#include "fila.h"
#include "fprio.h"
#include "auxiliares.h"

void agenda_evento (int tipo, int tempo, int heroiID, int baseID, int missaoID, struct fprio_t *LEF)
{
	struct evento_t *evento = malloc(sizeof(struct evento_t));
	
	evento->heroiID = heroiID;
	evento->baseID = baseID;
	evento->missaoID = missaoID;

	fprio_insere(LEF, evento, tipo, tempo);
}

struct cjto_t *uniao_cjto_habilidades (struct cjto_t *principal, struct cjto_t *inserido)
{
	struct cjto_t *novo = cjto_uniao(principal, inserido);
	principal = cjto_destroi(principal);
	
	return novo;
}

void refaz_cjto_habilidades (struct mundo_t *W, struct base_t *B)
{
	int i;
	
	B->habilidades = cjto_destroi(B->habilidades);

	B->habilidades = cjto_cria(N_HABILIDADES);
	for (i = 0; i < N_HEROIS; i++) 
	{
		struct heroi_t *H_presente = &W->Herois[i];
		if (cjto_pertence(B->presentes, H_presente->ID)) B->habilidades = uniao_cjto_habilidades(B->habilidades, H_presente->habilidades); // se o heroi pertence aos presentes da base, guarda seu cjto de habilidades }
	}
}

void imprime_depuracao (struct mundo_t *W, struct base_t *B, struct missao_t *M, int distancia, int T)
{
	int i;

	printf("%6d: MISSAO %d BASE %d DIST %d HEROIS [ ", T, M->ID, B->ID, distancia);
	cjto_imprime(B->presentes);
	printf(" ]\n");

	for (i = 0; i < N_HEROIS; i++)
	{
		struct heroi_t *H_presente = &W->Herois[i];
		if (cjto_pertence(B->presentes, H_presente->ID))
		{
			printf("%6d: MISSAO %d HAB HEROI %2d: [ ", T, M->ID, H_presente->ID);
			cjto_imprime(H_presente->habilidades);
			printf(" ]\n");
		}
	}

	printf("%6d: MISSAO %d UNIAO HAB BASE %d: [ ", T, M->ID, B->ID);
	cjto_imprime(B->habilidades);
	printf(" ]\n");
}

void encontra_bases_missao (struct mundo_t *W, struct missao_t *M, int *BMP_apta, int *BMP_inapta, int T)
{
	int i;
	int menor_d_apta = -1;
	*BMP_apta = -1;

	int menor_d_inapta = -1;
	*BMP_inapta = -1;

	for (i = 0; i < N_BASES; i++)
	{
		struct base_t *B = &W->Bases[i]; //base com ID = i;
		int distancia = distancia_cartesiana(M->local, B->local);
		imprime_depuracao(W, B, M, distancia, T);
		
		//verifica se o cjto de todas as habilidades dos herois presentes nas bases contém o cjto de habilidades da missão
		if (cjto_contem(B->habilidades, M->habilidades))
		{	
			if ((distancia < menor_d_apta) || (menor_d_apta == -1))
			{
				menor_d_apta = distancia; // se a distancia é menor q a distancia dita como menor, atualiza a menor
				*BMP_apta = i;
			}
		}
		else
		{
			if ((distancia < menor_d_inapta) || (menor_d_inapta == -1))
			{
				menor_d_inapta = distancia;
				*BMP_inapta = i;
			}
		}
	}
}

void aplica_recompensas (struct mundo_t *W, struct missao_t *M, struct base_t *B, int heroi_id, int T)
{
	int i;

	for (i = 0; i < N_HEROIS; i++)
	{
		if (cjto_pertence(B->presentes, i))
		{
			struct heroi_t *H = &W->Herois[i];

			if (!H->vivo) continue;

			if (i != heroi_id) H->xp++;

			else 
			{
				H->habilidades = uniao_cjto_habilidades(H->habilidades, M->habilidades);

				//insere as habilidades do heroi nas habilidades da base
				B->habilidades = uniao_cjto_habilidades(B->habilidades, H->habilidades);
				agenda_evento(EV_MORRE, T, H->ID, B->ID, M->ID, W->LEF); 
			}
		}
	}
}

void missao_cumprida (struct missao_t *M, struct base_t *B, int T)
{
	M->cumprida = 1;
	B->nMissoes++;

	printf("%6d: MISSAO %d CUMPRIDA BASE %d HABS: [ ", T, M->ID, B->ID);
	cjto_imprime(B->habilidades);
	printf(" ]\n");
}

int heroi_maior_xp (struct mundo_t *W, struct base_t *B)
{
	int i;
	int heroi_mais_xp = -1;
	int maior_xp = -1;

	for (i = 0; i < N_HEROIS; i++)
	{
		if (cjto_pertence(B->presentes, i))
		{
			struct heroi_t *H = &W->Herois[i];

			if (H->vivo == 0) continue;

			if (H->xp > maior_xp)
			{
				maior_xp = H->xp;
				heroi_mais_xp = i;
			}
		}
	}

	return heroi_mais_xp;
}

void estatisticas_herois (struct mundo_t *W, double *taxa_mortalidade)
{
	int i;
	int herois_mortos = 0;

	for (i = 0; i < N_HEROIS; i++)
	{
		struct heroi_t *H = &W->Herois[i];

		if (H->vivo)
		{
			printf("HEROI %2d VIVO PAC %3d VEL %4d EXP %4d HABS [ ", H->ID, H->paciencia, H->velocidade, H->xp);
			cjto_imprime(H->habilidades);
			printf(" ]\n");
		}
		else
		{
			herois_mortos++;
			printf("HEROI %2d MORTO PAC %3d VEL %4d EXP %4d HABS [ ", H->ID, H->paciencia, H->velocidade, H->xp);
			cjto_imprime(H->habilidades);
			printf(" ]\n");	
		}
	}

	*taxa_mortalidade = (herois_mortos * 100.0) /  N_HEROIS;

	printf("\n");
}

void estatisticas_bases (struct mundo_t *W)
{
	int i;

	for (i = 0; i < N_BASES; i++)
	{
		struct base_t *B = &W->Bases[i];
		printf("BASE %2d LOT %2d FILA MAX %2d MISSOES %d\n", B->ID, B->lotacao, B->filaMAX, B->nMissoes);
	}
	printf("\n");
}

void estatisticas_missoes (struct mundo_t *W)
{
	int i;
	int missoes_cumpridas = 0;
	int tentativas_totais = 0;
	int tentativas_min = -1;
	int tentativas_max = -1;
	double sucesso, media_tentativas;

	for (i = 0; i < N_MISSOES; i++)
	{
		struct missao_t *M = &W->Missoes[i];
		
		missoes_cumpridas += M->cumprida;
		tentativas_totais += M->tentativas;

		if (M->tentativas > tentativas_max) tentativas_max = M->tentativas;

		if ((M->tentativas < tentativas_min) || (tentativas_min == -1)) tentativas_min = M->tentativas;
	}

	sucesso = (missoes_cumpridas * 100.0) / N_MISSOES;
	printf("MISSOES CUMPRIDAS: %d/%d (%.1f%%)\n", missoes_cumpridas, N_MISSOES, sucesso);

	media_tentativas = tentativas_totais / (double) N_MISSOES;
	printf("TENTATIVAS/MISSAO: MIN %d, MAX %d, MEDIA %.1f\n", tentativas_min, tentativas_max, media_tentativas);
}

void eventos_iniciais (struct mundo_t *W)
{
	int i;

	//herois
	for (i = 0; i < N_HEROIS; i++)
	{
		struct heroi_t *H = &W->Herois[i];

		H->baseID = num_aleat(0, N_BASES - 1); //[0...N_BASES-1]
		int T = num_aleat(0, 4320);
		agenda_evento(EV_CHEGA, T, H->ID, H->baseID, -1, W->LEF); //na lef chega (tempo, H, base)
	}

	//missoes
	for (i = 0; i < N_MISSOES; i++)
	{
		int T = num_aleat(0, T_FIM_DO_MUNDO);
		agenda_evento(EV_MISSAO, T, -1, -1, i, W->LEF); //na lef missao (tempo, M)
	}

	//fim
	agenda_evento(EV_FIM, T_FIM_DO_MUNDO, -1, -1, -1, W->LEF); //lef evento FIM, com T_FIM_DO_MUNDO , FIM (tempo)- tempo = T_FIM_DO_MUNDO
}

void evento_chega (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	if (!H->vivo) return;

	struct base_t *B = &W->Bases[evento->baseID];

	H->baseID = B->ID;

	bool espera;

	if ((B->presentes->num < B->lotacao) && (fila_tamanho(B->espera) == 0)) espera = true;

	else espera = (H->paciencia) > (10 * fila_tamanho(B->espera));

	if (espera)
	{
		printf("%6d: CHEGA HEROI %2d BASE %d (%2d/%2d) ESPERA\n", T, H->ID, H->baseID, B->presentes->num, B->lotacao);
		agenda_evento(EV_ESPERA, T, H->ID, H->baseID, -1, W->LEF); //na lef o evento espera(agora, H, B)
	}

	else
	{
		printf("%6d: CHEGA HEROI %2d BASE %d (%2d/%2d) DESISTE\n", T, H->ID, H->baseID, B->presentes->num, B->lotacao);
		agenda_evento(EV_DESISTE, T, H->ID, H->baseID, -1, W->LEF); //na lef o evento desiste(agora, H, B)
	}
}

void evento_espera (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	if (!H->vivo) return;

	struct base_t *B = &W->Bases[evento->baseID];

	fila_insere(B->espera, H->ID);

	int tam_fila = fila_tamanho(B->espera);
	if (tam_fila > B->filaMAX) B->filaMAX = tam_fila;

	printf("%6d: ESPERA HEROI %2d BASE %d (%2d)\n", T, H->ID, B->ID, fila_tamanho(B->espera) - 1); //antes ou depois do insere?
	agenda_evento(EV_AVISA, T, -1, B->ID, -1, W->LEF); //na lef o evento avisa(agora, B)
}

void evento_desiste (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	if (!H->vivo) return;

	int destino = num_aleat(0, N_BASES - 1);
	struct base_t *D = &W->Bases[destino];

	printf("%6d: DESISTE HEROI %2d BASE %d\n", T, H->ID, evento->baseID);
	agenda_evento(EV_VIAJA, T, H->ID, D->ID, -1, W->LEF); //na lef o evento viaja(agora, H, D)
}

void evento_avisa (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct base_t *B = &W->Bases[evento->baseID];
	int heroi;

	printf("%6d: AVISA PORTEIRO BASE %d (%2d/%2d) FILA [ ", T, B->ID, B->presentes->num, B->lotacao);
	fila_imprime(B->espera);
	printf(" ]\n");

	while ((B->presentes->num < B->lotacao) && (fila_tamanho(B->espera) != 0))
	{
		fila_retira(B->espera, &heroi);

		struct heroi_t *H = &W->Herois[heroi];
		if (!H->vivo) continue;

		cjto_insere(B->presentes, H->ID);

		//insere as habilidades do heroi nas habilidades da base função
		B->habilidades = uniao_cjto_habilidades(B->habilidades, H->habilidades);

		printf("%6d: AVISA PORTEIRO BASE %d ADMITE %2d\n", T, B->ID, H->ID);
		agenda_evento(EV_ENTRA, T, H->ID, B->ID, -1, W->LEF); //na lef o evento ENTRA(agora, H', B)
	}
}

void evento_entra (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	if (!H->vivo) return;

	struct base_t *B = &W->Bases[evento->baseID];
	int TPB = 15 + H->paciencia * num_aleat(1, 20);

	printf("%6d: ENTRA HEROI %2d BASE %d (%2d/%2d) SAI %d\n", T, H->ID, B->ID, B->presentes->num, B->lotacao, T + TPB);
	agenda_evento(EV_SAI, T + TPB, H->ID, B->ID, -1, W->LEF); // na lef SAI (agora + TPB, H, B) 
}

void evento_sai (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	if (!H->vivo) return;

	struct base_t *B = &W->Bases[evento->baseID];

	cjto_retira(B->presentes, H->ID);

	// refaz o cjto de habilidades de todos os herois da base
	refaz_cjto_habilidades(W, B);

	int destino = num_aleat(0, N_BASES - 1);
	struct base_t *D = &W->Bases[destino];

	printf("%6d: SAI HEROI %2d BASE %d (%2d/%2d)\n", T, H->ID, B->ID, B->presentes->num, B->lotacao);
	agenda_evento(EV_VIAJA, T, H->ID, D->ID, -1, W->LEF); // na lef VIAJA(agora, H, D)
	agenda_evento(EV_AVISA, T, -1, B->ID, -1, W->LEF); // na lef AVISA(agora, B)
}

void evento_viaja (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	if (!H->vivo) return;

	struct base_t *D = &W->Bases[evento->baseID];
	struct base_t *B = &W->Bases[H->baseID];

	int distancia = distancia_cartesiana(D->local, B->local);
	int duracao = distancia / H->velocidade;

	printf("%6d: VIAJA HEROI %2d BASE %d BASE %d DIST %d VEL %d CHEGA %d\n", T, H->ID, B->ID, D->ID, distancia, H->velocidade, T + duracao);
	agenda_evento(EV_CHEGA, T + duracao, H->ID, D->ID, -1, W->LEF); //na lef CHEGA(agora + duração, H, D)
}

void evento_morre (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct heroi_t *H = &W->Herois[evento->heroiID];
	struct base_t *B = &W->Bases[evento->baseID];
	struct missao_t *M = &W->Missoes[evento->missaoID];

	cjto_retira(B->presentes, H->ID);
	H->vivo = 0;

	// refaz o cjto de habilidades de todos os herois da base
	refaz_cjto_habilidades(W, B);

	printf("%6d: MORRE HEROI %2d MISSAO %d\n", T, H->ID, M->ID);
	agenda_evento(EV_AVISA, T, -1, B->ID, -1, W->LEF);
}

void evento_missao (struct mundo_t *W, struct evento_t *evento, int T)
{
	struct missao_t *M = &W->Missoes[evento->missaoID];
	int id_heroi = -1;
	int BMP_apta, BMP_inapta;

	printf("%6d: MISSAO %d TENT %d HAB REQ: [ ", T, M->ID, M->tentativas);
	cjto_imprime(M->habilidades);
	printf(" ]\n");

	encontra_bases_missao(W, M, &BMP_apta, &BMP_inapta, T);

	if (BMP_apta != -1) 
	{
		struct base_t *BMP = &W->Bases[BMP_apta];
		aplica_recompensas(W, M, BMP, id_heroi, T);
		missao_cumprida(M, BMP, T);
		return;
	}

	if ((W->nCompostosV != 0) && (T % 2500 == 0))
	{
		struct base_t *BMP = &W->Bases[BMP_inapta];

		W->nCompostosV--;

		id_heroi = heroi_maior_xp(W, BMP);
		aplica_recompensas(W, M, BMP, id_heroi, T);
		missao_cumprida(M, BMP, T);
		return;
	}

	agenda_evento(EV_MISSAO, T + 24*60, -1, -1, M->ID, W->LEF); //na lef o evento missao para o dia seguinte
	M->tentativas++;
	printf("%6d: MISSAO %d IMPOSSIVEL\n", T, M->ID);
}

void evento_fim (struct mundo_t *W, int T)
{
	double taxa_mortalidade;

	printf("%6d: FIM\n\n", T);

	estatisticas_herois(W, &taxa_mortalidade);

	estatisticas_bases(W);

	printf("EVENTOS TRATADOS: %d\n", W->nEventos);

	estatisticas_missoes(W);

	printf("TAXA MORTALIDADE: %.1f%%\n", taxa_mortalidade);

	W->acabou = 1;
}

void executa_simulacao (struct mundo_t *W)
{
	int tipo, T;
	struct evento_t *evento;

	while ((!W->acabou) && (fprio_tamanho(W->LEF) > 0))
	{
		evento = (struct evento_t *) fprio_retira(W->LEF, &tipo, &T);
		if (evento == NULL) return;

		W->relogio = T;
		W->nEventos++;

		if (tipo == EV_CHEGA) evento_chega(W, evento, T);
		else if (tipo == EV_ESPERA) evento_espera(W, evento, T);
		else if (tipo == EV_DESISTE) evento_desiste(W, evento, T);
		else if (tipo == EV_AVISA) evento_avisa(W, evento, T);
		else if (tipo == EV_ENTRA) evento_entra(W, evento, T);
		else if (tipo == EV_SAI) evento_sai(W, evento, T);
		else if (tipo == EV_VIAJA) evento_viaja(W, evento, T);
		else if (tipo == EV_MORRE) evento_morre(W, evento, T);
		else if (tipo == EV_MISSAO) evento_missao(W, evento, T);
		else if (tipo == EV_FIM) evento_fim(W, T);
		
		free(evento);
	}
}
