/**
 * 12. Codifique un programa que a) encuentre el área y el perímetro de un polígono regular de
 * N lados. La única información con la que cuenta es el número de lados N, y la longitud a del
 * lado. Alternativamente, b) encuentre el área y el perímetro del polígono regular de N lados,
 * si desconoce la longitud de cada lado, pero sabe que se encuentra inscrito en un círculo de
 * radio R. Previamente realice el análisis geométrico y algebraico y escriba las expresiones
 * analíticas para calcular el área y el perímetro, en función de N y a: area(N, a) y
 * perimetro(N, a); y en función de N y R: area(N, R) y perimetro(N, R).
 */

#include <math.h>
#include <stdio.h>

#define PI 3.14159265358979323846

/*
 * Analisis geometrico y algebraico:
 * Un poligono regular de N lados se divide en N triangulos isosceles iguales con angulo central
 * theta = 2*PI / N. Al dividir cada triangulo en dos triangulos rectangulos con angulo PI / N:
 *
 * a) En funcion de N y la longitud del lado a:
 *    - perimetro(N, a) = N * a
 *    - apotema = (a / 2) / tan(PI / N)
 *    - area(N, a) = (perimetro * apotema) / 2 = (N * a^2) / (4 * tan(PI / N))
 *
 * b) En funcion de N y el radio circunscrito R:
 *    - a = 2 * R * sin(PI / N)
 *    - perimetro(N, R) = 2 * N * R * sin(PI / N)
 *    - area(N, R) = N * (1/2) * R^2 * sin(2 * PI / N) = (N * R^2 / 2) * sin(2 * PI / N)
 */

double perimetroLado(int N, double a) {
    return (double) N * a;
}

double areaLado(int N, double a) {
    return ((double) N * a * a) / (4.0 * tan(PI / (double) N));
}

double perimetroRadio(int N, double R) {
    return 2.0 * (double) N * R * sin(PI / (double) N);
}

double areaRadio(int N, double R) {
    return 0.5 * (double) N * R * R * sin((2.0 * PI) / (double) N);
}

int main(void) {
    int lados[4] = {3, 4, 6, 8};
    double R = 10.0;
    int i;

    printf("=== Area y Perimetro de un Poligono Regular de N Lados ===\n\n");
    printf("Formulas:\n");
    printf("  perimetro(N, a) = N * a\n");
    printf("  area(N, a)      = (N * a^2) / (4 * tan(pi / N))\n");
    printf("  perimetro(N, R) = 2 * N * R * sin(pi / N)\n");
    printf("  area(N, R)      = (N * R^2 / 2) * sin(2 * pi / N)\n\n");

    printf("Pruebas con radio R = %.2f (calculando el lado equivalente a = 2*R*sin(pi/N)):\n\n", R);
    for (i = 0; i < 4; i++) {
        int N = lados[i];
        double a = 2.0 * R * sin(PI / (double) N);

        printf("N = %d lados (R = %.2f, a = %.4f):\n", N, R, a);
        printf("  a) Con (N, a) -> Perimetro = %8.4f | Area = %8.4f\n", perimetroLado(N, a),
               areaLado(N, a));
        printf("  b) Con (N, R) -> Perimetro = %8.4f | Area = %8.4f\n\n", perimetroRadio(N, R),
               areaRadio(N, R));
    }

    return 0;
}
