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
 *      estado.h    → tipo Estado (linha, coluna) recebido pelas funções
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

#ifndef VISITADOS_H
#define VISITADOS_H

#include "estado.h"
#include "labirinto.h"

/* ============================== Implementação ============================== */

//matriz de visitados: tem o mesmo tamanho do labirinto.
//se o marcado[l][c] = 1, entao a coordenada (l,c) já foi visitada
//se o marcado[l][c] = 0, entao a coordenada (l,c) ainda não foi visitada
typedef struct {
	int marcado[LINHAS][COLUNAS];
} Visitados;

//deixa tudo como "não visitado" (coloca 0 em todas as posições).
//Chamar UMA vez antes de usar, senão a matriz começa com lixo de memória.
//exemplo: Visitados v;  visitados_iniciar(&v);
static inline void visitados_iniciar(Visitados *v) {
	for (int l = 0; l < LINHAS; l++) {
		for (int c = 0; c < COLUNAS; c++) {
			v->marcado[l][c] = 0;
		}
	}
}

//pergunta: "essa célula ja foi visitada?"
//retorna 1 se ja visitou, 0 se não visitou.
//se a célula estiver fora da matriz, devolve 0 (não existe, então não visitou).
static inline int visitados_ja_visitou(const Visitados *v, const Estado *e) {
	if (e->linha < 0 || e->linha >= LINHAS || e->coluna < 0 || e->coluna >= COLUNAS)
		return 0; // proteção: evita ler fora da matriz

	return v->marcado[e->linha][e->coluna];
}

//marca a coordenada como visitada (coloca 1 na posição dela).
//se ela ja estava marcada, nada muda.
static inline void visitados_marcar(Visitados *v, const Estado *e) {
	if (e->linha < 0 || e->linha >= LINHAS || e->coluna < 0 || e->coluna >= COLUNAS)
		return; // proteção: evita escrever fora da matriz

	v->marcado[e->linha][e->coluna] = 1;
}
#endif /* VISITADOS_H */
