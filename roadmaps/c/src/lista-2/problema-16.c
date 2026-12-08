/**
 * 16. ¿Cuál es el contenido del arreglo al final del siguiente código?
 *    int matriz[8][8];
 *    int pieza[8] = {1, 4, 2, 3, 7, 0, 6, 5};
 *    int i = 0, j = 0, k = 0, N = 8;
 *    for (i = 0; i < N; i++)
 *        for (j = 0; j < N; j++) {
 *            if (i % 2 == 0) matriz[i][j] = j % 2;
 *            else            matriz[i][j] = (j + 1) % 2;
 *        }
 *    for (i = 0, k = N; i < N; i++, k--) {
 *        j = pieza[k];
 *        matriz[i][j] = k;
 *    }
 */

#include <stdio.h>

void imprimirTablero(int matriz[8][8], int N) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%2d ", matriz[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    int matriz[8][8];
    int pieza[8] = {1, 4, 2, 3, 7, 0, 6, 5};
    int i = 0, j = 0, k = 0, N = 8;

    // Paso 1: Llena la matriz como un tablero de ajedrez (alternando 0 y 1)
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (i % 2 == 0) {
                matriz[i][j] = j % 2;
            } else {
                matriz[i][j] = (j + 1) % 2;
            }
        }
    }

    printf("1. Matriz despues del primer ciclo (patron de tablero 0 y 1):\n");
    imprimirTablero(matriz, N);

    // Nota importante sobre el código del enunciado:
    // En el PDF aparece k = N (8), lo que intenta leer pieza[8] fuera de rango (indices validos:
    // 0..7). Para ejecutarlo sin error de memoria, iniciamos en k = N - 1 (7 hasta 0).
    printf("\nNota: En el enunciado k empezaba en N = 8 (fuera de limite en pieza[8]).\n");
    printf("Se corrige a k = N - 1 (7..0) para evitar acceso invalido de memoria.\n\n");

    for (i = 0, k = N - 1; i < N; i++, k--) {
        j = pieza[k];
        matriz[i][j] = k;
    }

    printf("2. Matriz final despues de colocar los valores de k en cada fila:\n");
    imprimirTablero(matriz, N);

    return 0;
}
