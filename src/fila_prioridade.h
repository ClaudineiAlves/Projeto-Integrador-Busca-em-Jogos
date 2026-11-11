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
