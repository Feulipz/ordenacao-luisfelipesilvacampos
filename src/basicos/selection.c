#include "../metricas.h"

/*
 * Selection Sort
 * Para cada posição i, procura o MENOR elemento em v[i..n-1]
 * e o coloca em v[i] com uma única troca.
 * Comparações: sempre n(n-1)/2, qualquer que seja a entrada.
 * Trocas: no máximo n-1 (só troca se o mínimo não já estiver em i).
 */
void selectionSort(int v[], int n, Metricas *m) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;

        for (int j = i + 1; j < n; j++) {
            m->comparacoes++;
            if (v[j] < v[min]) {
                min = j;
            }
        }

        if (min != i) {
            int aux = v[i];
            v[i] = v[min];
            v[min] = aux;
            m->trocas++;
        }
    }
}