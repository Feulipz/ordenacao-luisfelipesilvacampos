#include <stdio.h>
#include <stdlib.h>
#include "../metricas.h"

/*
 * Merge Sort
 * Divide o vetor ao meio, ordena cada metade recursivamente e
 * intercala (merge) as duas metades ordenadas usando um vetor auxiliar.
 *
 * Critério de "trocas" (movimentações): cada cópia de um elemento para o
 * auxiliar e de volta para v conta 1.
 */

/* Intercala v[ini..meio] e v[meio+1..fim], ambos já ordenados */
static void intercalar(int v[], int aux[], int ini, int meio, int fim, Metricas *m) {
    int i = ini, j = meio + 1, k = ini;

    while (i <= meio && j <= fim) {
        m->comparacoes++;
        if (v[i] <= v[j]) {             /* <= mantém o algoritmo estável */
            aux[k++] = v[i++];
        } else {
            aux[k++] = v[j++];
        }
        m->trocas++;
    }
    while (i <= meio) {                 /* sobras da metade esquerda */
        aux[k++] = v[i++];
        m->trocas++;
    }
    while (j <= fim) {                  /* sobras da metade direita */
        aux[k++] = v[j++];
        m->trocas++;
    }
    for (k = ini; k <= fim; k++) {      /* copia de volta para v */
        v[k] = aux[k];
        m->trocas++;
    }
}

static void mergeRec(int v[], int aux[], int ini, int fim, Metricas *m) {
    if (ini >= fim) {
        return;                         /* 0 ou 1 elemento: já ordenado */
    }
    int meio = ini + (fim - ini) / 2;   /* evita overflow de (ini+fim) */
    mergeRec(v, aux, ini, meio, m);
    mergeRec(v, aux, meio + 1, fim, m);
    intercalar(v, aux, ini, meio, fim, m);
}

void mergeSort(int v[], int n, Metricas *m) {
    if (n < 2) {
        return;
    }
    /* Vetor auxiliar alocado UMA vez, aqui dentro (exigência do enunciado) */
    int *aux = malloc((size_t)n * sizeof(int));
    if (aux == NULL) {
        fprintf(stderr, "mergeSort: falha ao alocar memoria\n");
        return;
    }
    mergeRec(v, aux, 0, n - 1, m);
    free(aux);
}