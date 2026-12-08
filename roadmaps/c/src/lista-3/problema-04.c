/**
 * 4. Codifique las funciones para crear, inicializar, desplegar, y destruir un arreglo dinámico
 * de N datos de tipo double. Incorpore funciones para calcular la suma y el promedio de los
 * números contenidos en el arreglo.
 */

#include <stdio.h>
#include <stdlib.h>

// Crea un arreglo dinámico de N elementos de tipo double
double *crearArregloDouble(int N) {
    if (N <= 0) {
        return NULL;
    }
    return (double *) malloc((size_t) N * sizeof(double));
}

// Inicializa el arreglo con valores de ejemplo (por ejemplo 1.5, 3.0, 4.5, ...)
void inicializarArregloDouble(double *arr, int N) {
    int i;
    if (arr == NULL) {
        return;
    }
    for (i = 0; i < N; i++) {
        arr[i] = (double) (i + 1) * 1.5;
    }
}

// Despliega el contenido del arreglo
void desplegarArregloDouble(const double *arr, int N) {
    int i;
    if (arr == NULL) {
        return;
    }
    printf("Arreglo: [");
    for (i = 0; i < N; i++) {
        printf("%.2f", arr[i]);
        if (i < N - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

// Calcula la suma de los N elementos
double sumarArregloDouble(const double *arr, int N) {
    double suma = 0.0;
    int i;
    if (arr == NULL || N <= 0) {
        return 0.0;
    }
    for (i = 0; i < N; i++) {
        suma += arr[i];
    }
    return suma;
}

// Calcula el promedio de los N elementos
double promedioArregloDouble(const double *arr, int N) {
    if (arr == NULL || N <= 0) {
        return 0.0;
    }
    return sumarArregloDouble(arr, N) / (double) N;
}

// Libera la memoria del arreglo
void destruirArregloDouble(double *arr) {
    free(arr);
}

int main(void) {
    int N = 8;
    double *datos = crearArregloDouble(N);

    if (datos == NULL) {
        printf("No se pudo reservar memoria.\n");
        return 1;
    }

    printf("=== Arreglo Dinamico de Datos double ===\n\n");
    inicializarArregloDouble(datos, N);
    desplegarArregloDouble(datos, N);

    printf("Suma:     %.2f\n", sumarArregloDouble(datos, N));
    printf("Promedio: %.2f\n", promedioArregloDouble(datos, N));

    destruirArregloDouble(datos);

    return 0;
}
