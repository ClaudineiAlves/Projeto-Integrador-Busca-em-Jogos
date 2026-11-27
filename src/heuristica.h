/*
 * ============================================================================
 *  heuristica.h — Biblioteca (arquivo único): função heurística h(n)
 * ============================================================================
 *
 *      Estima o custo de uma célula até a saída
 *
 *  Funções
 *      heuristica_custo_minimo()  menor custo de terreno do labirinto em uso (o "m" da fórmula)
 *      distancia_manhattan()      |diferença de linhas| + |diferença de colunas|
 *      heuristica_calcular()      h(n) = (d - 1) * m + custo da saída (0 na própria saída)
 * ============================================================================
 */

#ifndef HEURISTICA_H
#define HEURISTICA_H

#include <stdlib.h>

#include "estado.h"
#include "labirinto.h"

// Menor custo de terreno entre as células transitáveis do labirinto (ignora paredes). É o "m" da
// fórmula. Chamar UMA vez no início da busca e reaproveitar o valor. Devolve 0 se não houver
// nenhuma célula transitável.
static inline int heuristica_custo_minimo(void) {
	int menor_custo = 0; // ainda não achei nenhuma célula transitável(tudo que não seja parede).

	// Percorre o labirinto inteiro.
	for (int linha = 0; linha < LINHAS; linha++) {
		for (int coluna = 0; coluna < COLUNAS; coluna++) {
			int custo_celula = custo(linha, coluna); //-1 se for parede

			// Ignora paredes.
			if (custo_celula < 0)
				continue;

			// Guarda o menor custo visto até agora.
			if (menor_custo == 0 || custo_celula < menor_custo)
				menor_custo = custo_celula;
		}
	}
	return menor_custo;
}

// Distância de Manhattan entre dois estados: |distancia linhas| + |distancia colunas|.
static inline int distancia_manhattan(const Estado *estado_a, const Estado *estado_b) {
	if (estado_a == NULL || estado_b == NULL)
		return 0;

	int diferenca_linhas = abs(
	    estado_a->linha -
	    estado_b->linha); // abs devolve como se fosse o módulo do número, retornando ele positivo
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

	// PASSO 1: se já estamos na saída, não falta nada.
	if (estado_igual(atual, saida))
		return 0;

	// PASSO 2: mínimo de passos até a saída (d).
	int distancia = distancia_manhattan(atual, saida);

	// PASSO 3: custo do terreno da saída (c_S). O último passo entra nela. Se a saída for inválida
	// (parede), usa custo_minimo para nunca superestimar.
	int custo_da_saida = custo(saida->linha, saida->coluna);
	if (custo_da_saida < 0)
		custo_da_saida = custo_minimo;

	// PASSO 4: h = (d - 1) passos pelo terreno mais barato + o passo final.
	// Subtrai 1 porque o último passo é cobrado à parte.
	// Com o -1, a estimativa fica mais justa e continua admissível.
	return (distancia - 1) * custo_minimo + custo_da_saida;
}

#endif
