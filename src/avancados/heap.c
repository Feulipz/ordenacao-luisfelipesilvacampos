#include "../metricas.h"

/*
 * Heap Sort
 * 1) Constrói um max-heap no próprio vetor (filhos de i: 2i+1 e 2i+2).
 * 2) Repetidamente troca a raiz (maior) com o último elemento do heap,
 *    diminui o heap e restaura a propriedade com "peneirar" (heapify).
 * O(n log n) em todos os casos, sem memória extra.
 */

static void trocar(int v[], int a, int b, Metricas *m) {
    int aux = v[a];
    v[a] = v[b];
    v[b] = aux;
    m->trocas++;
}

/* Desce v[i] até a posição correta em um heap de tamanho n */
static void peneirar(int v[], int n, int i, Metricas *m) {
    while (1) {
        int maior = i;
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;

        if (esq < n) {
            m->comparacoes++;
            if (v[esq] > v[maior]) maior = esq;
        }
        if (dir < n) {
            m->comparacoes++;
            if (v[dir] > v[maior]) maior = dir;
        }
        if (maior == i) {
            return;                     /* pai já é maior que os filhos */
        }
        trocar(v, i, maior, m);
        i = maior;                      /* continua descendo */
    }
}

void heapSort(int v[], int n, Metricas *m) {
    /* Fase 1: constrói o max-heap a partir do último nó com filhos */
    for (int i = n / 2 - 1; i >= 0; i--) {
        peneirar(v, n, i, m);
    }
    /* Fase 2: move o maior para o fim e reduz o heap */
    for (int fim = n - 1; fim > 0; fim--) {
        trocar(v, 0, fim, m);
        peneirar(v, fim, 0, m);
    }
}