#include <stdio.h>
#include <time.h>

int num_aleat (int min, int max)
{
	return (rand() % (max - min + 1)) + min;
}

int distancia_cartesiana (struct local_t *P1, struct local_t *P1)
{
	return sqrt((P1.x - P2.x)*(P1.x - P2.x) + (P1.y - P2.y)*(P1.y - P2.y));
}

/*int encontra_BMP_apta (int distancia, struct base_t *B, struct missao_t *M)
{
	if (cjto_contem(B->habilidades, M->habilidades))
	{

	} 
}

int encontra_BMP_inapta ()
{

}*/