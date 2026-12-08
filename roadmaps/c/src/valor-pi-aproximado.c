/**
 * Obtener uno valor apróximado de PI
 */

#include <math.h>
#include <stdio.h>

int main(void) {
    int n;                                   // Número de lados
    double r, a;                             // Radio del círculo
    double pi, area, numerador, denominador; // Área del polígono regular

    printf("\n");

    printf("Ingrese el número de lados del polígono regular: ");
    scanf("%d", &n);

    printf("Ingrese el radio del círculo: ");
    scanf("%lf", &r);

    // Formula a= rSin(π/n)
    a = r * sin(M_PI / ((float) n));

    // Fórmula del área de un polígono regular: (n * a^2) / (4 * tan(π/n))
    numerador = ((float) n) * pow(a, 2);
    denominador = 4 * tan(M_PI / ((float) n));
    area = numerador / denominador;

    // Fórmula para obtener el valor de Pi: Pi = Área / r^2
    pi = area / pow(r, 2);

    printf("El valor de Pi apróximado es: %.2lf\n", pi);

    return 0;
}
