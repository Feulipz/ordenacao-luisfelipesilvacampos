/*
 * src/bench.c - benchmark (gera o CSV da análise experimental)
 *
 * Matriz de experimentos (especificação do trabalho):
 *   - Tamanhos: 1.000, 5.000, 10.000 e 50.000 para todos os algoritmos;
 *               500.000 só para os avançados (merge, quick, heap).
 *   - Tipos de entrada: aleatorio, crescente, decrescente.
 *   - 5 repetições por combinação; o tempo registrado é a MÉDIA.
 *   - Semente fixa srand(42) para reprodutibilidade.
 *   - clock() mede só a ordenação (não a geração nem a cópia).
 *
 * Saída (stdout), em CSV:
 *   algoritmo,tipo,n,tempo_ms,comparacoes,trocas
 * Mensagens de progresso vão para stderr, para não sujar o CSV.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ordenacao.h"

#define REPETICOES 5

typedef struct {
    const char *nome;
    void (*funcao)(int v[], int n, Metricas *m);
    int avancado;               /* 1 = também roda com n = 500.000 */
} Algoritmo;

static const Algoritmo ALGORITMOS[] = {
    {"bubble",    bubbleSort,    0},
    {"selection", selectionSort, 0},
    {"insertion", insertionSort, 0},
    {"merge",     mergeSort,     1},
    {"quick",     quickSort,     1},
    {"heap",      heapSort,      1},
};
static const int NUM_ALGORITMOS = sizeof(ALGORITMOS) / sizeof(ALGORITMOS[0]);

static const int TAMANHOS[] = {1000, 5000, 10000, 50000, 500000};
static const int NUM_TAMANHOS = sizeof(TAMANHOS) / sizeof(TAMANHOS[0]);
#define N_SO_AVANCADOS 500000

static const char *TIPOS[] = {"aleatorio", "crescente", "decrescente"};
static const int NUM_TIPOS = sizeof(TIPOS) / sizeof(TIPOS[0]);

/* Preenche v conforme o tipo de entrada (0, 1 ou 2) */
static void gerarVetor(int v[], int n, int tipo) {
    if (tipo == 0) {                    /* aleatorio */
        srand(42);
        for (int i = 0; i < n; i++) v[i] = rand();
    } else if (tipo == 1) {             /* crescente */
        for (int i = 0; i < n; i++) v[i] = i;
    } else {                            /* decrescente */
        for (int i = 0; i < n; i++) v[i] = n - i;
    }
}

static int estaOrdenado(const int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (v[i] > v[i + 1]) return 0;
    }
    return 1;
}

int main(void) {
    int nMax = TAMANHOS[NUM_TAMANHOS - 1];
    int *original = malloc((size_t)nMax * sizeof(int));
    int *v = malloc((size_t)nMax * sizeof(int));
    if (original == NULL || v == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente\n");
        free(original);
        free(v);
        return EXIT_FAILURE;
    }

    printf("algoritmo,tipo,n,tempo_ms,comparacoes,trocas\n");

    for (int a = 0; a < NUM_ALGORITMOS; a++) {
        const Algoritmo *alg = &ALGORITMOS[a];

        for (int t = 0; t < NUM_TIPOS; t++) {
            for (int s = 0; s < NUM_TAMANHOS; s++) {
                int n = TAMANHOS[s];
                if (n == N_SO_AVANCADOS && !alg->avancado) {
                    continue;           /* básicos não rodam com 500.000 */
                }

                fprintf(stderr, "Rodando %-9s %-11s n=%d...\n", alg->nome, TIPOS[t], n);
                gerarVetor(original, n, t);

                double somaMs = 0.0;
                Metricas m = {0, 0};

                for (int r = 0; r < REPETICOES; r++) {
                    memcpy(v, original, (size_t)n * sizeof(int));
                    m.comparacoes = 0;
                    m.trocas = 0;

                    clock_t inicio = clock();       /* mede SÓ a ordenação */
                    alg->funcao(v, n, &m);
                    clock_t fim = clock();
                    somaMs += 1000.0 * (double)(fim - inicio) / CLOCKS_PER_SEC;

                    if (!estaOrdenado(v, n)) {
                        fprintf(stderr, "ERRO: %s nao ordenou (%s, n=%d)\n",
                                alg->nome, TIPOS[t], n);
                        free(original);
                        free(v);
                        return EXIT_FAILURE;
                    }
                }

                /* Mesma entrada em todas as repetições: comparações e trocas
                   são iguais; o tempo varia, por isso usamos a média. */
                printf("%s,%s,%d,%.3f,%lu,%lu\n", alg->nome, TIPOS[t], n,
                       somaMs / REPETICOES, m.comparacoes, m.trocas);
                fflush(stdout);
            }
        }
    }

    free(original);
    free(v);
    return EXIT_SUCCESS;
}