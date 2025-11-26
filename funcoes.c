#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "mundo.h"

int num_aleat (int min, int max)
{
	return (rand() % (max - min + 1)) + min;
}

int distancia_cartesiana (struct coord_t P1, struct coord_t P2)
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
