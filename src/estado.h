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
 *  ---------------------------------------------------------------------------
 *  Como funciona uma biblioteca só em .h (vale para todos os .h do projeto)
 *  ---------------------------------------------------------------------------
 *
 *  Structs e funções ficam aqui mesmo, sem um .c separado. O main.c inclui
 *  este arquivo com #include, e o compilador "cola" o conteúdo dentro dele.
 *
 *  static inline (usar em TODAS as funções deste arquivo)
 *      static → a função é privada de cada .c que inclui o .h. Se dois .c
 *               incluíssem uma função comum, o link daria "multiple
 *               definition"; com static cada um tem a sua cópia.
 *      inline → sugestão para o compilador colar o corpo da função onde ela
 *               é chamada, em vez de fazer a chamada (bom para funções curtas
 *               e muito usadas). É só sugestão: o resultado é o mesmo.
 *      Juntos   também evitam o aviso "defined but not used" para funções
 *               que o main.c não usar. Exige C99 ou mais novo (o GCC do
 *               Code::Blocks já usa por padrão).
 *
 *  #ifndef / #define / #endif (include guard, no topo e no fim do arquivo)
 *      Impede que o MESMO .c receba este arquivo duas vezes (ex.: astar.h e
 *      main.c incluem estado.h). O static resolve outro problema: conflito
 *      ENTRE .c diferentes.
 *
 *  Cuidado: variável global no .h
 *      Uma variável "static" aqui também vira uma cópia por .c, e cada cópia
 *      muda sozinha. Não guardar estado mutável (fila, visitados, contadores)
 *      como global no .h: criar a struct em quem usa e passar um ponteiro
 *      para as funções.
 *      Ex.:  Visitados v;  visitados_iniciar(&v);
 * ============================================================================
 */

#ifndef ESTADO_H
#define ESTADO_H

#include <stdlib.h>

/* TODO(time): struct do estado e struct do nó. */

/* ============================== Implementação ============================== */

/* TODO(time): criar nó, comparar estados, testar objetivo, liberar nós. */

#endif /* ESTADO_H */
