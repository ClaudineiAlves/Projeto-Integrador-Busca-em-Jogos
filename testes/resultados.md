# Cenários e resultados do A*

<!--
  Preencher depois de rodar o programa. Esta tabela vai direto para o relatório
  ("Tabela de Resultados"). Mínimo de 5 cenários, de complexidade crescente.
  Use sempre a mesma versão do código para todos os cenários e anote qual foi
  (hash do commit), para os números serem reproduzíveis.
-->

Versão do código (commit): `TODO`
Máquina / compilador usados para medir o tempo: `TODO`

## Cenários

<!-- Descreva cada cenário: onde ficam a entrada e a saída e o que o torna
     mais difícil que o anterior (distância, paredes, lama/água no caminho). -->

Todos usam o mesmo labirinto 7×7 de `src/labirinto.h`; muda só a entrada e a
saída (tabela `cenarios` em `src/cenarios.h`).

| # | Nível | Labirinto | Entrada (l, c) | Saída (l, c) | Por que é deste nível |
|---|---|---|---|---|---|
| 1 | Fácil | 7×7 | (1, 0) | (3, 1) | Reta curta, só chão (custo 1). A heurística acerta exatamente. |
| 2 | Fácil | 7×7 | (1, 0) | (0, 4) | Curto, com uma lama no caminho; as outras rotas são muito mais caras. |
| 3 | Médio | 7×7 | (4, 0) | (0, 3) | Mais longo, duas lamas, 4 rotas possíveis. |
| 4 | Médio | 7×7 | (4, 3) | (3, 4) | Saída logo atrás de uma parede: Manhattan diz 2, o caminho real tem 8 passos e passa por água. |
| 5 | Difícil | 7×7 | (1, 0) | (6, 6) | Labirinto inteiro, 3 rotas (custos 19, 21, 25). A rota mais curta (11 passos) custa 21; a ótima tem 13 passos. |
| 6 | Difícil | 7×7 | (2, 4) | (5, 4) | Começa num beco com água; Manhattan diz 3. A rota mais curta (11 passos) custa 27; a ótima tem 13 passos e custa 25. |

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

## Resultados

| # | Achou? | Tempo (ms) | Nós expandidos | Profundidade (movimentos) | Custo total |
|---|---|---|---|---|---|
| 1 | | | | | |
| 2 | | | | | |
| 3 | | | | | |
| 4 | | | | | |
| 5 | | | | | |
| 6 | | | | | |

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
