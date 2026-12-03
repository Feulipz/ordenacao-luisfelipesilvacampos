# Trabalho Prático: Algoritmos de Ordenação em C

**Disciplina:** Estrutura de Dados
**Aluno:** Luís Felipe Silva Campos

Implementação, teste e análise experimental de 6 algoritmos de ordenação em C11:

| Categoria | Algoritmos |
|---|---|
| Básicos (O(n²)) | Bubble Sort, Selection Sort, Insertion Sort |
| Avançados (O(n log n)) | Merge Sort, Quick Sort (mediana de três), Heap Sort |

Todos contam **comparações** e **trocas** pela struct `Metricas` (`src/metricas.h`).

> **Observação:** trabalho realizado individualmente, com autorização do
> professor (concedida em [PREENCHER: DD/MM/AAAA]).

**Vídeo de apresentação:** [PREENCHER: link do YouTube]

---

## Requisitos

Linux (ou WSL no Windows) com:

```bash
sudo apt install build-essential cppcheck
```

(`build-essential` inclui gcc, make, gcov e gprof.)

## Compilação e execução

```bash
make                       # compila o programa principal (sort_main)
./sort_main 10000          # roda os 6 algoritmos com n = 10.000
./sort_main 50000 quick    # roda só o Quick Sort com n = 50.000
```

Algoritmos aceitos: `bubble`, `selection`, `insertion`, `merge`, `quick`, `heap`.
O vetor é aleatório com semente fixa (`srand(42)`). A saída mostra tempo,
comparações e trocas de cada algoritmo.

## Comandos do Makefile

| Comando | O que faz | Saída |
|---|---|---|
| `make test` | Roda os 28 testes automatizados | Terminal (PASSOU/FALHOU) |
| `make bench` | Benchmark completo (leva alguns minutos) | `docs/resultados.csv` |
| `make coverage` | Cobertura de código com gcov | `docs/gcov/` |
| `make profile` | Profiling com gprof (n = 50.000) | `docs/perfil_bruto.txt` |
| `make profile N=2000000 ALG=heap` | Profiling de um algoritmo específico | `docs/perfil_bruto.txt` |
| `make cppcheck` | Análise estática | `docs/cppcheck_bruto.txt` |
| `make clean` | Apaga executáveis e arquivos intermediários | — |

Verificação completa:

```bash
make clean && make all && make test && make coverage && make bench && make profile && make cppcheck
```

## Estrutura do repositório

```
├── Makefile
├── src/
│   ├── basicos/        # bubble.c, selection.c, insertion.c
│   ├── avancados/      # merge.c, quick.c, heap.c
│   ├── metricas.h      # struct Metricas
│   ├── ordenacao.h     # protótipos dos 6 algoritmos
│   ├── main.c          # ponto de entrada (aceita n e algoritmo)
│   └── bench.c         # benchmark que gera o CSV
├── tests/
│   └── test_basic.c    # testes automatizados
└── docs/               # relatórios e análises
```

## Resultados e documentação

| Documento | Conteúdo |
|---|---|
| [docs/analise.md](docs/analise.md) | Análise experimental: medições x teoria de complexidade |
| [docs/resultados.csv](docs/resultados.csv) | Dados brutos do benchmark |
| [docs/cobertura.md](docs/cobertura.md) | Cobertura gcov (≥ 94% em todos os algoritmos) |
| [docs/perfil.md](docs/perfil.md) | Interpretação do profiling gprof |
| [docs/cppcheck.md](docs/cppcheck.md) | Análise estática (sem problemas apontados) |
| [docs/uso-ia.md](docs/uso-ia.md) | Transparência sobre o uso de IA |

## Qualidade

- Compilação com `-Wall -Wextra -std=c11` **sem warnings**.
- 28 testes automatizados passando (`make test`).
- Cobertura de linhas: 100% em 5 dos 6 algoritmos e 94,12% no `merge.c`
  (as linhas não cobertas são o tratamento de falha do `malloc`).
- cppcheck sem nenhum apontamento.