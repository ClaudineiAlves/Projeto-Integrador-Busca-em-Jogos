/*
 * ============================================================================
 *  main.c — Ponto de entrada: menu do programa
 * ============================================================================
 *
 *  Único .c do projeto. Todas as outras partes são bibliotecas de arquivo
 *  único (.h com structs e funções "static inline", no padrão do labirinto.h).
 *  No Code::Blocks basta abrir este arquivo e apertar F9: os .h entram pelos
 *  #include abaixo, sem precisar de projeto (.cbp).
 *
 *  Como os .h entram aqui
 *      Cada #include "x.h" cola o conteúdo de x.h neste arquivo antes de
 *      compilar. Os include guards (#ifndef X_H) garantem que um .h incluído
 *      por vários outros (ex.: estado.h, via astar.h e fila_prioridade.h)
 *      entre uma vez só. As funções das bibliotecas são "static inline":
 *      viram parte deste main.c (detalhes no cabeçalho de qualquer .h).
 *
 *  Regra do projeto: não criar outro .c. Função nova vai no .h da parte
 *  certa, como static inline. Variáveis com estado (fila, visitados,
 *  métricas) são criadas aqui ou dentro do A* e passadas por ponteiro.
 *
 *  Responsabilidade
 *      Conversar com o usuário. Não implementa busca nem estrutura de dados:
 *      só escolhe o cenário, chama o A* e mostra o resultado.
 *
 *  Usa (chama funções de)
 *      cenarios.h   → listar e carregar os cenários de teste (entrada/saída)
 *      labirinto.h  → imprimir o labirinto (imprimir_labirinto_simples)
 *      astar.h      → executar a busca A* num cenário
 *      metricas.h   → imprimir as métricas da execução
 *
 *  Fluxo sugerido do menu
 *      1. Mostrar a lista de cenários (fácil → difícil).
 *      2. Usuário escolhe um cenário (validar a opção: não aceitar fora da faixa
 *         nem letra no lugar de número).
 *      3. Imprimir o labirinto com a entrada e a saída do cenário.
 *      4. Rodar o A*.
 *      5. Imprimir:
 *           - o caminho encontrado (sequência de posições ou de movimentos);
 *           - opcional: o labirinto com o caminho marcado;
 *           - as 4 métricas: tempo (ms), nós expandidos, profundidade, custo.
 *      6. Opção para rodar todos os cenários em sequência (ajuda a montar a
 *         tabela do relatório e a apresentação).
 *      0. Sair.
 *
 *  Cuidados
 *      - Console do Code::Blocks no Windows: preferir a impressão simples
 *        (imprimir_labirinto_simples). A versão com emojis depende de UTF-8.
 *      - Liberar toda a memória antes de sair (o A* devolve o resultado; quem
 *        aloca, libera — ver astar.h).
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h> //strtol

#include "astar.h"
#include "cenarios.h"
#include "labirinto.h"
#include "metricas.h"

//Opção do menu que roda todos os cenários em sequência (logo depois do último cenário).
#define OPCAO_TODOS (NUM_CENARIOS + 1)

//Lê uma linha do teclado e converte para número inteiro.
//Devolve 1 se a linha era um número válido, 0 se não era (letra, vazio, "3a"...),
//e -1 se a entrada acabou (Ctrl+Z / Ctrl+D).
static int ler_numero(int *numero) {
	char linha[64];

	//PASSO 1: lê a linha inteira (assim uma letra não fica "presa" no teclado).
	if (fgets(linha, sizeof(linha), stdin) == NULL)
		return -1;

	//PASSO 2: converte. "fim" aponta para o primeiro caractere que não é número.
	char *fim;
	long valor = strtol(linha, &fim, 10);
	if (fim == linha)
		return 0; //não tinha número nenhum

	//PASSO 3: depois do número só pode ter espaço ou o Enter.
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

//Roda o A* em UM cenário e mostra tudo: labirinto, caminho e métricas.
static void rodar_cenario(int numero) {
	const Cenario *cenario = cenario_obter(numero);
	char nome[32];
	snprintf(nome, sizeof(nome), "Cenario %d", numero);

	labirinto_usar(cenario->labirinto); //a impressão abaixo já é do labirinto do cenário
	printf("\n--- %s (%s, labirinto %s): %s ---\n", nome, cenario->nivel,
	       labirinto_nome(cenario->labirinto), cenario->descricao);
	printf("Entrada (%d,%d) -> Saida (%d,%d)\n\n", cenario->entrada_l, cenario->entrada_c,
	       cenario->saida_l, cenario->saida_c);
	imprimir_labirinto_cenario(cenario->entrada_l, cenario->entrada_c, cenario->saida_l,
	                           cenario->saida_c, NULL);

	//PASSO 1: roda a busca.
	ResultadoBusca resultado;
	astar_executar(cenario, &resultado);

	//PASSO 2: mostra o resultado.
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

	//PASSO 3: quem recebeu o resultado libera.
	astar_liberar_resultado(&resultado);
}

//Roda todos os cenários e imprime só as métricas, uma linha por cenário.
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
		if (leu == -1) //entrada acabou: sai sem travar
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
