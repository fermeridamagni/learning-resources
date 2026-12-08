/**
 * 5. Codifique las funciones para ordenar y desordenar un arreglo de N enteros:
 *    void ordenarArreglo(int *arreglo, int N);
 *    void desordenarArreglo(int *arreglo, int N);
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Ordena el arreglo de menor a mayor (método de la burbuja)
void ordenarArreglo(int *arreglo, int N) {
    int i, j, aux;
    if (arreglo == NULL || N <= 1) {
        return;
    }
    for (i = 0; i < N - 1; i++) {
        for (j = 0; j < N - 1 - i; j++) {
            if (arreglo[j] > arreglo[j + 1]) {
                aux = arreglo[j];
                arreglo[j] = arreglo[j + 1];
                arreglo[j + 1] = aux;
            }
        }
    }
}

// Desordena aleatoriamente el arreglo intercambiando posiciones
void desordenarArreglo(int *arreglo, int N) {
    int i, pos, aux;
    if (arreglo == NULL || N <= 1) {
        return;
    }
    for (i = N - 1; i > 0; i--) {
        pos = rand() % (i + 1);
        aux = arreglo[i];
        arreglo[i] = arreglo[pos];
        arreglo[pos] = aux;
    }
}

void imprimirArreglo(const int *arreglo, int N) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%d ", arreglo[i]);
    }
    printf("\n");
}

int main(void) {
    int N = 12;
    int *datos = (int *) malloc((size_t) N * sizeof(int));
    int i;

    if (datos == NULL) {
        return 1;
    }

    srand((unsigned int) time(NULL));

    // Llenamos el arreglo con valores aleatorios del 1 al 99
    for (i = 0; i < N; i++) {
        datos[i] = (rand() % 99) + 1;
    }

    printf("Original:    ");
    imprimirArreglo(datos, N);

    ordenarArreglo(datos, N);
    printf("Ordenado:    ");
    imprimirArreglo(datos, N);

    desordenarArreglo(datos, N);
    printf("Desordenado: ");
    imprimirArreglo(datos, N);

    free(datos);
    return 0;
}
