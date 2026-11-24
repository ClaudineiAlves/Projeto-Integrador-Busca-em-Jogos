# Estrutura do relatório (PDF)

<!--
  Roteiro das seções exigidas pelo enunciado da A2 (versão vigente do PI).
  Escrevam o texto no editor que preferirem e exportem em PDF para esta pasta.
  Os itens marcados com ⚠️ são os que o enunciado cobra explicitamente.
-->

## Capa ⚠️
- Nome e RA de todos os integrantes, **em ordem alfabética**.
- Disciplinas: Programação e Estrutura de Dados (prática) e Inteligência Artificial Computacional.

## 1. Introdução ⚠️
<!-- Apresentação do projeto e objetivo: resolver o jogo de forma autônoma com
     a Busca A*, em C puro, controlando memória e ponteiros. Citar a
     simplificação de 30/10 (só A*). -->

## 2. Desenvolvimento

### 2.1 Jogo escolhido e justificativa ⚠️
<!-- Por que o Grid Pathfinder (opção B) e não o 8-Puzzle ou o Sokoban. -->

### 2.2 Modelagem do problema ⚠️
<!-- Definição formal:
     - espaço de estados (o que é um estado);
     - estado inicial e teste de objetivo;
     - transições válidas (movimentos e quando são permitidos);
     - função de custo g(n) com os terrenos (chão 1, lama 3, água 5). -->

**Espaço de estados.** Um estado é a célula onde o agente está, dada por
`(linha, coluna)`:

    S = { (l, c) | 0 ≤ l < 7, 0 ≤ c < 7 e a célula (l, c) não é parede }

O labirinto 7×7 tem 49 células, 16 delas paredes, então |S| = **33 estados**.
No código, o estado é a struct `Estado` (`src/estado.h`) e o tipo de cada
célula vem da matriz `labirinto` (`src/labirinto.h`): 0 parede, 1 chão,
3 lama, 5 água.

**Estado inicial e teste de objetivo.** Todos os cenários usam o mesmo
labirinto e mudam só a entrada e a saída (`src/cenarios.h`):

- estado inicial: s₀ = (entrada_l, entrada_c) do cenário;
- teste de objetivo: o estado atual é igual à saída, s = (saida_l, saida_c)
  (`no_eh_objetivo()`).

**Transições válidas.** São 4 ações, sem diagonal:

| Ação | Destino a partir de (l, c) |
|---|---|
| CIMA | (l − 1, c) |
| BAIXO | (l + 1, c) |
| ESQUERDA | (l, c − 1) |
| DIREITA | (l, c + 1) |

Uma ação só é permitida se o destino estiver dentro da matriz e não for
parede, isto é, se `custo(destino) ≠ −1`. Por isso cada estado tem no máximo 4
sucessores. `gerar_vizinhos()` (`src/vizinhos.h`) testa as ações sempre nesta
ordem (cima, baixo, esquerda, direita), o que afeta o desempate entre nós
de mesmo f(n) e, com isso, o número de nós expandidos.

**Função de custo.** O custo de uma ação é o custo do terreno da célula de
**destino** (a célula em que o agente entra):

    c(s, a, s') = custo(s')  ∈ {1, 3, 5}

O custo da célula inicial não é cobrado, porque o agente já começa nela. O custo
acumulado de um nó n é a soma dos terrenos pisados desde a entrada:

    g(n₀) = 0
    g(n)  = g(pai(n)) + custo(estado(n))

e a profundidade é o número de movimentos (profundidade(pai) + 1). Exemplo, no
cenário 2, com o caminho (1,0) → (1,1) → (0,1) → (0,2) → (0,3) → (0,4):
g = 1 + 1 + 3 + 1 + 1 = **7**, com profundidade 5 (a lama em (0,2) custa 3).

Como o custo depende só do destino, ir e voltar entre duas células pode ter
custos diferentes: entrar na lama em (0,2) custa 3, e sair dela para o chão em
(0,1) custa 1. E como os passos não custam todos o mesmo, a rota com menos
passos nem sempre é a mais barata. No cenário 5, a rota mais curta tem 11
passos e custa 21, e a ótima tem 13 passos e custa 19.

O A* ordena a fronteira por f(n) = g(n) + h(n). A heurística h(n) e a prova
de admissibilidade estão na seção 2.3.

### 2.3 Heurística h(n) e admissibilidade ⚠️
<!-- A fórmula e a PROVA de que nunca superestima o custo real.
     Um exemplo calculado à mão ajuda. -->

### 2.4 Estruturas de dados e organização do código
<!-- Fila de prioridade (implementação e desempate), controle de visitados,
     representação do nó, gerência de memória. Diagrama dos arquivos .c/.h. -->

### 2.5 Tabela de resultados ⚠️
<!-- Copiar de testes/resultados.md: ≥ 5 cenários, fácil → difícil, com
     tempo (ms), nós expandidos, profundidade e custo total. -->

### 2.6 Discussão crítica ⚠️
<!-- Baseada nas 4 métricas:
     - completude: o A* sempre achou solução quando existia?
     - otimização: o caminho é o de menor custo? (ligar com a admissibilidade)
     - consumo de recursos: como tempo e nós expandidos crescem do fácil ao
       difícil; memória usada pela fila e pelos visitados. -->

## 3. Conclusão
<!-- O que o time aprendeu; dificuldades e como foram resolvidas. -->

## Referências
<!-- Sites com data de acesso, livros, material da disciplina. -->
