#ifndef AUXILIARES
#define AUXILIARES

// Define as coordenadas de um local
struct coord_t
{
	int x;
	int y;
};

// Retorna um número aleatório entre min e max
int num_aleat (int min, int max);

// Retorna a distância entre dois pontos P1 e P2
int distancia_cartesiana (struct coord_t P1, struct coord_t P2);

#endif