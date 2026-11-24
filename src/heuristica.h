/*
 * ============================================================================
 *  heuristica.h — Biblioteca (arquivo único): função heurística h(n)
 * ============================================================================
 *
 *  Responsabilidade
 *      Estimar o custo de uma célula até a saída. É o que guia o A*.
 *
 *  Inclui
 *      <stdlib.h>  → abs()
 *      estado.h    → tipo Estado e estado_igual()
 *      labirinto.h → LINHAS, COLUNAS e custo(l, c)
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

#ifndef HEURISTICA_H
#define HEURISTICA_H

#include <stdlib.h>

#include "estado.h"
#include "labirinto.h"

// Menor custo de terreno entre as células transitáveis do labirinto (ignora paredes). É o "m" da fórmula. Chamar UMA vez no início da busca e
// reaproveitar o valor. Devolve 0 se não houver nenhuma célula transitável.
static inline int heuristica_custo_minimo(void) {
	int menor_custo = 0; //ainda não achei nenhuma célula transitável(tudo que não seja parede).

	//Percorre o labirinto inteiro.
	for (int linha = 0; linha < LINHAS; linha++) {
		for (int coluna = 0; coluna < COLUNAS; coluna++) {
			int custo_celula = custo(linha, coluna); //-1 se for parede

			//Ignora paredes.
			if (custo_celula < 0)
				continue;

			//Guarda o menor custo visto até agora.
			if (menor_custo == 0 || custo_celula < menor_custo)
				menor_custo = custo_celula;
		}
	}
	return menor_custo;
}

//Distância de Manhattan entre dois estados: |distancia linhas| + |distancia colunas|.
static inline int distancia_manhattan(const Estado *estado_a, const Estado *estado_b) {
	if (estado_a == NULL || estado_b == NULL)
		return 0;

	int diferenca_linhas = abs(estado_a->linha - estado_b->linha); //abs devolve como se fosse o módulo do número, retornando ele positivo
	int diferenca_colunas = abs(estado_a->coluna - estado_b->coluna);
	return diferenca_linhas + diferenca_colunas;
}

/*
 * h(n) = 0                       se n é a saída
 * h(n) = (d - 1) * m + c_S       caso contrário
 *   d   = distância de Manhattan até a saída (mínimo de passos)
 *   m   = menor custo de terreno do mapa (custo_minimo)
 *   c_S = custo do terreno da saída
 *
 * ADMISSÍVEL (nunca superestima o custo real):
 *   Qualquer caminho até a saída tem pelo menos d passos (cada passo reduz a
 *   distância de Manhattan em no máximo 1). O último passo entra na saída e
 *   custa exatamente c_S; os outros, pelo menos d - 1, custam >= m cada um.
 *   Logo custo real >= (d - 1) * m + c_S = h(n).
 *   (prova completa e prova de consistência em heuristica.h)
 */
static inline int heuristica_calcular(const Estado *atual, const Estado *saida, int custo_minimo) {
	if (atual == NULL || saida == NULL)
		return 0;

	//PASSO 1: se já estamos na saída, não falta nada.
	if (estado_igual(atual, saida))
		return 0;

	//PASSO 2: mínimo de passos até a saída (d).
	int distancia = distancia_manhattan(atual, saida);

	//PASSO 3: custo do terreno da saída (c_S). O último passo entra nela. Se a saída for inválida (parede), usa
	//custo_minimo para nunca superestimar.
	int custo_da_saida = custo(saida->linha, saida->coluna);
	if (custo_da_saida < 0)
		custo_da_saida = custo_minimo;

	//PASSO 4: h = (d - 1) passos pelo terreno mais barato + o passo final.
	//Subtrai 1 porque o último passo é cobrado à parte.
	//Com o -1, a estimativa fica mais justa e continua admissível.
	return (distancia - 1) * custo_minimo + custo_da_saida;
}

#endif
