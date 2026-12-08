/**
 * 17. Considere que tiene N números aleatorios. Escriba un algoritmo para ordenarlos,
 * ascendente y descendentemente, y otro para desordenarlos aleatoriamente.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 15

// Imprime los elementos del arreglo
void imprimirArreglo(const int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Ordena de menor a mayor (método de la burbuja)
void ordenarAscendente(int arr[], int n) {
    int i, j, aux;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                aux = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = aux;
            }
        }
    }
}

// Ordena de mayor a menor (método de la burbuja)
void ordenarDescendente(int arr[], int n) {
    int i, j, aux;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (arr[j] < arr[j + 1]) {
                aux = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = aux;
            }
        }
    }
}

// Desordena el arreglo intercambiando posiciones al azar
void desordenar(int arr[], int n) {
    int i, pos, aux;
    for (i = n - 1; i > 0; i--) {
        pos = rand() % (i + 1);
        aux = arr[i];
        arr[i] = arr[pos];
        arr[pos] = aux;
    }
}

int main(void) {
    int numeros[N];
    int i;

    // Inicializamos la semilla aleatoria
    srand((unsigned int) time(NULL));

    // Llenamos el arreglo con N números aleatorios del 1 al 100
    for (i = 0; i < N; i++) {
        numeros[i] = (rand() % 100) + 1;
    }

    printf("Arreglo original:    ");
    imprimirArreglo(numeros, N);

    ordenarAscendente(numeros, N);
    printf("Orden ascendente:    ");
    imprimirArreglo(numeros, N);

    ordenarDescendente(numeros, N);
    printf("Orden descendente:   ");
    imprimirArreglo(numeros, N);

    desordenar(numeros, N);
    printf("Arreglo desordenado: ");
    imprimirArreglo(numeros, N);

    return 0;
}
