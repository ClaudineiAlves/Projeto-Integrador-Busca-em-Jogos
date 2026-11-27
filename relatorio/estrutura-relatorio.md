# Estrutura do relatório (PDF)

<!--
  Roteiro das seções exigidas pelo enunciado da A2 (versão vigente do PI).
  Escrevam o texto no editor que preferirem e exportem em PDF para esta pasta.
  Os itens marcados com ⚠️ são os que o enunciado cobra explicitamente.
-->

## Capa ⚠️
- Nome e RA de todos os integrantes, **em ordem alfabética**.
- Disciplinas: Programação e Estrutura de Dados (prática) e Inteligência Artificial Computacional.

**Resolução Autônoma de Jogos com Estruturas de Dados e IA Clássica**
Busca A* no Grid Pathfinder (opção B)

Curso: Ciência de Dados e Inteligência Artificial
Disciplinas: Programação e Estrutura de Dados (prática) e Inteligência Artificial Computacional
Atividade Avaliativa A2 — 2026

Integrantes (ordem alfabética):

- TODO: nome completo — RA
- TODO: nome completo — RA
- TODO: nome completo — RA

<!-- Preencher com Breno, Claudinei e Mateus (nome completo e RA) e conferir a
     ordem alfabética pelo nome completo. -->

## 1. Introdução ⚠️
<!-- Apresentação do projeto e objetivo: resolver o jogo de forma autônoma com
     a Busca A*, em C puro, controlando memória e ponteiros. Citar a
     simplificação de 30/10 (só A*). -->

Este trabalho apresenta um sistema em linguagem C pura que resolve um jogo de
forma autônoma, sem intervenção do usuário depois que o cenário é escolhido. O
jogo escolhido foi o **Grid Pathfinder**: um agente precisa sair da entrada de
um labirinto e chegar à saída pelo caminho de **menor custo**, sabendo que cada
tipo de terreno tem um custo diferente (chão 1, lama 3, água 5) e que as
paredes não podem ser atravessadas.

O objetivo é ligar, na prática, uma estrutura de dados a um algoritmo clássico
de Inteligência Artificial. A busca usada é a **Busca A\***, que escolhe o
próximo estado a expandir por uma **fila de prioridade** ordenada por
f(n) = g(n) + h(n), onde g(n) é o custo já gasto e h(n) é uma estimativa do
custo que falta. Por ser em C, toda a memória da busca (nós, fila, caminho) é
alocada e liberada pelo próprio programa, com ponteiros.

O enunciado original também pedia BFS e DFS e uma comparação entre as buscas.
Pelo aviso do professor no Canvas em 30/10, o projeto foi simplificado: **só a
Busca A\*** é implementada, e a tabela de resultados mostra o desempenho dela em
nove cenários de dificuldade crescente, em quatro labirintos, sem comparação com
outras buscas.

O código foi dividido em um único `main.c` (o menu) e bibliotecas de arquivo
único (`.h`), uma para cada parte do problema: labirinto, cenários, estado e nó,
vizinhos, heurística, fila de prioridade, visitados, métricas e a própria busca.

## 2. Desenvolvimento

### 2.1 Jogo escolhido e justificativa ⚠️
<!-- Por que o Grid Pathfinder (opção B) e não o 8-Puzzle ou o Sokoban. -->

O enunciado oferece três jogos: o 8-Puzzle (A), o Grid Pathfinder (B) e um
Sokoban simplificado (C). O time escolheu o **Grid Pathfinder** pelos motivos
abaixo.

- **O custo variável é o centro do problema.** Com chão, lama e água, a rota
  com menos passos nem sempre é a mais barata. Isso mostra exatamente o que o
  A* faz de diferente: ele ordena pelo custo acumulado g(n), e não pela
  quantidade de passos. No cenário 5, por exemplo, a rota mais curta tem 11
  passos e custa 21, e o A* escolhe a de 13 passos, que custa 19.
- **A modelagem é direta e fácil de explicar.** O estado é só uma célula
  (linha, coluna), as transições são 4 movimentos e o custo de cada passo é o
  terreno de destino. No 8-Puzzle o estado é o tabuleiro inteiro (9!/2 =
  181.440 estados alcançáveis), e no Sokoban o estado inclui a posição de cada
  caixa, além da detecção de *deadlocks*.
- **A heurística pode ser provada com pouca matemática.** A distância de
  Manhattan, ajustada pelo menor custo do mapa, nunca superestima o custo real
  (seção 2.3). No Sokoban, achar uma heurística admissível e informativa é bem
  mais difícil.
- **O resultado é visual.** O programa imprime o labirinto com o caminho
  marcado, o que facilita conferir a resposta e apresentar o trabalho.
- **Dá para controlar a dificuldade.** Com a mesma grade 7×7, montamos quatro
  labirintos de formatos diferentes e nove cenários do fácil ao difícil, cada um
  com um ponto que testa o A*: lama no caminho, parede que engana a heurística,
  rota curta que é mais cara, um corredor único e longo, salas ligadas por
  portas e um rio sem paredes.

A desvantagem é que o espaço de estados é pequeno (de 31 a 49 estados), então os tempos
de execução ficam abaixo de 1 ms e servem mais para comparar os cenários entre
si do que para medir desempenho em escala (ver seção 2.6).

### 2.2 Modelagem do problema ⚠️
<!-- Definição formal:
     - espaço de estados (o que é um estado);
     - estado inicial e teste de objetivo;
     - transições válidas (movimentos e quando são permitidos);
     - função de custo g(n) com os terrenos (chão 1, lama 3, água 5). -->

**Espaço de estados.** Um estado é a célula onde o agente está, dada por
`(linha, coluna)`:

    S = { (l, c) | 0 ≤ l < 7, 0 ≤ c < 7 e a célula (l, c) não é parede }

Todos os labirintos têm a mesma grade 7×7 (49 células); o que muda é quantas
delas são paredes, e portanto o tamanho de S:

| Labirinto | Formato | Paredes | \|S\| (estados) | Cenários |
|---|---|---|---|---|
| Três rotas | Corredores com 3 rotas e 3 becos sem saída | 16 | 33 | 1 a 6 |
| Espiral | Um corredor só, que dá a volta por fora e fecha até o meio | 18 | 31 | 7 |
| Quatro salas | 4 salas 3×3 separadas por paredes, com uma porta em cada parede | 9 | 40 | 8 |
| Rio com ponte | Sem paredes; um rio de água com ponte só na última linha | 0 | 49 | 9 |

```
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
```

No código, o estado é a struct `Estado` (`src/estado.h`) e os labirintos ficam
na tabela `labirintos[]` (`src/labirinto.h`): 0 parede, 1 chão, 3 lama, 5 água.
O ponteiro `labirinto` aponta para o labirinto em uso, e `custo()` e
`eh_parede()` leem sempre dele.

**Estado inicial e teste de objetivo.** Cada cenário (`src/cenarios.h`) diz em
qual labirinto acontece, onde fica a entrada e onde fica a saída. Antes de
começar a busca, `astar_executar()` chama `labirinto_usar()` com o labirinto do
cenário. Então:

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

**Fórmula.** Seja n um nó na célula (l, c) e S a saída do cenário:

    h(n) = 0                       se n está na saída
    h(n) = (d − 1) · m + c_S       caso contrário

- d = |l − l_S| + |c − c_S| é a distância de Manhattan até a saída;
- m é o menor custo de terreno do mapa, ignorando as paredes. Nos quatro
  labirintos, m = 1, porque todos têm chão;
- c_S é o custo do terreno da própria saída.

A ideia é que qualquer caminho até a saída tem pelo menos d passos. O último
passo entra na saída e custa exatamente c_S. Os d − 1 passos anteriores custam,
cada um, pelo menos m. No código, `heuristica_calcular()` (`src/heuristica.h`)
implementa a fórmula, e `heuristica_custo_minimo()` calcula m uma única vez,
no início da busca.

**Prova de admissibilidade.** Uma heurística é admissível se h(n) ≤ h\*(n)
para todo n, onde h\*(n) é o custo real do caminho mais barato de n até a
saída.

1. Se n é a saída, h(n) = 0 = h\*(n).
2. Senão, considere qualquer caminho de n até S, com k passos. Cada passo muda
   a linha ou a coluna em 1, então a distância de Manhattan cai no máximo 1 por
   passo, e k ≥ d.
3. O custo de um passo é o custo da célula de destino. O último passo entra em S
   e custa c_S. Os k − 1 passos anteriores entram em células transitáveis e
   custam, cada um, pelo menos m.
4. Logo, o custo do caminho é ≥ (k − 1) · m + c_S ≥ (d − 1) · m + c_S = h(n).

Como isso vale para qualquer caminho, vale também para o mais barato:
h(n) ≤ h\*(n). Portanto, h é **admissível**.

**Prova de consistência.** Uma heurística é consistente se, para todo nó n e
todo vizinho n′, h(n) ≤ c(n, n′) + h(n′), onde c(n, n′) = custo(n′) ≥ m.

- n é a saída: h(n) = 0 ≤ c(n, n′) + h(n′), pois os dois termos são ≥ 0.
- n′ é a saída: então d = 1 e h(n) = c_S = c(n, S) = c(n, S) + h(S).
- Nenhum dos dois é a saída: um passo muda d em no máximo 1, então d′ ≥ d − 1 e
  h(n′) = (d′ − 1) · m + c_S ≥ (d − 2) · m + c_S = h(n) − m. Logo,
  h(n) ≤ h(n′) + m ≤ h(n′) + c(n, n′).

Toda heurística consistente também é admissível. A consistência é o que permite
ao A\* **fechar** uma célula na primeira vez que ela sai da fila, sem precisar
reabri-la depois (seção 2.4).

**Por que (d − 1) · m + c_S e não só d · m.** Como c_S ≥ m, a nossa fórmula é
sempre maior ou igual a d · m. Ela continua admissível e fica mais próxima do
custo real quando a saída é lama ou água, o que faz o A\* expandir menos nós.

**Exemplos calculados à mão** (m = 1):

| Cenário | Entrada → Saída | d | c_S | h(entrada) | Custo real | Erro |
|---|---|---|---|---|---|---|
| 1 | (1,0) → (3,1) | 3 | 1 | (3 − 1)·1 + 1 = **3** | 3 | 0 |
| 2 | (1,0) → (0,4) | 5 | 1 | (5 − 1)·1 + 1 = **5** | 7 | 2 |
| 4 | (4,3) → (3,4) | 2 | 1 | (2 − 1)·1 + 1 = **2** | 14 | 12 |
| 6 | (2,4) → (5,4) | 3 | 3 | (3 − 1)·1 + 3 = **5** | 25 | 20 |
| 7 | (0,0) → (4,2) | 6 | 1 | (6 − 1)·1 + 1 = **6** | 38 | 32 |
| 9 | (3,0) → (3,6) | 6 | 1 | (6 − 1)·1 + 1 = **6** | 12 | 6 |

Nos seis casos, h ≤ custo real, como a prova garante. No cenário 1, o caminho
é todo de chão e não há obstáculos, então a heurística é exata. Nos cenários 4
e 6, as paredes obrigam a dar uma volta grande, e a distância de Manhattan não
enxerga isso. O cenário 7 (Espiral) é o pior caso: a saída está a 6 casas em
linha reta, mas o único caminho tem 30 passos. No cenário 9 (Rio), não há
paredes, e o erro vem só do terreno: a heurística conta todo passo como chão. O efeito desse erro no número de nós expandidos é discutido na
seção 2.6.

### 2.4 Estruturas de dados e organização do código
<!-- Fila de prioridade (implementação e desempate), controle de visitados,
     representação do nó, gerência de memória. Diagrama dos arquivos .c/.h. -->

**Organização dos arquivos.** O código tem um único `main.c`, que é o menu, e
nove bibliotecas de arquivo único (`.h`), cada uma com as structs e as funções
de uma parte do problema. Todas as funções são `static inline`, então basta
abrir o `main.c` no Code::Blocks e compilar, sem precisar de projeto `.cbp`.

```
main.c ──► cenarios ──► labirinto.h
   │                       ▲
   ├──► astar ──► estado ◄─┼── fila_prioridade
   │       ├────► vizinhos ┤
   │       ├────► visitados┘
   │       ├────► heuristica (→ estado, labirinto)
   │       └────► metricas
   └──► metricas
```

| Arquivo | Responsabilidade |
|---|---|
| `labirinto.h` | Os 4 labirintos 7×7, `labirinto_usar()`, `custo()`, `eh_parede()` e impressão |
| `cenarios.h` | Os 9 cenários (labirinto, entrada e saída de cada um) |
| `estado.h` | `Estado`, `Acao`, `No` e `RegistroNos` (dono da memória dos nós) |
| `vizinhos.h` | Transições válidas e custo de cada passo |
| `heuristica.h` | h(n) e o menor custo do mapa |
| `fila_prioridade.h` | Fronteira do A\* (heap binário) |
| `visitados.h` | Células já fechadas |
| `metricas.h` | Tempo, nós expandidos, profundidade e custo |
| `astar.h` | A busca, a reconstrução do caminho e o resultado |

**Estado e nó (`estado.h`).** O `Estado` guarda só `(linha, coluna)`. O `No` é
o estado mais o que o A\* precisa saber sobre ele: ponteiro para o pai, ação que
levou até ele, g, h, f = g + h e profundidade. O f e a profundidade são
calculados em `no_criar()`.

**Gerência de memória.** Um nó não pode ser liberado quando sai da fila, porque
os filhos dele continuam apontando para ele como pai, e é por esses ponteiros
que o caminho é reconstruído no fim. Por isso, todo nó criado é anotado num
`RegistroNos`, uma lista encadeada (campo `proximo_da_lista`), e
`registro_liberar()` libera todos juntos no fim da busca. Antes disso,
`astar_reconstruir_caminho()` segue os pais da saída até a entrada e copia o
caminho para um vetor alocado com `malloc`, já na ordem certa. Quem recebe o
resultado (o `main.c`) libera esse vetor com `astar_liberar_resultado()`. Cada
`malloc` é verificado. Se faltar memória, a busca para e o resultado avisa.

**Fila de prioridade (`fila_prioridade.h`).** É um **heap binário de mínimo**
guardado num vetor: os filhos da posição i estão em 2i + 1 e 2i + 2, e o pai em
(i − 1) / 2. O nó de menor f está sempre na posição 0.

| Implementação | Inserir | Remover o menor |
|---|---|---|
| Lista/vetor ordenado | O(n) | O(1) |
| Vetor sem ordem | O(1) | O(n) |
| **Heap binário (usado)** | **O(log n)** | **O(log n)** |

O heap foi escolhido porque o A\* faz as duas operações o tempo todo. Inserir
coloca o item no fim e o faz "subir" (`fila_subir`); remover leva o último item
para a raiz e o faz "descer" (`fila_descer`). O vetor começa com 16 posições e
dobra de tamanho com `realloc` quando enche. Um ponteiro temporário evita perder
o vetor se o `realloc` falhar. A fila guarda só ponteiros para os nós: quem é
dono dos nós é o registro.

**Desempate.** Quando dois nós têm o mesmo f, sai primeiro o de **menor h**
(está mais perto da saída). Se h também empatar, sai o que **chegou antes** na
fila. Com isso, a ordem de expansão é sempre a mesma, e o número de nós
expandidos não muda entre execuções. A fila foi testada isoladamente, com
valores conhecidos fora de ordem (f = 7, 2, 9, 2, 5), empates, 5.000 nós e
inserções e remoções intercaladas (`fila_teste_isolado()`).

**Visitados (`visitados.h`) e melhor g.** Como a malha é pequena e de tamanho
fixo (7×7 em todos os labirintos), os visitados são uma matriz 7×7 de 0/1: consultar e marcar custam O(1).
Uma célula é marcada quando é **fechada** (expandida). O `astar.h` também
guarda, numa segunda matriz 7×7, o **menor g já encontrado** para cada célula.

A fila não tem operação de "atualizar prioridade". Por isso, quando uma célula
é alcançada por um caminho mais barato, um nó novo é inserido, e a cópia antiga
fica na fila. Quando a cópia antiga sair, a célula já estará fechada, e ela é
descartada. Vizinhos com g igual ou pior que o melhor conhecido nem chegam a
ser alocados. Como a heurística é consistente, uma célula fechada nunca precisa
ser reaberta.

**Vizinhos (`vizinhos.h`).** `gerar_vizinhos()` testa as 4 ações sempre na
mesma ordem (cima, baixo, esquerda, direita) e devolve só as válidas, isto é, as
que têm `custo(destino) ≠ −1`, junto com o custo do passo.

**O laço do A\* (`astar_executar()`).**

1. Passa a usar o labirinto do cenário (`labirinto_usar()`), inicia o
   registro, a fila, os visitados e a matriz de melhor g, e liga o cronômetro.
2. Cria o nó da entrada (g = 0, h = h(entrada)) e o insere na fila.
3. Enquanto a fila não estiver vazia:
   1. remove o nó de menor f;
   2. se a célula dele já foi fechada, descarta o nó (cópia antiga);
   3. se é a saída, reconstrói o caminho e para;
   4. fecha a célula e conta um nó expandido;
   5. para cada vizinho válido e ainda não fechado, calcula g = g(pai) +
      custo(destino) e, se for melhor que o conhecido, cria o nó e o insere na
      fila.
4. Para o cronômetro e libera a fila e todos os nós.
5. Se a fila esvaziou sem chegar na saída, não há solução.

**Métricas (`metricas.h`).** A struct `Metricas` guarda o tempo (ms), os nós
expandidos, a profundidade e o custo. Um nó conta como expandido quando sai da
fila e gera vizinhos; o nó da saída não conta. No Linux, o tempo vem de
`clock()`. No Windows, vem de `QueryPerformanceCounter`, porque lá o `clock()`
mede de 1 em 1 ms, e o A\* nestes cenários leva menos que isso. O tempo é
impresso com 4 casas decimais.

### 2.5 Tabela de resultados ⚠️
<!-- Copiar de testes/resultados.md: ≥ 5 cenários, fácil → difícil, com
     tempo (ms), nós expandidos, profundidade e custo total. -->

Os cenários 1 a 6 usam o labirinto Três rotas e mudam só a entrada e a saída;
os cenários 7 a 9 usam um labirinto novo cada, com a mesma grade 7×7 (desenhos
na seção 2.2). A dificuldade cresce com a distância, o terreno no caminho, o
quanto as paredes fazem a heurística errar e se a rota com menos passos deixa
de ser a mais barata.

| # | Nível | Labirinto | Entrada → Saída | O que testa |
|---|---|---|---|---|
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

| # | Nível | Achou? | Tempo (ms) | Nós expandidos | Profundidade (movimentos) | Custo total | Custo ótimo (gabarito) |
|---|---|---|---|---|---|---|---|
| 1 | Fácil | Sim | 0,007 | 3 | 3 | 3 | 3 |
| 2 | Fácil | Sim | 0,005 | 5 | 5 | 7 | 7 |
| 3 | Médio | Sim | 0,008 | 11 | 7 | 11 | 11 |
| 4 | Médio | Sim | 0,008 | 12 | 8 | 14 | 14 |
| 5 | Difícil | Sim | 0,010 | 24 | 13 | 19 | 19 |
| 6 | Difícil | Sim | 0,011 | 23 | 13 | 25 | 25 |
| 7 | Médio | Sim | 0,016 | 30 | 30 | 38 | 38 |
| 8 | Médio | Sim | 0,024 | 23 | 8 | 12 | 12 |
| 9 | Difícil | Sim | 0,031 | 20 | 12 | 12 | 12 |

Ambiente: TODO (máquina e compilador da medição final). Os nós expandidos, a
profundidade e o custo não mudam entre execuções. O tempo varia cerca de
0,001 ms. O gabarito foi calculado à parte, antes de o A\* existir (detalhes e
caminhos em `testes/resultados.md`).

<!-- Valores de tempo medidos no Linux (GCC 16.2.1, clock()). Medir de novo no
     Code::Blocks (Windows) com a opção 10 do menu, trocar os tempos e preencher
     o "Ambiente" acima. As outras colunas não mudam. -->

### 2.6 Discussão crítica ⚠️
<!-- Baseada nas 4 métricas:
     - completude: o A* sempre achou solução quando existia?
     - otimização: o caminho é o de menor custo? (ligar com a admissibilidade)
     - consumo de recursos: como tempo e nós expandidos crescem do fácil ao
       difícil; memória usada pela fila e pelos visitados. -->

A discussão usa os resultados da seção 2.5 (`testes/resultados.md`).

**Completude.** O A* encontrou a saída nos nove cenários. Isso era esperado: o
espaço de estados é finito (no máximo 49 células), todo passo custa pelo menos 1 e cada
célula é expandida no máximo uma vez (depois de fechada, ela não volta para a
fila). Por isso a busca sempre termina: ou chega na saída, ou a fila fica vazia.
O caso sem solução também foi testado numa cópia do labirinto Três rotas em que a saída
foi cercada por paredes: o A* expandiu as 24 células alcançáveis, a fila
esvaziou e o programa informou que não existe caminho, sem vazamento de
memória.

**Otimalidade.** Nos nove cenários o custo e a profundidade encontrados são
iguais aos do gabarito, calculado à parte, e o caminho impresso é o mesmo. Os
cenários 5, 6 e 9 são os que mais testam isso. Nos cenários 5 e 6 existe uma
rota mais curta em passos (11), mas mais cara, e o A* escolheu a rota de 13
passos e menor custo (19 e 25). No cenário 9 a diferença é maior: atravessar o
rio a nado leva 6 passos e custa 14, e o A* preferiu dar a volta pela ponte,
com o dobro de passos (12) e custo 12. No cenário 8, as duas rotas têm 8
passos, e o A* escolheu a porta de baixo, que custa 12 (a de cima custa 14).
Isso vem de duas propriedades da heurística (seção 2.3):

- ela é **admissível** (nunca superestima o custo real), então o A* não
  descarta o caminho ótimo;
- ela é **consistente**, então, quando uma célula sai da fila pela primeira vez,
  o g dela já é o menor possível. Por isso o programa pode fechar a célula de
  vez e descartar as cópias antigas que ainda estão na fila.

Quando a mesma célula é alcançada de novo por um caminho mais barato antes de
ser fechada, o programa guarda o menor g conhecido para cada célula e só insere
o nó novo se ele for mais barato. Caminhos iguais ou piores são descartados
antes de alocar memória.

**Consumo de recursos.** No labirinto Três rotas, os nós expandidos crescem
com a dificuldade: 3 e 5 nos fáceis, 11 e 12 nos médios, 24 e 23 nos difíceis,
de um total de 33 estados. O número de nós expandidos depende mais de **quanto
a heurística erra** do que do tamanho do caminho:

- no cenário 1, h(entrada) = 3 e o custo real é 3. A heurística é exata e o A*
  expande só as 3 células do caminho;
- no cenário 4, h(entrada) = 2, mas o custo real é 14, porque a saída fica logo
  atrás de uma parede. O caminho tem 8 movimentos, e mesmo assim são expandidos
  12 nós;
- nos cenários 5 e 6, o erro da heurística (8 e 20) faz o A* explorar quase o
  labirinto inteiro (24 e 23 de 33 células) antes de confirmar a rota mais
  barata.

Os labirintos novos mostram que o erro da heurística só custa nós expandidos
quando existe **para onde errar**:

- no cenário 7 (Espiral), a heurística erra 32 (diz 6, o real é 38), o maior
  erro de todos, e mesmo assim os 30 nós expandidos são exatamente as células
  do caminho. Como só existe um corredor, não há rota errada para explorar: o
  A* faz o caminho inteiro, mas não desperdiça nada;
- no cenário 8 (Quatro salas), o erro é pequeno (diz 8, o real é 12), mas as
  salas são abertas e muitas células têm o mesmo f. O A* expande 23 das 40
  células para um caminho de 8 movimentos: primeiro segue pela porta de cima
  até a frente da porta com água, em (3,5), e só então volta e desce pela
  porta de baixo;
- no cenário 9 (Rio), o erro é 6 (diz 6, o real é 12). O A* expande 20 das 49
  células: primeiro explora a margem esquerda e chega a entrar na água, em
  (2,2), (3,2) e (4,2), e só depois de ver que nadar sai caro desce até a
  ponte.

O tempo seguiu a mesma tendência: de 0,005 a 0,031 ms. Esses valores são
pequenos demais para conclusões finas: estão perto da resolução do relógio e
variam cerca de 0,001 ms entre execuções. Por isso o número de nós expandidos é
a métrica mais confiável para comparar o esforço entre os cenários.

A memória também é pequena e previsível. Cada nó ocupa 48 bytes e, no pior
cenário (o 9, Rio), foram criados 37 nós (cerca de 1,8 KB). A fila começa com 16 posições
e dobra de tamanho com `realloc` se precisar. A matriz de visitados e a de
melhor g ocupam 49 inteiros cada. Todos os nós ficam numa lista e são liberados
juntos no fim da busca, porque um nó já fechado ainda é apontado como "pai"
pelos filhos e é necessário para reconstruir o caminho. O caminho final é
copiado para um vetor antes dessa liberação.

**Limitações.** Com no máximo 49 estados, os labirintos não mostram o custo da busca em
problemas grandes, em que a fila e os nós alocados crescem muito. A heurística
usa o menor custo do mapa (m = 1) para todos os passos, então fica fraca quando
o caminho passa por muita lama ou água. Uma heurística mais informada
expandiria menos nós, mas precisaria continuar admissível.

## 3. Conclusão
<!-- O que o time aprendeu; dificuldades e como foram resolvidas. -->

O sistema cumpre o objetivo do projeto: resolve o Grid Pathfinder sozinho com a
Busca A\*, guiada por uma fila de prioridade (heap binário) ordenada por
f(n) = g(n) + h(n), e encontrou o caminho de menor custo nos nove cenários e
nos quatro labirintos, inclusive nos três em que a rota mais curta em passos
não é a mais barata (cenários 5, 6 e 9). As
quatro métricas pedidas são impressas no mesmo formato em todos os cenários.

O principal aprendizado foi ver, na prática, como a estrutura de dados define o
comportamento da busca. A fila de prioridade é o que faz o A* expandir primeiro
o nó mais promissor; o critério de desempate (menor h, depois ordem de chegada)
muda quantos nós são expandidos. A qualidade da heurística aparece direto no
número de nós expandidos (cenário 1 contra o cenário 4), mas o formato do
labirinto também pesa: na Espiral, a heurística erra muito e nenhum nó é
desperdiçado, porque não há outra rota.

Dificuldades e como foram resolvidas:

- **Organizar o código em bibliotecas `.h`.** No começo, um `main()` de teste
  dentro de um `.h` e funções sem `static inline` impediam a compilação. O time
  adotou o padrão `static inline` em todas as funções e moveu os testes para a
  pasta `testes/`.
- **Liberar a memória dos nós.** Um nó não pode ser liberado quando sai da
  fila, porque os filhos ainda apontam para ele. A solução foi guardar todos os
  nós numa lista e liberar tudo no fim, depois de copiar o caminho.
- **Revisitar células.** A fila não tem operação de "atualizar prioridade". Em
  vez disso, o nó mais barato é inserido de novo, e a cópia antiga é descartada
  quando sai da fila.
- **Montar cenários que testam o A* de verdade.** O labirinto foi redesenhado
  para 7×7, com três rotas de custos diferentes e becos sem saída, e um
  gabarito foi calculado à parte para conferir os resultados. Depois, para não
  depender de um único desenho, foram criados mais três labirintos na mesma
  grade (Espiral, Quatro salas e Rio com ponte). Para isso, o labirinto virou
  uma tabela de matrizes e cada cenário passou a dizer qual usa.

## Referências
<!-- Sites com data de acesso, livros, material da disciplina. -->

- CORMEN, T. H.; LEISERSON, C. E.; RIVEST, R. L.; STEIN, C. **Algoritmos:
  teoria e prática**. 3. ed. Rio de Janeiro: Elsevier, 2012. (Heaps e filas de
  prioridade.)
- HART, P. E.; NILSSON, N. J.; RAPHAEL, B. A formal basis for the heuristic
  determination of minimum cost paths. **IEEE Transactions on Systems Science
  and Cybernetics**, v. 4, n. 2, p. 100–107, 1968.
- RUSSELL, S.; NORVIG, P. **Inteligência Artificial: uma abordagem moderna**.
  4. ed. Rio de Janeiro: GEN LTC, 2022. (Busca A\*, admissibilidade e
  consistência.)
- Enunciado da Atividade Avaliativa A2 — Resolução Autônoma de Jogos com
  Estruturas de Dados e IA Clássica, 2026, e material das disciplinas de
  Programação e Estrutura de Dados e de Inteligência Artificial Computacional.
