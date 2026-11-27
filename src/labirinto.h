/*
 * ============================================================================
 *  labirinto.h — Biblioteca do labirinto (arquivo único) 7x7 com custos de terreno
 * ============================================================================
 *
 *  O labirinto é uma matriz de inteiros LINHAS x COLUNAS (7 x 7). Cada
 *  célula guarda o tipo de terreno, e o valor do tipo é o próprio custo de
 *  passar por ela:
 *
 *      Tipo     Valor   Custo        Simples   Emoji
 *      PAREDE     0     bloqueada       #      | ou —
 *      CHAO       1     1               .        .
 *      LAMA       3     3               :        🫟
 *      AGUA       5     5               ~        💧
 *
 *  As posições são dadas como (linha, coluna), começando em 0.
 *  A entrada fica em (ENTRADA_L, ENTRADA_C) e a saída em (SAIDA_L, SAIDA_C);
 *  na impressão elas aparecem como 'E' e 'S'.
 *
 *  ---------------------------------------------------------------------------
 *  Funções
 *  ---------------------------------------------------------------------------
 *
 *  int custo(int l, int c)
 *      Custo de entrar na célula (l, c): 1, 3 ou 5.
 *      Retorna -1 se a célula for parede ou estiver fora da matriz.
 *      Use para checar se um vizinho pode ser visitado e quanto custa.
 *
 *  int eh_parede(int l, int c)
 *      Retorna 1 se (l, c) estiver dentro da matriz e for parede; 0 caso
 *      contrário.
 *
 *  char simbolo_simples(int l, int c)
 *      Caractere que representa a célula na impressão simples
 *      ('#', '.', ':', '~', 'E' ou 'S').
 *
 *  const char *simbolo_emoji(int l, int c)
 *      Texto (UTF-8) que representa a célula na impressão com emojis.
 *      Paredes com outra parede ao lado viram "———" (trecho horizontal);
 *      paredes isoladas na linha viram "|" (trecho vertical).
 *
 *  void imprimir_labirinto_simples(void)
 *      Imprime o labirinto com caracteres ASCII, com números de linha e
 *      coluna e uma legenda. Funciona em qualquer terminal (inclusive o
 *      console do Code::Blocks no Windows).
 *
 *  void imprimir_labirinto_emoji(void)
 *      Imprime o labirinto com | e — nas paredes e emojis na lama e na água.
 *      Usa o código ANSI "\033[nG" para colocar cada célula numa coluna fixa,
 *      então o alinhamento não depende de como o terminal mede cada emoji.
 *      Precisa de um terminal com UTF-8 e suporte a ANSI (Linux, VS Code /
 *      Codium, Windows Terminal).
 *
 *  ---------------------------------------------------------------------------
 *  Exemplo de uso
 *  ---------------------------------------------------------------------------
 *
 *      #include <stdio.h>
 *      #include "labirinto.h"
 *
 *      int main(void) {
 *          imprimir_labirinto_simples();
 *          printf("Custo de (3,3): %d\n", custo(2, 3));   // 5 (água)
 *          return 0;
 *      }
 *
 *  Compilar:  gcc main.c -o labirinto
 *
 *  Biblioteca em arquivo único: tudo (matriz e funções) fica aqui no .h.
 *  As funções são "static inline", então o .h pode ser incluído em mais de
 *  um .c sem dar erro de definição duplicada (cada .c recebe sua cópia).
 * ============================================================================
 */

#ifndef LABIRINTO_H
#define LABIRINTO_H

/* Dimensões */
#define LINHAS 7
#define COLUNAS 7

/* Tipos de célula (o valor é o custo; parede = 0 = não atravessa) */
#define PAREDE 0
#define CHAO 1
#define LAMA 3
#define AGUA 5

/* Entrada e saída (linha, coluna) */
#define ENTRADA_L 1
#define ENTRADA_C 0
#define SAIDA_L 6
#define SAIDA_C 6

#include <stdio.h>

/* ============================== Implementação ============================== */

/* Para mudar o desenho do labirinto, edite os números da matriz abaixo
   (0 parede, 1 chão, 3 lama, 5 água) e, se precisar, os #define de
   entrada e saída acima. */

/* Texto de cada célula na impressão com emojis.
   Os emojis estão como escapes Unicode para funcionar mesmo que o arquivo
   não seja salvo em UTF-8. */
#define CEL_PAREDE_H "\u2014\u2014\u2014" /* ——— parede horizontal */
#define CEL_PAREDE_V "|"                  /* |   parede vertical   */
#define CEL_CHAO "."
#define CEL_LAMA "\U0001FADF" /* 🫟 */
#define CEL_AGUA "\U0001F4A7" /* 💧 */
#define CEL_ENTRADA "E"
#define CEL_SAIDA "S"

/* Sem moldura de paredes: a borda da matriz já bloqueia (custo() devolve -1
   fora dela). São 3 rotas da entrada à saída, com custos 19, 21 e 25. A mais
   curta em passos (11, custo 21) NÃO é a mais barata (13 passos, custo 19),
   e há 3 becos sem saída, um deles com água. */
static int labirinto[LINHAS][COLUNAS] = {
    /*  0  1  2  3  4  5  6 */
    {0, 1, 3, 1, 1, 5, 1}, /* 0 */
    {1, 1, 0, 0, 0, 0, 1}, /* 1  <- entrada em (1,0) */
    {0, 1, 1, 5, 1, 0, 3}, /* 2 */
    {0, 1, 0, 0, 1, 0, 1}, /* 3 */
    {1, 3, 1, 1, 0, 0, 5}, /* 4 */
    {1, 0, 5, 0, 3, 0, 1}, /* 5 */
    {1, 1, 5, 1, 1, 1, 1}  /* 6  -> saída em (6,6) */
};

/* ---------- Consultas ---------- */

static inline int custo(int l, int c) {
	if (l < 0 || l >= LINHAS || c < 0 || c >= COLUNAS)
		return -1;
	if (labirinto[l][c] == PAREDE)
		return -1;
	return labirinto[l][c];
}

static inline int eh_parede(int l, int c) {
	if (l < 0 || l >= LINHAS || c < 0 || c >= COLUNAS)
		return 0;
	return labirinto[l][c] == PAREDE;
}

/* ---------- Impressão simples (# . : ~) ---------- */

/* Símbolo só do terreno, sem E/S (usado quando a entrada e a saída vêm do cenário). */
static inline char simbolo_terreno(int l, int c) {
	switch (labirinto[l][c]) {
		case PAREDE:
			return '#';
		case CHAO:
			return '.';
		case LAMA:
			return ':';
		case AGUA:
			return '~';
		default:
			return '?';
	}
}

static inline char simbolo_simples(int l, int c) {
	if (l == ENTRADA_L && c == ENTRADA_C)
		return 'E';
	if (l == SAIDA_L && c == SAIDA_C)
		return 'S';
	return simbolo_terreno(l, c);
}

static inline void imprimir_labirinto_simples(void) {
	printf("   ");
	for (int c = 0; c < COLUNAS; c++)
		printf("%d ", c);
	printf("\n");
	for (int l = 0; l < LINHAS; l++) {
		printf("%d  ", l);
		for (int c = 0; c < COLUNAS; c++)
			printf("%c ", simbolo_simples(l, c));
		printf("\n");
	}
	printf("\nLegenda: # parede | . chao (1) | : lama (3) | ~ agua (5) | E entrada | S saida\n");
}

/* ---------- Impressão de um cenário (E/S do cenário + caminho) ---------- */

/* Igual à impressão simples, mas a entrada e a saída são as do cenário (e não
   os #define acima, que são só o cenário 5). no_caminho: matriz com 1 nas
   células do caminho encontrado (aparecem como '*'), ou NULL para não marcar. */
static inline void imprimir_labirinto_cenario(int entrada_l, int entrada_c, int saida_l,
                                              int saida_c, int no_caminho[LINHAS][COLUNAS]) {
	printf("   ");
	for (int c = 0; c < COLUNAS; c++)
		printf("%d ", c);
	printf("\n");
	for (int l = 0; l < LINHAS; l++) {
		printf("%d  ", l);
		for (int c = 0; c < COLUNAS; c++) {
			char simbolo = simbolo_terreno(l, c);
			if (no_caminho != NULL && no_caminho[l][c])
				simbolo = '*';
			if (l == entrada_l && c == entrada_c)
				simbolo = 'E';
			if (l == saida_l && c == saida_c)
				simbolo = 'S';
			printf("%c ", simbolo);
		}
		printf("\n");
	}
	printf("\nLegenda: # parede | . chao (1) | : lama (3) | ~ agua (5) | E entrada | S saida");
	if (no_caminho != NULL)
		printf(" | * caminho");
	printf("\n");
}

/* ---------- Impressão com | — e emojis ---------- */

static inline const char *simbolo_emoji(int l, int c) {
	if (l == ENTRADA_L && c == ENTRADA_C)
		return CEL_ENTRADA;
	if (l == SAIDA_L && c == SAIDA_C)
		return CEL_SAIDA;
	switch (labirinto[l][c]) {
		case PAREDE:
			if (eh_parede(l, c - 1) || eh_parede(l, c + 1))
				return CEL_PAREDE_H;
			return CEL_PAREDE_V;
		case CHAO:
			return CEL_CHAO;
		case LAMA:
			return CEL_LAMA;
		case AGUA:
			return CEL_AGUA;
		default:
			return "?";
	}
}

static inline void imprimir_labirinto_emoji(void) {
	printf("    ");
	for (int c = 0; c < COLUNAS; c++)
		printf("%-3d", c);
	printf("\n");
	for (int l = 0; l < LINHAS; l++) {
		printf("%-4d", l);
		/* \033[nG move o cursor para a coluna n da linha (começa em 1).
		   A célula c começa na coluna 5 + 3*c. */
		for (int c = 0; c < COLUNAS; c++)
			printf("\033[%dG%s", 5 + 3 * c, simbolo_emoji(l, c));
		printf("\n");
	}
	printf("\nLegenda: | e %s parede | . chao (1) | %s  lama (3) | %s  agua (5) | E entrada | S "
	       "saida\n",
	       "\u2014", "\U0001FADF", "\U0001F4A7");
}

#endif /* LABIRINTO_H */
