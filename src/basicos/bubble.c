#include "../metricas.h"

/*
 * Bubble Sort
 * Percorre o vetor várias vezes comparando vizinhos (v[j] e v[j+1]).
 * Se estiverem fora de ordem, troca. A cada passada, o maior valor
 * restante "borbulha" até o final do vetor.
 *
 * Otimização: se uma passada inteira não fizer nenhuma troca,
 * o vetor já está ordenado e podemos parar (melhor caso O(n)).
 */
void bubbleSort(int v[], int n, Metricas *m) {
    for (int i = 0; i < n - 1; i++) {
        int trocou = 0;

        /* Os últimos i elementos já estão na posição final */
        for (int j = 0; j < n - 1 - i; j++) {
            m->comparacoes++;              /* comparamos dois valores do vetor */
            if (v[j] > v[j + 1]) {
                int aux = v[j];            /* troca v[j] <-> v[j+1] */
                v[j] = v[j + 1];
                v[j + 1] = aux;
                m->trocas++;               /* contamos 1 troca */
                trocou = 1;
            }
        }

        if (!trocou) {
            break;                         /* nenhuma troca: já está ordenado */
        }
    }
}