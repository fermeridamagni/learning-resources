/**
 * 5. Indique la salida de los siguientes ciclos anidados para L, N, M = 1, 2, 3, 5, 7, 11, 13:
 *   a. for (i = 0; i < N; i++)
 *          for (j = 0; j < M; j++)
 *              printf("i=%d j=%d\n", i, j);
 *      printf("i=%d j=%d\n", i, j);
 *   b. for (i = 0; i < N; i++)
 *          for (j = 0; j < M; j++)
 *              for (k = 0; k < L; k++)
 *                  printf("i=%d j=%d\n", i, j);
 *      printf("i=%d j=%d\n", i, j);
 * (Nota: en el enunciado faltaban los argumentos de printf y declarar k en b.)
 */

#include <stdio.h>

int main(void) {
    int valores[7] = {1, 2, 3, 5, 7, 11, 13};
    int idx, i, j, k;

    printf("=== Inciso a) Ciclos Anidados Dobles (N = M) ===\n\n");
    for (idx = 0; idx < 7; idx++) {
        int N = valores[idx];
        int M = valores[idx];
        int total = 0;

        printf("N = M = %d:\n", N);
        for (i = 0; i < N; i++) {
            for (j = 0; j < M; j++) {
                // Para casos pequeños imprimimos todo; para grandes mostramos resumen
                if (N <= 3) {
                    printf("  i=%d j=%d\n", i, j);
                }
                total++;
            }
        }
        if (N > 3) {
            printf("  (Se ejecutaron %d impresiones desde i=0,j=0 hasta i=%d,j=%d)\n", total, N - 1,
                   M - 1);
        }
        printf("  Fuera del ciclo -> i=%d j=%d\n\n", i, j);
    }

    printf("=== Inciso b) Ciclos Anidados Triples (N = M = L) ===\n\n");
    for (idx = 0; idx < 7; idx++) {
        int N = valores[idx];
        int M = valores[idx];
        int L = valores[idx];
        int total = 0;

        printf("N = M = L = %d:\n", N);
        for (i = 0; i < N; i++) {
            for (j = 0; j < M; j++) {
                for (k = 0; k < L; k++) {
                    if (N <= 2) {
                        printf("  i=%d j=%d (k=%d)\n", i, j, k);
                    }
                    total++;
                }
            }
        }
        if (N > 2) {
            printf("  (Se ejecutaron %d impresiones: cada par (i,j) se repite %d veces)\n", total,
                   L);
        }
        printf("  Fuera del ciclo -> i=%d j=%d (k=%d)\n\n", i, j, k);
    }

    return 0;
}
