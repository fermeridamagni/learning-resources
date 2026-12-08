/**
 * 4. Calcule las N raíces complejas z_k = e^(i*2*pi*k/N), k = 0, ..., N - 1, correspondientes
 * al círculo unitario z^N = 1 para N = 0, 1, 2, 3, 4, 5, 6, 7, 8, 9. Mapee las N raíces a
 * elementos consecutivos de Z_N = {0, 1, 2, ..., N - 1}.
 */

#include <math.h>
#include <stdio.h>

#define PI 3.14159265358979323846

int main(void) {
    int n, k;
    double angulo, re, im;

    printf("=== N Raices Complejas de la Unidad (z^N = 1) ===\n\n");

    for (n = 0; n <= 9; n++) {
        printf("N = %d:\n", n);

        // Para N = 0 la ecuación z^0 = 1 se cumple para todo z != 0 y Z_0 es vacío
        if (n == 0) {
            printf("  Z_0 es vacio: no hay raices definidas para N = 0.\n\n");
            continue;
        }

        // Calculamos cada raíz z_k y la mapeamos al elemento k de Z_N
        for (k = 0; k < n; k++) {
            angulo = (2.0 * PI * (double) k) / (double) n;
            re = cos(angulo);
            im = sin(angulo);

            // Evitamos imprimir -0.0000 por redondeo
            if (fabs(re) < 1e-12) {
                re = 0.0;
            }
            if (fabs(im) < 1e-12) {
                im = 0.0;
            }

            printf("  Z_%d[%d] -> z_%d = %7.4f %+7.4fi  (angulo = %.4f rad)\n", n, k, k, re, im,
                   angulo);
        }
        printf("\n");
    }

    return 0;
}
