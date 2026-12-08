/**
 * 3. Considere las siguientes funciones para apartar y liberar memoria para un arreglo dinámico
 * de N enteros. Invoque apropiadamente las funciones para crear y destruir 3 arreglos cuyas
 * longitudes son N = 10, 100, 1000. Codifique una función que inicialice las celdas del arreglo
 * con ceros y una función que despliegue el contenido del arreglo.
 */

#include <stdio.h>
#include <stdlib.h>

// Aparta memoria dinámica para un arreglo de N enteros
int *crearArreglo(int N) {
    int *arr = NULL;

    if (N <= 0) {
        return NULL;
    }

    arr = (int *) malloc((size_t) N * sizeof(int));
    return arr;
}

// Libera la memoria del arreglo dinámico
void destruirArreglo(int *arr) {
    free(arr);
}

// Inicializa todas las celdas del arreglo con ceros
void inicializarArreglo(int *arr, int N) {
    int i;
    if (arr == NULL) {
        return;
    }
    for (i = 0; i < N; i++) {
        arr[i] = 0;
    }
}

// Despliega el contenido del arreglo (compacto cuando N es grande para facilitar la lectura)
void desplegarArreglo(const int *arr, int N) {
    int i;
    if (arr == NULL) {
        printf("(arreglo nulo)\n");
        return;
    }

    printf("Arreglo de N = %d elementos: [", N);
    if (N <= 20) {
        for (i = 0; i < N; i++) {
            printf("%d", arr[i]);
            if (i < N - 1) {
                printf(", ");
            }
        }
    } else {
        for (i = 0; i < 10; i++) {
            printf("%d, ", arr[i]);
        }
        printf("..., ");
        for (i = N - 5; i < N; i++) {
            printf("%d", arr[i]);
            if (i < N - 1) {
                printf(", ");
            }
        }
    }
    printf("]\n");
}

int main(void) {
    int *arr1 = crearArreglo(10);
    int *arr2 = crearArreglo(100);
    int *arr3 = crearArreglo(1000);

    printf("=== Arreglos Dinamicos de Enteros (N = 10, 100, 1000) ===\n\n");

    // Inicializamos los 3 arreglos en cero
    inicializarArreglo(arr1, 10);
    inicializarArreglo(arr2, 100);
    inicializarArreglo(arr3, 1000);

    // Desplegamos su contenido
    desplegarArreglo(arr1, 10);
    desplegarArreglo(arr2, 100);
    desplegarArreglo(arr3, 1000);

    // Liberamos la memoria de los 3 arreglos
    destruirArreglo(arr1);
    destruirArreglo(arr2);
    destruirArreglo(arr3);

    printf("\nMemoria de los 3 arreglos liberada correctamente.\n");

    return 0;
}
