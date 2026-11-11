/*
 * ============================================================================
 *  heuristica.h — Biblioteca (arquivo único): função heurística h(n)
 * ============================================================================
 *
 *  Responsabilidade
 *      Estimar o custo de uma célula até a saída. É o que guia o A*.
 *
 *  Inclui
 *      <stdlib.h> → abs(), se a fórmula precisar
 *
 *  Quem inclui este arquivo
 *      astar.h → calcula h ao criar cada nó
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  - A fórmula de h(n) a partir da posição atual e da posição da saída
 *    (static inline, implementada aqui mesmo).
 *  - Ela precisa levar em conta que os passos custam 1, 3 ou 5.
 *  - Exigência do relatório: PROVAR que h(n) é admissível, isto é, que nunca
 *    superestima o custo real até a saída. Se superestimar, o A* pode
 *    devolver um caminho que não é o mais barato. Deixar um comentário curto
 *    com o argumento junto da função.
 *  - Bom para a apresentação: calcular h à mão em 2 ou 3 células e comparar
 *    com o custo real encontrado.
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

#ifndef HEURISTICA_H
#define HEURISTICA_H

#include <stdlib.h>

/* ============================== Implementação ============================== */

/* TODO(time): função h(n). */

#endif /* HEURISTICA_H */
