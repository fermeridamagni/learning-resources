/**
 * 8. ¿Cuál es el contenido del arreglo al final de los siguientes ciclos?
 *    int arr[100];
 *    int k = 0, c = 0;
 *    a. for (k = 0; k < N; k++) arr[k] = 2 * k;
 *    b. for (k = 0; k < N; k++) arr[k] = 2 * k + 1;
 *    c. for (k = 0, c = 1; k < N && c < N; k++, c++) { arr[k] = 2 * k; arr[c] = 0; }
 *    d. for (k = 0, c = 1; k < N && c < N; k++, c++) { arr[k] = 0; arr[c] = 2 * k + 1; }
 */

#include <stdio.h>

void limpiarArreglo(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        arr[i] = 0;
    }
}

void imprimirArreglo(const char *etiqueta, const int arr[], int n) {
    int i;
    printf("%s: [", etiqueta);
    for (i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

int main(void) {
    int arr[100];
    int k = 0, c = 0;
    int N = 10;

    printf("=== Contenido del Arreglo para N = %d ===\n\n", N);

    // a) Números pares: 0, 2, 4, ..., 2*(N-1)
    limpiarArreglo(arr, N);
    for (k = 0; k < N; k++) {
        arr[k] = 2 * k;
    }
    imprimirArreglo("a) arr[k] = 2*k                 ", arr, N);

    // b) Números impares: 1, 3, 5, ..., 2*(N-1)+1
    limpiarArreglo(arr, N);
    for (k = 0; k < N; k++) {
        arr[k] = 2 * k + 1;
    }
    imprimirArreglo("b) arr[k] = 2*k+1               ", arr, N);

    // c) En cada paso arr[k] = 2*k sobrescribe el 0 del paso anterior; solo el último queda en 0
    limpiarArreglo(arr, N);
    for (k = 0, c = 1; k < N && c < N; k++, c++) {
        arr[k] = 2 * k;
        arr[c] = 0;
    }
    imprimirArreglo("c) arr[k] = 2*k; arr[c] = 0     ", arr, N);

    // d) En cada paso arr[k] = 0 borra lo escrito en el paso anterior; solo queda arr[N-1]
    limpiarArreglo(arr, N);
    for (k = 0, c = 1; k < N && c < N; k++, c++) {
        arr[k] = 0;
        arr[c] = 2 * k + 1;
    }
    imprimirArreglo("d) arr[k] = 0; arr[c] = 2*k+1   ", arr, N);

    return 0;
}
