/**
 * 20. Cree un programa que ordene rápidamente una secuencia de números mediante el algoritmo
 * recursivo de Quicksort (ordenarRapidamente y particionar).
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Reorganiza el subarreglo alrededor del pivote (arr[sup]) y regresa su posición final
int particionar(int *arr, int inf, int sup) {
    int pivote = 0, aux = 0, i = 0, j = 0;

    pivote = arr[sup];
    i = inf;

    for (j = inf; j < sup; j++) {
        if (arr[j] < pivote) {
            aux = arr[j];
            arr[j] = arr[i];
            arr[i] = aux;
            i++;
        }
    }

    aux = arr[sup];
    arr[sup] = arr[i];
    arr[i] = aux;

    return i;
}

// Ordena recursivamente el arreglo entre los índices [inf, sup] con Quicksort
void ordenarRapidamente(int *arr, int inf, int sup) {
    int pivote = 0;

    if (arr == NULL) {
        return;
    }

    if (inf < sup) {
        pivote = particionar(arr, inf, sup);
        ordenarRapidamente(arr, inf, pivote - 1);
        ordenarRapidamente(arr, pivote + 1, sup);
    }
}

void imprimirArreglo(const int *arr, int N) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(void) {
    int ejemplo[10] = {42, 17, 8, 99, 23, 4, 16, 55, 1, 30};
    int N = 15;
    int *aleatorios = (int *) malloc((size_t) N * sizeof(int));
    int i;

    if (aleatorios == NULL) {
        return 1;
    }

    srand((unsigned int) time(NULL));

    printf("=== Ordenamiento Rapido (Quicksort) ===\n\n");

    // Prueba 1: arreglo fijo
    printf("Ejemplo 1 (antes):   ");
    imprimirArreglo(ejemplo, 10);
    ordenarRapidamente(ejemplo, 0, 9);
    printf("Ejemplo 1 (despues): ");
    imprimirArreglo(ejemplo, 10);

    // Prueba 2: arreglo dinámico con números aleatorios
    for (i = 0; i < N; i++) {
        aleatorios[i] = (rand() % 100) + 1;
    }
    printf("\nEjemplo 2 (antes):   ");
    imprimirArreglo(aleatorios, N);
    ordenarRapidamente(aleatorios, 0, N - 1);
    printf("Ejemplo 2 (despues): ");
    imprimirArreglo(aleatorios, N);

    free(aleatorios);
    return 0;
}
