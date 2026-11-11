/*
 * ============================================================================
 *  fila_prioridade.h — Biblioteca (arquivo único): fronteira do A*
 * ============================================================================
 *
 *  Responsabilidade
 *      Guardar os nós que ainda vão ser expandidos e sempre devolver o de
 *      MENOR f(n) = g(n) + h(n). Obrigatória pelo enunciado: "A* orientada
 *      obrigatoriamente por uma Fila de Prioridade".
 *
 *  Inclui
 *      estado.h   → o tipo do nó (guardado na fila) e seus campos f e h
 *      <stdlib.h> → malloc / realloc / free
 *
 *  Quem inclui este arquivo
 *      astar.h → inserir nós gerados e remover o próximo a expandir
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  Operações (static inline, implementadas aqui mesmo)
 *      - criar a fila;
 *      - inserir um nó;
 *      - remover e devolver o nó de menor f;
 *      - testar se está vazia;
 *      - liberar a fila.
 *
 *  Decisões para documentar no relatório
 *      - Implementação: lista encadeada ordenada, vetor ordenado ou heap
 *        binário (custo de inserir/remover de cada uma).
 *      - Desempate quando dois nós têm o mesmo f (ex.: menor h primeiro, ou
 *        ordem de chegada). Muda o número de nós expandidos.
 *      - Tamanho: fixo (vetor) ou dinâmico (realloc / lista).
 *
 *  Teste isolado sugerido (antes de ligar no A*)
 *      Inserir nós com f conhecidos fora de ordem (ex.: 7, 2, 9, 2, 5) e
 *      conferir que saem em ordem crescente, respeitando o desempate.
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

#ifndef FILA_PRIORIDADE_H
#define FILA_PRIORIDADE_H

#include <stdlib.h>

#include "estado.h"

/* TODO(time): struct da fila. */

/* ============================== Implementação ============================== */

/* TODO(time): criar, inserir, remover menor f, vazia, liberar. */

#endif /* FILA_PRIORIDADE_H */
