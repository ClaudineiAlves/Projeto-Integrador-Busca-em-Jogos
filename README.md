# PED + IAC · Projeto Integrador simplificado (A2): A* no labirinto

> Programação e Estrutura de Dados (prática) e Inteligência Artificial Computacional, 2026.
> Times de 3 a 4 alunos. Entrega dos arquivos pelo Canvas.

Sistema em **C puro**, modular, que representa o estado de um jogo e encontra a solução sozinho com a **Busca A\***, orientada por uma **fila de prioridade** com f(n) = g(n) + h(n).

> **Simplificação do PI (aviso do Prof. Alexandre no Canvas, 30/10/2026):** não é mais necessário implementar a Busca em Largura (BFS) nem a Busca em Profundidade (DFS); **apenas a Busca A\***. Onde o enunciado pedia comparações entre as abordagens, também não precisa mais.
> O enunciado vigente é o da **A2** (`enunciados/segundo-projeto-A2.pdf`). O do PI (`enunciados/projeto-integrador-PI.pdf`) fica só como histórico.

**Jogo escolhido: Opção B, Grid Pathfinder.** O labirinto fica fixo no código, na biblioteca **`src/labirinto.h`**: matrizes 7×7 em que o valor da célula é o custo (**chão 1, lama 3, água 5**, os do enunciado; `0` = parede). São 4 labirintos com a mesma grade e formatos diferentes: **Três rotas** (o original, entrada em (1,0) e saída em (6,6)), **Espiral**, **Quatro salas** e **Rio com ponte**; cada cenário diz qual usa. A biblioteca traz `custo()`, `eh_parede()`, `labirinto_usar()` e duas impressões (simples e com emojis). Não há leitura de mapa em arquivo.

| Símbolo | Significado    |
| ------- | -------------- |
| `E`     | entrada        |
| `S`     | saída          |
| `#`     | parede         |
| `.`     | chão (custo 1) |
| `:`     | lama (custo 3) |
| `~`     | água (custo 5) |

## Entrega

|                      |                                                                                       |
| -------------------- | ------------------------------------------------------------------------------------- |
| Entrega              | **22/11/2026, 23h59** (o enunciado diz 23/11; o time antecipou)                       |
| Apresentação         | **27/11/2026**                                                                        |
| Grupo no Canvas      | Pessoas → `ATIV_02`                                                                   |
| Busca                | **A\*** (fila de prioridade, f(n) = g(n) + h(n))                                      |
| Tabela de resultados | desempenho do A\* em ≥ 5 cenários (fácil → difícil), sem comparação com outras buscas |

Arquivos entregues:

- **Relatório em PDF:** capa com nome e RA em ordem alfabética; introdução; desenvolvimento com a escolha do jogo justificada, a modelagem (espaço de estados, transições válidas, h(n) e prova de admissibilidade), a tabela de resultados e a discussão crítica (completude, otimização e consumo de recursos).
- **Código-fonte** compatível com o **Code::Blocks**.

Métricas obrigatórias em cada execução: **tempo total (ms)**, **nós expandidos/visitados**, **profundidade da solução** (nº de movimentos) e **custo total do caminho**.

## Avaliação

- Entregar tudo na forma descrita; o desrespeito tira nota.
- O desenvolvimento é acompanhado **nas aulas de laboratório**: conta a participação de cada integrante na criação das estruturas e na implementação da busca e da heurística.
- O time apresenta. **Aluno ausente na apresentação fica sem nota.**
- Notas comparativas (do melhor projeto ao pior); a nota individual depende do laboratório e das arguições.

## Estrutura

```
Projeto-Integrador-Busca-em-Jogos/
├── .vscode/
│   ├── tasks.json              → compilar src/main.c (e os .h que ele inclui) em build/programa (gcc)
│   ├── launch.json             → depurar com gdb (F5)
│   └── c_cpp_properties.json   → IntelliSense apontando para o gcc do sistema
├── src/           → main.c + bibliotecas .h (esqueleto comentado) + labirinto.h
├── testes/        → resultados.md: cenários e tabela de resultados (modelo)
├── relatorio/     → estrutura-relatorio.md (roteiro das seções) e o PDF final
├── apresentacao/  → roteiro-apresentacao.md: falas, demo e perguntas da arguição
├── enunciados/    → PDFs dos enunciados (o da A2 é o vigente)
├── build/         → executáveis gerados (criada ao compilar; ignorada pelo git)
├── README.md      → este arquivo
├── guide_github.md → como baixar, trabalhar e enviar alterações pelo GitHub Desktop
└── .gitignore
```

### `src/`

Código compatível com o **Code::Blocks**. **`main.c` é o único `.c`**; todo o resto são **bibliotecas de arquivo único** (`.h` com structs e funções `static inline`, no padrão do `labirinto.h`). Por isso basta abrir o `main.c` no Code::Blocks e apertar F9, sem projeto `.cbp`. Antes da entrega, compile e rode no Code::Blocks.

Todas as bibliotecas estão implementadas e o `main.c` tem o menu: escolher um cenário (1 a 9) mostra o labirinto, o caminho encontrado e as 4 métricas; a opção 10 roda todos os cenários em sequência. Em cada `.h`, o cabeçalho explica o que o arquivo faz; a explicação de `static inline` e dos include guards fica uma vez só, no cabeçalho do `main.c`.

| Arquivo             | O que faz                                                                    | Usa                                          |
| ------------------- | ---------------------------------------------------------------------------- | -------------------------------------------- |
| `main.c`            | Menu: escolhe o cenário, roda o A\*, mostra caminho e métricas               | `cenarios`, `labirinto`, `astar`, `metricas` |
| `labirinto.h`       | Os 4 labirintos 7×7, custos, `custo()`, `eh_parede()`, impressão (já pronto) | —                                            |
| `cenarios.h`        | Os ≥ 5 cenários (fácil → difícil)                                            | `labirinto`                                  |
| `estado.h`          | Estado (linha, coluna) e nó de busca (g, h, f, profundidade, pai)            | —                                            |
| `fila_prioridade.h` | Fronteira do A\*: sempre devolve o menor f                                   | `estado`                                     |
| `visitados.h`       | Células fechadas e melhor g por célula                                       | `estado`, `labirinto`                        |
| `vizinhos.h`        | Transições válidas e custo de cada passo                                     | `estado`, `labirinto`                        |
| `heuristica.h`      | h(n) admissível                                                              | `estado`, `labirinto`                        |
| `metricas.h`        | Tempo (ms), nós expandidos, profundidade, custo                              | —                                            |
| `astar.h`           | A busca A\* e a reconstrução do caminho                                      | todos os acima                               |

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

### `testes/`

Pelo menos **5 cenários**, de complexidade crescente (fácil, médio e difícil). Aqui ficam a descrição de cada cenário e os resultados observados. Anote as métricas de cada execução: elas viram a tabela do relatório.

### `relatorio/`

O PDF entregue no Canvas.

### `apresentacao/`

Roteiro, divisão das falas e pontos que cada integrante precisa saber explicar na arguição.

## Planejamento

A organização e as tarefas ficam no Notion.
