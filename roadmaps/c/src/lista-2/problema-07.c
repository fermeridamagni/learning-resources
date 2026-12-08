/**
 * 7. Codifique un programa para calcular la energía cinética K, potencial U, el Hamiltoniano
 * H = K + U y el Lagrangiano L = K - U, en términos del tiempo t = 0, 1, 2, ..., N, de un
 * objeto que se encuentra en las siguientes situaciones físicas (Nota: escriba una función
 * para cada término energético, K, U, H y L):
 *   a) Caída libre, el objeto se detiene cuando la energía potencial es igual a cero:
 *      K = (1/2)mv^2, U = mgh, v = v0 - gt, h = h0 + v0*t - (1/2)gt^2
 *   b) Ascenso, el objeto se detiene cuando la energía cinética es igual a cero:
 *      K = (1/2)mv^2, U = mgh, v = v0 - gt, h = h0 + v0*t - (1/2)gt^2
 *   c) Movimiento circular uniforme (oscilador):
 *      K = (1/2)mv^2, U = kx^2, x = A*cos(w*t + phi), v = -A*w*sin(w*t + phi)
 */

#include <math.h>
#include <stdio.h>

#define G 9.81

// Funciones para cada término energético
double energiaCinetica(double m, double v) {
    return 0.5 * m * v * v;
}

double energiaPotencialGrav(double m, double h) {
    return m * G * h;
}

double energiaPotencialElastica(double k, double x) {
    return k * x * x;
}

double hamiltoniano(double K, double U) {
    return K + U;
}

double lagrangiano(double K, double U) {
    return K - U;
}

int main(void) {
    int t;
    int N = 10;

    // a) Caída libre: soltamos un objeto de 2 kg desde 200 m con v0 = 0
    printf("=== a) Caida Libre (m = 2 kg, h0 = 200 m, v0 = 0 m/s) ===\n");
    printf(" t |    h (m) |   v (m/s) |     K (J) |     U (J) |     H (J) |     L (J)\n");
    {
        double m = 2.0, h0 = 200.0, v0 = 0.0;
        for (t = 0; t <= N; t++) {
            double v = v0 - G * (double) t;
            double h = h0 + v0 * (double) t - 0.5 * G * (double) t * (double) t;
            double K, U, H, L;
            if (h <= 0.0) {
                h = 0.0;
                U = energiaPotencialGrav(m, h);
                K = energiaCinetica(m, v);
                H = hamiltoniano(K, U);
                L = lagrangiano(K, U);
                printf("%2d | %8.2f | %9.2f | %9.2f | %9.2f | %9.2f | %9.2f  (U = 0, se detiene)\n",
                       t, h, v, K, U, H, L);
                break;
            }
            K = energiaCinetica(m, v);
            U = energiaPotencialGrav(m, h);
            H = hamiltoniano(K, U);
            L = lagrangiano(K, U);
            printf("%2d | %8.2f | %9.2f | %9.2f | %9.2f | %9.2f | %9.2f\n", t, h, v, K, U, H, L);
        }
    }

    // b) Ascenso: lanzamos un objeto de 2 kg hacia arriba con v0 = 49.05 m/s desde h0 = 0
    printf("\n=== b) Ascenso (m = 2 kg, h0 = 0 m, v0 = 49.05 m/s) ===\n");
    printf(" t |    h (m) |   v (m/s) |     K (J) |     U (J) |     H (J) |     L (J)\n");
    {
        double m = 2.0, h0 = 0.0, v0 = 49.05;
        for (t = 0; t <= N; t++) {
            double v = v0 - G * (double) t;
            double h = h0 + v0 * (double) t - 0.5 * G * (double) t * (double) t;
            double K, U, H, L;
            if (v <= 0.0) {
                v = 0.0;
                K = energiaCinetica(m, v);
                U = energiaPotencialGrav(m, h);
                H = hamiltoniano(K, U);
                L = lagrangiano(K, U);
                printf("%2d | %8.2f | %9.2f | %9.2f | %9.2f | %9.2f | %9.2f  (K = 0, se detiene)\n",
                       t, h, v, K, U, H, L);
                break;
            }
            K = energiaCinetica(m, v);
            U = energiaPotencialGrav(m, h);
            H = hamiltoniano(K, U);
            L = lagrangiano(K, U);
            printf("%2d | %8.2f | %9.2f | %9.2f | %9.2f | %9.2f | %9.2f\n", t, h, v, K, U, H, L);
        }
    }

    // c) Movimiento circular uniforme / oscilatorio
    printf("\n=== c) Movimiento Circular Uniforme (m = 2 kg, k = 4, A = 3, w = 1, phi = 0) ===\n");
    printf(" t |    x (m) |   v (m/s) |     K (J) |     U (J) |     H (J) |     L (J)\n");
    {
        double m = 2.0, k = 4.0, A = 3.0, w = 1.0, phi = 0.0;
        for (t = 0; t <= N; t++) {
            double x = A * cos(w * (double) t + phi);
            double v = -A * w * sin(w * (double) t + phi);
            double K = energiaCinetica(m, v);
            double U = energiaPotencialElastica(k, x);
            double H = hamiltoniano(K, U);
            double L = lagrangiano(K, U);
            printf("%2d | %8.2f | %9.2f | %9.2f | %9.2f | %9.2f | %9.2f\n", t, x, v, K, U, H, L);
        }
    }

    return 0;
}
