/**
 * 3. ¿Qué valores va adquiriendo la variable k cuando N = 0, 1, 10, 30, 60, 90, 100?
 * Codifíquelos nuevamente en términos de ciclos while.
 *   a. for (k = 0; k < N; k++)   printf("%d\n", k); printf("final= %d\n", k);
 *   b. for (k = N; k >= 0; k--)  printf("%d\n", k); printf("final= %d\n", k);
 *   c. for (k = 1; k < N; k*=2)  printf("%d\n", k); printf("final= %d", k);
 *   d. for (k = N; k > 0; k/2)   printf("%d\n", k); printf("final= %d", k);
 */

#include <stdio.h>

int main(void) {
    int valores_n[7] = {0, 1, 10, 30, 60, 90, 100};
    int i, k;

    printf("=== Reescritura de Ciclos for a Ciclos while ===\n\n");

    // Inciso a)
    printf("a) while (k < N) con k++:\n");
    for (i = 0; i < 7; i++) {
        int N = valores_n[i];
        int cuenta = 0;
        k = 0;
        printf("   N = %3d -> ", N);
        while (k < N) {
            if (N <= 10 || k < 5 || k >= N - 2) {
                printf("%d ", k);
            } else if (k == 5) {
                printf("... ");
            }
            k++;
            cuenta++;
        }
        printf("| total: %d | final = %d\n", cuenta, k);
    }

    // Inciso b)
    printf("\nb) while (k >= 0) con k--:\n");
    for (i = 0; i < 7; i++) {
        int N = valores_n[i];
        int cuenta = 0;
        k = N;
        printf("   N = %3d -> ", N);
        while (k >= 0) {
            if (N <= 10 || k > N - 5 || k <= 1) {
                printf("%d ", k);
            } else if (k == N - 5) {
                printf("... ");
            }
            k--;
            cuenta++;
        }
        printf("| total: %d | final = %d\n", cuenta, k);
    }

    // Inciso c)
    printf("\nc) while (k < N) con k *= 2:\n");
    for (i = 0; i < 7; i++) {
        int N = valores_n[i];
        k = 1;
        printf("   N = %3d -> ", N);
        while (k < N) {
            printf("%d ", k);
            k *= 2;
        }
        printf("| final = %d\n", k);
    }

    // Inciso d)
    // Nota: en el código original "k/2" no guarda el resultado en k, lo que causa ciclo infinito
    // para N > 0. Aquí indicamos eso y también mostramos el resultado corrigiendo a k = k / 2.
    printf("\nd) Original tiene 'k/2' sin asignacion -> CICLO INFINITO para todo N > 0.\n");
    printf("   Version corregida con while (k > 0) y k = k / 2:\n");
    for (i = 0; i < 7; i++) {
        int N = valores_n[i];
        k = N;
        printf("   N = %3d -> ", N);
        while (k > 0) {
            printf("%d ", k);
            k = k / 2;
        }
        printf("| final = %d\n", k);
    }

    return 0;
}
