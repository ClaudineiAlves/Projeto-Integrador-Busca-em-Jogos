/*
 * ============================================================================
 *  heuristica.h — Biblioteca : função heurística h(n)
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


//A heuristica.h tem 3 funções, e juntas respondem a uma pergunta: "a partir desta célula, quanto custa, no mínimo,
//chegar na saída?" O A* usa essa estimativa para decidir qual célula expandir primeiro.

//Percorre o labirinto inteiro, ignora as paredes e devolve o menor custo de terreno que existe (chama uma vez o início da
//busca e reaproveita o valor).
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

//conta quantos passos separam duas células andando só na horizontal e na vertical, sem considerar paredes
//distância de Manhattan entre dois estados: |distancia linhas| + |distancia colunas|.
static inline int distancia_manhattan(const Estado *estado_a, const Estado *estado_b) {
	if (estado_a == NULL || estado_b == NULL)
		return 0;

	int diferenca_linhas = abs(
	    estado_a->linha -
	    estado_b->linha); // abs devolve como se fosse o módulo do número.
	int diferenca_colunas = abs(estado_a->coluna - estado_b->coluna);
	return diferenca_linhas + diferenca_colunas;
}

//essa é a principal função desta biblioteca, pois ela devolve:

//h = 0 (se já está na saída)
//h = (d − 1) · m + c_S (caso contrário)

//"d" é a distância de Manhattan até a saída;
//"m" é o menor custo do mapa (custo_minimo);
//"c_S" é o custo do terreno da própria saída.

static inline int heuristica_calcular(const Estado *atual, const Estado *saida, int custo_minimo) {
	if (atual == NULL || saida == NULL)
		return 0;

	//se já estamos na saída, não falta nada, ou seja, retorna 0.
	if (estado_igual(atual, saida))
		return 0;

	//mínimo de passos até a saída (d).
	int distancia = distancia_manhattan(atual, saida);

	//custo do terreno da saída (c_S). O último passo entra nela. Se a saída for inválida
	//(parede), usa custo_minimo para nunca superestimar.
	int custo_da_saida = custo(saida->linha, saida->coluna);
	if (custo_da_saida < 0)
		custo_da_saida = custo_minimo;

	//h = (d - 1) passos pelo terreno mais barato + o passo final.
	//Subtrai 1 porque o último passo é cobrado à parte.
	//Com o -1, a estimativa fica mais justa e continua admissível.
	return (distancia - 1) * custo_minimo + custo_da_saida;
}

#endif
