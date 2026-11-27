/*
 * ============================================================================
 *  main.c — Ponto de entrada: menu do programa
 * ============================================================================
 *  Como funciona uma biblioteca só em .h
 *  ---------------------------------------------------------------------------
 *
 *  Structs e funções ficam no próprio .h, sem um .c separado. Cada
 *  #include "x.h" cola o conteúdo de x.h neste arquivo antes de compilar.
 *
 *  static inline (usado em TODAS as funções dos .h)
 *      static → a função é privada de cada .c que inclui o .h. Se dois .c
 *               incluíssem uma função comum, o link daria "multiple
 *               definition"; com static cada um tem a sua cópia.
 *      inline → para o compilador colar o corpo da função onde ela
 *               é chamada, em vez de fazer a chamada
 *      Juntos   também evitam o aviso "defined but not used" para funções
 *               que o main.c não usar.
 *
 *  #ifndef / #define / #endif (include guard, no topo e no fim de cada .h)
 *      Impede que o MESMO .c receba um .h duas vezes (ex.: estado.h, que
 *      entra via astar.h e via fila_prioridade.h). O static resolve outro
 *      problema: conflito ENTRE .c diferentes.
 *
 *  Variável global no .h
 *      Uma variável "static" num .h também vira uma cópia por .c, e cada
 *      cópia muda sozinha. Por isso fila, visitados e métricas não são
 *      globais: são criadas em quem usa e passadas por ponteiro.
 *      Ex.:  Visitados v;  visitados_iniciar(&v);
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h> //strtol

#include "astar.h"
#include "cenarios.h"
#include "labirinto.h"
#include "metricas.h"

// Opção do menu que roda todos os cenários em sequência (logo depois do último cenário).
#define OPCAO_TODOS (NUM_CENARIOS + 1)

// Lê uma linha do teclado e converte para número inteiro.
// Devolve 1 se a linha era um número válido, 0 se não era (letra, vazio, "3a"...),
// e -1 se a entrada acabou (Ctrl+Z / Ctrl+D).
static int ler_numero(int *numero) {
	char linha[64];

	// PASSO 1: lê a linha inteira (assim uma letra não fica "presa" no teclado).
	if (fgets(linha, sizeof(linha), stdin) == NULL)
		return -1;

	// PASSO 2: converte. "fim" aponta para o primeiro caractere que não é número.
	char *fim;
	long valor = strtol(linha, &fim, 10);
	if (fim == linha)
		return 0; // não tinha número nenhum

	// PASSO 3: depois do número só pode ter espaço ou o Enter.
	while (*fim == ' ' || *fim == '\t' || *fim == '\r' || *fim == '\n')
		fim++;
	if (*fim != '\0')
		return 0;

	*numero = (int)valor;
	return 1;
}

static void imprimir_menu(void) {
	printf("\n========== A* no labirinto (Grid Pathfinder) ==========\n");
	cenarios_listar();
	printf("%d) Rodar todos os cenarios (linhas para a tabela)\n", OPCAO_TODOS);
	printf("0) Sair\n");
	printf("Opcao: ");
}

// Roda o A* em UM cenário e mostra tudo: labirinto, caminho e métricas.
static void rodar_cenario(int numero) {
	const Cenario *cenario = cenario_obter(numero);
	char nome[32];
	snprintf(nome, sizeof(nome), "Cenario %d", numero);

	labirinto_usar(cenario->labirinto); // a impressão abaixo já é do labirinto do cenário
	printf("\n--- %s (%s, labirinto %s): %s ---\n", nome, cenario->nivel,
	       labirinto_nome(cenario->labirinto), cenario->descricao);
	printf("Entrada (%d,%d) -> Saida (%d,%d)\n\n", cenario->entrada_l, cenario->entrada_c,
	       cenario->saida_l, cenario->saida_c);
	imprimir_labirinto_cenario(cenario->entrada_l, cenario->entrada_c, cenario->saida_l,
	                           cenario->saida_c, NULL);

	// PASSO 1: roda a busca.
	ResultadoBusca resultado;
	astar_executar(cenario, &resultado);

	// PASSO 2: mostra o resultado.
	printf("\n");
	if (resultado.faltou_memoria)
		printf("ERRO: faltou memoria durante a busca.\n");
	else if (!resultado.achou)
		printf("Nao existe caminho da entrada ate a saida.\n");
	else {
		astar_imprimir_caminho(&resultado);
		printf("\n");
		astar_imprimir_labirinto_caminho(cenario, &resultado);
	}

	printf("\n");
	metricas_imprimir(&resultado.metricas, nome);
	printf("(nos criados na busca: %d)\n", resultado.nos_criados);

	// PASSO 3: quem recebeu o resultado libera.
	astar_liberar_resultado(&resultado);
}

// Roda todos os cenários e imprime só as métricas, uma linha por cenário.
static void rodar_todos(void) {
	printf("\n");
	for (int numero = 1; numero <= NUM_CENARIOS; numero++) {
		const Cenario *cenario = cenario_obter(numero);
		char nome[32];
		snprintf(nome, sizeof(nome), "Cenario %d - %s", numero, cenario->nivel);

		ResultadoBusca resultado;
		astar_executar(cenario, &resultado);
		metricas_imprimir(&resultado.metricas, nome);
		astar_liberar_resultado(&resultado);
	}
}

int main(void) {
	for (;;) {
		imprimir_menu();

		int opcao;
		int leu = ler_numero(&opcao);
		if (leu == -1) // entrada acabou: sai sem travar
			break;
		if (leu == 0 || opcao < 0 || opcao > OPCAO_TODOS) {
			printf("Opcao invalida. Digite um numero de 0 a %d.\n", OPCAO_TODOS);
			continue;
		}

		if (opcao == 0)
			break;
		if (opcao == OPCAO_TODOS)
			rodar_todos();
		else
			rodar_cenario(opcao);
	}

	printf("Fim.\n");
	return 0;
}
