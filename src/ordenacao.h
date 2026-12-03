/* src/ordenacao.h - protótipos dos 6 algoritmos de ordenação */
#ifndef ORDENACAO_H
#define ORDENACAO_H

#include "metricas.h"

void bubbleSort(int v[], int n, Metricas *m);
void selectionSort(int v[], int n, Metricas *m);
void insertionSort(int v[], int n, Metricas *m);
void mergeSort(int v[], int n, Metricas *m);
void quickSort(int v[], int n, Metricas *m);
void heapSort(int v[], int n, Metricas *m);

#endif