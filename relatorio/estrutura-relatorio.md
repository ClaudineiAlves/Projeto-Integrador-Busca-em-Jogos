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
