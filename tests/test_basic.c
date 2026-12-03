#include <stdio.h>
#include <stdlib.h>
#include "../src/metricas.h"

/* ---- PARTE 1: protótipo (a função está em src/basicos/bubble.c) ---- */
void bubbleSort(int v[], int n, Metricas *m);

static int falhas = 0;   /* contador de testes que falharam */

/* ---- PARTE 2: confere se o vetor está em ordem crescente ---- */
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

/* ---- PARTE 3: os casos de teste ---- */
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

/* ---- PARTE 4: main ---- */
int main(void) {
    testarBubble();

    if (falhas > 0) {
        printf("\n%d teste(s) FALHARAM\n", falhas);
        return EXIT_FAILURE;   /* != 0: avisa que algo deu errado */
    }
    printf("\nTodos os testes PASSARAM\n");
    return EXIT_SUCCESS;       /* 0: tudo certo */
}