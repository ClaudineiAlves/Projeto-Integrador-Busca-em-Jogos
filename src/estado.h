/*
 * ============================================================================
 *  estado.h — Biblioteca (arquivo único): estado do problema e nó de busca
 * ============================================================================
 *
 *  Responsabilidade
 *      Definir COMO o problema é representado: o estado (onde o agente está)
 *      e o nó de busca (o estado + as informações que o A* precisa).
 *      Critério avaliado no laboratório: "criação das principais estruturas".
 *
 *  Inclui
 *      <stdlib.h> → malloc / free
 *
 *  Quem inclui este arquivo
 *      fila_prioridade.h → guarda e ordena nós
 *      vizinhos.h        → recebe um estado e gera os estados vizinhos
 *      astar.h           → cria, expande e libera nós; reconstrói o caminho
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  1. Estado
 *      No Grid Pathfinder o estado é a célula onde o agente está:
 *      (linha, coluna). É isso que o relatório chama de "espaço de estados".
 *
 *  2. Nó de busca — campos que o A* vai precisar:
 *      - o estado (linha, coluna);
 *      - g: custo acumulado desde a entrada (soma dos terrenos pisados);
 *      - h: estimativa até a saída (vem de heuristica.h);
 *      - f = g + h: a prioridade na fila;
 *      - profundidade: número de movimentos desde a entrada (métrica);
 *      - ponteiro para o nó pai: permite reconstruir o caminho no final.
 *
 *  3. Funções (static inline, implementadas aqui mesmo)
 *      - criar um nó (malloc; verificar se o malloc falhou);
 *      - comparar dois estados (mesma linha e mesma coluna?);
 *      - testar se o estado é a saída (objetivo);
 *      - liberar os nós.
 *
 *  Gerência de memória
 *      Os nós fechados continuam sendo apontados como "pai" dos filhos, então
 *      não dá para liberar um nó assim que ele sai da fila. Uma estratégia
 *      comum: guardar todo nó criado numa lista e liberar tudo no fim da busca.
 *      Decidir e documentar no relatório.
 *
 *  Biblioteca em arquivo único, como labirinto.h: structs e funções ficam
 *  neste .h; as funções são "static inline".
 * ============================================================================
 */

#ifndef ESTADO_H
#define ESTADO_H

#include <stdlib.h>

/* TODO(time): struct do estado e struct do nó. */

/* ============================== Implementação ============================== */

/* TODO(time): criar nó, comparar estados, testar objetivo, liberar nós. */

#endif /* ESTADO_H */
