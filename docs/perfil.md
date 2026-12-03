# Profiling de Desempenho (gprof)

Gerado com `make profile` (compilação `-O0 -pg`, n = 50.000, todos os algoritmos).
Relatório completo em `docs/perfil_bruto.txt`.

## Flat profile (resumo)
| Função | % do tempo | Tempo (s) | Chamadas |
|---|---|---|---|
| bubbleSort | 68,93% | 10,03 | 1 |
| selectionSort | 16,98% | 2,47 | 1 |
| insertionSort | 13,68% | 1,99 | 1 |
| peneirar (Heap) | 0,14% | 0,02 | 74.999 |
| medianaDeTres (Quick) | 0,14% | 0,02 | 45.288 |
| intercalar (Merge) | 0,07% | 0,01 | 49.999 |
| quickRec (Quick) | 0,07% | 0,01 | 1 |

Tempo total amostrado: 14,55 s.

## Interpretação
- Os três algoritmos básicos (O(n²)) somam cerca de 99,6% do tempo de
  execução. O Bubble Sort é o maior gargalo (68,93%), cerca de 4 vezes
  o Selection Sort: além de fazer o mesmo número de comparações, ele
  realiza muitas trocas, enquanto o Selection faz no máximo n − 1.
- Os avançados (O(n log n)) aparecem com no máximo 0,14% cada. Com
  n = 50.000 eles terminam em poucos milissegundos, perto da resolução
  de 10 ms do gprof, por isso suas funções somam só algumas amostras.
- O número de chamadas das funções auxiliares confirma a teoria:
  - `intercalar` foi chamada 49.999 vezes = n − 1 (uma por intercalação).
  - `peneirar` foi chamada 74.999 vezes = n/2 (25.000, construção do heap)
    + n − 1 (49.999, fase de extração).

## Perfil individual do Heap Sort (n = 2.000.000)
Comando: `make profile N=2000000 ALG=heap` (saída em `docs/perfil_heap.txt`).

| Função | % do tempo | Chamadas |
|---|---|---|
| peneirar | 79,89% | 2.999.999 |
| trocar | 13,22% | 40.096.739 |
| heapSort | 0,00% | 1 |

- `peneirar` concentra o trabalho do algoritmo. O número de chamadas bate
  com a teoria: n/2 = 1.000.000 na construção do heap + (n − 1) = 1.999.999
  na fase de extração = 2.999.999.
- O número de chamadas de `trocar` é idêntico ao total de trocas contado
  pela struct Metricas (40.096.739), o que confirma a contagem.
- `heapSort` em si quase não consome tempo: apenas coordena as duas fases.