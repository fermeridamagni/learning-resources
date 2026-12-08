/**
 * 0. Codifique, utilizando operaciones de aritmética de punto flotante, las siguientes fórmulas
 * físicas e indique los valores máximos y mínimos que puede representar cada variable:
 *   a. F = m * w^2 * r
 *   b. F = m * g - k * x
 *   c. F = q * E + q * (v x B)
 *   d. theta = theta_0 + w * t + (1/2) * w * t^2
 */

#include <float.h>
#include <stdio.h>

int main(void) {
    // Rangos representables de variables de punto flotante
    printf("=== Limites de Variables de Punto Flotante ===\n");
    printf("Tipo float  -> minimo positivo: %e | maximo: %e\n", (double) FLT_MIN, (double) FLT_MAX);
    printf("Tipo double -> minimo positivo: %e | maximo: %e\n\n", DBL_MIN, DBL_MAX);

    // a) F = m * w^2 * r (vector en 3D)
    {
        double m = 2.5;
        double w = 3.0;
        double r[3] = {1.0, 2.0, -0.5};
        double F[3];
        int i;

        for (i = 0; i < 3; i++) {
            F[i] = m * (w * w) * r[i];
        }
        printf("a) F = m * w^2 * r:\n");
        printf("   m = %.2f, w = %.2f, r = (%.2f, %.2f, %.2f)\n", m, w, r[0], r[1], r[2]);
        printf("   F = (%.2f, %.2f, %.2f) N\n\n", F[0], F[1], F[2]);
    }

    // b) F = m * g - k * x (vector en 3D)
    {
        double m = 5.0;
        double k = 12.0;
        double g[3] = {0.0, -9.81, 0.0};
        double x[3] = {0.0, -0.5, 0.0};
        double F[3];
        int i;

        for (i = 0; i < 3; i++) {
            F[i] = m * g[i] - k * x[i];
        }
        printf("b) F = m * g - k * x:\n");
        printf("   m = %.2f, k = %.2f, g = (%.2f, %.2f, %.2f), x = (%.2f, %.2f, %.2f)\n", m, k,
               g[0], g[1], g[2], x[0], x[1], x[2]);
        printf("   F = (%.2f, %.2f, %.2f) N\n\n", F[0], F[1], F[2]);
    }

    // c) F = q * E + q * (v x B) (Fuerza de Lorentz con producto cruz 3D)
    {
        double q = 1.6e-19;
        double E[3] = {100.0, 0.0, 0.0};
        double v[3] = {0.0, 2.0e5, 0.0};
        double B[3] = {0.0, 0.0, 0.5};
        double vxB[3];
        double F[3];
        int i;

        // Calculamos el producto cruz v x B
        vxB[0] = v[1] * B[2] - v[2] * B[1];
        vxB[1] = v[2] * B[0] - v[0] * B[2];
        vxB[2] = v[0] * B[1] - v[1] * B[0];

        for (i = 0; i < 3; i++) {
            F[i] = q * E[i] + q * vxB[i];
        }
        printf("c) F = q * E + q * (v x B):\n");
        printf("   q = %.2e C, E = (%.1f, %.1f, %.1f), v = (%.1e, %.1e, %.1e), B = (%.1f, %.1f, "
               "%.1f)\n",
               q, E[0], E[1], E[2], v[0], v[1], v[2], B[0], B[1], B[2]);
        printf("   F = (%.4e, %.4e, %.4e) N\n\n", F[0], F[1], F[2]);
    }

    // d) theta = theta_0 + w * t + (1/2) * w * t^2
    {
        double theta0 = 0.5;
        double w = 2.0;
        double t = 4.0;
        double theta = theta0 + w * t + 0.5 * w * t * t;

        printf("d) theta = theta_0 + w * t + (1/2) * w * t^2:\n");
        printf("   theta_0 = %.2f rad, w = %.2f, t = %.2f s\n", theta0, w, t);
        printf("   theta = %.2f rad\n", theta);
    }

    return 0;
}
