# Cenários e resultados do A*

<!--
  Preencher depois de rodar o programa. Esta tabela vai direto para o relatório
  ("Tabela de Resultados"). Mínimo de 5 cenários, de complexidade crescente.
  Use sempre a mesma versão do código para todos os cenários e anote qual foi
  (hash do commit), para os números serem reproduzíveis.
-->

Versão do código (commit): `46144af` + comentários e cabeçalho do menu (ainda sem
commit; a busca é a mesma).
Máquina / compilador usados para medir o tempo: notebook com AMD Ryzen 5 5625U e
16 GB de RAM, Arch Linux (kernel 7.2), GCC 16.2.1,
`gcc -std=c99 -Wall -Wextra src/main.c` (sem otimização), tempo por `clock()`.
Se medirem no Code::Blocks (Windows), o tempo vem do `QueryPerformanceCounter` e
os valores mudam; as outras colunas, não.

## Cenários

<!-- Descreva cada cenário: onde ficam a entrada e a saída e o que o torna
     mais difícil que o anterior (distância, paredes, lama/água no caminho). -->

Todos usam a mesma grade 7×7. Os cenários 1 a 6 usam o labirinto original
(**Três rotas**) e mudam só a entrada e a saída; os cenários 7 a 9 usam um
labirinto novo cada (`labirintos[]` em `src/labirinto.h`, tabela `cenarios` em
`src/cenarios.h`).

Os labirintos novos (`#` parede, `.` chão, `:` lama, `~` água):

```
   Espiral          Quatro salas       Rio com ponte
   0 1 2 3 4 5 6    0 1 2 3 4 5 6      0 1 2 3 4 5 6
0  . . . : . . .    . . . # . . .      . . ~ ~ . . .
1  # # # # # # .    . . : . . . .      : . ~ ~ . : .
2  . . : . . # .    . ~ . # : . .      : . ~ ~ . : .
3  . # # # . # .    # . # # # ~ #      . . ~ ~ . . .
4  . # . . . # .    . . . # . . .      : . ~ ~ . : .
5  . # # # # # .    . : . . . . .      : . ~ ~ . : .
6  . . . ~ . . .    . . . # . . .      : . . . . : .
```

- **Espiral**: um corredor só, que dá a volta por fora e fecha até o meio. Não
  há escolha de rota; mede o pior caso da heurística.
- **Quatro salas**: salas 3×3 separadas pela linha 3 e pela coluna 3, com uma
  porta em cada parede: (1,3), (3,1), (3,5) e (5,3).
- **Rio com ponte**: nenhuma parede. O rio (colunas 2 e 3) só tem ponte na
  linha 6; as faixas de lama deixam um único caminho mais barato.

| # | Nível | Labirinto | Entrada (l, c) | Saída (l, c) | Por que é deste nível |
|---|---|---|---|---|---|
| 1 | Fácil | Três rotas | (1, 0) | (3, 1) | Reta curta, só chão (custo 1). A heurística acerta exatamente. |
| 2 | Fácil | Três rotas | (1, 0) | (0, 4) | Curto, com uma lama no caminho; as outras rotas são muito mais caras. |
| 3 | Médio | Três rotas | (4, 0) | (0, 3) | Mais longo, duas lamas, 4 rotas possíveis. |
| 4 | Médio | Três rotas | (4, 3) | (3, 4) | Saída logo atrás de uma parede: Manhattan diz 2, o caminho real tem 8 passos e passa por água. |
| 5 | Difícil | Três rotas | (1, 0) | (6, 6) | Labirinto inteiro, 3 rotas (custos 19, 21, 25). A rota mais curta (11 passos) custa 21; a ótima tem 13 passos. |
| 6 | Difícil | Três rotas | (2, 4) | (5, 4) | Começa num beco com água; Manhattan diz 3. A rota mais curta (11 passos) custa 27; a ótima tem 13 passos e custa 25. |
| 7 | Médio | Espiral | (0, 0) | (4, 2) | Rota única, mas Manhattan diz 6 e o caminho real tem 30 passos (custo 38): o A\* percorre a espiral inteira. |
| 8 | Médio | Quatro salas | (1, 1) | (5, 5) | Duas rotas de 8 passos (porta de cima ou de baixo). A de cima passa por lama e água e custa 14; a de baixo custa 12. |
| 9 | Difícil | Rio com ponte | (3, 0) | (3, 6) | Sem paredes. Atravessar o rio a nado (6 passos) custa 14; dar a volta pela ponte (12 passos) custa 12. |

### Gabarito

Valores ótimos calculados à parte (o caminho ótimo é único em todos). O A*
tem de achar exatamente este custo e esta profundidade; se não achar, há bug.

| # | Custo ótimo | Profundidade (movimentos) | Caminho ótimo |
|---|---|---|---|
| 1 | 3 | 3 | (1,0) (1,1) (2,1) (3,1) |
| 2 | 7 | 5 | (1,0) (1,1) (0,1) (0,2) (0,3) (0,4) |
| 3 | 11 | 7 | (4,0) (4,1) (3,1) (2,1) (1,1) (0,1) (0,2) (0,3) |
| 4 | 14 | 8 | (4,3) (4,2) (4,1) (3,1) (2,1) (2,2) (2,3) (2,4) (3,4) |
| 5 | 19 | 13 | (1,0) (1,1) (2,1) (3,1) (4,1) (4,0) (5,0) (6,0) (6,1) (6,2) (6,3) (6,4) (6,5) (6,6) |
| 6 | 25 | 13 | (2,4) (2,3) (2,2) (2,1) (3,1) (4,1) (4,0) (5,0) (6,0) (6,1) (6,2) (6,3) (6,4) (5,4) |
| 7 | 38 | 30 | (0,0) → (0,6) → (6,6) → (6,0) → (2,0) → (2,4) → (4,4) → (4,2), sempre em linha reta entre esses pontos |
| 8 | 12 | 8 | (1,1) (2,1) (3,1) (4,1) (4,2) (5,2) (5,3) (5,4) (5,5) |
| 9 | 12 | 12 | (3,0) (3,1) (4,1) (5,1) (6,1) (6,2) (6,3) (6,4) (5,4) (4,4) (3,4) (3,5) (3,6) |

## Resultados

Saída da opção 10 do menu ("Rodar todos os cenarios"). Rodado 11 vezes; o tempo
é a mediana. Os nós, a profundidade e o custo não mudam; o tempo varia até
0,003 ms.

| # | Achou? | Tempo (ms) | Nós expandidos | Profundidade (movimentos) | Custo total | Bate com o gabarito? |
|---|---|---|---|---|---|---|
| 1 | Sim | 0,008 | 3 | 3 | 3 | Sim |
| 2 | Sim | 0,005 | 5 | 5 | 7 | Sim |
| 3 | Sim | 0,008 | 11 | 7 | 11 | Sim |
| 4 | Sim | 0,007 | 12 | 8 | 14 | Sim |
| 5 | Sim | 0,010 | 24 | 13 | 19 | Sim |
| 6 | Sim | 0,011 | 23 | 13 | 25 | Sim |
| 7 | Sim | 0,010 | 30 | 30 | 38 | Sim |
| 8 | Sim | 0,015 | 23 | 8 | 12 | Sim |
| 9 | Sim | 0,019 | 20 | 12 | 12 | Sim |

Dados extras para a discussão crítica (não são das 4 métricas):

| # | h(entrada) | Custo real | Nós criados (malloc) |
|---|---|---|---|
| 1 | 3 | 3 | 6 |
| 2 | 5 | 7 | 7 |
| 3 | 7 | 11 | 16 |
| 4 | 2 | 14 | 17 |
| 5 | 11 | 19 | 27 |
| 6 | 5 | 25 | 27 |
| 7 | 6 | 38 | 31 |
| 8 | 8 | 12 | 33 |
| 9 | 6 | 12 | 37 |

Em todos os cenários o caminho impresso é igual ao do gabarito.

Teste de "sem solução" (feito numa cópia do labirinto, fora do repo): fechando
com paredes as células (0,5), (1,6) e (6,5), a saída (6,6) fica isolada. O A*
expande as 24 células alcançáveis, a fila esvazia e o programa imprime "Nao
existe caminho da entrada ate a saida", sem vazamento de memória (testado com
`-fsanitize=address`).

## Observações

<!-- O que chamou atenção: o caminho desviou de água/lama? Algum cenário
     expandiu muito mais nós que o esperado? Isso alimenta a discussão crítica. -->

Pontos para conferir ao rodar:

- **Cenários 5 e 6:** o A* tem de escolher a rota de 13 passos, não a de 11.
  Se a profundidade sair 11, o custo do terreno não está entrando no g(n).
- **Cenário 4:** a heurística erra muito (diz 2, o real é 14), então devem
  ser expandidos bem mais nós do que a distância sugere.
- **Nós expandidos:** dependem de como a fila desempata f(n) iguais, então
  podem variar entre implementações. Explicar o desempate no relatório.
