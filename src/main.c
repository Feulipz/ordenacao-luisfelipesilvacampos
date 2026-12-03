/*
 * src/main.c - ponto de entrada
 *
 * Uso: ./sort_main <n> [bubble|selection|insertion|merge|quick|heap]
 *   - Gera um vetor aleatório de n elementos (semente fixa: srand(42)).
 *   - Sem o 2º argumento, roda os 6 algoritmos, cada um sobre uma cópia
 *     do MESMO vetor.
 *   - Com o 2º argumento, roda só o algoritmo indicado.
 *   - Imprime tempo (clock()), comparações e trocas de cada execução.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ordenacao.h"

/* Associa o nome digitado na linha de comando à função de ordenação */
typedef struct {
    const char *nome;
    void (*funcao)(int v[], int n, Metricas *m);
} Algoritmo;

static const Algoritmo ALGORITMOS[] = {
    {"bubble",    bubbleSort},
    {"selection", selectionSort},
    {"insertion", insertionSort},
    {"merge",     mergeSort},
    {"quick",     quickSort},
    {"heap",      heapSort},
};
static const int NUM_ALGORITMOS = sizeof(ALGORITMOS) / sizeof(ALGORITMOS[0]);

static void uso(const char *programa) {
    fprintf(stderr, "Uso: %s <n> [bubble|selection|insertion|merge|quick|heap]\n",
            programa);
}

/* Confere se o vetor terminou em ordem crescente */
static int estaOrdenado(const int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (v[i] > v[i + 1]) {
            return 0;
        }
    }
    return 1;
}

/* Copia o vetor original, ordena a cópia e imprime as métricas */
static void executar(const Algoritmo *alg, const int original[], int n) {
    int *v = malloc((size_t)n * sizeof(int));
    if (v == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente\n");
        return;
    }
    memcpy(v, original, (size_t)n * sizeof(int));

    Metricas m = {0, 0};
    clock_t inicio = clock();           /* mede SÓ a ordenação */
    alg->funcao(v, n, &m);
    clock_t fim = clock();
    double tempo_ms = 1000.0 * (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("%-10s tempo=%10.3f ms  comparacoes=%12lu  trocas=%12lu  %s\n",
           alg->nome, tempo_ms, m.comparacoes, m.trocas,
           estaOrdenado(v, n) ? "[ordenado]" : "[ERRO: nao ordenado]");
    free(v);
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 3) {
        uso(argv[0]);
        return EXIT_FAILURE;
    }

    /* Lê n e valida (strtol detecta texto inválido como "abc") */
    char *resto;
    long n = strtol(argv[1], &resto, 10);
    if (*resto != '\0' || n <= 0 || n > 100000000L) {
        fprintf(stderr, "Erro: n deve ser um inteiro positivo\n");
        uso(argv[0]);
        return EXIT_FAILURE;
    }

    /* Se veio o 2º argumento, procura o algoritmo pelo nome */
    const Algoritmo *escolhido = NULL;
    if (argc == 3) {
        for (int i = 0; i < NUM_ALGORITMOS; i++) {
            if (strcmp(argv[2], ALGORITMOS[i].nome) == 0) {
                escolhido = &ALGORITMOS[i];
            }
        }
        if (escolhido == NULL) {
            fprintf(stderr, "Erro: algoritmo '%s' desconhecido\n", argv[2]);
            uso(argv[0]);
            return EXIT_FAILURE;
        }
    }

    /* Gera o vetor aleatório com semente fixa (reprodutível) */
    int *original = malloc((size_t)n * sizeof(int));
    if (original == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente\n");
        return EXIT_FAILURE;
    }
    srand(42);
    for (long i = 0; i < n; i++) {
        original[i] = rand();
    }

    printf("n = %ld\n", n);
    if (escolhido != NULL) {
        executar(escolhido, original, (int)n);
    } else {
        for (int i = 0; i < NUM_ALGORITMOS; i++) {
            executar(&ALGORITMOS[i], original, (int)n);
        }
    }

    free(original);
    return EXIT_SUCCESS;
}