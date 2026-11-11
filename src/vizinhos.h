/*
 * ============================================================================
 *  vizinhos.h — Biblioteca (arquivo único): transições válidas
 * ============================================================================
 *
 *  Responsabilidade
 *      Dado um estado (linha, coluna), dizer para quais células o agente
 *      pode ir e quanto custa cada passo. É o que o relatório chama de
 *      "transições válidas".
 *
 *  Inclui
 *      labirinto.h → custo(l, c): 1, 3 ou 5; -1 se parede ou fora da matriz
 *      estado.h    → tipo do estado
 *
 *  Quem inclui este arquivo
 *      astar.h → para cada nó expandido, pede os vizinhos
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  Função (static inline, implementada aqui mesmo) que gera os vizinhos:
 *  - Movimentos: cima, baixo, esquerda, direita (4 direções, sem diagonal).
 *  - Vizinho válido: custo(l, c) != -1.
 *  - Custo do passo: o custo da célula de DESTINO (para onde o agente entra).
 *    Documentar essa regra no relatório (modelagem de g(n)).
 *  - Ordem fixa dos movimentos: afeta desempates e o número de nós
 *    expandidos; anotar qual foi usada.
 *  - Forma de devolver: vetor de até 4 vizinhos + quantidade, por exemplo.
 * ============================================================================
 */

#ifndef VIZINHOS_H
#define VIZINHOS_H

#include "estado.h"
#include "labirinto.h"

/* ============================== Implementação ============================== */

/* TODO(time): função que gera os vizinhos válidos e o custo de cada passo. */

#endif /* VIZINHOS_H */
