/**
 * 2. Determine la salida de la siguiente función, indicando para cada variable si el paso de
 * parámetros es por valor o por referencia.
 */

#include <stdio.h>

// Parámetros de realizarAcrobacias:
//   int x  -> paso por VALOR (copia de 'a', modificar x no afecta a 'a')
//   int *q -> paso por REFERENCIA (dirección de 'alpha')
//   int y  -> paso por VALOR (copia de 'c')
//   int *p -> paso por REFERENCIA (dirección de 'omega')
//   int *w -> paso por REFERENCIA (dirección de 'delta')
int realizarAcrobacias(int x, int *q, int y, int *p, int *w) {
    int k = 0, c = 0;

    for (k = 0; k < x; k += *w) {
        c = 0;
        while (1) {
            // Como c empieza en 0 y y vale 6, (c < y) es verdadero de inmediato y siempre hace
            // break
            if (c < y) {
                break;
            }
            if (k % 2 == 0) {
                *q += k;
            } else {
                *p += k;
            }
            c++;
        }
    }

    // Solo cambia la copia local x; regresa y - x = 6 - (-600) = 606
    x = -600;
    return (y - x);
}

int main(void) {
    int a = 100, b = 100, c = 6, alpha = 6, omega = 7, delta = 3;

    printf("=== Analisis de Paso por Valor y por Referencia ===\n");
    printf("Paso de parametros:\n");
    printf("  a -> x      : por VALOR\n");
    printf("  &alpha -> q : por REFERENCIA\n");
    printf("  c -> y      : por VALOR\n");
    printf("  &omega -> p : por REFERENCIA\n");
    printf("  &delta -> w : por REFERENCIA\n\n");

    b = realizarAcrobacias(a, &alpha, c, &omega, &delta);

    // Nota: en el enunciado original el tercer printf imprimia 'beta' (no declarada) en vez de
    // 'omega'.
    printf("Salida del programa:\n");
    printf("a= %d, b=%d, c=%d\n", a, b, c);
    printf("alpha= %d\n", alpha);
    printf("omega= %d (en el enunciado decia 'beta' por error de escritura)\n", omega);
    printf("delta= %d\n", delta);

    return 0;
}
