# Análise Experimental: Medições x Teoria

Dados gerados com `make bench` (compilação `-O2`) e salvos em
`docs/resultados.csv`. Cada tempo é a média de 5 execuções sobre a mesma
entrada (semente fixa `srand(42)`), medindo apenas a ordenação com `clock()`.

## 1. Critério de contagem

**Comparações:** apenas comparações entre dois valores do vetor
(nunca as condições de laço como `i < n`).

**Trocas:**

| Algoritmo | O que conta como "troca" |
|---|---|
| Bubble | Troca de dois elementos vizinhos |
| Selection | Troca do mínimo com a posição `i` (só quando `min != i`) |
| Insertion | Movimentação: cada deslocamento `v[j+1] = v[j]` + a inserção da chave quando ela muda de lugar |
| Merge | Movimentação: cada cópia de elemento para o vetor auxiliar e de volta |
| Quick | Troca de dois elementos na partição (só quando `i != j`) |
| Heap | Troca de dois elementos (raiz com o fim e durante o `peneirar`) |

## 2. Tabela-resumo (entrada aleatória)

| Algoritmo | n = 1.000 | n = 10.000 | n = 50.000 | n = 500.000 |
|---|---|---|---|---|
| Bubble | 2,838 ms | 297,535 ms | 10.070,904 ms | (não executado) |
| Selection | 1,859 ms | 193,763 ms | 4.301,651 ms | (não executado) |
| Insertion | 0,301 ms | 28,989 ms | 588,284 ms | (não executado) |
| Merge | 0,070 ms | 1,376 ms | 9,149 ms | 74,107 ms |
| Quick | 0,066 ms | 1,043 ms | 8,589 ms | 67,306 ms |
| Heap | 0,086 ms | 1,113 ms | 10,041 ms | 91,122 ms |

Com n = 50.000 e entrada aleatória, o Quick Sort (8,589 ms) foi cerca de
**1.170 vezes** mais rápido que o Bubble Sort (10.070,904 ms).

## 3. Crescimento: O(n²) x O(n log n)

**Básicos, O(n²):** quando n aumenta 5 vezes (10.000 para 50.000), o
custo deve aumentar 5² = **25 vezes**.

| Algoritmo | Razão das comparações | Razão do tempo |
|---|---|---|
| Bubble | 25,0x | 33,8x |
| Selection | 25,0x | 22,2x |
| Insertion | 25,2x | 20,3x |

Os três têm dois laços aninhados: para cada elemento, percorrem
uma parte do resto do vetor, o que dá da ordem de n²/2 operações.
As comparações confirmam exatamente o fator 25.

**Avançados, O(n log n):** quando n aumenta 10 vezes (50.000 para
500.000), o custo deve aumentar 10 × log₂(500.000)/log₂(50.000) ≈ **12,1 vezes**.

| Algoritmo | Razão das comparações | Razão do tempo |
|---|---|---|
| Merge | 12,3x | 8,1x |
| Quick | 11,7x | 7,8x |
| Heap | 12,3x | 9,1x |

Os três dividem o problema em log n níveis (metades no Merge e no
Quick, altura da árvore no Heap), com trabalho proporcional a n por
nível. Novamente, as comparações batem com a teoria (~12x).

## 4. Influência do tipo de entrada

### Insertion Sort em entrada já ordenada
É o **melhor caso, O(n)**: cada elemento faz **uma** comparação com o
anterior e para (`break`), sem nenhuma movimentação. Com n = 50.000:
49.999 comparações (n − 1), 0 movimentações e **0,075 ms**, contra
588,284 ms na entrada aleatória (cerca de 7.800 vezes mais rápido).
Na entrada decrescente (pior caso) o tempo dobra em relação à aleatória
(1.147,945 ms), assim como as comparações (de ≈ n²/4 para ≈ n²/2).

### Bubble Sort nos três tipos (n = 50.000)
| Entrada | Comparações | Trocas | Tempo |
|---|---|---|---|
| Crescente | 49.999 | 0 | 0,057 ms |
| Aleatória | 1.249.968.214 | 625.788.611 | 10.070,904 ms |
| Decrescente | 1.249.975.000 | 1.249.975.000 | 11.694,804 ms |

- **Crescente:** a variável `trocou` encerra o algoritmo após uma única
  passada sem trocas, o que dá O(n).
- **Aleatória e decrescente:** praticamente o mesmo número de comparações,
  mas a decrescente troca em **toda** comparação (o dobro de trocas),
  por isso é o pior caso.

### Quick Sort nos três tipos (n = 500.000)
| Entrada | Comparações | Trocas | Tempo |
|---|---|---|---|
| Aleatória | 12.982.753 | 2.249.014 | 67,306 ms |
| Crescente | 9.524.304 | 0 | 8,949 ms |
| Decrescente | 9.524.321 | 250.000 | 10,141 ms |

Com a **mediana de três**, em entradas ordenadas o pivô escolhido é
exatamente o valor do meio, o que divide o vetor em duas metades
perfeitas. Por isso as entradas ordenadas foram as mais rápidas: 0 trocas
na crescente e n/2 = 250.000 na decrescente (cada par simétrico trocado
uma vez). Com pivô fixo no primeiro ou no último elemento, essas mesmas
entradas seriam o **pior caso O(n²)**, com recursão de profundidade n.

### Selection Sort: indiferente à entrada
Faz sempre n(n−1)/2 = 1.249.975.000 comparações com n = 50.000, em
qualquer entrada, pois sempre percorre todo o resto do vetor para achar o
mínimo. Os tempos foram praticamente iguais nos três tipos (4.229 a
4.324 ms). Só as trocas mudam: 0 na crescente, 25.000 (n/2) na
decrescente e 49.983 (≈ n) na aleatória.

### Merge e Heap
- **Merge:** o número de movimentações é **idêntico** nos três tipos
  (18.951.424 com n = 500.000), pois ele sempre copia tudo para o auxiliar
  e de volta. Nas entradas ordenadas, as comparações caem quase pela
  metade, porque uma das metades se esgota antes durante a intercalação.
- **Heap:** é o menos sensível à entrada (de 52,769 ms a 91,122 ms com
  n = 500.000) e faz mais comparações que os outros avançados
  (17.397.036 contra 12.982.753 do Quick na entrada aleatória).

## 5. Resultados que não bateram com a teoria

**1. O tempo não cresceu na mesma proporção que as comparações.**
As comparações seguiram a teoria quase exatamente (25x e ~12x), mas os
tempos não: o Bubble cresceu 33,8x (acima de 25x) e os avançados
cresceram só 7,8x a 9,1x (abaixo de 12,1x).
*Hipótese:* o tempo real não depende só do número de operações.
(a) **Memória cache:** com n = 10.000 o vetor ocupa ~39 KB e cabe quase
todo no cache L1. Com n = 50.000 ocupa ~195 KB e passa a depender
do L2, que é mais lento. Isso pode explicar o Bubble acima de 25x.
(b) **Medições curtas:** com n = 50.000 os avançados levam menos de 10 ms.
Nessa escala pesam o custo fixo de cada execução e o processador
ainda ajustando a frequência (turbo), o que "infla" o tempo menor
e reduz a razão calculada.

**2. Bubble e Insertion têm a mesma complexidade, mas o Insertion foi
~17 vezes mais rápido** (588,284 ms contra 10.070,904 ms, aleatório,
n = 50.000).
*Explicação:* os dois "movem" praticamente a mesma quantidade de elementos
(cerca de 625 milhões, que é o número de pares fora de ordem do vetor).
Mas o Bubble faz o dobro de comparações (1,25 bilhão contra 626 milhões)
e cada troca custa 3 escritas na memória (usa `aux`), enquanto o
deslocamento do Insertion custa só 1. A notação O(n²) ignora essas
constantes, mas elas aparecem no tempo real.

**3. O Selection foi ~2,3 vezes mais rápido que o Bubble com as mesmas
comparações** (4.301,651 contra 10.070,904 ms).
*Explicação:* mesmo motivo. O Selection faz no máximo n − 1 trocas
(49.983), enquanto o Bubble fez 625 milhões.

**4. O Merge levou tempos diferentes nas entradas, mesmo com o mesmo
número de movimentações** (74,107 ms aleatória contra 19,122 ms crescente).
*Hipótese:* além de fazer menos comparações, na entrada ordenada a
condição `v[i] <= v[j]` tem resultado previsível, e o processador
acerta a **previsão de desvio** (branch prediction) quase sempre. Na
entrada aleatória ele erra com frequência e precisa descartar trabalho.

## 6. Conclusão

- **Melhor desempenho geral:** Quick Sort, o mais rápido na entrada
  aleatória com n = 500.000 (67,306 ms), seguido do Merge (74,107 ms) e
  do Heap (91,122 ms).
- **Entre os básicos:** o Insertion Sort é o melhor, e é imbatível em
  entradas já ordenadas ou quase ordenadas (O(n)).
- **Pior desempenho:** Bubble Sort, sobretudo na entrada decrescente.
- **Teoria x prática:** o número de comparações seguiu a complexidade
  teórica quase exatamente. O tempo seguiu a tendência geral, mas
  sofreu influência de fatores que a notação O ignora: constantes
  (custo de cada troca), cache e previsão de desvio.