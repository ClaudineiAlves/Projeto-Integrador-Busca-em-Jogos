/*
 * Teste isolado do estado.h (NAO faz parte da entrega).
 * Compilar e rodar a partir da raiz do projeto:
 *     gcc -std=c99 -Wall -Wextra testes/teste_estado.c -o build/teste_estado && ./build/teste_estado
 */

#include <assert.h> //permite utilizar a função assert(), que verifica se uma condição é verdadeira.
#include <stdio.h>
#include "../src/estado.h"

int main(void) {
	//Estado: criar, copiar, comparar, imprimir
	Estado a = estado_criar(1, 0), copia, outro = estado_criar(2, 3);
	estado_copiar(&copia, &a);
	assert(estado_igual(&a, &copia));
	assert(!estado_igual(&a, &outro));
	assert(!estado_igual(&a, NULL));
	estado_copiar(NULL, &a); /* nao pode quebrar */
	printf("estado: "); estado_imprimir(&a); printf("\n");

	//Cadeia de nos: raiz -> filho -> neto
	RegistroNos registro;
	registro_iniciar(&registro);
	No *raiz  = no_criar(&registro, estado_criar(1, 0), NULL,  ACAO_NENHUMA, 0, 5);
	No *filho = no_criar(&registro, estado_criar(1, 1), raiz,  ACAO_DIREITA, 1, 4);
	No *neto  = no_criar(&registro, estado_criar(2, 1), filho, ACAO_BAIXO,   4, 3);
	assert(raiz && filho && neto);
	assert(raiz->profundidade == 0 && filho->profundidade == 1 && neto->profundidade == 2);
	assert(raiz->prioridade_f == 5 && filho->prioridade_f == 5 && neto->prioridade_f == 7);
	assert(neto->pai == filho && filho->pai == raiz && raiz->pai == NULL);
	assert(registro.quantidade_nos == 3);
	assert(no_eh_objetivo(neto, &neto->estado));
	assert(!no_eh_objetivo(raiz, &neto->estado));
	no_imprimir(raiz); no_imprimir(filho); no_imprimir(neto);

	//executa até 100000 nós dentro do laço
	No *anterior = raiz;
	for (int i = 0; i < 100000; i++) {
		anterior = no_criar(&registro, estado_criar(i % 7, i % 5), anterior, ACAO_CIMA, i, 1);
		assert(anterior);
	}
	assert(registro.quantidade_nos == 100003); //para verificar se os 3(raiz, filho, neto) nós iniciais + os 100000 nós também foram contabilizados

	//Liberar tudo
	registro_liberar(&registro);
	assert(registro.quantidade_nos == 0 && registro.primeiro_no == NULL);
	registro_liberar(&registro); //liberar duas vezes, para caso não tenha liberado até o final, ter certeza e liberar novamente
	printf("Tudo ok e executado\n"); //coloquei só para ver se executa até o final
	return 0;
}
