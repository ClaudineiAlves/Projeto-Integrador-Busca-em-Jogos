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
 *  Vários labirintos, mesma grade
 *      Há NUM_LABIRINTOS desenhos, todos 7x7, guardados em labirintos[].
 *      O ponteiro "labirinto" aponta para o que está em uso (começa no
 *      LAB_TRES_ROTAS); custo(), eh_parede() e as impressões leem sempre
 *      dele. Cada cenário diz qual labirinto usa, e quem roda o cenário
 *      chama labirinto_usar() antes (astar_executar já faz isso).
 *
 *      #  Nome            Formato
 *      0  Tres rotas      corredores com 3 rotas e 3 becos (o original)
 *      1  Espiral         um corredor só, enrolado até o meio
 *      2  Quatro salas    4 salas 3x3 ligadas por 4 portas
 *      3  Rio com ponte   campo sem paredes, cortado por um rio de água
 *
 *      Os #define ENTRADA_L/C e SAIDA_L/C valem só para o LAB_TRES_ROTAS.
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
 *  int labirinto_usar(int indice)
 *      Passa a usar labirintos[indice] (LAB_TRES_ROTAS, LAB_ESPIRAL, ...).
 *      Retorna 1 se deu certo, 0 se o índice não existe (aí nada muda).
 *
 *  const char *labirinto_nome(int indice)
 *      Nome do labirinto para mostrar no menu ("?" se o índice não existe).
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

/* Para mudar o desenho de um labirinto, edite os números da sua matriz em
   labirintos[] (0 parede, 1 chão, 3 lama, 5 água). Para criar outro, some
   um bloco em labirintos[], um nome em nomes_labirintos[], um LAB_... e
   aumente NUM_LABIRINTOS. */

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

/* Índices dos labirintos (posição em labirintos[]). */
#define LAB_TRES_ROTAS 0
#define LAB_ESPIRAL 1
#define LAB_SALAS 2
#define LAB_RIO 3
#define NUM_LABIRINTOS 4

/* Sem moldura de paredes em nenhum: a borda da matriz já bloqueia (custo()
   devolve -1 fora dela). Só leitura (const), então pode ficar global no .h. */
static const int labirintos[NUM_LABIRINTOS][LINHAS][COLUNAS] = {
    /* LAB_TRES_ROTAS: 3 rotas da entrada à saída, com custos 19, 21 e 25. A
       mais curta em passos (11, custo 21) NÃO é a mais barata (13 passos,
       custo 19), e há 3 becos sem saída, um deles com água. */
    {
        /*  0  1  2  3  4  5  6 */
        {0, 1, 3, 1, 1, 5, 1}, /* 0 */
        {1, 1, 0, 0, 0, 0, 1}, /* 1  <- entrada em (1,0) */
        {0, 1, 1, 5, 1, 0, 3}, /* 2 */
        {0, 1, 0, 0, 1, 0, 1}, /* 3 */
        {1, 3, 1, 1, 0, 0, 5}, /* 4 */
        {1, 0, 5, 0, 3, 0, 1}, /* 5 */
        {1, 1, 5, 1, 1, 1, 1}  /* 6  -> saída em (6,6) */
    },
    /* LAB_ESPIRAL: um único corredor que dá a volta por fora e vai
       fechando até o meio. Não há escolha de rota; o que pesa é que a
       distância de Manhattan fica muito abaixo do caminho real. */
    {
        /*  0  1  2  3  4  5  6 */
        {1, 1, 1, 3, 1, 1, 1}, /* 0 */
        {0, 0, 0, 0, 0, 0, 1}, /* 1 */
        {1, 1, 3, 1, 1, 0, 1}, /* 2 */
        {1, 0, 0, 0, 1, 0, 1}, /* 3 */
        {1, 0, 1, 1, 1, 0, 1}, /* 4 */
        {1, 0, 0, 0, 0, 0, 1}, /* 5 */
        {1, 1, 1, 5, 1, 1, 1}  /* 6 */
    },
    /* LAB_SALAS: 4 salas 3x3 separadas pela linha 3 e pela coluna 3, com
       uma porta em cada parede: (1,3), (3,1), (3,5) e (5,3). Indo de uma
       sala para a oposta, as duas rotas têm o mesmo número de passos; o
       terreno perto das portas é que decide. */
    {
        /*  0  1  2  3  4  5  6 */
        {1, 1, 1, 0, 1, 1, 1}, /* 0 */
        {1, 1, 3, 1, 1, 1, 1}, /* 1 */
        {1, 5, 1, 0, 3, 1, 1}, /* 2 */
        {0, 1, 0, 0, 0, 5, 0}, /* 3 */
        {1, 1, 1, 0, 1, 1, 1}, /* 4 */
        {1, 3, 1, 1, 1, 1, 1}, /* 5 */
        {1, 1, 1, 0, 1, 1, 1}  /* 6 */
    },
    /* LAB_RIO: nenhuma parede. Um rio de água (2 células de largura) desce
       pelas colunas 2 e 3 e só tem ponte na linha 6. Atravessar a nado é
       curto mas caro; a ponte é longe mas barata. Faixas de lama nas
       colunas 0 e 5 deixam um único caminho mais barato. */
    {
        /*  0  1  2  3  4  5  6 */
        {1, 1, 5, 5, 1, 1, 1}, /* 0 */
        {3, 1, 5, 5, 1, 3, 1}, /* 1 */
        {3, 1, 5, 5, 1, 3, 1}, /* 2 */
        {1, 1, 5, 5, 1, 1, 1}, /* 3 */
        {3, 1, 5, 5, 1, 3, 1}, /* 4 */
        {3, 1, 5, 5, 1, 3, 1}, /* 5 */
        {3, 1, 1, 1, 1, 3, 1}  /* 6  <- ponte em (6,2) e (6,3) */
    },
};

static const char *const nomes_labirintos[NUM_LABIRINTOS] = {
    "Tres rotas", "Espiral", "Quatro salas", "Rio com ponte"};

/* Labirinto em uso. É o único estado mutável do .h: só o main.c inclui este
   arquivo, então existe uma cópia só. Trocar sempre por labirinto_usar(). */
static const int (*labirinto)[COLUNAS] = labirintos[LAB_TRES_ROTAS];

static inline int labirinto_usar(int indice) {
	if (indice < 0 || indice >= NUM_LABIRINTOS)
		return 0;
	labirinto = labirintos[indice];
	return 1;
}

static inline const char *labirinto_nome(int indice) {
	if (indice < 0 || indice >= NUM_LABIRINTOS)
		return "?";
	return nomes_labirintos[indice];
}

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
