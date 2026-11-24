/*
 * ============================================================================
 *  estado.h — Biblioteca (arquivo único): estado do problema e nó de busca
 * ============================================================================
 *
 *  Responsabilidade
 *      Definir COMO o problema é representado: o estado (onde o agente está)
 *      e o nó de busca (o estado + as informações que o A* precisa).
 *      Critério avaliado no laboratório: "criação das principais estruturas".
 *
 *  Inclui
 *      <stdlib.h> → malloc / free
 *
 *  Quem inclui este arquivo
 *      fila_prioridade.h → guarda e ordena nós
 *      vizinhos.h        → recebe um estado e gera os estados vizinhos
 *      astar.h           → cria, expande e libera nós; reconstrói o caminho
 *
 *  ---------------------------------------------------------------------------
 *  O que definir aqui (TODO do time)
 *  ---------------------------------------------------------------------------
 *
 *  1. Estado
 *      No Grid Pathfinder o estado é a célula onde o agente está:
 *      (linha, coluna). É isso que o relatório chama de "espaço de estados".
 *
 *  2. Nó de busca — campos que o A* vai precisar:
 *      - o estado (linha, coluna);
 *      - g: custo acumulado desde a entrada (soma dos terrenos pisados);
 *      - h: estimativa até a saída (vem de heuristica.h);
 *      - f = g + h: a prioridade na fila;
 *      - profundidade: número de movimentos desde a entrada (métrica);
 *      - ponteiro para o nó pai: permite reconstruir o caminho no final.
 *
 *  3. Funções (static inline, implementadas aqui mesmo)
 *      - criar um nó (malloc; verificar se o malloc falhou);
 *      - comparar dois estados (mesma linha e mesma coluna?);
 *      - testar se o estado é a saída (objetivo);
 *      - liberar os nós.
 *
 *  Gerência de memória
 *      Os nós fechados continuam sendo apontados como "pai" dos filhos, então
 *      não dá para liberar um nó assim que ele sai da fila. Uma estratégia
 *      comum: guardar todo nó criado numa lista e liberar tudo no fim da busca.
 *      Decidir e documentar no relatório.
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

/*
 * ============================================================================
 *  estado.h — Estado do problema e nó de busca
 * ============================================================================
 *
 *  PARA QUE SERVE ESTE ARQUIVO
 *      Define COMO o programa representa o problema:
 *        - Estado: ONDE o agente está (linha e coluna no labirinto).
 *        - No:     o estado + as informações que o A* precisa para decidir
 *                  qual caminho seguir (custos, quem é o pai, etc.).
 *
 *  QUEM USA ESTE ARQUIVO
 *      fila_prioridade.h → guarda e ordena nós
 *      vizinhos.h        → trabalha com estados vizinhos
 *      astar.h           → cria nós, expande e reconstrói o caminho
 *
 *  GLOSSÁRIO (nomes do código  ↔  nomes do relatório)
 *      custo_g      = g(n)  custo REAL já gasto desde a entrada
 *      estimativa_h = h(n)  estimativa do que FALTA até a saída
 *      prioridade_f = f(n)  g + h  (quanto menor, mais cedo o nó é expandido)
 *
 *  FUNÇÕES DESTE ARQUIVO
 *      estado_criar, estado_copiar, estado_igual, estado_imprimir
 *      acao_nome
 *      registro_iniciar, no_criar, registro_liberar
 *      no_eh_objetivo, no_imprimir
 *
 *  OBSERVAÇÃO SOBRE "static inline"
 *      Todas as funções são "static inline" (padrão do projeto): ficam
 *      dentro do main.c na hora de compilar, sem precisar de outro .c.
 * ============================================================================
 */

#ifndef ESTADO_H
#define ESTADO_H

#include <stdio.h>
#include <stdlib.h> //malloc e free


///ESTRUTURAS

//ESTADO — a "foto" da situação do agente.
// Esta parte serve para saber em qual célula ele está, como por exemplo: linha = 1, coluna = 0, ficaria célula (1,0)
// Exemplo: linha = 1, coluna = 0  →  célula (1,0).
typedef struct {
	int linha;  //de cima para baixo, começando em 0
	int coluna; //da esquerda para a direita, começando em
} Estado;


//ACAO — o movimento que levou de um nó ao nó seguinte.
//Só são permitidos 4 movimentos (cima, baixo, direita, esquerda)
//ACAO_NENHUMA é usada só no primeiro nó, pois nao vem de nenhum lugar
typedef enum {
	ACAO_NENHUMA = 0,
	ACAO_CIMA,
	ACAO_BAIXO,
	ACAO_ESQUERDA,
	ACAO_DIREITA
} Acao;


//NO é um "ponto de decisão" da busca. É o estado mais tudo o que o A* precisa saber sobre ele.
typedef struct No {
	Estado estado;      //onde o agente está neste nó
	struct No *pai;     //nó de onde viemos (NULL no nó da entrada), seguindo os pais de trás para frente, reconstruímos o caminho completo
	Acao acao;          //movimento feito para sair do pai e chegar aqui
	int custo_g;        //g: soma dos custos dos terrenos pisados até aqui
	int estimativa_h;   //h: estimativa do custo que falta até a saída
	int prioridade_f;   //f = g + h: define a ordem na fila de prioridade
	int profundidade;   //quantos movimentos foram feitos desde a entrada
	struct No *proximo_da_lista; //USO INTERNO: liga todos os nós criados numa lista, para liberar a memória no fim
} No;

//REGISTRO DE NÓS é uma lista de tudo que foi alocado.
//Por que isso existe? Quando o A* termina de expandir um nó, os filhos dele
//ainda apontam para ele (campo "pai" da estrutura anterior). Se déssemos "free" logo, os filhos
//ficariam apontando para memória inválida. Então guardamos todos os nós numa lista e liberamos tudo de uma vez só no fim da busca.
//Desenho da lista (o último nó criado fica na frente):
//exemplo: primeiro_no → [nó C] → [nó B] → [nó A] → NULL

typedef struct {
	No *primeiro_no;   //início da lista de nós alocados
	int quantidade_nos; //quantos nós já foram criados (útil como métrica)
} RegistroNos;


///IMPLEMENTAÇÃO----------------------------
//ESTADO------------------------------------

//Cria um estado a partir de linha e coluna.
static inline Estado estado_criar(int linha, int coluna) {
	Estado novo_estado;
	novo_estado.linha = linha;
	novo_estado.coluna = coluna;
	return novo_estado;
}

//Copia o conteúdo de "origem" para "destino".
static inline void estado_copiar(Estado *destino, const Estado *origem) {
	//Proteção: se algum ponteiro for NULL, não faz nada (evita travar).
	if (destino == NULL || origem == NULL)
		return;

	destino->linha = origem->linha;
	destino->coluna = origem->coluna;
}

//Compara dois estados. Devolve 1 se forem a MESMA célula, 0 se forem diferentes.
static inline int estado_igual(const Estado *estado_a, const Estado *estado_b) {
	//Proteção contra ponteiro NULL.
	if (estado_a == NULL || estado_b == NULL)
		return 0;

	//São iguais só se a linha E a coluna forem iguais.
	return estado_a->linha == estado_b->linha && estado_a->coluna == estado_b->coluna;
}

//Imprime o estado no formato (linha,coluna), sem pular linha.
static inline void estado_imprimir(const Estado *estado) {
	if (estado == NULL) {
		printf("(null)");
		return;
	}
	printf("(%d,%d)", estado->linha, estado->coluna);
}


///AÇÃO


//Converte a ação em texto, para imprimir o caminho de forma legível.
static inline const char *acao_nome(Acao acao) {
	switch (acao) {
		case ACAO_CIMA:
			return "CIMA";
		case ACAO_BAIXO:
			return "BAIXO";
		case ACAO_ESQUERDA:
			return "ESQUERDA";
		case ACAO_DIREITA:
			return "DIREITA";
		default:
			return "-"; //ACAO_NENHUMA (nó da entrada)
	}
}


//REGISTRO DE NÓS (dono da memória)

//Deixa o registro vazio. Chamar UMA vez antes de criar nós.
static inline void registro_iniciar(RegistroNos *registro) {
	if (registro == NULL)
		return;

	registro->primeiro_no = NULL; //lista vazia
	registro->quantidade_nos = 0;
}

//Libera (free) TODOS os nós criados. Chamar no fim da busca, DEPOIS de
//copiar o caminho para um vetor de Estado (os nós deixam de existir aqui).
static inline void registro_liberar(RegistroNos *registro) {
	if (registro == NULL)
		return;

	//Começa pelo primeiro nó da lista e anda até o fim.
	No *no_atual = registro->primeiro_no;

	while (no_atual != NULL) {
		//PASSO 1: guardar quem é o próximo ANTES de liberar o atual.
        //Depois do free, o conteúdo do nó não pode mais ser lido.
		No *proximo_no = no_atual->proximo_da_lista;

		//PASSO 2: liberar o nó atual.
		free(no_atual);

		//PASSO 3: avançar para o próximo.
		no_atual = proximo_no;
	}

	//Deixa o registro vazio de novo (chamar duas vezes é seguro).
	registro->primeiro_no = NULL;
	registro->quantidade_nos = 0;
}


///NÓ
//Cria um nó novo e já o coloca no registro.
//registro - onde o nó será anotado (para ser liberado depois)
//estado - a célula deste nó
//pai - nó anterior (NULL se for o nó da entrada)
//acao - movimento que levou do pai até aqui
//custo_g - custo acumulado até esta célula
//estimativa_h - estimativa do custo restante (vem de heuristica.h)
//Devolve o ponteiro para o nó criado, ou NULL se faltar memória.

static inline No *no_criar(RegistroNos *registro, Estado estado, No *pai, Acao acao, int custo_g,
                           int estimativa_h) {
	if (registro == NULL)
		return NULL;

	//PASSO 1: pedir memória para um nó.
	No *novo_no = (No *)malloc(sizeof(No));
	if (novo_no == NULL)
		return NULL; //sem memória: quem chamou decide o que fazer

	//PASSO 2: preencher os campos recebidos.
	novo_no->estado = estado;
	novo_no->pai = pai;
	novo_no->acao = acao;
	novo_no->custo_g = custo_g;
	novo_no->estimativa_h = estimativa_h;

	//PASSO 3: calcular a prioridade f = g + h.
	novo_no->prioridade_f = custo_g + estimativa_h;

	//PASSO 4: calcular a profundidade.
	//Sem pai (entrada) = 0 movimentos. Com pai = movimentos do pai + 1.
	if (pai == NULL)
		novo_no->profundidade = 0;
	else
		novo_no->profundidade = pai->profundidade + 1;

	//PASSO 5: anotar o nó no registro, na FRENTE da lista.
    //(a) o novo nó aponta para o antigo primeiro;
    //(b) o registro passa a apontar para o novo nó.
	novo_no->proximo_da_lista = registro->primeiro_no;
	registro->primeiro_no = novo_no;
	registro->quantidade_nos++;

	return novo_no;
}

//Devolve 1 se o nó está na célula objetivo (a saída), 0 caso contrário.
static inline int no_eh_objetivo(const No *no, const Estado *objetivo) {
	if (no == NULL || objetivo == NULL)
		return 0;

	return estado_igual(&no->estado, objetivo);
}

//Imprime todos os dados do nó em uma linha (útil para depurar).
static inline void no_imprimir(const No *no) {
	if (no == NULL) {
		printf("(no nulo)\n");
		return;
	}

	printf("No ");
	estado_imprimir(&no->estado);
	printf(" acao=%s g=%d h=%d f=%d prof=%d pai=", acao_nome(no->acao), no->custo_g,
	       no->estimativa_h, no->prioridade_f, no->profundidade);

	//O pai pode não existir (nó da entrada).
	if (no->pai != NULL)
		estado_imprimir(&no->pai->estado);
	else
		printf("-");

	printf("\n");
}

#endif
