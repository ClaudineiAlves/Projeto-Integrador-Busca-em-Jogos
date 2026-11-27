# Estrutura do relatório (PDF)

<!--
  Roteiro das seções exigidas pelo enunciado da A2 (versão vigente do PI).
  Os itens marcados com ⚠️ são os que o enunciado cobra explicitamente.
  A versão final é relatorio/relatorio.docx (capa e formatação feitas no
  editor); este arquivo acompanha o mesmo texto. Ao mudar o texto, mudar nos
  dois.
-->

## Capa ⚠️
- Nome e RA de todos os integrantes, **em ordem alfabética**.
- Disciplinas: Programação e Estrutura de Dados (prática) e Inteligência Artificial Computacional.

**PONTIFÍCIA UNIVERSIDADE CATÓLICA DE CAMPINAS**

**BACHARELADO EM CIÊNCIAS DE DADOS E INTELIGÊNCIA ARTIFICIAL**

**PROJETO INTEGRADOR**

Resolução Autônoma de Jogos com Estruturas de Dados e IA Clássica

Busca A\* no Grid Pathfinder (opção B)

Breno Martin de Toledo – RA 26011547\
Claudinei Alves Pereira Reis – RA 26019325\
Mateus de Amorim Maiali – RA 26010939

Prof. Alexandre Seidy - Inteligência Artificial Computacional\
Prof. Leonardo Rezende Costa - Programação e Estrutura de Dados Prática\
Profa. Lúcia F. A. Guimarães - Programação e Estrutura de Dados

CAMPINAS

2026

## 1. Introdução ⚠️
<!-- Apresentação do projeto e objetivo: resolver o jogo de forma autônoma com
     a Busca A*, em C puro, controlando memória e ponteiros. Citar a
     simplificação de 30/10 (só A*). -->

Este trabalho apresenta um sistema em linguagem C que resolve um jogo de forma autônoma, ou seja, depois que o usuário escolhe o cenário o programa encontra a solução sozinho. O jogo escolhido foi o Grid Pathfinder, em que um agente precisa sair da entrada de um labirinto e chegar à saída pelo caminho de menor custo. Cada tipo de terreno tem um custo diferente (chão 1, lama 3 e água 5) e as paredes não podem ser atravessadas.

O objetivo do projeto é aplicar uma estrutura de dados junto com um algoritmo clássico de Inteligência Artificial. Usamos a Busca A\*, que decide qual estado expandir a seguir por meio de uma fila de prioridade ordenada por f(n) = g(n) + h(n), em que g(n) é o custo gasto até o momento e h(n) é uma estimativa do custo que ainda falta. Toda a memória usada na busca (nós, fila e caminho) é alocada e liberada pelo próprio programa, com ponteiros.

O enunciado original também pedia a Busca em Largura (BFS) e a Busca em Profundidade (DFS), com uma comparação entre elas. Seguindo o aviso do professor no Canvas em 30/10, implementamos apenas a Busca A\*, e a tabela de resultados mostra o desempenho dela em nove cenários, sem comparação com outras buscas.

O código ficou dividido em um único arquivo `main.c`, que contém o menu, e em bibliotecas de arquivo único (`.h`), uma para cada parte do problema: labirinto, cenários, estado e nó, vizinhos, heurística, fila de prioridade, visitados, métricas e a própria busca.

## 2. Desenvolvimento

### 2.1 Jogo escolhido e justificativa ⚠️
<!-- Por que o Grid Pathfinder (opção B) e não o 8-Puzzle ou o Sokoban. -->

O enunciado oferece três jogos: o 8-Puzzle (A), o Grid Pathfinder (B) e um Sokoban simplificado (C). Escolhemos o Grid Pathfinder pelos seguintes motivos:

- O custo variável é a parte mais interessante do problema. Como existem chão, lama e água, nem sempre a rota com menos passos é a mais barata, e é nisso que o A\* se diferencia, porque ele ordena os nós pelo custo acumulado g(n) e não pelo número de passos. No cenário 5, por exemplo, a rota mais curta tem 11 passos e custa 21, enquanto o A\* escolhe uma rota de 13 passos que custa 19.
- A modelagem é simples de explicar. O estado é apenas uma célula (linha, coluna), existem 4 movimentos possíveis e o custo de cada passo é o do terreno de destino.
- A heurística pode ser provada sem muita matemática. A distância de Manhattan, ajustada pelo menor custo do mapa, nunca superestima o custo real (seção 2.3).
- O resultado pode ser visto na tela, já que o programa imprime o labirinto com o caminho encontrado marcado.
- Conseguimos controlar a dificuldade dos testes. Usando a mesma grade 7×7, montamos quatro labirintos com formatos diferentes e nove cenários, do fácil ao difícil. Cada cenário testa um ponto do A\*, como lama no caminho, uma parede que engana a heurística, uma rota curta que sai mais cara, um corredor único e longo, salas ligadas por portas e um rio sem paredes.

Por outro lado, o espaço de estados é pequeno (entre 31 e 49 estados). Por isso os tempos de execução ficaram abaixo de 1 ms e servem mais para comparar os cenários entre si do que para medir o desempenho em problemas maiores (seção 2.6).

### 2.2 Modelagem do problema ⚠️
<!-- Definição formal:
     - espaço de estados (o que é um estado);
     - estado inicial e teste de objetivo;
     - transições válidas (movimentos e quando são permitidos);
     - função de custo g(n) com os terrenos (chão 1, lama 3, água 5). -->

**Espaço de estados.** Cada estado é a célula em que o agente está, representada por `(linha, coluna)`:

    S = { (l, c) | 0 ≤ l < 7, 0 ≤ c < 7 e a célula (l, c) não é parede }

Os quatro labirintos usam a mesma grade 7×7, com 49 células. O que muda entre eles é a quantidade de paredes e, com isso, o tamanho de S:

| Labirinto | Formato | Paredes | \|S\| (estados) | Cenários |
|----|----|----|----|----|
| Três rotas | Corredores com 3 rotas e 3 becos sem saída | 16 | 33 | 1 a 6 |
| Espiral | Um corredor só, que dá a volta por fora e fecha até o meio | 18 | 31 | 7 |
| Quatro salas | 4 salas 3×3 separadas por paredes, com uma porta em cada parede | 9 | 40 | 8 |
| Rio com ponte | Sem paredes; um rio de água com ponte só na última linha | 0 | 49 | 9 |

       Três rotas       Espiral          Quatro salas     Rio com ponte
       0 1 2 3 4 5 6    0 1 2 3 4 5 6    0 1 2 3 4 5 6    0 1 2 3 4 5 6
    0  # . : . . ~ .    . . . : . . .    . . . # . . .    . . ~ ~ . . .
    1  . . # # # # .    # # # # # # .    . . : . . . .    : . ~ ~ . : .
    2  # . . ~ . # :    . . : . . # .    . ~ . # : . .    : . ~ ~ . : .
    3  # . # # . # .    . # # # . # .    # . # # # ~ #    . . ~ ~ . . .
    4  . : . . # # ~    . # . . . # .    . . . # . . .    : . ~ ~ . : .
    5  . # ~ # : # .    . # # # # # .    . : . . . . .    : . ~ ~ . : .
    6  . . ~ . . . .    . . . ~ . . .    . . . # . . .    : . . . . : .

       # parede   . chão (1)   : lama (3)   ~ água (5)

No código, o estado é a struct `Estado` (`src/estado.h`). Os labirintos ficam guardados na tabela `labirintos[]` (`src/labirinto.h`), em que 0 é parede, 1 é chão, 3 é lama e 5 é água. O ponteiro `labirinto` indica qual labirinto está em uso, e as funções `custo()` e `eh_parede()` sempre consultam esse labirinto.

**Estado inicial e teste de objetivo.** Cada cenário (`src/cenarios.h`) informa qual labirinto usa e onde ficam a entrada e a saída. Antes de começar a busca, `astar_executar()` chama `labirinto_usar()` com o labirinto do cenário. Assim:

- estado inicial: s₀ = (entrada_l, entrada_c) do cenário;
- teste de objetivo: o estado atual é igual à saída, s = (saida_l, saida_c) (`no_eh_objetivo()`).

**Transições válidas.** São 4 ações possíveis, sem movimentos na diagonal:

| Ação     | Destino a partir de (l, c) |
|----------|----------------------------|
| CIMA     | (l − 1, c)                 |
| BAIXO    | (l + 1, c)                 |
| ESQUERDA | (l, c − 1)                 |
| DIREITA  | (l, c + 1)                 |

Uma ação só é permitida se o destino estiver dentro da matriz e não for parede, ou seja, se `custo(destino) ≠ −1`. Assim, cada estado tem no máximo 4 sucessores. A função `gerar_vizinhos()` (`src/vizinhos.h`) testa as ações sempre na mesma ordem (cima, baixo, esquerda, direita). Essa ordem influencia o desempate entre nós com o mesmo f(n) e, por consequência, o número de nós expandidos.

**Função de custo.** O custo de uma ação é o custo do terreno da célula de destino, isto é, da célula em que o agente entra:

    c(s, a, s') = custo(s')  ∈ {1, 3, 5}

O custo da célula inicial não é cobrado, porque o agente já começa nela. O custo acumulado de um nó n é a soma dos terrenos pisados desde a entrada:

    g(n₀) = 0
    g(n)  = g(pai(n)) + custo(estado(n))

A profundidade é o número de movimentos, calculada como profundidade(pai) + 1. Por exemplo, no cenário 2 o caminho (1,0) → (1,1) → (0,1) → (0,2) → (0,3) → (0,4) tem g = 1 + 1 + 3 + 1 + 1 = 7 e profundidade 5, já que a lama em (0,2) custa 3.

Como o custo depende apenas do destino, ir e voltar entre duas células pode ter custos diferentes. Entrar na lama em (0,2) custa 3, mas sair dela para o chão em (0,1) custa 1. Além disso, como os passos não têm todos o mesmo custo, a rota com menos passos nem sempre é a mais barata. No cenário 5, a rota mais curta tem 11 passos e custa 21, enquanto a ótima tem 13 passos e custa 19.

O A\* ordena a fronteira por f(n) = g(n) + h(n). A heurística h(n) e a prova de que ela é admissível estão na seção 2.3.

### 2.3 Heurística h(n) e admissibilidade ⚠️
<!-- A fórmula e a PROVA de que nunca superestima o custo real.
     Um exemplo calculado à mão ajuda. -->

**Fórmula.** Seja n um nó na célula (l, c) e S a saída do cenário:

    h(n) = 0                       se n está na saída
    h(n) = (d − 1) · m + c_S       caso contrário

- d = \|l − l_S\| + \|c − c_S\| é a distância de Manhattan até a saída;
- m é o menor custo de terreno do mapa, ignorando as paredes. Nos quatro labirintos, m = 1, porque todos têm chão;
- c_S é o custo do terreno da própria saída.

A ideia é que qualquer caminho até a saída tem pelo menos d passos. O último passo entra na saída e custa exatamente c_S, e cada um dos d − 1 passos anteriores custa pelo menos m. No código, `heuristica_calcular()` (`src/heuristica.h`) implementa essa fórmula, e `heuristica_custo_minimo()` calcula m uma única vez, no início da busca.

**Prova de admissibilidade.** Uma heurística é admissível se h(n) ≤ h\*(n) para todo n, onde h\*(n) é o custo real do caminho mais barato de n até a saída.

1.  Se n é a saída, h(n) = 0 = h\*(n).
2.  Senão, considere qualquer caminho de n até S, com k passos. Cada passo muda a linha ou a coluna em 1, então a distância de Manhattan cai no máximo 1 por passo, e k ≥ d.
3.  O custo de um passo é o custo da célula de destino. O último passo entra em S e custa c_S. Os k − 1 passos anteriores entram em células transitáveis e custam, cada um, pelo menos m.
4.  Logo, o custo do caminho é ≥ (k − 1) · m + c_S ≥ (d − 1) · m + c_S = h(n).

Como isso vale para qualquer caminho, vale também para o mais barato, ou seja, h(n) ≤ h\*(n). Portanto, h é admissível.

**Prova de consistência.** Uma heurística é consistente se, para todo nó n e todo vizinho n′, h(n) ≤ c(n, n′) + h(n′), onde c(n, n′) = custo(n′) ≥ m.

- n é a saída: h(n) = 0 ≤ c(n, n′) + h(n′), pois os dois termos são ≥ 0.
- n′ é a saída: então d = 1 e h(n) = c_S = c(n, S) = c(n, S) + h(S).
- Nenhum dos dois é a saída: um passo muda d em no máximo 1, então d′ ≥ d − 1 e h(n′) = (d′ − 1) · m + c_S ≥ (d − 2) · m + c_S = h(n) − m. Logo, h(n) ≤ h(n′) + m ≤ h(n′) + c(n, n′).

Toda heurística consistente também é admissível. É a consistência que permite ao A\* fechar uma célula na primeira vez que ela sai da fila, sem precisar reabri-la depois (seção 2.4).

**Por que (d − 1) · m + c_S e não apenas d · m.** Como c_S ≥ m, a nossa fórmula sempre dá um valor maior ou igual a d · m. Ela continua admissível e fica mais próxima do custo real quando a saída é lama ou água, o que faz o A\* expandir menos nós.

**Exemplos calculados à mão** (m = 1):

| Cenário | Entrada → Saída | d   | c_S | h(entrada)            | Custo real | Erro |
|---------|-----------------|-----|-----|-----------------------|------------|------|
| 1       | (1,0) → (3,1)   | 3   | 1   | (3 − 1)·1 + 1 = **3** | 3          | 0    |
| 2       | (1,0) → (0,4)   | 5   | 1   | (5 − 1)·1 + 1 = **5** | 7          | 2    |
| 4       | (4,3) → (3,4)   | 2   | 1   | (2 − 1)·1 + 1 = **2** | 14         | 12   |
| 6       | (2,4) → (5,4)   | 3   | 3   | (3 − 1)·1 + 3 = **5** | 25         | 20   |
| 7       | (0,0) → (4,2)   | 6   | 1   | (6 − 1)·1 + 1 = **6** | 38         | 32   |
| 9       | (3,0) → (3,6)   | 6   | 1   | (6 − 1)·1 + 1 = **6** | 12         | 6    |

Em todos os casos h ficou menor ou igual ao custo real, como a prova garante. No cenário 1 o caminho é todo de chão e não há obstáculos, então a heurística acerta o valor exato. Nos cenários 4 e 6 as paredes obrigam o agente a dar uma volta grande, o que a distância de Manhattan não leva em conta. O cenário 7 (Espiral) é o pior caso, pois a saída está a 6 casas em linha reta, mas o único caminho tem 30 passos. No cenário 9 (Rio) não há paredes e o erro vem só do terreno, já que a heurística considera todo passo como chão. O efeito desse erro no número de nós expandidos é discutido na seção 2.6.

### 2.4 Estruturas de dados e organização do código
<!-- Fila de prioridade (implementação e desempate), controle de visitados,
     representação do nó, gerência de memória. Diagrama dos arquivos .c/.h. -->

**Organização dos arquivos.** O código tem um único `main.c`, com o menu, e nove bibliotecas de arquivo único (`.h`), cada uma com as structs e funções de uma parte do problema. Todas as funções são `static inline`, por isso basta abrir o `main.c` no Code::Blocks e compilar, sem precisar criar um projeto `.cbp`.

    main.c ──► cenarios ──► labirinto.h
       │                       ▲
       ├──► astar ──► estado ◄─┼── fila_prioridade
       │       ├────► vizinhos ┤
       │       ├────► visitados┘
       │       ├────► heuristica (→ estado, labirinto)
       │       └────► metricas
       └──► metricas

| Arquivo | Responsabilidade |
|----|----|
| `labirinto.h` | Os 4 labirintos 7×7, `labirinto_usar()`, `custo()`, `eh_parede()` e impressão |
| `cenarios.h` | Os 9 cenários (labirinto, entrada e saída de cada um) |
| `estado.h` | `Estado`, `Acao`, `No` e `RegistroNos` (dono da memória dos nós) |
| `vizinhos.h` | Transições válidas e custo de cada passo |
| `heuristica.h` | h(n) e o menor custo do mapa |
| `fila_prioridade.h` | Fronteira do A\* (heap binário) |
| `visitados.h` | Células já fechadas |
| `metricas.h` | Tempo, nós expandidos, profundidade e custo |
| `astar.h` | A busca, a reconstrução do caminho e o resultado |

**Estado e nó (**`estado.h`**).** O `Estado` guarda apenas `(linha, coluna)`. O `No` contém o estado e as informações que o A\* precisa sobre ele: o ponteiro para o pai, a ação que levou até ele, g, h, f = g + h e a profundidade. O f e a profundidade são calculados dentro de `no_criar()`.

**Gerência de memória.** Um nó não pode ser liberado assim que sai da fila, porque os filhos continuam apontando para ele como pai, e são esses ponteiros que permitem reconstruir o caminho no final. Por isso, todo nó criado é registrado em um `RegistroNos`, que é uma lista encadeada (campo `proximo_da_lista`), e a função `registro_liberar()` libera todos de uma vez no fim da busca. Antes disso, `astar_reconstruir_caminho()` percorre os pais a partir da saída e copia o caminho, já na ordem correta, para um vetor alocado com `malloc`. Quem recebe o resultado (o `main.c`) libera esse vetor com `astar_liberar_resultado()`. Todo `malloc` é verificado e, se faltar memória, a busca é interrompida e o resultado indica o erro.

**Fila de prioridade (**`fila_prioridade.h`**).** Implementamos um heap binário de mínimo guardado em um vetor, em que os filhos da posição i ficam em 2i + 1 e 2i + 2 e o pai fica em (i − 1) / 2. O nó de menor f fica sempre na posição 0.

| Implementação            | Inserir      | Remover o menor |
|--------------------------|--------------|-----------------|
| Lista/vetor ordenado     | O(n)         | O(1)            |
| Vetor sem ordem          | O(1)         | O(n)            |
| **Heap binário (usado)** | **O(log n)** | **O(log n)**    |

Escolhemos o heap porque o A\* insere e remove nós o tempo todo. Na inserção, o item entra no fim do vetor e “sobe” até a posição certa (`fila_subir`); na remoção, o último item vai para a raiz e “desce” (`fila_descer`). O vetor começa com 16 posições e dobra de tamanho com `realloc` quando fica cheio, usando um ponteiro temporário para não perder o vetor caso o `realloc` falhe. A fila guarda apenas ponteiros para os nós, que pertencem ao registro.

**Desempate.** Quando dois nós têm o mesmo f, sai primeiro o de menor h, que está mais perto da saída. Se o h também for igual, sai o que entrou primeiro na fila. Assim a ordem de expansão é sempre a mesma e o número de nós expandidos não muda de uma execução para outra. Testamos a fila separadamente antes de usá-la no A\*, com valores conhecidos fora de ordem (f = 7, 2, 9, 2, 5), empates, 5.000 nós e inserções e remoções intercaladas (`fila_teste_isolado()`).

**Visitados (**`visitados.h`**) e melhor g.** Como a malha é pequena e tem tamanho fixo (7×7 em todos os labirintos), os visitados são uma matriz 7×7 de 0 e 1, e tanto a consulta quanto a marcação custam O(1). Uma célula é marcada quando é fechada, ou seja, quando é expandida. O `astar.h` também guarda, em uma segunda matriz 7×7, o menor g já encontrado para cada célula.

A fila não tem uma operação de “atualizar prioridade”. Então, quando uma célula é alcançada por um caminho mais barato, inserimos um nó novo e a cópia antiga continua na fila. Quando essa cópia sair, a célula já vai estar fechada e ela é descartada. Vizinhos com g igual ou pior que o melhor conhecido nem chegam a ser alocados. Como a heurística é consistente, uma célula fechada nunca precisa ser reaberta.

**Vizinhos (**`vizinhos.h`**).** A função `gerar_vizinhos()` testa as 4 ações sempre na mesma ordem (cima, baixo, esquerda, direita) e devolve apenas as válidas, ou seja, as que têm `custo(destino) ≠ −1`, junto com o custo do passo.

**O laço do A\* (**`astar_executar()`**).**

1.  Passa a usar o labirinto do cenário (`labirinto_usar()`), inicia o registro, a fila, os visitados e a matriz de melhor g, e liga o cronômetro.
2.  Cria o nó da entrada (g = 0, h = h(entrada)) e o insere na fila.
3.  Enquanto a fila não estiver vazia:
    1.  remove o nó de menor f;
    2.  se a célula dele já foi fechada, descarta o nó (cópia antiga);
    3.  se é a saída, reconstrói o caminho e para;
    4.  fecha a célula e conta um nó expandido;
    5.  para cada vizinho válido e ainda não fechado, calcula g = g(pai) + custo(destino) e, se for melhor que o conhecido, cria o nó e o insere na fila.
4.  Para o cronômetro e libera a fila e todos os nós.
5.  Se a fila esvaziou sem chegar na saída, não há solução.

**Métricas (**`metricas.h`**).** A struct `Metricas` guarda o tempo (ms), os nós expandidos, a profundidade e o custo. Consideramos um nó expandido quando ele sai da fila e gera vizinhos, por isso o nó da saída não é contado. No Linux o tempo é medido com `clock()`. No Windows usamos `QueryPerformanceCounter`, porque lá o `clock()` só mede de 1 em 1 ms e o A\* leva menos que isso nesses cenários. O tempo é impresso com 4 casas decimais.

### 2.5 Tabela de resultados ⚠️
<!-- Copiar de testes/resultados.md: ≥ 5 cenários, fácil → difícil, com
     tempo (ms), nós expandidos, profundidade e custo total. -->

Os cenários 1 a 6 usam o labirinto Três rotas e mudam apenas a entrada e a saída. Os cenários 7 a 9 usam um labirinto novo cada um, com a mesma grade 7×7 (os desenhos estão na seção 2.2). A dificuldade aumenta com a distância, com o terreno no caminho, com o quanto as paredes fazem a heurística errar e quando a rota com menos passos deixa de ser a mais barata.

| \# | Nível | Labirinto | Entrada → Saída | O que testa |
|----|----|----|----|----|
| 1 | Fácil | Três rotas | (1,0) → (3,1) | Reta curta, só chão |
| 2 | Fácil | Três rotas | (1,0) → (0,4) | Uma lama no caminho |
| 3 | Médio | Três rotas | (4,0) → (0,3) | Mais longo, duas lamas, várias rotas |
| 4 | Médio | Três rotas | (4,3) → (3,4) | Saída atrás de uma parede: Manhattan 2, caminho real de 8 passos |
| 5 | Difícil | Três rotas | (1,0) → (6,6) | Labirinto inteiro: a rota mais curta (11 passos) custa 21 |
| 6 | Difícil | Três rotas | (2,4) → (5,4) | Começa num beco; a rota mais curta (11 passos) custa 27 |
| 7 | Médio | Espiral | (0,0) → (4,2) | Rota única e longa: Manhattan 6, caminho real de 30 passos |
| 8 | Médio | Quatro salas | (1,1) → (5,5) | Duas portas com o mesmo número de passos (8); o terreno decide: 12 contra 14 |
| 9 | Difícil | Rio com ponte | (3,0) → (3,6) | Sem paredes: atravessar a nado (6 passos) custa 14; a ponte (12 passos) custa 12 |

**Resultados do A\*:**

| \# | Nível | Achou? | Tempo (ms) | Nós expandidos | Profundidade (movimentos) | Custo total | Custo ótimo (gabarito) |
|----|----|----|----|----|----|----|----|
| 1 | Fácil | Sim | 0,008 | 3 | 3 | 3 | 3 |
| 2 | Fácil | Sim | 0,005 | 5 | 5 | 7 | 7 |
| 3 | Médio | Sim | 0,008 | 11 | 7 | 11 | 11 |
| 4 | Médio | Sim | 0,007 | 12 | 8 | 14 | 14 |
| 5 | Difícil | Sim | 0,010 | 24 | 13 | 19 | 19 |
| 6 | Difícil | Sim | 0,011 | 23 | 13 | 25 | 25 |
| 7 | Médio | Sim | 0,010 | 30 | 30 | 38 | 38 |
| 8 | Médio | Sim | 0,015 | 23 | 8 | 12 | 12 |
| 9 | Difícil | Sim | 0,019 | 20 | 12 | 12 | 12 |

Os tempos foram medidos em um notebook com processador AMD Ryzen 5 5625U e 16 GB de RAM, no Arch Linux (kernel 7.2), com o GCC 16.2.1 e o comando `gcc -std=c99 -Wall -Wextra src/main.c`, sem otimização. O tempo vem do `clock()` e cada valor é a mediana de 11 execuções da opção 10 do menu. Os nós expandidos, a profundidade e o custo não mudaram entre as execuções, e o tempo variou no máximo 0,003 ms. O gabarito foi calculado separadamente, antes da implementação do A\* (os detalhes e os caminhos estão em `testes/resultados.md`).

### 2.6 Discussão crítica ⚠️
<!-- Baseada nas 4 métricas:
     - completude: o A* sempre achou solução quando existia?
     - otimização: o caminho é o de menor custo? (ligar com a admissibilidade)
     - consumo de recursos: como tempo e nós expandidos crescem do fácil ao
       difícil; memória usada pela fila e pelos visitados. -->

A discussão a seguir usa os resultados da seção 2.5 (`testes/resultados.md`).

**Completude.** O A\* encontrou a saída nos nove cenários, o que já era esperado. O espaço de estados é finito (no máximo 49 células), todo passo custa pelo menos 1 e cada célula é expandida no máximo uma vez, porque depois de fechada ela não volta para a fila. Assim, a busca sempre termina, chegando à saída ou esvaziando a fila. Também testamos o caso sem solução, em uma cópia do labirinto Três rotas com a saída cercada por paredes. O A\* expandiu as 24 células alcançáveis, a fila esvaziou e o programa informou que não existe caminho, sem vazamento de memória.

**Otimalidade.** Nos nove cenários, o custo e a profundidade encontrados foram iguais aos do gabarito, e o caminho impresso também foi o mesmo. Os cenários 5, 6 e 9 são os que mais testam esse ponto. Nos cenários 5 e 6 existe uma rota mais curta (11 passos), porém mais cara, e o A\* escolheu a rota de 13 passos com menor custo (19 e 25). No cenário 9 a diferença é ainda maior: atravessar o rio a nado leva 6 passos e custa 14, e o A\* preferiu dar a volta pela ponte, com o dobro de passos (12) e custo 12. Já no cenário 8, as duas rotas têm 8 passos e o A\* escolheu a porta de baixo, que custa 12 (a de cima custa 14). Esse comportamento se deve a duas propriedades da heurística (seção 2.3):

- ela é admissível, ou seja, nunca superestima o custo real, então o A\* não descarta o caminho ótimo;
- ela é consistente, então, quando uma célula sai da fila pela primeira vez, o g dela já é o menor possível. Por isso o programa pode fechar a célula de vez e descartar as cópias antigas que ainda estão na fila.

Se a mesma célula é alcançada de novo por um caminho mais barato antes de ser fechada, o programa compara com o menor g conhecido para aquela célula e só insere o nó novo se ele for mais barato. Caminhos iguais ou piores são descartados antes de alocar memória.

**Consumo de recursos.** No labirinto Três rotas, o número de nós expandidos aumenta com a dificuldade: 3 e 5 nos cenários fáceis, 11 e 12 nos médios e 24 e 23 nos difíceis, de um total de 33 estados. Percebemos que esse número depende mais do quanto a heurística erra do que do tamanho do caminho:

- no cenário 1, h(entrada) = 3 e o custo real também é 3. A heurística é exata e o A\* expande só as 3 células do caminho;
- no cenário 4, h(entrada) = 2, mas o custo real é 14, porque a saída fica logo atrás de uma parede. O caminho tem 8 movimentos e mesmo assim foram expandidos 12 nós;
- nos cenários 5 e 6, o erro da heurística (8 e 20) faz o A\* explorar quase o labirinto inteiro (24 e 23 de 33 células) antes de confirmar a rota mais barata.

Com os labirintos novos, vimos que o erro da heurística só aumenta os nós expandidos quando existem outras rotas para o A\* explorar:

- no cenário 7 (Espiral), a heurística erra 32 (estima 6 e o custo real é 38), o maior erro entre os cenários. Mesmo assim, os 30 nós expandidos são exatamente as células do caminho, porque só existe um corredor e não há rota errada para explorar;
- no cenário 8 (Quatro salas), o erro é pequeno (estima 8 e o real é 12), mas as salas são abertas e muitas células têm o mesmo f. O A\* expande 23 das 40 células para um caminho de 8 movimentos. Primeiro ele segue pela porta de cima até chegar à porta com água, em (3,5), e só depois volta e desce pela porta de baixo;
- no cenário 9 (Rio), o erro é 6 (estima 6 e o real é 12). O A\* expande 20 das 49 células. Ele explora primeiro a margem esquerda e chega a entrar na água, em (2,2), (3,2) e (4,2), e só desce até a ponte quando os caminhos pela água passam a ter um f maior.

Os tempos ficaram entre 0,005 e 0,019 ms. Eles tendem a crescer com a dificuldade, mas não acompanham exatamente os nós expandidos: o cenário 7 expande 30 nós em 0,010 ms, enquanto o cenário 9 expande 20 nós em 0,019 ms. Uma explicação é que o tempo também inclui criar e inserir nós na fila (37 nós criados no cenário 9, contra 31 no 7), além de os valores estarem perto da resolução do relógio, variando até 0,003 ms entre execuções. Por isso consideramos o número de nós expandidos a métrica mais confiável para comparar o esforço entre os cenários.

O uso de memória também é pequeno e previsível. Cada nó ocupa 48 bytes e, no pior caso (cenário 9, Rio), foram criados 37 nós, cerca de 1,8 KB. A fila começa com 16 posições e dobra de tamanho com `realloc` se precisar, e as matrizes de visitados e de melhor g ocupam 49 inteiros cada. Os nós ficam todos em uma lista e são liberados juntos no fim da busca, porque um nó já fechado ainda é o pai de outros nós e é necessário para reconstruir o caminho. Antes dessa liberação, o caminho final é copiado para um vetor.

**Limitações.** Com no máximo 49 estados, os labirintos não mostram como a busca se comporta em problemas grandes, em que a fila e a quantidade de nós alocados crescem bastante. Além disso, a heurística usa o menor custo do mapa (m = 1) para todos os passos, então ela fica fraca quando o caminho passa por muita lama ou água. Uma heurística mais informada expandiria menos nós, mas teria que continuar admissível.

## 3. Conclusão
<!-- O que o time aprendeu; dificuldades e como foram resolvidas. -->

O sistema cumpre o objetivo do projeto. Ele resolve o Grid Pathfinder sozinho com a Busca A\*, guiada por uma fila de prioridade (heap binário) ordenada por f(n) = g(n) + h(n), e encontrou o caminho de menor custo nos nove cenários e nos quatro labirintos, inclusive nos três em que a rota mais curta em passos não é a mais barata (cenários 5, 6 e 9). As quatro métricas pedidas são impressas no mesmo formato em todos os cenários.

Com o projeto, conseguimos ver como a estrutura de dados influencia o comportamento da busca. É a fila de prioridade que faz o A\* expandir primeiro o nó mais promissor, e o critério de desempate (menor h e depois ordem de chegada) muda a quantidade de nós expandidos. A qualidade da heurística aparece diretamente no número de nós expandidos, como mostra a comparação entre os cenários 1 e 4, mas o formato do labirinto também influencia: na Espiral a heurística erra muito e mesmo assim nenhum nó é desperdiçado, porque não existe outra rota.

As principais dificuldades e como as resolvemos foram:

- Organizar o código em bibliotecas `.h`. No começo, um `main()` de teste dentro de um `.h` e funções sem `static inline` impediam a compilação. Passamos a usar `static inline` em todas as funções e movemos os testes para a pasta `testes/`.
- Liberar a memória dos nós. Um nó não pode ser liberado quando sai da fila, porque os filhos ainda apontam para ele. A solução foi guardar todos os nós em uma lista e liberar tudo no fim, depois de copiar o caminho.
- Revisitar células. Como a fila não tem operação de “atualizar prioridade”, o nó mais barato é inserido de novo e a cópia antiga é descartada quando sai da fila.
- Montar cenários que realmente testassem o A\*. Redesenhamos o labirinto para 7×7, com três rotas de custos diferentes e becos sem saída, e calculamos um gabarito separadamente para conferir os resultados. Depois, para não depender de um único desenho, criamos mais três labirintos na mesma grade (Espiral, Quatro salas e Rio com ponte). Para isso, o labirinto passou a ser uma tabela de matrizes e cada cenário passou a indicar qual deles usa.
