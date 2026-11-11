/*
 * ============================================================================
 *  astar.h — Biblioteca (arquivo único): busca A*
 * ============================================================================
 *
 *  Responsabilidade
 *      Encontrar o caminho de MENOR CUSTO da entrada até a saída de um
 *      cenário, usando f(n) = g(n) + h(n). É a única busca do projeto
 *      (aviso do professor de 30/10: sem BFS e sem DFS).
 *
 *  Inclui (e chama funções de)
 *      estado.h          → criar nós, testar objetivo, liberar
 *      fila_prioridade.h → fronteira: criar, inserir, remover menor f, vazia
 *      visitados.h       → não reexpandir células / guardar melhor g
 *      vizinhos.h        → transições válidas e custo de cada passo
 *      heuristica.h      → h(n) de cada nó criado
 *      metricas.h        → cronometrar e contar nós expandidos
 *      cenarios.h        → entrada e saída do cenário a resolver
 *
 *  Quem inclui este arquivo
 *      main.c → chama a busca e imprime o resultado
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  Resultado da busca (o que main.c precisa receber)
 *      - achou ou não achou;
 *      - o caminho (sequência de posições, da entrada à saída);
 *      - as métricas: tempo (ms), nós expandidos, profundidade, custo total.
 *      Definir quem libera a memória do caminho (sugestão: uma função
 *      "liberar resultado" aqui mesmo).
 *
 *  Laço do A* (static inline, implementado aqui mesmo), na ordem:
 *      1. Iniciar visitados, fila e cronômetro.
 *      2. Criar o nó da entrada (g = 0, h = h(entrada)) e inserir na fila.
 *      3. Enquanto a fila não estiver vazia:
 *           a. remover o nó de menor f;
 *           b. se já foi fechado com custo melhor, descartar;
 *           c. se é a saída: parar e reconstruir o caminho pelos pais
 *              (da saída até a entrada, depois inverter a ordem);
 *           d. fechar o nó e contar como expandido;
 *           e. para cada vizinho válido: calcular g, h e f; inserir na fila
 *              se for o melhor caminho conhecido até aquela célula.
 *      4. Parar o cronômetro, preencher o resultado e liberar fila/nós.
 *      5. Fila vazia sem achar a saída = não há solução.
 * ============================================================================
 */

#ifndef ASTAR_H
#define ASTAR_H

#include <stdlib.h>

#include "cenarios.h"
#include "estado.h"
#include "fila_prioridade.h"
#include "heuristica.h"
#include "metricas.h"
#include "visitados.h"
#include "vizinhos.h"

/* TODO(time): struct do resultado. */

/* ============================== Implementação ============================== */

/* TODO(time): executar A*, reconstruir caminho, liberar resultado. */

#endif /* ASTAR_H */
