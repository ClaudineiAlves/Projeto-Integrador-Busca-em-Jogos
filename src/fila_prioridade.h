/*
 * ============================================================================
 *  fila_prioridade.h — Biblioteca (arquivo único): fronteira do A*
 * ============================================================================
 *
 *  Responsabilidade
 *      Guardar os nós que ainda vão ser expandidos e sempre devolver o de
 *      MENOR f(n) = g(n) + h(n). Obrigatória pelo enunciado: "A* orientada
 *      obrigatoriamente por uma Fila de Prioridade".
 *
 *  Inclui
 *      estado.h   → o tipo do nó (guardado na fila) e seus campos f e h
 *      <stdlib.h> → malloc / realloc / free
 *
 *  Quem inclui este arquivo
 *      astar.h → inserir nós gerados e remover o próximo a expandir
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  Operações (static inline, implementadas aqui mesmo)
 *      - criar a fila;
 *      - inserir um nó;
 *      - remover e devolver o nó de menor f;
 *      - testar se está vazia;
 *      - liberar a fila.
 *
 *  Decisões para documentar no relatório
 *      - Implementação: lista encadeada ordenada, vetor ordenado ou heap
 *        binário (custo de inserir/remover de cada uma).
 *      - Desempate quando dois nós têm o mesmo f (ex.: menor h primeiro, ou
 *        ordem de chegada). Muda o número de nós expandidos.
 *      - Tamanho: fixo (vetor) ou dinâmico (realloc / lista).
 *
 *  Teste isolado sugerido (antes de ligar no A*)
 *      Inserir nós com f conhecidos fora de ordem (ex.: 7, 2, 9, 2, 5) e
 *      conferir que saem em ordem crescente, respeitando o desempate.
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

#ifndef FILA_PRIORIDADE_H
#define FILA_PRIORIDADE_H

#include <stdio.h>  //printf (usado só pelo teste isolado)
#include <stdlib.h> //malloc, realloc e free

#include "estado.h"

///ESTRUTURAS

//Quantas posições a fila tem logo que é criada.
#define FILA_CAPACIDADE_INICIAL 16

//ITEM DA FILA: um nó + o número de chegada dele.
//O número de chegada (1º nó inserido = 0, 2º = 1, ...) é usado só no
//desempate final, para o resultado ser sempre o mesmo.
typedef struct {
	No *no;             //ponteiro para o nó (o nó em si é do registro, não da fila)
	long ordem_chegada; //em que ordem este nó entrou na fila
} ItemFila;

typedef struct {
	ItemFila *itens;    //vetor (alocado com malloc/realloc) onde fica o heap
	int quantidade;     //quantos itens estão na fila agora
	int capacidade;     //quantos itens cabem no vetor antes de precisar aumentar
	long proxima_ordem; //número de chegada que o próximo nó inserido vai receber
} FilaPrioridade;

///IMPLEMENTAÇÃO----------------------------

//FUNÇÕES INTERNAS (usadas só dentro deste arquivo)--------------------

//Decide quem "vem antes" na fila: é aqui que o critério de desempate vive.
//Devolve 1 se o item a deve sair ANTES do item b, e 0 caso contrário.
static inline int fila_item_vem_antes(const ItemFila *item_a, const ItemFila *item_b) {
	//1º critério: menor f(n) = g + h vem antes (regra do A*).
	if (item_a->no->prioridade_f != item_b->no->prioridade_f)
		return item_a->no->prioridade_f < item_b->no->prioridade_f;

	//2º critério (empate em f): menor h vem antes (está mais perto da saída).
	if (item_a->no->estimativa_h != item_b->no->estimativa_h)
		return item_a->no->estimativa_h < item_b->no->estimativa_h;

	//3º critério (empate em f e h): quem chegou primeiro vem antes.
	return item_a->ordem_chegada < item_b->ordem_chegada;
}

//Troca dois itens de lugar no vetor.
static inline void fila_trocar(ItemFila *item_a, ItemFila *item_b) {
	ItemFila guardado = *item_a; //PASSO 1: guarda o primeiro
	*item_a = *item_b;           //PASSO 2: o segundo vai para o lugar do primeiro
	*item_b = guardado;          //PASSO 3: o primeiro guardado vai para o lugar do segundo
}

//SOBE o item da "posicao" enquanto ele vier antes do pai.
//Usada após inserir: o novo item entra no fim do vetor e "sobe" até o lugar certo.
static inline void fila_subir(FilaPrioridade *fila, int posicao) {
	//Repete até chegar na raiz (posição 0), que não tem pai.
	while (posicao > 0) {
		int posicao_pai = (posicao - 1) / 2; //fórmula do pai no heap

		//Se o item NÃO vem antes do pai, já está no lugar certo: para.
		if (!fila_item_vem_antes(&fila->itens[posicao], &fila->itens[posicao_pai]))
			break;

		//Senão, troca com o pai e continua subindo a partir da posição do pai.
		fila_trocar(&fila->itens[posicao], &fila->itens[posicao_pai]);
		posicao = posicao_pai;
	}
}

//DESCE o item da "posicao" enquanto algum filho vier antes dele.
//Usada após remover: o último item vai para a raiz e "desce" até o lugar certo.
static inline void fila_descer(FilaPrioridade *fila, int posicao) {
	for (;;) {
		int filho_esquerdo = 2 * posicao + 1; //fórmula dos filhos no heap
		int filho_direito = 2 * posicao + 2;
		int quem_vem_antes = posicao; //começa supondo que o próprio item é o melhor

		//Se o filho esquerdo existe e vem antes, ele passa a ser o melhor.
		if (filho_esquerdo < fila->quantidade &&
		    fila_item_vem_antes(&fila->itens[filho_esquerdo], &fila->itens[quem_vem_antes]))
			quem_vem_antes = filho_esquerdo;

		//Se o filho direito existe e vem antes do melhor até agora, ele vence.
		if (filho_direito < fila->quantidade &&
		    fila_item_vem_antes(&fila->itens[filho_direito], &fila->itens[quem_vem_antes]))
			quem_vem_antes = filho_direito;

		//Se o próprio item continua sendo o melhor, está no lugar certo: para.
		if (quem_vem_antes == posicao)
			break;

		//Senão, troca com o filho que vence e continua descendo a partir dele.
		fila_trocar(&fila->itens[posicao], &fila->itens[quem_vem_antes]);
		posicao = quem_vem_antes;
	}
}

//FUNÇÕES PÚBLICAS (as que o astar.h usa)-----------------------------

//Prepara uma fila vazia. Chamar UMA vez antes de usar.
//Exemplo: FilaPrioridade fila;  fila_iniciar(&fila);
//Devolve 1 se deu certo, 0 se faltou memória.
static inline int fila_iniciar(FilaPrioridade *fila) {
	if (fila == NULL)
		return 0;

	//PASSO 1: pedir memória para o vetor inicial.
	fila->itens = (ItemFila *)malloc(FILA_CAPACIDADE_INICIAL * sizeof(ItemFila));

	//PASSO 2: se faltou memória, deixa a fila inutilizável e avisa.
	if (fila->itens == NULL) {
		fila->capacidade = 0;
		fila->quantidade = 0;
		fila->proxima_ordem = 0;
		return 0;
	}

	//PASSO 3: fila vazia, com espaço para FILA_CAPACIDADE_INICIAL itens.
	fila->capacidade = FILA_CAPACIDADE_INICIAL;
	fila->quantidade = 0;
	fila->proxima_ordem = 0;
	return 1;
}

//Devolve 1 se a fila não tem nenhum nó, 0 se tem pelo menos um.
//Se a fila for NULL, também conta como vazia.
static inline int fila_vazia(const FilaPrioridade *fila) {
	return fila == NULL || fila->quantidade == 0;
}

//Devolve quantos nós estão na fila agora.
static inline int fila_tamanho(const FilaPrioridade *fila) {
	if (fila == NULL)
		return 0;
	return fila->quantidade;
}

//Coloca um nó na fila, no lugar certo pela ordem de prioridade.
//Devolve 1 se deu certo, 0 se faltou memória (ou parâmetro inválido).
static inline int fila_inserir(FilaPrioridade *fila, No *no) {
	if (fila == NULL || no == NULL || fila->itens == NULL)
		return 0;

	//PASSO 1: se o vetor está cheio, dobra a capacidade.
	if (fila->quantidade == fila->capacidade) {
		int nova_capacidade = fila->capacidade * 2;

		//Usa uma variável temporária: se o realloc falhar, o vetor antigo
		//continua válido (se atribuíssemos direto, perderíamos o ponteiro).
		ItemFila *novo_vetor = (ItemFila *)realloc(fila->itens, nova_capacidade * sizeof(ItemFila));
		if (novo_vetor == NULL)
			return 0; //sem memória: a fila continua como estava

		fila->itens = novo_vetor;
		fila->capacidade = nova_capacidade;
	}

	//PASSO 2: coloca o novo item na primeira posição livre (o fim do heap).
	int posicao_nova = fila->quantidade;
	fila->itens[posicao_nova].no = no;
	fila->itens[posicao_nova].ordem_chegada = fila->proxima_ordem;
	fila->proxima_ordem++; //o próximo a chegar terá número maior
	fila->quantidade++;

	//PASSO 3: faz o item subir até o lugar certo do heap.
	fila_subir(fila, posicao_nova);
	return 1;
}

//Tira da fila e devolve o nó de MENOR f (com o desempate documentado acima).
//Devolve NULL se a fila está vazia. O nó continua existindo (é do registro).
static inline No *fila_remover_menor(FilaPrioridade *fila) {
	//PASSO 1: se não há nada, não há o que remover.
	if (fila_vazia(fila))
		return NULL;

	//PASSO 2: o melhor nó está sempre na posição 0 (raiz do heap). Guarda ele.
	No *melhor_no = fila->itens[0].no;

	//PASSO 3: leva o último item do vetor para a raiz, ocupando o lugar do removido.
	fila->quantidade--;
	fila->itens[0] = fila->itens[fila->quantidade];

	//PASSO 4: se ainda sobrou algum item, faz o da raiz descer até o lugar certo.
	if (fila->quantidade > 0)
		fila_descer(fila, 0);

	return melhor_no;
}

//Libera a memória do vetor interno da fila.
//ATENÇÃO: NÃO libera os nós! Eles pertencem ao registro (registro_liberar).
static inline void fila_liberar(FilaPrioridade *fila) {
	if (fila == NULL)
		return;

	free(fila->itens); //free(NULL) é permitido, então chamar duas vezes é seguro
	fila->itens = NULL;
	fila->quantidade = 0;
	fila->capacidade = 0;
	fila->proxima_ordem = 0;
}

///TESTE ISOLADO----------------------------
//Teste da fila com valores conhecidos, SEM depender do A*.
//Para rodar, chame fila_teste_isolado() no main (por exemplo, numa opção do
//menu ou no início do programa). Se não for chamada, não faz nada.

//Confere uma condição do teste: imprime [ok] ou [FALHOU] e conta as falhas.
static inline void fila_teste_conferir(int *falhas, int condicao, const char *descricao) {
	if (condicao) {
		printf("  [ok]     %s\n", descricao);
	} else {
		printf("  [FALHOU] %s\n", descricao);
		(*falhas)++; //soma 1 no contador de falhas de quem chamou
	}
}

//Roda todos os testes. Devolve 1 se TODOS passaram, 0 se algum falhou.
static inline int fila_teste_isolado(void) {
	int falhas = 0;          //quantas conferências falharam
	RegistroNos registro;    //dono dos nós criados no teste
	FilaPrioridade fila;     //a fila que está sendo testada

	registro_iniciar(&registro);
	printf("=== TESTE DA FILA DE PRIORIDADE ===\n");

	//TESTE 1: fila recém-criada --------------------------------------
	printf("Teste 1: fila vazia\n");
	int iniciou = fila_iniciar(&fila);
	fila_teste_conferir(&falhas, iniciou, "fila criada");
	if (!iniciou) { //sem memória nem para começar: não dá para testar mais nada
		registro_liberar(&registro);
		return 0;
	}
	fila_teste_conferir(&falhas, fila_vazia(&fila) && fila_tamanho(&fila) == 0,
	                    "comeca vazia, tamanho 0");
	fila_teste_conferir(&falhas, fila_remover_menor(&fila) == NULL,
	                    "remover de fila vazia devolve NULL");

	//TESTE 2: valores conhecidos fora de ordem -----------------------
	//Cada linha da tabela é {identificador, g, h}. O identificador fica guardado
	//em estado.linha só para sabermos qual nó saiu. Resultado: f = 7, 2, 9, 2, 5.
	//Os dois nós com f = 2 testam o desempate: o de h = 1 (id 4) deve sair antes
	//do de h = 2 (id 2).
	printf("Teste 2: valores conhecidos f = 7, 2, 9, 2, 5\n");
	int valores[5][3] = {{1, 4, 3}, {2, 0, 2}, {3, 5, 4}, {4, 1, 1}, {5, 2, 3}};
	int ordem_esperada[5] = {4, 2, 5, 1, 3}; //f: 2 (h=1), 2 (h=2), 5, 7, 9
	int inseriu_tudo = 1;
	for (int i = 0; i < 5; i++) {
		No *no = no_criar(&registro, estado_criar(valores[i][0], 0), NULL, ACAO_NENHUMA,
		                  valores[i][1], valores[i][2]);
		if (no == NULL || !fila_inserir(&fila, no))
			inseriu_tudo = 0;
	}
	fila_teste_conferir(&falhas, inseriu_tudo && fila_tamanho(&fila) == 5,
	                    "5 nos inseridos, tamanho 5");

	int ordem_certa = 1;
	printf("           saida (id:f:h) = ");
	for (int i = 0; i < 5; i++) {
		No *no = fila_remover_menor(&fila);
		if (no == NULL) {
			ordem_certa = 0;
			break;
		}
		printf("%d:%d:%d ", no->estado.linha, no->prioridade_f, no->estimativa_h);
		if (no->estado.linha != ordem_esperada[i])
			ordem_certa = 0;
	}
	printf("\n");
	fila_teste_conferir(&falhas, ordem_certa, "saiu na ordem 4, 2, 5, 1, 3 (f crescente, desempate por menor h)");
	fila_teste_conferir(&falhas, fila_vazia(&fila), "fila ficou vazia");

	//TESTE 3: empate total (mesmo f e mesmo h) -> ordem de chegada ----
	printf("Teste 3: empate total, vale a ordem de chegada\n");
	int fifo_certo = 1;
	for (int id = 10; id < 15; id++) { //todos com g = 3, h = 4, logo f = 7
		No *no = no_criar(&registro, estado_criar(id, 0), NULL, ACAO_NENHUMA, 3, 4);
		if (no == NULL || !fila_inserir(&fila, no))
			fifo_certo = 0;
	}
	for (int id = 10; id < 15; id++) {
		No *no = fila_remover_menor(&fila);
		if (no == NULL || no->estado.linha != id) //tem que sair 10, 11, 12, 13, 14
			fifo_certo = 0;
	}
	fila_teste_conferir(&falhas, fifo_certo, "saiu na ordem 10, 11, 12, 13, 14 (quem chegou antes sai antes)");

	//TESTE 4: muitos nós (a fila precisa crescer) ---------------------
	//Gera 5000 nós com g e h "aleatórios" (sempre os mesmos, para o teste ser
	//repetível) e pequenos, para haver muitos empates. Depois confere que a saída
	//é estritamente crescente pelo critério (f, h, ordem de chegada).
	printf("Teste 4: 5000 nos (a fila precisa crescer)\n");
	int total_nos = 5000;
	unsigned int semente = 12345u;
	int inseriu_muitos = 1;
	for (int i = 0; i < total_nos; i++) {
		semente = semente * 1103515245u + 12345u; //gerador simples de números
		int g = (int)((semente >> 16) % 20);
		semente = semente * 1103515245u + 12345u;
		int h = (int)((semente >> 16) % 20);

		No *no = no_criar(&registro, estado_criar(i, 0), NULL, ACAO_NENHUMA, g, h);
		if (no == NULL || !fila_inserir(&fila, no))
			inseriu_muitos = 0;
	}
	fila_teste_conferir(&falhas, inseriu_muitos && fila_tamanho(&fila) == total_nos,
	                    "5000 nos inseridos (capacidade cresceu com realloc)");

	int ordem_do_heap_certa = 1;
	int quantos_sairam = 0;
	No *anterior = NULL; //nó que saiu na rodada anterior
	while (!fila_vazia(&fila)) {
		No *atual = fila_remover_menor(&fila);
		quantos_sairam++;
		if (anterior != NULL) {
			//Aqui estado.linha (= i) cresce com a chegada, então serve como 3º critério.
			int saiu_certo;
			if (anterior->prioridade_f != atual->prioridade_f)
				saiu_certo = anterior->prioridade_f < atual->prioridade_f;
			else if (anterior->estimativa_h != atual->estimativa_h)
				saiu_certo = anterior->estimativa_h < atual->estimativa_h;
			else
				saiu_certo = anterior->estado.linha < atual->estado.linha;
			if (!saiu_certo)
				ordem_do_heap_certa = 0;
		}
		anterior = atual;
	}
	fila_teste_conferir(&falhas, quantos_sairam == total_nos, "os 5000 nos sairam (nenhum se perdeu)");
	fila_teste_conferir(&falhas, ordem_do_heap_certa, "ordem de saida estritamente crescente por (f, h, chegada)");

	//TESTE 5: inserir e remover intercalado (como o A* faz) -----------
	//Insere 3 e remove 2, várias vezes. Cada nó removido tem que ter o menor f
	//entre todos os que ficaram na fila.
	printf("Teste 5: inserir e remover intercalado\n");
	int intercalado_certo = 1;
	int proximo_id = 0;
	for (int rodada = 0; rodada < 500; rodada++) {
		for (int k = 0; k < 3; k++) {
			semente = semente * 1103515245u + 12345u;
			int g = (int)((semente >> 16) % 30);
			semente = semente * 1103515245u + 12345u;
			int h = (int)((semente >> 16) % 30);
			No *no = no_criar(&registro, estado_criar(proximo_id++, 0), NULL, ACAO_NENHUMA, g, h);
			if (no == NULL || !fila_inserir(&fila, no))
				intercalado_certo = 0;
		}
		for (int k = 0; k < 2; k++) {
			No *removido = fila_remover_menor(&fila);
			if (removido == NULL) {
				intercalado_certo = 0;
				continue;
			}
			//Confere: nenhum nó que sobrou na fila pode ter f menor que o removido.
			for (int p = 0; p < fila.quantidade; p++)
				if (fila.itens[p].no->prioridade_f < removido->prioridade_f)
					intercalado_certo = 0;
		}
	}
	fila_teste_conferir(&falhas, intercalado_certo && fila_tamanho(&fila) == 500,
	                    "todo no removido tinha o menor f (restaram 500 na fila)");

	//TESTE 6: parâmetros inválidos não podem quebrar o programa -------
	printf("Teste 6: ponteiros NULL\n");
	fila_teste_conferir(&falhas,
	                    fila_inserir(NULL, NULL) == 0 && fila_inserir(&fila, NULL) == 0 &&
	                        fila_vazia(NULL) == 1 && fila_tamanho(NULL) == 0 &&
	                        fila_remover_menor(NULL) == NULL,
	                    "funcoes com NULL devolvem valor seguro, sem travar");
	fila_liberar(NULL);

	//TESTE 7: liberar --------------------------------------------------
	printf("Teste 7: liberar\n");
	fila_liberar(&fila);
	fila_liberar(&fila); //chamar duas vezes tem que ser seguro
	fila_teste_conferir(&falhas, fila.itens == NULL && fila_vazia(&fila), "fila liberada (duas vezes, sem erro)");
	fila_teste_conferir(&falhas, fila_inserir(&fila, registro.primeiro_no) == 0,
	                    "fila liberada nao aceita novos nos");
	registro_liberar(&registro); //quem libera os nós é o registro, não a fila

	//RESULTADO ----------------------------------------------------------
	if (falhas == 0)
		printf("=== TODOS OS TESTES DA FILA PASSARAM ===\n");
	else
		printf("=== %d CONFERENCIA(S) FALHARAM ===\n", falhas);

	return falhas == 0;
}

#endif
