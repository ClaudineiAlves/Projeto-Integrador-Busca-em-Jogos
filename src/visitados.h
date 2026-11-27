/*
 * ============================================================================
 *  visitados.h — Biblioteca (arquivo único): estados visitados
 * ============================================================================
 *
 *      Verificar se já passou por esta célula, para o A* não entrar
 *      em loop nem expandir a mesma célula à toa.
 *
 *  Funções
 *      visitados_iniciar()     marca todas as células como não visitadas
 *      visitados_ja_visitou()  1 se a célula já foi visitada (fechada)
 *      visitados_marcar()      marca a célula como visitada
 * ============================================================================
 */

#ifndef VISITADOS_H
#define VISITADOS_H

#include "estado.h"
#include "labirinto.h"

// matriz de visitados: tem o mesmo tamanho do labirinto.
// se o marcado[l][c] = 1, entao a coordenada (l,c) já foi visitada
// se o marcado[l][c] = 0, entao a coordenada (l,c) ainda não foi visitada
typedef struct {
	int marcado[LINHAS][COLUNAS];
} Visitados;

// deixa tudo como "não visitado" (coloca 0 em todas as posições).
// Chamar UMA vez antes de usar, senão a matriz começa com lixo de memória.
// exemplo: Visitados v;  visitados_iniciar(&v);
static inline void visitados_iniciar(Visitados *v) {
	for (int l = 0; l < LINHAS; l++) {
		for (int c = 0; c < COLUNAS; c++) {
			v->marcado[l][c] = 0;
		}
	}
}

// pergunta: "essa célula ja foi visitada?"
// retorna 1 se ja visitou, 0 se não visitou.
// se a célula estiver fora da matriz, devolve 0 (não existe, então não visitou).
static inline int visitados_ja_visitou(const Visitados *v, const Estado *e) {
	if (e->linha < 0 || e->linha >= LINHAS || e->coluna < 0 || e->coluna >= COLUNAS)
		return 0; // proteção: evita ler fora da matriz

	return v->marcado[e->linha][e->coluna];
}

// marca a coordenada como visitada (coloca 1 na posição dela).
// se ela ja estava marcada, nada muda.
static inline void visitados_marcar(Visitados *v, const Estado *e) {
	if (e->linha < 0 || e->linha >= LINHAS || e->coluna < 0 || e->coluna >= COLUNAS)
		return; // proteção: evita escrever fora da matriz

	v->marcado[e->linha][e->coluna] = 1;
}
#endif /* VISITADOS_H */
