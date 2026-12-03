#include <stdio.h>
#include <stdlib.h>
#include "../src/metricas.h"

/* ---- Protótipos (as funções estão em src/basicos/ e src/avancados/) ---- */
void bubbleSort(int v[], int n, Metricas *m);
void selectionSort(int v[], int n, Metricas *m);
void insertionSort(int v[], int n, Metricas *m);
void mergeSort(int v[], int n, Metricas *m);
void quickSort(int v[], int n, Metricas *m);
void heapSort(int v[], int n, Metricas *m);

static int falhas = 0;   /* contador de testes que falharam */

/* Confere se o vetor está em ordem crescente */
static int estaOrdenado(const int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (v[i] > v[i + 1]) {
            return 0;    /* achou um par fora de ordem */
        }
    }
    return 1;
}

/* Imprime o resultado e conta a falha */
static void verificar(const char *nome, const int v[], int n) {
    if (estaOrdenado(v, n)) {
        printf("[PASSOU] %s\n", nome);
    } else {
        printf("[FALHOU] %s\n", nome);
        falhas++;
    }
}

/* ---- Testes do Bubble Sort ---- */
static void testarBubble(void) {
    /* Caso 1: aleatório, com valor repetido (5) */
    int a[] = {5, 2, 9, 1, 5, 6};
    Metricas m1 = {0, 0};
    bubbleSort(a, 6, &m1);
    verificar("bubble - aleatorio", a, 6);

    /* Caso 2: já ordenado -> não deve fazer nenhuma troca */
    int b[] = {1, 2, 3, 4, 5};
    Metricas m2 = {0, 0};
    bubbleSort(b, 5, &m2);
    verificar("bubble - ja ordenado", b, 5);
    if (m2.trocas != 0) {
        printf("[FALHOU] bubble - ordenado nao deveria trocar\n");
        falhas++;
    }

    /* Caso 3: invertido (pior caso) */
    int c[] = {5, 4, 3, 2, 1};
    Metricas m3 = {0, 0};
    bubbleSort(c, 5, &m3);
    verificar("bubble - invertido", c, 5);

    /* Caso 4: bordas -> n=0 e n=1 não podem travar */
    int d[] = {42};
    Metricas m4 = {0, 0};
    bubbleSort(d, 0, &m4);
    bubbleSort(d, 1, &m4);
    verificar("bubble - n=0 e n=1", d, 1);
}

/* ---- Testes do Selection Sort ---- */
static void testarSelection(void) {
    /* Caso 1: aleatório, com valor repetido (5) */
    int a[] = {5, 2, 9, 1, 5, 6};
    Metricas m1 = {0, 0};
    selectionSort(a, 6, &m1);
    verificar("selection - aleatorio", a, 6);

    /* Caso 2: já ordenado -> sempre n(n-1)/2 comparações (n=5: 10) e 0 trocas */
    int b[] = {1, 2, 3, 4, 5};
    Metricas m2 = {0, 0};
    selectionSort(b, 5, &m2);
    verificar("selection - ja ordenado", b, 5);
    if (m2.comparacoes != 10 || m2.trocas != 0) {
        printf("[FALHOU] selection - metricas no ordenado (comp=%lu, trocas=%lu)\n",
               m2.comparacoes, m2.trocas);
        falhas++;
    }

    /* Caso 3: invertido */
    int c[] = {5, 4, 3, 2, 1};
    Metricas m3 = {0, 0};
    selectionSort(c, 5, &m3);
    verificar("selection - invertido", c, 5);

    /* Caso 4: bordas -> n=0 e n=1 não podem travar */
    int d[] = {42};
    Metricas m4 = {0, 0};
    selectionSort(d, 0, &m4);
    selectionSort(d, 1, &m4);
    verificar("selection - n=0 e n=1", d, 1);
}

/* ---- Testes do Insertion Sort ---- */
static void testarInsertion(void) {
    /* Caso 1: aleatório, com valor repetido (5) */
    int a[] = {5, 2, 9, 1, 5, 6};
    Metricas m1 = {0, 0};
    insertionSort(a, 6, &m1);
    verificar("insertion - aleatorio", a, 6);

    /* Caso 2: já ordenado -> melhor caso: n-1 comparações (n=5: 4) e 0 movimentações */
    int b[] = {1, 2, 3, 4, 5};
    Metricas m2 = {0, 0};
    insertionSort(b, 5, &m2);
    verificar("insertion - ja ordenado", b, 5);
    if (m2.comparacoes != 4 || m2.trocas != 0) {
        printf("[FALHOU] insertion - metricas no ordenado (comp=%lu, trocas=%lu)\n",
               m2.comparacoes, m2.trocas);
        falhas++;
    }

    /* Caso 3: invertido (pior caso) */
    int c[] = {5, 4, 3, 2, 1};
    Metricas m3 = {0, 0};
    insertionSort(c, 5, &m3);
    verificar("insertion - invertido", c, 5);

    /* Caso 4: bordas -> n=0 e n=1 não podem travar */
    int d[] = {42};
    Metricas m4 = {0, 0};
    insertionSort(d, 0, &m4);
    insertionSort(d, 1, &m4);
    verificar("insertion - n=0 e n=1", d, 1);
}

/* ---- Testes do Merge Sort ---- */
static void testarMerge(void) {
    /* Caso 1: aleatório, com valor repetido (5) */
    int a[] = {5, 2, 9, 1, 5, 6};
    Metricas m1 = {0, 0};
    mergeSort(a, 6, &m1);
    verificar("merge - aleatorio", a, 6);

    /* Caso 2: já ordenado */
    int b[] = {1, 2, 3, 4, 5};
    Metricas m2 = {0, 0};
    mergeSort(b, 5, &m2);
    verificar("merge - ja ordenado", b, 5);

    /* Caso 3: invertido */
    int c[] = {5, 4, 3, 2, 1};
    Metricas m3 = {0, 0};
    mergeSort(c, 5, &m3);
    verificar("merge - invertido", c, 5);

    /* Caso 4: bordas -> n=0 e n=1 não podem travar */
    int d[] = {42};
    Metricas m4 = {0, 0};
    mergeSort(d, 0, &m4);
    mergeSort(d, 1, &m4);
    verificar("merge - n=0 e n=1", d, 1);

    /* Caso 5: vetor grande (10.000 valores) -> testa a recursão e o malloc */
    int n = 10000;
    int *g = malloc((size_t)n * sizeof(int));
    if (g != NULL) {
        srand(42);
        for (int i = 0; i < n; i++) {
            g[i] = rand() % 1000;
        }
        Metricas m5 = {0, 0};
        mergeSort(g, n, &m5);
        verificar("merge - aleatorio n=10000", g, n);
        free(g);
    }
}

/* ---- Testes do Quick Sort ---- */
static void testarQuick(void) {
    /* Caso 1: aleatório, com valor repetido (5) */
    int a[] = {5, 2, 9, 1, 5, 6};
    Metricas m1 = {0, 0};
    quickSort(a, 6, &m1);
    verificar("quick - aleatorio", a, 6);

    /* Caso 2: já ordenado (com pivô fixo seria o pior caso) */
    int b[] = {1, 2, 3, 4, 5};
    Metricas m2 = {0, 0};
    quickSort(b, 5, &m2);
    verificar("quick - ja ordenado", b, 5);

    /* Caso 3: invertido */
    int c[] = {5, 4, 3, 2, 1};
    Metricas m3 = {0, 0};
    quickSort(c, 5, &m3);
    verificar("quick - invertido", c, 5);

    /* Caso 4: bordas -> n=0 e n=1 não podem travar */
    int d[] = {42};
    Metricas m4 = {0, 0};
    quickSort(d, 0, &m4);
    quickSort(d, 1, &m4);
    verificar("quick - n=0 e n=1", d, 1);

    /* Caso 5: todos iguais -> a partição não pode entrar em laço infinito */
    int e[] = {7, 7, 7, 7, 7, 7};
    Metricas m5 = {0, 0};
    quickSort(e, 6, &m5);
    verificar("quick - todos iguais", e, 6);

    /* Caso 6: vetor grande já ordenado -> testa a escolha do pivô */
    int n = 10000;
    int *g = malloc((size_t)n * sizeof(int));
    if (g != NULL) {
        for (int i = 0; i < n; i++) {
            g[i] = i;
        }
        Metricas m6 = {0, 0};
        quickSort(g, n, &m6);
        verificar("quick - ordenado n=10000", g, n);
        free(g);
    }
}

/* ---- Testes do Heap Sort ---- */
static void testarHeap(void) {
    /* Caso 1: aleatório, com valor repetido (5) */
    int a[] = {5, 2, 9, 1, 5, 6};
    Metricas m1 = {0, 0};
    heapSort(a, 6, &m1);
    verificar("heap - aleatorio", a, 6);

    /* Caso 2: já ordenado */
    int b[] = {1, 2, 3, 4, 5};
    Metricas m2 = {0, 0};
    heapSort(b, 5, &m2);
    verificar("heap - ja ordenado", b, 5);

    /* Caso 3: invertido */
    int c[] = {5, 4, 3, 2, 1};
    Metricas m3 = {0, 0};
    heapSort(c, 5, &m3);
    verificar("heap - invertido", c, 5);

    /* Caso 4: bordas -> n=0 e n=1 não podem travar */
    int d[] = {42};
    Metricas m4 = {0, 0};
    heapSort(d, 0, &m4);
    heapSort(d, 1, &m4);
    verificar("heap - n=0 e n=1", d, 1);

    /* Caso 5: vetor grande (10.000 valores) */
    int n = 10000;
    int *g = malloc((size_t)n * sizeof(int));
    if (g != NULL) {
        srand(42);
        for (int i = 0; i < n; i++) {
            g[i] = rand() % 1000;
        }
        Metricas m5 = {0, 0};
        heapSort(g, n, &m5);
        verificar("heap - aleatorio n=10000", g, n);
        free(g);
    }
}

int main(void) {
    testarBubble();
    testarSelection();
    testarInsertion();
    testarMerge();
    testarQuick();
    testarHeap();

    if (falhas > 0) {
        printf("\n%d teste(s) FALHARAM\n", falhas);
        return EXIT_FAILURE;   /* != 0: avisa que algo deu errado */
    }
    printf("\nTodos os testes PASSARAM\n");
    return EXIT_SUCCESS;       /* 0: tudo certo */
}