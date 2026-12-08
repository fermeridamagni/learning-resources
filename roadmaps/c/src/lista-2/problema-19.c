/**
 * 19. Complete el código para multiplicar las siguientes matrices cuadradas de 3x3 y calcule el
 * contenido de las celdas de la matriz resultante C = AB:
 *     A = [[1, 7, 5], [8, 4, 0], [3, 6, 3]]
 *     B = [[4, 6, 7], [3, 1, 2], [8, 5, 0]]
 *     C_ij = sumatoria_{k=0}^{N-1} A_ik * B_kj
 */

#include <stdio.h>

#define N 3

void imprimirMatriz(const char *nombre, int mat[N][N]) {
    int i, j;
    printf("%s =\n", nombre);
    for (i = 0; i < N; i++) {
        printf("  [");
        for (j = 0; j < N; j++) {
            printf("%3d", mat[i][j]);
            if (j < N - 1) {
                printf(" ");
            }
        }
        printf(" ]\n");
    }
    printf("\n");
}

int main(void) {
    int matA[N][N] = {{1, 7, 5}, {8, 4, 0}, {3, 6, 3}};
    int matB[N][N] = {{4, 6, 7}, {3, 1, 2}, {8, 5, 0}};
    int matC[N][N];
    int i = 0, j = 0, k = 0;

    // Multiplicación de matrices C = A * B
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            matC[i][j] = 0;
            for (k = 0; k < N; k++) {
                matC[i][j] += matA[i][k] * matB[k][j];
            }
        }
    }

    printf("=== Multiplicacion de Matrices 3x3 (C = A * B) ===\n\n");
    imprimirMatriz("A", matA);
    imprimirMatriz("B", matB);
    imprimirMatriz("C = A * B", matC);

    return 0;
}
