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

#define MAX_VIZINHOS 4

//um vizinho possível: para onde vai, com qual movimento e quanto custa.
typedef struct {
	int linha;
	int coluna;
	Acao acao; // ACAO_CIMA, ACAO_BAIXO, ACAO_ESQUERDA ou ACAO_DIREITA (enum de estado.h)
	int custo; // custo do passo = custo do destino (1, 3 ou 5)
} Vizinho;

//essa funcao serve para ver onde o personagem pode ir a partir de onde ele esta
//o que entra: atual (lugar onde o personagem ta, que seria linha e coluna)
//             viz: vetor vazio que a funcao vai preencher
//o que sai: os vizinhos validos encontrados
//           as posicoes de viz[0] ate viz[n-1] que tem valor, o resto nao é lido
//como funciona: testa os 4 movimentos, um de cada vez, e pra cada um, pergunta o custo do lugar de destino com custo.
//               se for -1, o movimento é ignorado pois é a parede ou fora do labirinto, e se nao for -1, o vizinho é
//               guardado no vetor, com todas as informacoes da estrutura com apelido de vizinho.
//
static inline int gerar_vizinhos(const Estado *atual, Vizinho viz[MAX_VIZINHOS]) {
	int l = atual->linha;
	int c = atual->coluna;
	int n = 0;   // quantos vizinhos válidos já foram achados
	int cst;     // custo da célula que está sendo testada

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

#endif /* VIZINHOS_H */
