#include "../metricas.h"

/*
 * Quick Sort
 * Escolhe um pivô, particiona o vetor (menores à esquerda, maiores à
 * direita) e ordena cada parte recursivamente.
 *
 * ESCOLHA DO PIVÔ: mediana de três (v[ini], v[meio], v[fim]).
 * Com pivô fixo no primeiro/último elemento, uma entrada já ordenada
 * gera partições de tamanho n-1 e 0 -> O(n²) e recursão de profundidade n
 * (estouro de pilha com n = 500.000). A mediana de três evita isso
 * nas entradas crescente e decrescente.
 *
 * Partição de Hoare: dois índices andam um em direção ao outro.
 * Recursão na parte MENOR e laço na maior: profundidade O(log n).
 */

static void trocar(int v[], int a, int b, Metricas *m) {
    int aux = v[a];
    v[a] = v[b];
    v[b] = aux;
    m->trocas++;
}

/* Devolve o VALOR da mediana entre v[ini], v[meio] e v[fim] */
static int medianaDeTres(const int v[], int ini, int fim, Metricas *m) {
    int a = v[ini];
    int b = v[ini + (fim - ini) / 2];
    int c = v[fim];

    m->comparacoes++;
    if (a < b) {
        m->comparacoes++;
        if (b < c) return b;                    /* a < b < c */
        m->comparacoes++;
        return (a < c) ? c : a;
    }
    m->comparacoes++;
    if (a < c) return a;                        /* b <= a < c */
    m->comparacoes++;
    return (b < c) ? c : b;
}

static void quickRec(int v[], int ini, int fim, Metricas *m) {
    while (ini < fim) {
        int pivo = medianaDeTres(v, ini, fim, m);
        int i = ini, j = fim;

        while (i <= j) {
            while (m->comparacoes++, v[i] < pivo) i++;
            while (m->comparacoes++, v[j] > pivo) j--;
            if (i <= j) {
                if (i != j) {
                    trocar(v, i, j, m);
                }
                i++;
                j--;
            }
        }

        /* Agora v[ini..j] <= pivo <= v[i..fim] */
        if (j - ini < fim - i) {
            quickRec(v, ini, j, m);             /* recursão na parte menor */
            ini = i;                            /* laço continua na maior */
        } else {
            quickRec(v, i, fim, m);
            fim = j;
        }
    }
}

void quickSort(int v[], int n, Metricas *m) {
    if (n < 2) {
        return;
    }
    quickRec(v, 0, n - 1, m);
}