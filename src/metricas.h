/*
 * ============================================================================
 *  metricas.h — Biblioteca (arquivo único): métricas de cada execução
 * ============================================================================
 *
 *  Responsabilidade
 *      Medir e imprimir as 4 métricas exigidas pelo enunciado:
 *        1. tempo total de execução, em milissegundos;
 *        2. total de nós expandidos/visitados;
 *        3. profundidade da solução (número de movimentos);
 *        4. custo total do caminho (soma dos terrenos: 1, 3, 5).
 *
 *  Inclui
 *      <stdio.h> → printf
 *      <time.h>  → clock() e CLOCKS_PER_SEC para o tempo em ms
 *
 *  Quem inclui este arquivo
 *      astar.h → preenche as métricas durante a busca
 *      main.c  → imprime as métricas (uma linha por cenário facilita a tabela)
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  - Struct com os 4 valores.
 *  - Funções (static inline, implementadas aqui mesmo): iniciar cronômetro,
 *    parar e calcular ms, imprimir num formato fixo (o mesmo em todos os
 *    cenários, para copiar direto para a tabela do relatório).
 *  - Atenção: em labirintos pequenos o A* pode levar menos de 1 ms e o
 *    clock() devolver 0. Opções: imprimir com casas decimais, ou repetir a
 *    busca N vezes e dividir o tempo por N. Documentar a escolha.
 * ============================================================================
 */

#ifndef METRICAS_H
#define METRICAS_H

#include <stdio.h>
#include <time.h>

/* TODO(time): struct das métricas. */

/* ============================== Implementação ============================== */

/* TODO(time): iniciar/parar cronômetro, converter para ms, imprimir. */

#endif /* METRICAS_H */
