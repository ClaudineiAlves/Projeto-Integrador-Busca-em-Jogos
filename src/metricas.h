/*
 * ============================================================================
 *  metricas.h — Biblioteca (arquivo único): métricas de cada execução
 * ============================================================================
 *
 *      Mede e imprime as 4 métricas:
 *        1. tempo total de execução, em milissegundos;
 *        2. total de nós expandidos/visitados;
 *        3. profundidade da solução (número de movimentos);
 *        4. custo total do caminho (soma dos terrenos: 1, 3, 5).
 *
 *  Funções
 *      metricas_agora_ms()           instante atual em ms (QueryPerformanceCounter no Windows)
 *      metricas_iniciar()            zera as métricas e liga o cronômetro
 *      metricas_contar_expandido()   soma 1 nos nós expandidos
 *      metricas_registrar_solucao()  guarda a profundidade e o custo quando acha a saída
 *      metricas_parar()              desliga o cronômetro e guarda o tempo total
 *      metricas_imprimir()           imprime as 4 métricas numa linha
 * ============================================================================
 */

#ifndef METRICAS_H
#define METRICAS_H

#include <stdio.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h> //QueryPerformanceCounter: no Windows o clock() só mede de 1 em 1 ms
#endif

// guarda as 4 métricas de UMA execução do A*.
typedef struct {
	double tempo_ms;    // 1. tempo total da busca, em milissegundos
	int nos_expandidos; // 2. nós retirados da fila e abertos (geraram vizinhos)
	int profundidade;   // 3. movimentos da entrada até a saída (só se achou)
	int custo_total;    // 4. custo do caminho encontrado (só se achou)
	int achou;          // 1 = achou a saída, 0 = não achou
	double inicio_ms;   // USO INTERNO: instante em que o cronômetro começou
} Metricas;

// devolve o instante atual em milissegundos (uso interno do cronômetro).
static inline double metricas_agora_ms(void) {
#ifdef _WIN32
	LARGE_INTEGER frequencia, contador;
	QueryPerformanceFrequency(&frequencia);
	QueryPerformanceCounter(&contador);
	return (double)contador.QuadPart * 1000.0 / (double)frequencia.QuadPart;
#else
	return (double)clock() * 1000.0 / (double)CLOCKS_PER_SEC;
#endif
}

// zera tudo e liga o cronômetro. Chamar no COMEÇO da busca.
static inline void metricas_iniciar(Metricas *m) {
	m->tempo_ms = 0.0;
	m->nos_expandidos = 0;
	m->profundidade = 0;
	m->custo_total = 0;
	m->achou = 0;
	m->inicio_ms = metricas_agora_ms();
}

// conta um nó expandido (retirado da fila e aberto para gerar vizinhos).
static inline void metricas_contar_expandido(Metricas *m) { m->nos_expandidos++; }

// anota que a saída foi encontrada, com a profundidade e o custo do nó da saída.
// se a busca terminar sem achar, NÃO chamar: achou continua 0.
static inline void metricas_registrar_solucao(Metricas *m, int profundidade, int custo_total) {
	m->achou = 1;
	m->profundidade = profundidade;
	m->custo_total = custo_total;
}

// desliga o cronômetro e guarda o tempo total. Chamar no FIM da busca,
// tanto se achou quanto se não achou.
static inline void metricas_parar(Metricas *m) { m->tempo_ms = metricas_agora_ms() - m->inicio_ms; }

// imprime as métricas numa linha, no mesmo formato em todos os cenários
//(para copiar direto para a tabela do relatório).
// nome_cenario: texto que identifica o cenário, ex.: "Labirinto 7x7".
static inline void metricas_imprimir(const Metricas *m, const char *nome_cenario) {
	if (m->achou) {
		printf("[%s] Tempo: %.4f ms | Nos expandidos: %d | Profundidade: %d | Custo total: %d\n",
		       nome_cenario, m->tempo_ms, m->nos_expandidos, m->profundidade, m->custo_total);
	} else {
		printf("[%s] Tempo: %.4f ms | Nos expandidos: %d | Profundidade: - | Custo total: - "
		       "(sem solucao)\n",
		       nome_cenario, m->tempo_ms, m->nos_expandidos);
	}
}

#endif /* METRICAS_H */
