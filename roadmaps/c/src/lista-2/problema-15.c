/**
 * 15. ¿Cuál es el contenido de la matriz para el par de ciclos dobles?
 *    int matriz[10][10];
 *    int i = 0, j = 0, N = 10;
 *    for (i = 0; i < N; i++)
 *        for (j = 0; j < N; j++)
 *            matriz[i][j] = i * j;
 *    for (i = 0; i < N; i++)
 *        for (j = 0; j < N; j++)
 *            matriz[i][j] = i + j;
 */

#include <stdio.h>

void imprimirMatriz(int matriz[10][10], int N) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%3d ", matriz[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    int matriz[10][10];
    int i = 0, j = 0, N = 10;

    // Primer par de ciclos: tabla de multiplicar (i * j)
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            matriz[i][j] = i * j;
        }
    }
    printf("Contenido despues del primer ciclo doble (matriz[i][j] = i * j):\n");
    imprimirMatriz(matriz, N);

    // Segundo par de ciclos: tabla de sumas (i + j), sobrescribe la anterior
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            matriz[i][j] = i + j;
        }
    }
    printf("\nContenido final despues del segundo ciclo doble (matriz[i][j] = i + j):\n");
    imprimirMatriz(matriz, N);

    return 0;
}
