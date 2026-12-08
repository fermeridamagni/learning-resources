/**
 * 13. Considere que cuenta con un arreglo unidimensional de N enteros aleatorios. Codifique un
 * programa que realice las siguientes actividades:
 *   a. Encontrar el número más grande y el número más pequeño de todos.
 *   b. Calcular el valor promedio y la desviación estándar de todos los números.
 *   c. Ordenar los números de forma ascendente y descendente.
 *   d. Desordenar aleatoriamente el arreglo.
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 15

void imprimirArreglo(const int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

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

void desordenarArreglo(int arr[], int n) {
    int i, pos, aux;
    for (i = n - 1; i > 0; i--) {
        pos = rand() % (i + 1);
        aux = arr[i];
        arr[i] = arr[pos];
        arr[pos] = aux;
    }
}

int main(void) {
    int arr[N];
    int i, mayor, menor;
    double suma = 0.0, promedio, suma_dif2 = 0.0, desviacion;

    srand((unsigned int) time(NULL));

    // Llenamos el arreglo con N enteros aleatorios entre 1 y 100
    for (i = 0; i < N; i++) {
        arr[i] = (rand() % 100) + 1;
    }

    printf("Arreglo original: ");
    imprimirArreglo(arr, N);

    // a) Mayor y menor
    mayor = arr[0];
    menor = arr[0];
    for (i = 0; i < N; i++) {
        if (arr[i] > mayor) {
            mayor = arr[i];
        }
        if (arr[i] < menor) {
            menor = arr[i];
        }
        suma += (double) arr[i];
    }

    // b) Promedio y desviación estándar
    promedio = suma / (double) N;
    for (i = 0; i < N; i++) {
        double dif = (double) arr[i] - promedio;
        suma_dif2 += dif * dif;
    }
    desviacion = sqrt(suma_dif2 / (double) N);

    printf("\na) Numero mas grande: %d | Numero mas pequeno: %d\n", mayor, menor);
    printf("b) Promedio: %.2f | Desviacion estandar: %.2f\n\n", promedio, desviacion);

    // c) Ordenar ascendente y descendente
    ordenarAscendente(arr, N);
    printf("c) Ascendente:  ");
    imprimirArreglo(arr, N);

    ordenarDescendente(arr, N);
    printf("   Descendente: ");
    imprimirArreglo(arr, N);

    // d) Desordenar aleatoriamente
    desordenarArreglo(arr, N);
    printf("d) Desordenado: ");
    imprimirArreglo(arr, N);

    return 0;
}
