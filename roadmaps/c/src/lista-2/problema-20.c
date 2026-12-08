/**
 * 20. Escriba, pruebe y despliegue el contenido del siguiente arreglo cúbico:
 *    int N = 3;
 *    int volumen[N][N][N];
 *    int i = 0, j = 0, k = 0;
 *    for (i = 0; i < N; i++)
 *        for (j = 0; j < N; j++)
 *            for (k = 0; k < N; k++)
 *                volumen[i][j][k] = i * j * k;
 */

#include <stdio.h>

#define N 3

int main(void) {
    int volumen[N][N][N];
    int i = 0, j = 0, k = 0;

    // Llenamos el arreglo cúbico con el producto i * j * k
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            for (k = 0; k < N; k++) {
                volumen[i][j][k] = i * j * k;
            }
        }
    }

    // Desplegamos el contenido capa por capa
    printf("=== Contenido del Arreglo Cubico volumen[%d][%d][%d] (i * j * k) ===\n\n", N, N, N);
    for (i = 0; i < N; i++) {
        printf("Capa i = %d:\n", i);
        for (j = 0; j < N; j++) {
            printf("  ");
            for (k = 0; k < N; k++) {
                printf("volumen[%d][%d][%d]=%d   ", i, j, k, volumen[i][j][k]);
            }
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}
