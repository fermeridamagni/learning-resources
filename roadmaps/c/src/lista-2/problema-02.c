/**
 * 2. Indique el valor que adquiere la variable c dentro y fuera de los siguientes ciclos para
 * N = 0, 1, 10, 30, 60, 90, 100. Codifíquelos nuevamente en términos de ciclos for.
 *   a. int c = 0; while (c < N) { c += 10; } printf("%d", c);
 *   b. int c = 0; while (1) { if (c == N) break; c += 10; } printf("%d", c);
 *   c. int c = 0; while (1) { c += 10; if (c == N) break; } printf("%d", c);
 */

#include <stdio.h>

int main(void) {
    int valores_n[7] = {0, 1, 10, 30, 60, 90, 100};
    int i;

    printf("=== Analisis de Ciclos y Equivalencia con Ciclos for ===\n\n");

    // Inciso a)
    printf("a) for (c = 0; c < N; c += 10)\n");
    for (i = 0; i < 7; i++) {
        int N = valores_n[i];
        int c;
        printf("   N = %3d -> dentro: [", N);
        for (c = 0; c < N; c += 10) {
            // Dentro del ciclo original se suma 10 en cada vuelta
            printf("%d", c + 10);
            if (c + 10 < N) {
                printf(", ");
            }
        }
        printf("] | fuera: c = %d\n", c);
    }

    // Inciso b)
    printf("\nb) for (c = 0; ; c += 10) { if (c == N) break; }\n");
    for (i = 0; i < 7; i++) {
        int N = valores_n[i];
        int c;
        printf("   N = %3d -> ", N);
        if (N % 10 != 0) {
            // Si N no es múltiplo de 10, c nunca iguala a N y el ciclo nunca termina
            printf("CICLO INFINITO (c = 0, 10, 20, ... nunca iguala a %d)\n", N);
        } else {
            printf("dentro: [");
            for (c = 0;; c += 10) {
                if (c == N) {
                    break;
                }
                printf("%d", c + 10);
                if (c + 10 < N) {
                    printf(", ");
                }
            }
            printf("] | fuera: c = %d\n", c);
        }
    }

    // Inciso c)
    printf("\nc) for (c = 10; ; c += 10) { if (c == N) break; }\n");
    for (i = 0; i < 7; i++) {
        int N = valores_n[i];
        int c;
        printf("   N = %3d -> ", N);
        if (N <= 0 || N % 10 != 0) {
            // Como primero incrementa a 10 antes de comparar, falla para N = 0 y no múltiplos de 10
            printf("CICLO INFINITO (c = 10, 20, 30, ... nunca iguala a %d)\n", N);
        } else {
            printf("dentro: [");
            for (c = 0;;) {
                c += 10;
                printf("%d", c);
                if (c == N) {
                    break;
                }
                printf(", ");
            }
            printf("] | fuera: c = %d\n", c);
        }
    }

    return 0;
}
