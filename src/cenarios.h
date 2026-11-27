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
 *      labirinto.h → os labirintos, LAB_..., LINHAS, COLUNAS, ENTRADA_L/C,
 *                    SAIDA_L/C, custo(), labirinto_nome()
 *
 *  Quem inclui este arquivo
 *      main.c  → lista os cenários e deixa o usuário escolher
 *      astar.h → lê a entrada e a saída do cenário escolhido
 *
 *  ---------------------------------------------------------------------------
 *  Decisão: labirinto, entrada e saída de cada cenário
 *  ---------------------------------------------------------------------------
 *
 *  labirinto.h tem vários labirintos, todos 7x7 (labirintos[]). Cada cenário
 *  guarda qual labirinto usa, a sua entrada e a sua saída; o A* e a
 *  heurística devem usar as posições do cenário, não os #define
 *  ENTRADA_L/C e SAIDA_L/C (que são só o cenário 5). Os cenários 1 a 6 usam
 *  o labirinto original (Tres rotas); os 7 a 9, um labirinto novo cada.
 *
 *  A dificuldade cresce por: distância, terreno no caminho, quanto a
 *  heurística (distância de Manhattan) erra por causa das paredes, e se a
 *  rota com menos passos deixa de ser a mais barata.
 *
 *      #  Nível    Labirinto  Entrada  Saída  Custo ótimo  Passos  O que testa
 *      1  Fácil    Tres rotas (1,0)  (3,1)       3          3    reta, só chão
 *      2  Fácil    Tres rotas (1,0)  (0,4)       7          5    uma lama no caminho
 *      3  Médio    Tres rotas (4,0)  (0,3)      11          7    duas lamas, 4 rotas
 *      4  Médio    Tres rotas (4,3)  (3,4)      14          8    parede no meio: Manhattan
 *                                                                2, caminho real 8 passos
 *      5  Difícil  Tres rotas (1,0)  (6,6)      19         13    3 rotas; a mais curta (11
 *                                                                passos) custa 21
 *      6  Difícil  Tres rotas (2,4)  (5,4)      25         13    sai de um beco; Manhattan
 *                                                                3; a mais curta custa 27
 *      7  Médio    Espiral    (0,0)  (4,2)      38         30    rota única e longa;
 *                                                                Manhattan 6
 *      8  Médio    Salas      (1,1)  (5,5)      12          8    2 portas, mesmos passos;
 *                                                                a de cima custa 14
 *      9  Difícil  Rio        (3,0)  (3,6)      12         12    sem paredes; nadar (6
 *                                                                passos) custa 14
 *
 *  Custo e passos acima são o gabarito (calculados à parte): o A* tem de
 *  achar exatamente esses valores. Em todos, o caminho ótimo é único.
 *
 *  ---------------------------------------------------------------------------
 *  Funções
 *  ---------------------------------------------------------------------------
 *
 *  void cenarios_listar(void)
 *      Imprime a lista numerada (1 a NUM_CENARIOS) para o menu.
 *
 *  const Cenario *cenario_obter(int numero)
 *      Devolve o cenário de número 1..NUM_CENARIOS, ou NULL se o número
 *      estiver fora da faixa (o menu deve tratar o NULL).
 *
 *  int cenario_valido(const Cenario *c)
 *      1 se a entrada e a saída estão dentro da matriz e não são parede
 *      no labirinto EM USO; por isso, chamar labirinto_usar(c->labirinto)
 *      antes. Todos os cenários da tabela são válidos e têm caminho (os
 *      labirintos são todos conectados), então não há cenário "sem solução".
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

typedef struct {
	int labirinto;     /* LAB_TRES_ROTAS, LAB_ESPIRAL, ... (labirinto.h) */
	const char *nivel; /* "Facil", "Medio" ou "Dificil" (sem acento: console do Windows) */
	int entrada_l, entrada_c;
	int saida_l, saida_c;
	const char *descricao;
} Cenario;

#define NUM_CENARIOS 9

/* ============================== Implementação ============================== */

/* Só leitura (const), então pode ficar global no .h sem o problema da cópia por .c. */
static const Cenario cenarios[NUM_CENARIOS] = {
    {LAB_TRES_ROTAS, "Facil", 1, 0, 3, 1, "reta curta, so chao"},
    {LAB_TRES_ROTAS, "Facil", 1, 0, 0, 4, "curto, com uma lama no caminho"},
    {LAB_TRES_ROTAS, "Medio", 4, 0, 0, 3, "mais longo, duas lamas, varias rotas"},
    {LAB_TRES_ROTAS, "Medio", 4, 3, 3, 4, "saida logo atras da parede: precisa dar a volta"},
    {LAB_TRES_ROTAS, "Dificil", ENTRADA_L, ENTRADA_C, SAIDA_L, SAIDA_C,
     "labirinto inteiro: a rota mais curta nao e a mais barata"},
    {LAB_TRES_ROTAS, "Dificil", 2, 4, 5, 4, "comeca num beco com agua; rota curta e armadilha"},
    {LAB_ESPIRAL, "Medio", 0, 0, 4, 2, "um corredor so ate o meio: Manhattan 6, real 30 passos"},
    {LAB_SALAS, "Medio", 1, 1, 5, 5, "duas portas com os mesmos passos: o terreno decide"},
    {LAB_RIO, "Dificil", 3, 0, 3, 6, "atravessar o rio a nado ou dar a volta pela ponte"},
};

static inline void cenarios_listar(void) {
	for (int i = 0; i < NUM_CENARIOS; i++) {
		const Cenario *c = &cenarios[i];
		printf("%d) %-7s %-13s (%d,%d) -> (%d,%d)  %s\n", i + 1, c->nivel,
		       labirinto_nome(c->labirinto), c->entrada_l, c->entrada_c, c->saida_l, c->saida_c,
		       c->descricao);
	}
}

static inline const Cenario *cenario_obter(int numero) {
	if (numero < 1 || numero > NUM_CENARIOS)
		return NULL;
	return &cenarios[numero - 1];
}

static inline int cenario_valido(const Cenario *c) {
	return c != NULL && custo(c->entrada_l, c->entrada_c) != -1 &&
	       custo(c->saida_l, c->saida_c) != -1;
}

#endif /* CENARIOS_H */
