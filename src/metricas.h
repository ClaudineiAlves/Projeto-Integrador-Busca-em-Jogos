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

#ifndef METRICAS_H
#define METRICAS_H

#include <stdio.h>
#include <time.h>

/* TODO(time): struct das métricas. */

/* ============================== Implementação ============================== */

/* TODO(time): iniciar/parar cronômetro, converter para ms, imprimir. */

#endif /* METRICAS_H */
