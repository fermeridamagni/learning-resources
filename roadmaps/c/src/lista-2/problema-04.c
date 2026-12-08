/**
 * 4. Indique los valores que toman las variables i, j para N = 0, 1, 10, 20, 40, 60, 80, 100
 * en los siguientes ciclos de carrera:
 *   a. for (i = 0, j = 0; i < N && j < N; i += 6, j += 6)
 *   b. for (i = 0, j = 0; i < N || j < N; i += 6, j += 6)
 *   c. for (i = N, j = 0; i > 0 && j < N; i -= 6, j += 6)
 *   d. for (i = N, j = 0; i > 0 || j < N; i -= 6, j += 6)
 * (Nota: en el enunciado original el printf usaba 'k' por error; aqui se imprimen i y j.)
 */

#include <stdio.h>

int main(void) {
    int valores_n[8] = {0, 1, 10, 20, 40, 60, 80, 100};
    int idx, i, j;

    printf("=== Ciclos de Carrera con i y j ===\n\n");

    // Inciso a)
    printf("a) i = 0, j = 0; i < N && j < N; i += 6, j += 6\n");
    for (idx = 0; idx < 8; idx++) {
        int N = valores_n[idx];
        printf("   N = %3d -> ", N);
        for (i = 0, j = 0; i < N && j < N; i += 6, j += 6) {
            printf("(%d,%d) ", i, j);
        }
        printf("| final: i=%d, j=%d\n", i, j);
    }

    // Inciso b)
    printf("\nb) i = 0, j = 0; i < N || j < N; i += 6, j += 6\n");
    for (idx = 0; idx < 8; idx++) {
        int N = valores_n[idx];
        printf("   N = %3d -> ", N);
        for (i = 0, j = 0; i < N || j < N; i += 6, j += 6) {
            printf("(%d,%d) ", i, j);
        }
        printf("| final: i=%d, j=%d\n", i, j);
    }

    // Inciso c)
    printf("\nc) i = N, j = 0; i > 0 && j < N; i -= 6, j += 6\n");
    for (idx = 0; idx < 8; idx++) {
        int N = valores_n[idx];
        printf("   N = %3d -> ", N);
        for (i = N, j = 0; i > 0 && j < N; i -= 6, j += 6) {
            printf("(%d,%d) ", i, j);
        }
        printf("| final: i=%d, j=%d\n", i, j);
    }

    // Inciso d)
    printf("\nd) i = N, j = 0; i > 0 || j < N; i -= 6, j += 6\n");
    for (idx = 0; idx < 8; idx++) {
        int N = valores_n[idx];
        printf("   N = %3d -> ", N);
        for (i = N, j = 0; i > 0 || j < N; i -= 6, j += 6) {
            printf("(%d,%d) ", i, j);
        }
        printf("| final: i=%d, j=%d\n", i, j);
    }

    return 0;
}
