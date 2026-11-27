# Roteiro da apresentação (27/11)

<!--
  Todos os integrantes precisam estar presentes: aluno ausente fica sem nota.
  A nota individual também depende das arguições, então cada um deve saber
  explicar qualquer parte, não só a sua.
-->

## Divisão das falas

Mesma divisão do relatório: cada um apresenta o que escreveu e implementou.
Os tempos são uma sugestão para cerca de 12 minutos; ajustem se o professor
der outro limite.

| Parte                                         | Quem   | Tempo   |
| --------------------------------------------- | ------ | ------- |
| Problema e jogo escolhido                     | Alves  | 1,5 min |
| Modelagem (estados, transições, custos)       | Alves  | 1,5 min |
| Heurística e admissibilidade                  | Breno  | 2 min   |
| Estruturas: nó, registro e fila de prioridade | Breno  | 2 min   |
| Estruturas: vizinhos, visitados e métricas    | Mateus | 1,5 min |
| Demonstração ao vivo (cenários)               | Mateus | 2 min   |
| Resultados e discussão crítica                | Alves  | 1,5 min |

## O que falar em cada parte

### 1. Problema e jogo escolhido (Alves)

- Objetivo: resolver um jogo sozinho com a **Busca A\***, em C puro,
  controlando toda a memória.
- Escolhemos o **Grid Pathfinder** (opção B): labirinto com paredes e três
  terrenos, chão (1), lama (3) e água (5).
- Por que este: o custo variável é o que diferencia o A\*. A rota com menos
  passos nem sempre é a mais barata.
- Aviso de 30/10: só A\*, sem BFS, sem DFS e sem comparação entre buscas.

### 2. Modelagem (Alves)

- **Estado** = célula (linha, coluna). São **4 labirintos 7×7** (Três rotas,
  Espiral, Quatro salas e Rio com ponte), de **31 a 49 estados** conforme o
  número de paredes.
- **Estado inicial** = entrada do cenário; **objetivo** = estado igual à saída.
- **Transições**: cima, baixo, esquerda, direita, só se o destino está dentro
  da matriz e não é parede.
- **Custo de um passo** = custo da célula de **destino**. g(n) = g(pai) +
  custo(n), com g(entrada) = 0.
- Exemplo: cenário 2, g = 1 + 1 + 3 + 1 + 1 = 7 (a lama custa 3).

### 3. Heurística e admissibilidade (Breno)

- h(n) = (d − 1)·m + c_S, com d = Manhattan, m = menor custo do mapa (1) e c_S =
  custo da saída. h = 0 na saída.
- **Admissível**: todo caminho tem pelo menos d passos; o último custa c_S e os
  outros custam pelo menos m. Então o custo real é ≥ h.
- **Consistente**: um passo muda d em no máximo 1, então h cai no máximo m, e o
  passo custa ≥ m.
- Na lousa: cenário 1, h = 3 e custo real = 3 (exata); cenário 4, h = 2 e custo
  real = 14 (a parede engana a Manhattan, mas h continua menor).

### 4. Nó, registro e fila de prioridade (Breno)

- O nó tem estado, pai, ação, g, h, f e profundidade.
- **Registro de nós**: todos os nós numa lista, liberados juntos no fim, porque
  os filhos apontam para o pai e é assim que o caminho é reconstruído.
- **Fila = heap binário de mínimo**: inserir e remover em O(log n); vetor que
  dobra com `realloc`.
- **Desempate**: menor f, depois menor h, depois ordem de chegada. O resultado é
  sempre o mesmo.
- A fila foi testada sozinha antes de ligar no A\* (7 testes).

### 5. Vizinhos, visitados e métricas (Mateus)

- `gerar_vizinhos()`: 4 direções, sempre na mesma ordem, e só as válidas
  (`custo ≠ −1`).
- **Visitados**: matriz 7×7 de 0/1; consultar e marcar em O(1). Marca a célula
  quando ela é expandida (fechada).
- **Métricas**: tempo (ms), nós expandidos, profundidade e custo, num formato
  fixo. No Windows, o tempo vem do `QueryPerformanceCounter`, porque o `clock()`
  só mede de 1 em 1 ms.

### 6. Resultados e discussão crítica (Alves)

- **Completude**: achou a saída nos 9 cenários, nos 4 labirintos; sem caminho,
  a fila esvazia e o programa avisa (testado com a saída cercada).
- **Otimalidade**: custo e profundidade iguais ao gabarito nos 9. Nos cenários 5
  e 6, escolheu a rota de 13 passos e não a de 11, porque é mais barata. No 9,
  deu a volta pela ponte (12 passos, custo 12) em vez de nadar (6 passos, custo
  14).
- **Recursos**: no labirinto Três rotas, os nós expandidos sobem de 3 (fácil)
  para 24 (difícil), de 33 estados. O que mais pesa é o erro da heurística: no
  cenário 4, h = 2 contra 14 reais, e são 12 nós para um caminho de 8.
- O erro só custa nós quando há rota errada para explorar: na Espiral, h = 6
  contra 38 reais (o maior erro), mas os 30 nós expandidos são o próprio caminho,
  porque só existe um corredor.
- O tempo fica entre 0,005 e 0,019 ms. Por isso, a métrica mais confiável para
  comparar os cenários é o número de nós expandidos.

## Demonstração ao vivo

<!-- Ordem dos cenários a rodar e o que mostrar em cada um. Testar antes no
     computador da sala (Code::Blocks no Windows). -->

Antes de começar: abrir o `main.c` no Code::Blocks, compilar (F9) e deixar o
menu aberto. Ensaiar uma vez no computador da sala.

1. **Cenário 1 (fácil)**: mostrar o labirinto, o caminho de 3 passos e as
   métricas. A heurística é exata, então só 3 nós são expandidos.
2. **Cenário 4 (médio)**: a saída está logo atrás de uma parede. Mostrar que o
   caminho dá a volta (8 passos, custo 14) e que os nós expandidos sobem para 12.
3. **Cenário 5 (difícil)**: mostrar no labirinto marcado com `*` que o caminho
   desce pela esquerda (13 passos, custo 19) em vez da rota de 11 passos, que
   custa 21.
4. **Cenário 9 (difícil, Rio com ponte)**: mostrar que o A\* dá a volta pela
   ponte (12 passos, custo 12) em vez de atravessar a nado (6 passos, custo 14).
5. **Opção 10**: rodar todos os cenários e mostrar as 9 linhas de métricas, que
   são a tabela do relatório.
6. Se perguntarem por letras ou números inválidos: digitar `abc` ou `99` no menu
   e mostrar que o programa pede de novo, sem travar.

## Perguntas prováveis na arguição

<!-- Treinar respostas curtas. -->

- **Por que o A\* acha o caminho de menor custo? O que acontece se h(n)
  superestimar?**
  Ele expande sempre o nó de menor f = g + h. Com h admissível, o nó da saída
  só sai da fila quando nenhum outro caminho pode ser mais barato. Se h
  superestimar, um caminho bom pode ficar "parecendo caro", e o A\* pode
  devolver um caminho que não é o ótimo.
- **Por que usar fila de prioridade e não fila comum ou pilha?**
  A fila comum (BFS) expande por ordem de chegada e acha o caminho com menos
  passos, não o mais barato. A pilha (DFS) nem isso garante. A fila de
  prioridade expande sempre o menor f, que é a regra do A\*.
- **Como vocês evitam expandir a mesma célula várias vezes?**
  Matriz de visitados: quando uma célula é expandida, ela é fechada. Se uma
  cópia dela sair da fila depois, é descartada.
- **O que acontece quando a mesma célula é alcançada por um caminho mais
  barato?**
  Guardamos o menor g de cada célula. Se o caminho novo é mais barato, um nó
  novo entra na fila (a fila não tem "atualizar prioridade") e a cópia antiga é
  descartada quando sair. Se é igual ou pior, nem criamos o nó.
- **Como a memória é liberada no fim da busca?**
  Todo nó criado fica no registro (lista encadeada). No fim, copiamos o caminho
  para um vetor e liberamos todos os nós de uma vez. A fila libera só o vetor
  dela, e o `main.c` libera o caminho. Testamos com AddressSanitizer, sem
  vazamento.
- **Por que o caminho às vezes é mais longo em passos, mas mais barato em
  custo?**
  Porque os passos não custam o mesmo. No cenário 5, a rota de 11 passos pisa
  em mais terreno caro e custa 21; a de 13 passos tem 11 células de chão e
  custa 19.

Perguntas sobre o código (arguição individual):

- **Por que `static inline` em todas as funções?** As funções ficam nos `.h`.
  Com `static`, cada `.c` que inclui o `.h` tem a sua cópia e o link não dá
  "multiple definition"; `inline` é só uma sugestão de otimização.
- **Por que a heurística é consistente, e por que isso importa?** Um passo
  diminui h em no máximo m, e um passo custa pelo menos m. Com isso, uma célula
  fechada já tem o menor g e nunca precisa ser reaberta.
- **Por que heap e não lista ordenada?** Na lista ordenada, inserir custa O(n).
  No heap, inserir e remover custam O(log n).
- **Por que o nó da saída não conta como expandido?** A busca para quando ele
  sai da fila: ele não gera vizinhos.
- **Como o caminho é reconstruído?** Seguindo o ponteiro `pai` da saída até a
  entrada e preenchendo o vetor de trás para frente, para não precisar inverter.
