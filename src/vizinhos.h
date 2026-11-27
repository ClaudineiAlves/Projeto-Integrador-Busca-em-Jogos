/*
 * ============================================================================
 *  vizinhos.h — Biblioteca (arquivo único): transições válidas
 * ============================================================================
 *
 *      Dado um estado (linha, coluna), dizer para quais células o agente
 *      pode ir e quanto custa cada passo.
 *
 *  Funções
 *      gerar_vizinhos()  preenche os vizinhos válidos e o custo do passo; devolve quantos
 * ============================================================================
 */

#ifndef VIZINHOS_H
#define VIZINHOS_H

#include "estado.h"
#include "labirinto.h"

#define MAX_VIZINHOS 4

// um vizinho possível: para onde vai, com qual movimento e quanto custa.
typedef struct {
	int linha;
	int coluna;
	Acao acao; // ACAO_CIMA, ACAO_BAIXO, ACAO_ESQUERDA ou ACAO_DIREITA (enum de estado.h)
	int custo; // custo do passo = custo do destino (1, 3 ou 5)
} Vizinho;

// essa funcao serve para ver onde o personagem pode ir a partir de onde ele esta
// o que entra: atual (lugar onde o personagem ta, que seria linha e coluna)
//              viz: vetor vazio que a funcao vai preencher
// o que sai: os vizinhos validos encontrados
//            as posicoes de viz[0] ate viz[n-1] que tem valor, o resto nao é lido
// como funciona: testa os 4 movimentos, um de cada vez, e pra cada um, pergunta o custo do lugar de
// destino com custo.
//                se for -1, o movimento é ignorado pois é a parede ou fora do labirinto, e se nao
//                for -1, o vizinho é guardado no vetor, com todas as informacoes da estrutura com
//                apelido de vizinho.
//
static inline int gerar_vizinhos(const Estado *atual, Vizinho viz[MAX_VIZINHOS]) {
	int l = atual->linha;
	int c = atual->coluna;
	int n = 0; // quantos vizinhos válidos já foram achados
	int cst;   // custo da célula que está sendo testada

	// 1) CIMA: linha - 1
	cst = custo(l - 1, c);
	if (cst != -1) { // -1 = parede ou fora da matriz
		viz[n].linha = l - 1;
		viz[n].coluna = c;
		viz[n].acao = ACAO_CIMA;
		viz[n].custo = cst;
		n++;
	}

	// 2) BAIXO: linha + 1
	cst = custo(l + 1, c);
	if (cst != -1) {
		viz[n].linha = l + 1;
		viz[n].coluna = c;
		viz[n].acao = ACAO_BAIXO;
		viz[n].custo = cst;
		n++;
	}

	// 3) ESQUERDA: coluna - 1
	cst = custo(l, c - 1);
	if (cst != -1) {
		viz[n].linha = l;
		viz[n].coluna = c - 1;
		viz[n].acao = ACAO_ESQUERDA;
		viz[n].custo = cst;
		n++;
	}

	// 4) DIREITA: coluna + 1
	cst = custo(l, c + 1);
	if (cst != -1) {
		viz[n].linha = l;
		viz[n].coluna = c + 1;
		viz[n].acao = ACAO_DIREITA;
		viz[n].custo = cst;
		n++;
	}

	return n;
}

#endif
