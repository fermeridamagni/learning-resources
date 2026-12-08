/**
 * 11. Codifique un programa que encuentre todos los factores primos de los números que se
 * encuentran entre 1 y N. Pruebe su programa para N = 100, 1000, 10000, 100000, 1000000.
 */

#include <stdio.h>
#include <time.h>

// Encuentra los factores primos de x; si mostrar == 1 los imprime, y regresa cuántos encontró
int factoresPrimos(int x, int mostrar) {
    int d = 2;
    int cuenta = 0;
    int original = x;

    if (mostrar) {
        printf("  %7d: ", original);
    }

    if (x < 2) {
        if (mostrar) {
            printf("(sin factores primos)\n");
        }
        return 0;
    }

    while (d <= x / d) {
        while (x % d == 0) {
            if (mostrar) {
                if (cuenta > 0) {
                    printf(" * ");
                }
                printf("%d", d);
            }
            cuenta++;
            x = x / d;
        }
        d++;
    }

    if (x > 1) {
        if (mostrar) {
            if (cuenta > 0) {
                printf(" * ");
            }
            printf("%d", x);
        }
        cuenta++;
    }

    if (mostrar) {
        printf("\n");
    }

    return cuenta;
}

int main(void) {
    int pruebas[5] = {100, 1000, 10000, 100000, 1000000};
    int i, num;

    printf("=== Factores Primos de los Numeros entre 1 y N ===\n\n");

    for (i = 0; i < 5; i++) {
        int N = pruebas[i];
        long long total_factores = 0;
        clock_t inicio = clock();
        clock_t fin;
        double segundos;

        printf("Prueba para N = %d (mostrando primeros 5 y ultimos 3):\n", N);
        for (num = 1; num <= N; num++) {
            int mostrar = (num <= 5 || num > N - 3);
            if (num == 6) {
                printf("  ...\n");
            }
            total_factores += (long long) factoresPrimos(num, mostrar);
        }

        fin = clock();
        segundos = (double) (fin - inicio) / (double) CLOCKS_PER_SEC;
        printf("  Total de factores primos calculados de 1 a %d: %lld (tiempo: %.4f s)\n\n", N,
               total_factores, segundos);
    }

    return 0;
}
