/**
 * 1. Describa qué operación se está realizando en cada línea de código. ¿Cuál es la salida que
 * se despliega en la consola?
 */

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char *arr = NULL;    // Apuntador a char inicializado en NULL para el alfabeto
    char *cadena = NULL; // Apuntador a char inicializado en NULL para guardar subcadenas
    int N = 26, M = 100, k = 0, q = 0; // Longitudes y contadores de los ciclos
    char letra = 'A';                  // Carácter inicial del abecedario en mayúsculas

    // Reservamos memoria dinámica para 26 letras + 1 byte para '\0'
    arr = (char *) malloc((size_t) (N + 1) * sizeof(char));
    // Nota: en el enunciado faltaba reservar memoria para 'cadena' (por eso se declaraba M = 100)
    cadena = (char *) malloc((size_t) (M + 1) * sizeof(char));

    if (arr == NULL || cadena == NULL) {
        free(arr);
        free(cadena);
        return 1;
    }

    // Llenamos arr con las 26 letras consecutivas de la 'A' a la 'Z' usando aritmética ASCII
    for (k = 0; k < N; k++) {
        arr[k] = (char) (letra + k);
    }

    // Colocamos el carácter nulo de fin de cadena en la posición 26
    arr[26] = '\0';

    // Imprimimos cada letra separada por un espacio (sin salto de línea al final)
    for (k = 0; k < N; k++) {
        printf("%c ", arr[k]);
    }

    // Imprimimos la cadena completa arr pegada al final de la misma línea y hacemos salto de línea
    printf("%s\n", arr);

    // Copiamos en 'cadena' las letras en índices pares (0, 2, 4, ..., 24): A, C, E, ..., Y
    for (q = 0, k = 0; k < N; k += 2, q++) {
        cadena[q] = arr[k];
    }

    // Cerramos 'cadena' con el carácter nulo y la imprimimos
    cadena[q] = '\0';
    printf("%s\n", cadena);

    // Copiamos en 'cadena' desde el final (índice 25 = 'Z') retrocediendo de 6 en 6: Z, T, N, H, B
    for (q = 0, k = N - 1; k >= 0; k -= 6, q++) {
        cadena[q] = arr[k];
    }

    // Cerramos 'cadena' con el carácter nulo y la imprimimos
    cadena[q] = '\0';
    printf("%s\n", cadena);

    // Desplazamos cada carácter de arr una posición a la izquierda (incluido el '\0' en arr[26])
    // Esto elimina la 'A' inicial y deja "BCDEFGHIJKLMNOPQRSTUVWXYZ"
    for (q = 0; q < N; q++) {
        arr[q] = arr[q + 1];
    }

    // Imprimimos arr ya desplazado
    printf("%s\n", arr);

    // Liberamos la memoria dinámica reservada
    free(arr);
    free(cadena);

    return 0;
}
