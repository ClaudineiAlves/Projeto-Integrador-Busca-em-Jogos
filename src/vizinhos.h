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

#ifndef VIZINHOS_H
#define VIZINHOS_H

#include "estado.h"
#include "labirinto.h"

/* ============================== Implementação ============================== */

/* TODO(time): função que gera os vizinhos válidos e o custo de cada passo. */

#endif /* VIZINHOS_H */
