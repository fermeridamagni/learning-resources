/**
 * 12. ¿Cuál es la salida de este código?
 * (Programa de matrices dinámicas float ** con crearMatriz, destruirMatriz, sumarMatrices y
 * multiplicarMatrices para M = 3, N = 3.)
 */

#include <stdio.h>
#include <stdlib.h>

// Crea una matriz dinámica M x N y la llena con i * j
// (Corregido del PDF: 'matriz' -> 'matrix' y sizeof(float) en vez de sizeof(float *))
float **crearMatriz(int M, int N) {
    float **matrix = NULL;
    int i = 0, j = 0;

    matrix = (float **) malloc((size_t) M * sizeof(float *));
    if (matrix == NULL) {
        return NULL;
    }

    for (i = 0; i < M; i++) {
        matrix[i] = (float *) malloc((size_t) N * sizeof(float));
    }

    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            matrix[i][j] = (float) (i * j);
        }
    }

    return matrix;
}

void destruirMatriz(float **matrix, int M) {
    int i = 0;
    if (matrix == NULL) {
        return;
    }
    for (i = 0; i < M; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void sumarMatrices(float **mZ, float **mX, float **mY, int M, int N) {
    int i = 0, j = 0;
    if (mX == NULL || mY == NULL || mZ == NULL) {
        return;
    }
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            mZ[i][j] = mX[i][j] + mY[i][j];
        }
    }
}

void multiplicarMatrices(float **mZ, float **mX, float **mY, int M, int N, int L) {
    int i = 0, j = 0, k = 0;
    if (mX == NULL || mY == NULL || mZ == NULL) {
        return;
    }
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            mZ[i][j] = 0.0f;
            for (k = 0; k < L; k++) {
                mZ[i][j] += mX[i][k] * mY[k][j];
            }
        }
    }
}

void desplegarMatriz(const char *nombre, float **m, int M, int N) {
    int i, j;
    printf("%s:\n", nombre);
    for (i = 0; i < M; i++) {
        printf("  ");
        for (j = 0; j < N; j++) {
            printf("%6.1f ", (double) m[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main(void) {
    float **matrizA = NULL, **matrizB = NULL, **matrizC = NULL;
    int M = 3, N = 3;

    matrizA = crearMatriz(M, N);
    matrizB = crearMatriz(M, N);
    matrizC = crearMatriz(M, N);

    printf("=== Matrices Dinamicas (M = %d, N = %d) ===\n\n", M, N);
    desplegarMatriz("matrizA (i*j)", matrizA, M, N);
    desplegarMatriz("matrizB (i*j)", matrizB, M, N);

    // Nota: en el main del PDF faltaba pasar las dimensiones M, N (y L) en las llamadas
    sumarMatrices(matrizC, matrizA, matrizB, M, N);
    desplegarMatriz("matrizC = matrizA + matrizB", matrizC, M, N);

    multiplicarMatrices(matrizC, matrizA, matrizB, M, N, N);
    desplegarMatriz("matrizC = matrizA * matrizB", matrizC, M, N);

    destruirMatriz(matrizC, M);
    destruirMatriz(matrizB, M);
    destruirMatriz(matrizA, M);

    return 0;
}
