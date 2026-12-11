# The Boys

Trabalho final de Programação 1 (UFPR, 2025/2).

Simulação de eventos discretos de um mundo com heróis, bases e missões, inspirado na série *The Boys*.
Os eventos ficam em uma Lista de Eventos Futuros (uma fila de prioridade ordenada pelo tempo), e o programa 
processa um por um até o fim da simulação, mostrando no final as estatísticas do mundo.

## Como rodar

```bash
make
./theboys
```

## Estrutura

- `mundo.c`: cria e destrói o mundo (heróis, bases e missões)
- `eventos.c`: o que acontece em cada tipo de evento
- `fila.c` e `fprio.c`: TADs de fila e de fila de prioridade
- `auxiliares.c`: funções de apoio

Os arquivos `conjunto.h` e `conjunto.o` foram fornecidos pelo professor da disciplina.

## O que aprendi

- Modularizar um programa em C com TADs e makefile
- Simulação orientada a eventos com fila de prioridade
- Gerenciar memória dinâmica sem vazamentos (verificado com Valgrind)