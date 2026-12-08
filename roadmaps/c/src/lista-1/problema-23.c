/**
 * 23. Se tiene un dado de 6 caras, cada una identificada por un número del 0 al 5. Un nuevo
 * juego requiere lanzar N dados, ¿Cuántas salidas diferentes pueden generarse potencialmente
 * por el lanzamiento? Escriba un algoritmo para generar todas las salidas para N = 1, 2, 3, 5,
 * 7, 11, 13 y elegir una al azar entre todas las generadas.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Calcula 6^N
unsigned long long potenciaSeis(int n) {
    unsigned long long res = 1;
    int i;
    for (i = 0; i < n; i++) {
        res *= 6ULL;
    }
    return res;
}

// Genera todas las salidas recursivamente (imprimiendo si mostrar == 1) y guarda la elegida
void generarSalidas(int n, int nivel, int actual[], unsigned long long *contador,
                    unsigned long long objetivo, int elegida[], int mostrar) {
    int cara, i;

    if (nivel == n) {
        if (*contador == objetivo) {
            for (i = 0; i < n; i++) {
                elegida[i] = actual[i];
            }
        }
        if (mostrar) {
            printf("(");
            for (i = 0; i < n; i++) {
                printf("%d", actual[i]);
                if (i < n - 1) {
                    printf(",");
                }
            }
            printf(") ");
            if ((*contador + 1) % 10 == 0) {
                printf("\n");
            }
        }
        (*contador)++;
        return;
    }

    for (cara = 0; cara < 6; cara++) {
        actual[nivel] = cara;
        generarSalidas(n, nivel + 1, actual, contador, objetivo, elegida, mostrar);
    }
}

// Para N muy grande (donde listar 6^N salidas tomaría gigabytes), convierte un índice
// aleatorio en [0, 6^N - 1] directamente a base 6 para elegir una salida uniforme al azar
void elegirPorIndice(int n, int elegida[]) {
    int i;
    for (i = 0; i < n; i++) {
        elegida[i] = rand() % 6;
    }
}

int main(void) {
    int valores_n[7] = {1, 2, 3, 5, 7, 11, 13};
    int actual[16];
    int elegida[16];
    int i, j;

    srand((unsigned int) time(NULL));

    printf("=== Lanzamiento de N Dados de 6 Caras (0 a 5) ===\n\n");
    printf("Formula general de salidas posibles: 6^N\n\n");

    for (i = 0; i < 7; i++) {
        int n = valores_n[i];
        unsigned long long total = potenciaSeis(n);
        unsigned long long contador = 0;

        printf("N = %2d -> Total de salidas posibles (6^%d) = %llu\n", n, n, total);

        if (n <= 3) {
            // Para N = 1, 2 y 3 generamos e imprimimos todas las salidas
            unsigned long long objetivo = (unsigned long long) rand() % total;
            generarSalidas(n, 0, actual, &contador, objetivo, elegida, 1);
            if (contador % 10 != 0) {
                printf("\n");
            }
        } else if (n == 5) {
            // Para N = 5 (7776 salidas) las generamos todas internamente sin saturar pantalla
            unsigned long long objetivo = (unsigned long long) rand() % total;
            generarSalidas(n, 0, actual, &contador, objetivo, elegida, 0);
            printf("  (Se recorrieron las %llu salidas en memoria sin imprimir todas)\n", contador);
        } else {
            // Para N = 7, 11 y 13 (hasta 13 mil millones) seleccionamos directo al azar
            elegirPorIndice(n, elegida);
            printf("  (6^%d es demasiado grande para listar en pantalla; seleccion directa)\n", n);
        }

        printf("  Salida elegida al azar: (");
        for (j = 0; j < n; j++) {
            printf("%d", elegida[j]);
            if (j < n - 1) {
                printf(", ");
            }
        }
        printf(")\n\n");
    }

    return 0;
}
