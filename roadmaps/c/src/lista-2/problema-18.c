/**
 * 18. Escriba un programa que realice la conversión de un número complejo en representación
 * cartesiana z = x + iy, a una representación polar z = r * e^(i * theta), y viceversa.
 * Extienda su programa para que realice la suma y el producto de dos números complejos en
 * cualquier representación.
 */

#include <math.h>
#include <stdio.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;     // parte real
    double y;     // parte imaginaria
    double r;     // magnitud
    double theta; // ángulo en radianes
} Complejo;

// Crea un complejo a partir de forma cartesiana y calcula su forma polar
Complejo desdeCartesiana(double x, double y) {
    Complejo z;
    z.x = x;
    z.y = y;
    z.r = sqrt(x * x + y * y);
    z.theta = atan2(y, x);
    return z;
}

// Crea un complejo a partir de forma polar y calcula su forma cartesiana
Complejo desdePolar(double r, double theta) {
    Complejo z;
    z.r = r;
    z.theta = theta;
    z.x = r * cos(theta);
    z.y = r * sin(theta);
    return z;
}

// Suma dos complejos (aprovechando su forma cartesiana)
Complejo sumarComplejos(Complejo a, Complejo b) {
    return desdeCartesiana(a.x + b.x, a.y + b.y);
}

// Multiplica dos complejos (aprovechando su forma polar)
Complejo multiplicarComplejos(Complejo a, Complejo b) {
    return desdePolar(a.r * b.r, a.theta + b.theta);
}

void imprimirComplejo(const char *nombre, Complejo z) {
    printf(
        "  %-10s -> Cartesiana: %7.3f %+7.3fi | Polar: r = %7.3f, theta = %7.3f rad (%.1f deg)\n",
        nombre, z.x, z.y, z.r, z.theta, z.theta * 180.0 / PI);
}

int main(void) {
    Complejo z1 = desdeCartesiana(3.0, 4.0);
    Complejo z2 = desdePolar(2.0, PI / 3.0);
    Complejo suma = sumarComplejos(z1, z2);
    Complejo prod = multiplicarComplejos(z1, z2);

    printf("=== Conversion, Suma y Producto de Numeros Complejos ===\n\n");
    printf("z1 creado en forma cartesiana (3 + 4i):\n");
    imprimirComplejo("z1", z1);

    printf("\nz2 creado en forma polar (r = 2, theta = pi/3):\n");
    imprimirComplejo("z2", z2);

    printf("\nOperaciones entre z1 y z2:\n");
    imprimirComplejo("z1 + z2", suma);
    imprimirComplejo("z1 * z2", prod);

    return 0;
}
