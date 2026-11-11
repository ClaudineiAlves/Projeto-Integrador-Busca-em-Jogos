/*
 * ============================================================================
 *  cenarios.h — Biblioteca (arquivo único): cenários de teste (≥ 5)
 * ============================================================================
 *
 *  Responsabilidade
 *      Definir os cenários que o programa resolve e que vão para a tabela do
 *      relatório. O enunciado pede pelo menos 5, com complexidade crescente.
 *
 *  Inclui
 *      <stdio.h>   → printf ao listar os cenários
 *      labirinto.h → a malha, LINHAS, COLUNAS, ENTRADA_L/C, SAIDA_L/C, custo()
 *
 *  Quem inclui este arquivo
 *      main.c  → lista os cenários e deixa o usuário escolher
 *      astar.h → lê a entrada e a saída do cenário escolhido
 *
 *  ---------------------------------------------------------------------------
 *  ⚠️ DECISÃO PENDENTE (ver Notion → Decisões Pendentes)
 *  ---------------------------------------------------------------------------
 *
 *  labirinto.h tem UM labirinto só, com entrada e saída em #define.
 *  Para ter 5 cenários:
 *
 *  Opção 1 — mesmo labirinto, entrada/saída diferentes
 *      Cada cenário guarda (linha, coluna) de entrada e de saída. O A* e a
 *      heurística passam a receber essas posições em vez de usar os #define.
 *      Mais simples, mas num 10×10 é difícil ter um "difícil" de verdade.
 *
 *  Opção 2 — vários labirintos
 *      labirinto.h passa a ter várias matrizes (ou uma matriz maior com
 *      dimensões por cenário), e custo()/eh_parede()/impressão recebem qual
 *      labirinto usar. Dá complexidade crescente de verdade (tamanho, número
 *      de paredes, mistura de terrenos), mas mexe na biblioteca.
 *
 *  Em qualquer opção, cada cenário precisa de: nome/nível (fácil, médio,
 *  difícil), entrada, saída e, na opção 2, qual labirinto.
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  - Struct do cenário e a tabela com os ≥ 5 cenários.
 *  - Funções (static inline, implementadas aqui mesmo): listar os cenários
 *    para o menu; devolver o cenário escolhido (validando o índice).
 *  - Conferir para cada cenário: entrada e saída não são parede; existe
 *    caminho (ou, se for o cenário "sem solução", que o programa avisa).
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

#ifndef CENARIOS_H
#define CENARIOS_H

#include <stdio.h>

#include "labirinto.h"

/* TODO(time): struct do cenário, quantidade e tabela de cenários. */

/* ============================== Implementação ============================== */

/* TODO(time): listar cenários, obter cenário escolhido. */

#endif /* CENARIOS_H */
