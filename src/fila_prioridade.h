/*
 * ============================================================================
 *  fila_prioridade.h — Biblioteca : fronteira do A*
 * ============================================================================
 *
 *      Guarda os nós que ainda vão ser expandidos e sempre devolve o de
 *      MENOR f(n) = g(n) + h(n).
 *
 *  Funções
 *      fila_item_vem_antes()  quem sai primeiro: menor f, menor h, quem chegou antes
 *      fila_trocar()          troca dois itens de lugar no vetor
 *      fila_subir()           sobe um item no heap até o lugar certo (depois de inserir)
 *      fila_descer()          desce um item no heap até o lugar certo (depois de remover)
 *      fila_iniciar()         cria a fila vazia, alocando o vetor
 *      fila_vazia()           1 se a fila não tem nenhum nó
 *      fila_tamanho()         quantos nós estão na fila
 *      fila_inserir()         coloca um nó na fila (dobra o vetor com realloc se encher)
 *      fila_remover_menor()   tira e devolve o nó de menor f
 *      fila_liberar()         libera o vetor da fila (os nós são liberados pelo registro)
 *      fila_teste_conferir()  confere uma condição do teste e imprime [ok] ou [FALHOU]
 *      fila_teste_isolado()   roda os testes da fila; 1 se todos passaram
 * ============================================================================
 */

#ifndef FILA_PRIORIDADE_H
#define FILA_PRIORIDADE_H

#include <stdio.h>  //printf (usado só pelo teste isolado)
#include <stdlib.h> //malloc, realloc e free

#include "estado.h"

/// ESTRUTURAS

// Quantas posições a fila tem logo que é criada.
#define FILA_CAPACIDADE_INICIAL 16

//guarda o nó e a ordem em que ele entrou, para desempatar nós com o mesmo f e h
typedef struct {
	No *no;             // ponteiro para o nó (o nó em si é do registro, não da fila)
	long ordem_chegada; // em que ordem este nó entrou na fila
} ItemFila;

typedef struct {
	ItemFila *itens;    // vetor (alocado com malloc) onde fica o heap
	int quantidade;     // quantos itens estão na fila agora
	int capacidade;     // quantos itens cabem no vetor antes de precisar aumentar
	long proxima_ordem; // número de chegada que o próximo nó inserido vai receber
} FilaPrioridade;

/// IMPLEMENTAÇÃO

// Decide quem "vem antes" na fila: é aqui que o critério de desempate vive.
// Devolve 1 se o item "a" deve sair ANTES do item "b", e 0 caso contrário.
static inline int fila_item_vem_antes(const ItemFila *item_a, const ItemFila *item_b) {
	// 1º critério: menor f(n) = g + h vem antes (regra do A*).
	if (item_a->no->prioridade_f != item_b->no->prioridade_f)
		return item_a->no->prioridade_f < item_b->no->prioridade_f;

	// 2º critério (empate em f): menor h vem antes (está mais perto da saída).
	if (item_a->no->estimativa_h != item_b->no->estimativa_h)
		return item_a->no->estimativa_h < item_b->no->estimativa_h;

	// 3º critério (empate em f e h): quem chegou primeiro vem antes.
	return item_a->ordem_chegada < item_b->ordem_chegada;
}

// Troca dois itens de lugar no vetor.
//É a operação básica que o heap usa para reorganizar a fila e manter o menor f na posição 0
//quem decide quem é maior que o outro é a função de cima
static inline void fila_trocar(ItemFila *item_a, ItemFila *item_b) {
	ItemFila guardado = *item_a; // PASSO 1: guarda o primeiro
	*item_a = *item_b;           // PASSO 2: o segundo vai para o lugar do primeiro
	*item_b = guardado;          // PASSO 3: o primeiro guardado vai para o lugar do segundo
}

// Usada após inserir: O item novo entra no fim do vetor, que pode ser o lugar errado, e esta função o faz subir até a posição certa.
static inline void fila_subir(FilaPrioridade *fila, int posicao) {
	// Repete até chegar na raiz (posição 0), que não tem pai.
	while (posicao > 0) {
		int posicao_pai = (posicao - 1) / 2; // fórmula do pai no heap

		// Se o item NÃO vem antes do pai, já está no lugar certo: para.
		if (!fila_item_vem_antes(&fila->itens[posicao], &fila->itens[posicao_pai]))
			break;

		// Senão, troca com o pai e continua subindo a partir da posição do pai.
		fila_trocar(&fila->itens[posicao], &fila->itens[posicao_pai]);
		posicao = posicao_pai;
	}
}

// Usada após remover: É a função oposta à fila_subir, lá o item novo sobe, aqui o item que foi colocado no topo desce até o lugar certo.
static inline void fila_descer(FilaPrioridade *fila, int posicao) {
	for (;;) { //repete infinitamente até o break parar ele
		int filho_esquerdo = 2 * posicao + 1; // fórmula dos filhos no heap
		int filho_direito = 2 * posicao + 2;
		int quem_vem_antes = posicao; // começa supondo que o próprio item é o melhor

		// Se o filho esquerdo existe e vem antes, ele passa a ser o melhor.
		if (filho_esquerdo < fila->quantidade &&
		    fila_item_vem_antes(&fila->itens[filho_esquerdo], &fila->itens[quem_vem_antes]))
			quem_vem_antes = filho_esquerdo;

		// Se o filho direito existe e vem antes do melhor até agora, ele vence.
		if (filho_direito < fila->quantidade &&
		    fila_item_vem_antes(&fila->itens[filho_direito], &fila->itens[quem_vem_antes]))
			quem_vem_antes = filho_direito;

		// Se o próprio item continua sendo o melhor, está no lugar certo: para.
		if (quem_vem_antes == posicao)
			break;

		// Senão, troca com o filho que vence e continua descendo a partir dele.
		fila_trocar(&fila->itens[posicao], &fila->itens[quem_vem_antes]);
		posicao = quem_vem_antes;
	}
}

// FUNÇÕES PÚBLICAS (as que o astar.h usa)

// Prepara uma fila vazia. Chamar UMA vez antes de usar.
// Devolve 1 se deu certo, 0 se faltou memória.
static inline int fila_iniciar(FilaPrioridade *fila) {
	if (fila == NULL)
		return 0;

	// PASSO 1: pedir memória para o vetor inicial.
	fila->itens = (ItemFila *)malloc(FILA_CAPACIDADE_INICIAL * sizeof(ItemFila));

	// PASSO 2: se faltou memória, deixa a fila inutilizável e avisa.
	if (fila->itens == NULL) {
		fila->capacidade = 0;
		fila->quantidade = 0;
		fila->proxima_ordem = 0;
		return 0;
	}

	// PASSO 3: fila vazia, com espaço para FILA_CAPACIDADE_INICIAL itens.
	fila->capacidade = FILA_CAPACIDADE_INICIAL;
	fila->quantidade = 0;
	fila->proxima_ordem = 0;
	return 1;
}

// Devolve 1 se a fila não tem nenhum nó, 0 se tem pelo menos um.
// Se a fila for NULL, também conta como vazia.
static inline int fila_vazia(const FilaPrioridade *fila) {
	return fila == NULL || fila->quantidade == 0;
}

// Devolve quantos nós estão na fila agora.
static inline int fila_tamanho(const FilaPrioridade *fila) {
	if (fila == NULL)
		return 0;
	return fila->quantidade;
}

// Coloca um nó na fila, no lugar certo pela ordem de prioridade.
// Devolve 1 se deu certo, 0 se faltou memória.
static inline int fila_inserir(FilaPrioridade *fila, No *no) {
	if (fila == NULL || no == NULL || fila->itens == NULL)
		return 0;

	//se o vetor está cheio, dobra a capacidade.
	if (fila->quantidade == fila->capacidade) {
		int nova_capacidade = fila->capacidade * 2;

		// Usa uma variável temporária: se o realloc falhar, o vetor antigo
		// continua válido (se atribuíssemos direto, perderíamos o ponteiro).
		ItemFila *novo_vetor = (ItemFila *)realloc(fila->itens, nova_capacidade * sizeof(ItemFila));
		if (novo_vetor == NULL)
			return 0; // sem memória: a fila continua como estava

		fila->itens = novo_vetor;
		fila->capacidade = nova_capacidade;
	}

	//coloca o novo item na primeira posição livre.
	int posicao_nova = fila->quantidade;
	fila->itens[posicao_nova].no = no;
	fila->itens[posicao_nova].ordem_chegada = fila->proxima_ordem;
	fila->proxima_ordem++; // o próximo a chegar terá número maior
	fila->quantidade++;

	//faz o item subir até o lugar certo do heap.
	fila_subir(fila, posicao_nova);
	return 1;
}

// Tira da fila e devolve o nó de MENOR f.
// Devolve NULL se a fila está vazia.
static inline No *fila_remover_menor(FilaPrioridade *fila) {
	// PASSO 1: se não há nada, não há o que remover.
	if (fila_vazia(fila))
		return NULL;

	// PASSO 2: o melhor nó está sempre na posição 0 (raiz do heap). Guarda ele.
	No *melhor_no = fila->itens[0].no;

	// PASSO 3: leva o último item do vetor para a raiz, ocupando o lugar do removido.
	fila->quantidade--;
	fila->itens[0] = fila->itens[fila->quantidade];

	// PASSO 4: se ainda sobrou algum item, faz o da raiz descer até o lugar certo.
	if (fila->quantidade > 0)
		fila_descer(fila, 0);

	return melhor_no;
}

// Libera a memória do vetor interno da fila.
// NÃO libera os nós! Eles pertencem ao registro (registro_liberar).
static inline void fila_liberar(FilaPrioridade *fila) {
	if (fila == NULL)
		return;

	free(fila->itens);
	fila->itens = NULL;
	fila->quantidade = 0;
	fila->capacidade = 0;
	fila->proxima_ordem = 0;
}

#endif
