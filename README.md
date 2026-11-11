# PED + IAC · A2 e Projeto Integrador: resolução de jogos com busca

> Programação e Estrutura de Dados (prática) e Inteligência Artificial Computacional, 2026.
> Times de 3 a 4 alunos. Entrega dos arquivos pelo Canvas.

Sistema em **C puro**, modular, que representa o estado de um jogo e encontra a solução sozinho com busca clássica. O time escolhe **um** dos três jogos e usa o mesmo jogo nas duas entregas:

- **Opção A, 8-Puzzle:** tabuleiro 3×3; o vazio troca com um vizinho ortogonal. Mover a peça *k* custa *k*.
- **Opção B, Grid Pathfinder:** labirinto N×M com início, destino, paredes e terrenos de custos diferentes (ex.: limpo 1, lama 3, água 5).
- **Opção C, Sokoban simplificado:** mapa de até 10×10 com 2 ou 3 caixas; só empurra, nunca puxa. Exige poda de deadlocks óbvios.

## Entregas

| | A2 (2º projeto) | Projeto Integrador (PI) |
|---|---|---|
| Prazo | **23/11/2026, 23h59** | **27/11/2026, 23h59** |
| Grupo no Canvas | Pessoas → `ATIV_02` | Pessoas → `Grupos_PI` |
| Buscas | **A\*** (fila de prioridade, f(n) = g(n) + h(n)) | **BFS** (fila), **DFS limitada** (pilha + profundidade máxima) e **A\*** (fila de prioridade) |
| Tabela de resultados | A\* em ≥ 5 instâncias (fácil → difícil) | BFS × DFS × A\* nas mesmas ≥ 5 instâncias |

As duas entregas pedem os mesmos dois arquivos:
- **Relatório em PDF:** capa com nome e RA em ordem alfabética; introdução; desenvolvimento com a escolha do jogo justificada, a modelagem (espaço de estados, transições válidas, h(n) e prova de admissibilidade), a tabela de resultados e a discussão crítica.
- **Código-fonte `.c`** compatível com o **Code::Blocks**.

Métricas obrigatórias em cada execução: **tempo total (ms)**, **nós expandidos/visitados**, **profundidade da solução** (nº de movimentos) e **custo total do caminho**.

## Avaliação
- Entregar tudo na forma descrita; o desrespeito tira nota.
- O desenvolvimento é acompanhado **nas aulas de laboratório**: conta a participação de cada integrante na criação das estruturas e na implementação das buscas e heurísticas.
- O time apresenta. **Aluno ausente na apresentação fica sem nota.**
- Notas comparativas (do melhor projeto ao pior); a nota individual depende do laboratório e das arguições.

## Estrutura
```
Projeto-Integrador-Busca-em-Jogos/
├── .vscode/
│   ├── tasks.json              → compilar / compilar e executar (gcc)
│   ├── launch.json             → depurar com gdb (F5)
│   └── c_cpp_properties.json   → IntelliSense apontando para o gcc do sistema
├── src/           → código-fonte .c
├── testes/        → instâncias de teste e resultados observados
├── relatorio/     → relatórios em PDF (A2 e PI)
├── apresentacao/  → roteiro e anotações para a apresentação e a arguição
├── enunciados/    → PDFs dos dois enunciados
├── build/         → executáveis gerados (criada ao compilar; ignorada pelo git)
├── README.md      → este arquivo
├── guide_github.md → como baixar, trabalhar e enviar alterações pelo GitHub Desktop
└── .gitignore
```

### `src/`
A entrega é **um arquivo `.c` compatível com o Code::Blocks**. Antes de cada entrega, compile e rode no Code::Blocks.

### `testes/`
Pelo menos **5 instâncias** do jogo escolhido, de complexidade crescente (fácil, médio e difícil), sempre as mesmas para todas as buscas. Anote as métricas de cada execução: elas viram a tabela do relatório.

### `relatorio/`
Os PDFs entregues no Canvas (A2 e PI).

### `apresentacao/`
Roteiro, divisão das falas e pontos que cada integrante precisa saber explicar na arguição.

## Planejamento
A organização e as tarefas ficam no Notion.
