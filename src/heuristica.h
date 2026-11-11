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
 * ============================================================================
 */

#ifndef HEURISTICA_H
#define HEURISTICA_H

#include <stdlib.h>

/* ============================== Implementação ============================== */

/* TODO(time): função h(n). */

#endif /* HEURISTICA_H */
