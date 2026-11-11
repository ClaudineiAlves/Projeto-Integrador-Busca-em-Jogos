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

#include "astar.h"
#include "cenarios.h"
#include "labirinto.h"
#include "metricas.h"

int main(void) {
	/* TODO(time): menu descrito no cabeçalho acima. */
	return 0;
}
