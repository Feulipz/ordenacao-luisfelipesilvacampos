#include "../metricas.h"

/*
 * Insertion Sort
 * Mantém v[0..i-1] ordenado. Pega a "chave" v[i] e desloca para a
 * direita os elementos maiores que ela, abrindo espaço para inseri-la.
 *
 * Critério de "trocas" (movimentações): cada deslocamento v[j+1] = v[j]
 * conta 1. A cópia final da chave só conta se ela mudou de lugar.
 * Melhor caso (já ordenado): n-1 comparações e 0 movimentações -> O(n).
 */
void insertionSort(int v[], int n, Metricas *m) {
    for (int i = 1; i < n; i++) {
        int chave = v[i];
        int j = i - 1;

        while (j >= 0) {
            m->comparacoes++;
            if (v[j] <= chave) {
                break;                  /* achou a posição: para */
            }
            v[j + 1] = v[j];            /* desloca o maior para a direita */
            m->trocas++;
            j--;
        }

        if (j + 1 != i) {
            v[j + 1] = chave;           /* insere a chave no espaço aberto */
            m->trocas++;
        }
    }
}