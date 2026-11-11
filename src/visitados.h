/*
 * ============================================================================
 *  visitados.h — Biblioteca (arquivo único): estados visitados e melhor custo
 * ============================================================================
 *
 *  Responsabilidade
 *      Responder rápido "já passei por esta célula?" e "com qual custo g?",
 *      para o A* não entrar em loop nem expandir a mesma célula à toa.
 *
 *  Inclui
 *      labirinto.h → LINHAS e COLUNAS (tamanho da malha)
 *
 *  Quem inclui este arquivo
 *      astar.h → consultar e atualizar antes de inserir um vizinho na fila
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  Operações (static inline, implementadas aqui mesmo)
 *      - iniciar (tudo "não visitado" / custo infinito);
 *      - marcar uma célula como fechada (já expandida);
 *      - consultar se está fechada;
 *      - consultar / atualizar o melhor g conhecido para a célula.
 *
 *  Ponto de atenção do A*
 *      Uma célula pode ser alcançada de novo por um caminho MAIS BARATO do que
 *      o primeiro encontrado. Guardar o melhor g por célula permite descartar
 *      só os caminhos piores, sem perder o melhor. Explicar no relatório como
 *      isso foi tratado.
 *
 *  Como a malha é pequena e de tamanho conhecido, uma matriz LINHAS × COLUNAS
 *  costuma bastar.
 * ============================================================================
 */

#ifndef VISITADOS_H
#define VISITADOS_H

#include "labirinto.h"

/* TODO(time): estrutura dos visitados. */

/* ============================== Implementação ============================== */

/* TODO(time): iniciar, marcar fechado, consultar fechado, melhor g. */

#endif /* VISITADOS_H */
