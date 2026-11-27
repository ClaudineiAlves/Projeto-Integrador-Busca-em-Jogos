/*
 * ============================================================================
 *  astar.h — Biblioteca (arquivo único): busca A*
 * ============================================================================
 *
 *  Responsabilidade
 *      Encontrar o caminho de MENOR CUSTO da entrada até a saída de um
 *      cenário, usando f(n) = g(n) + h(n). É a única busca do projeto
 *      (aviso do professor de 30/10: sem BFS e sem DFS).
 *
 *  Inclui (e chama funções de)
 *      estado.h          → criar nós, testar objetivo, liberar
 *      fila_prioridade.h → fronteira: criar, inserir, remover menor f, vazia
 *      visitados.h       → não reexpandir células / guardar melhor g
 *      vizinhos.h        → transições válidas e custo de cada passo
 *      heuristica.h      → h(n) de cada nó criado
 *      metricas.h        → cronometrar e contar nós expandidos
 *      cenarios.h        → entrada e saída do cenário a resolver
 *
 *  Quem inclui este arquivo
 *      main.c → chama a busca e imprime o resultado
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  Resultado da busca (o que main.c precisa receber)
 *      - achou ou não achou;
 *      - o caminho (sequência de posições, da entrada à saída);
 *      - as métricas: tempo (ms), nós expandidos, profundidade, custo total.
 *      Definir quem libera a memória do caminho (sugestão: uma função
 *      "liberar resultado" aqui mesmo).
 *
 *  Laço do A* (static inline, implementado aqui mesmo), na ordem:
 *      1. Iniciar visitados, fila e cronômetro.
 *      2. Criar o nó da entrada (g = 0, h = h(entrada)) e inserir na fila.
 *      3. Enquanto a fila não estiver vazia:
 *           a. remover o nó de menor f;
 *           b. se já foi fechado com custo melhor, descartar;
 *           c. se é a saída: parar e reconstruir o caminho pelos pais
 *              (da saída até a entrada, depois inverter a ordem);
 *           d. fechar o nó e contar como expandido;
 *           e. para cada vizinho válido: calcular g, h e f; inserir na fila
 *              se for o melhor caminho conhecido até aquela célula.
 *      4. Parar o cronômetro, preencher o resultado e liberar fila/nós.
 *      5. Fila vazia sem achar a saída = não há solução.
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

#ifndef ASTAR_H
#define ASTAR_H

#include <stdlib.h> //malloc e free

#include "cenarios.h"
#include "estado.h"
#include "fila_prioridade.h"
#include "heuristica.h"
#include "metricas.h"
#include "visitados.h"
#include "vizinhos.h"

///ESTRUTURAS

//PASSO DO CAMINHO: uma posição do caminho final + o movimento que levou até ela.
typedef struct {
	Estado estado; //célula desta posição do caminho
	Acao acao;     //movimento feito para chegar aqui (ACAO_NENHUMA na entrada)
} PassoCaminho;

//RESULTADO DA BUSCA: tudo o que o main.c precisa receber do A*.
//Quem chama astar_executar() é dono do resultado e precisa chamar
//astar_liberar_resultado() no fim (é ele que dá free no caminho).
typedef struct {
	int achou;             //1 = achou a saída, 0 = não achou (fila esvaziou)
	int faltou_memoria;    //1 = a busca parou no meio porque um malloc falhou
	PassoCaminho *caminho; //vetor (malloc) da entrada até a saída; NULL se não achou
	int tamanho_caminho;   //quantas posições o caminho tem (= profundidade + 1)
	int nos_criados;       //quantos nós foram alocados na busca (memória usada)
	Metricas metricas;     //as 4 métricas: tempo, nós expandidos, profundidade, custo
} ResultadoBusca;

///IMPLEMENTAÇÃO----------------------------

//FUNÇÕES INTERNAS (usadas só dentro deste arquivo)--------------------

//Copia o caminho do nó da saída até a entrada para um vetor, já na ordem certa
//(entrada primeiro). Precisa ser feito ANTES de registro_liberar, porque depois
//disso os nós (e os ponteiros "pai") deixam de existir.
//Devolve 1 se deu certo, 0 se faltou memória.
static inline int astar_reconstruir_caminho(const No *no_saida, ResultadoBusca *resultado) {
	//PASSO 1: o caminho tem profundidade + 1 posições (a entrada conta como uma).
	int tamanho = no_saida->profundidade + 1;

	//PASSO 2: pedir memória para o vetor.
	PassoCaminho *caminho = (PassoCaminho *)malloc(tamanho * sizeof(PassoCaminho));
	if (caminho == NULL)
		return 0;

	//PASSO 3: seguir os pais da saída até a entrada, preenchendo o vetor de trás
	//para frente. Assim não precisa inverter a ordem depois.
	const No *no_atual = no_saida;
	for (int posicao = tamanho - 1; posicao >= 0; posicao--) {
		caminho[posicao].estado = no_atual->estado;
		caminho[posicao].acao = no_atual->acao;
		no_atual = no_atual->pai;
	}

	resultado->caminho = caminho;
	resultado->tamanho_caminho = tamanho;
	return 1;
}

//FUNÇÕES PÚBLICAS (as que o main.c usa)-----------------------------

//Roda o A* no cenário e preenche o resultado. Devolve 1 se achou a saída, 0 se não.
//
//Como o A* trata uma célula alcançada de novo (pergunta da arguição):
//  - melhor_g[l][c] guarda o menor g já visto para cada célula. Um vizinho só
//    entra na fila se chegou por um caminho MAIS BARATO que o melhor conhecido;
//    caminhos piores são descartados antes de criar o nó.
//  - A fila não tem "atualizar prioridade". Quando aparece um caminho melhor, um
//    nó novo é inserido e o antigo fica lá dentro. Quando o antigo sair da fila,
//    a célula já estará fechada e ele é só descartado.
//  - Uma célula fechada nunca é reaberta: como a heurística é consistente
//    (heuristica.h), quando uma célula sai da fila pela 1ª vez o g dela já é o
//    menor possível.
static inline int astar_executar(const Cenario *cenario, ResultadoBusca *resultado) {
	if (resultado == NULL)
		return 0;

	//Resultado começa "vazio" (não achou, sem caminho).
	resultado->achou = 0;
	resultado->faltou_memoria = 0;
	resultado->caminho = NULL;
	resultado->tamanho_caminho = 0;
	resultado->nos_criados = 0;
	metricas_iniciar(&resultado->metricas);

	//O cenário diz em qual labirinto ele acontece: troca antes de validar.
	if (cenario == NULL || !labirinto_usar(cenario->labirinto) || !cenario_valido(cenario)) {
		metricas_parar(&resultado->metricas);
		return 0;
	}

	Estado entrada = estado_criar(cenario->entrada_l, cenario->entrada_c);
	Estado saida = estado_criar(cenario->saida_l, cenario->saida_c);

	//PASSO 1: iniciar as estruturas da busca (todas locais, nada global).
	RegistroNos registro; //dono de todos os nós criados
	FilaPrioridade fila;  //fronteira: sempre devolve o menor f
	Visitados fechados;   //células já expandidas
	int melhor_g[LINHAS][COLUNAS];

	registro_iniciar(&registro);
	visitados_iniciar(&fechados);
	for (int l = 0; l < LINHAS; l++)
		for (int c = 0; c < COLUNAS; c++)
			melhor_g[l][c] = -1; //-1 = célula ainda não alcançada

	if (!fila_iniciar(&fila)) {
		resultado->faltou_memoria = 1;
		metricas_parar(&resultado->metricas);
		return 0;
	}

	//"m" da heurística: calculado uma vez só, como pede heuristica.h.
	int custo_minimo = heuristica_custo_minimo();

	//PASSO 2: nó da entrada (g = 0, h = h(entrada)) vai para a fila.
	No *no_entrada = no_criar(&registro, entrada, NULL, ACAO_NENHUMA, 0,
	                          heuristica_calcular(&entrada, &saida, custo_minimo));
	if (no_entrada == NULL || !fila_inserir(&fila, no_entrada))
		resultado->faltou_memoria = 1;
	else
		melhor_g[entrada.linha][entrada.coluna] = 0;

	//PASSO 3: enquanto houver nós na fronteira (e memória).
	while (!resultado->faltou_memoria && !fila_vazia(&fila)) {
		//(a) tira o nó de menor f.
		No *atual = fila_remover_menor(&fila);

		//(b) cópia antiga de uma célula já fechada: descarta.
		if (visitados_ja_visitou(&fechados, &atual->estado))
			continue;

		//(c) chegou na saída: guarda a solução e para.
		if (no_eh_objetivo(atual, &saida)) {
			if (astar_reconstruir_caminho(atual, resultado)) {
				resultado->achou = 1;
				metricas_registrar_solucao(&resultado->metricas, atual->profundidade,
				                           atual->custo_g);
			} else {
				resultado->faltou_memoria = 1;
			}
			break;
		}

		//(d) fecha a célula e conta como expandida.
		visitados_marcar(&fechados, &atual->estado);
		metricas_contar_expandido(&resultado->metricas);

		//(e) gera os vizinhos válidos e coloca na fila os que valem a pena.
		Vizinho vizinhos[MAX_VIZINHOS];
		int quantidade = gerar_vizinhos(&atual->estado, vizinhos);

		for (int i = 0; i < quantidade; i++) {
			Estado destino = estado_criar(vizinhos[i].linha, vizinhos[i].coluna);

			//Célula já fechada: já tem o menor custo, não precisa voltar.
			if (visitados_ja_visitou(&fechados, &destino))
				continue;

			//g do vizinho = g do atual + custo do terreno de destino.
			int novo_g = atual->custo_g + vizinhos[i].custo;

			//Já existe um caminho igual ou mais barato até essa célula: descarta.
			int g_conhecido = melhor_g[destino.linha][destino.coluna];
			if (g_conhecido != -1 && novo_g >= g_conhecido)
				continue;

			//Caminho mais barato: cria o nó e coloca na fila.
			int h = heuristica_calcular(&destino, &saida, custo_minimo);
			No *filho = no_criar(&registro, destino, atual, vizinhos[i].acao, novo_g, h);
			if (filho == NULL || !fila_inserir(&fila, filho)) {
				resultado->faltou_memoria = 1;
				break;
			}
			melhor_g[destino.linha][destino.coluna] = novo_g;
		}
	}

	//PASSO 4: para o cronômetro e libera a fila e os nós. O caminho já foi copiado
	//para resultado->caminho, então pode liberar tudo.
	//PASSO 5: se saiu do laço sem achar (fila vazia), achou continua 0 = sem solução.
	metricas_parar(&resultado->metricas);
	resultado->nos_criados = registro.quantidade_nos;
	fila_liberar(&fila);
	registro_liberar(&registro);

	return resultado->achou;
}

//Libera o caminho do resultado. Chamar sempre depois de usar o resultado
//(chamar duas vezes é seguro).
static inline void astar_liberar_resultado(ResultadoBusca *resultado) {
	if (resultado == NULL)
		return;

	free(resultado->caminho); //free(NULL) é permitido
	resultado->caminho = NULL;
	resultado->tamanho_caminho = 0;
}

//Imprime o caminho em duas formas: as posições e os movimentos.
//Ex.: (1,0) -> (1,1) -> (2,1)
//     DIREITA, BAIXO
static inline void astar_imprimir_caminho(const ResultadoBusca *resultado) {
	if (resultado == NULL || !resultado->achou) {
		printf("Nenhum caminho encontrado.\n");
		return;
	}

	printf("Caminho (%d movimentos):\n  ", resultado->tamanho_caminho - 1);
	for (int i = 0; i < resultado->tamanho_caminho; i++) {
		if (i > 0)
			printf(" -> ");
		estado_imprimir(&resultado->caminho[i].estado);
	}

	printf("\nMovimentos:\n  ");
	//Começa do 1 porque a posição 0 é a entrada (não veio de nenhum movimento).
	for (int i = 1; i < resultado->tamanho_caminho; i++) {
		if (i > 1)
			printf(", ");
		printf("%s", acao_nome(resultado->caminho[i].acao));
	}
	printf("\n");
}

//Imprime o labirinto do cenário com o caminho marcado com '*'.
static inline void astar_imprimir_labirinto_caminho(const Cenario *cenario,
                                                    const ResultadoBusca *resultado) {
	if (cenario == NULL)
		return;

	//PASSO 1: matriz com 1 nas células que fazem parte do caminho.
	int no_caminho[LINHAS][COLUNAS] = {{0}};
	if (resultado != NULL && resultado->achou) {
		for (int i = 0; i < resultado->tamanho_caminho; i++)
			no_caminho[resultado->caminho[i].estado.linha][resultado->caminho[i].estado.coluna] = 1;
	}

	//PASSO 2: a impressão do labirinto.h faz o resto (E e S do cenário).
	imprimir_labirinto_cenario(cenario->entrada_l, cenario->entrada_c, cenario->saida_l,
	                           cenario->saida_c, no_caminho);
}

#endif /* ASTAR_H */
