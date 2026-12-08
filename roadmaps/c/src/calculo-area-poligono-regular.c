/**
 * Diseñe un algoritmo que calcule el área de cualquier polígono regular.
 *
 * Las entradas son:
 *  - Número de lados (n)
 *  - Tamaño del lado (l)
 *
 * Salidas:
 * - Área del polígono regular
 */

#include <math.h>
#include <stdio.h>

int main(void) {
    int n;                               // Número de lados
    double l;                            // Tamaño del lado
    double area, numerador, denominador; // Área del polígono regular

    printf("\n");

    printf("Ingrese el número de lados del polígono regular: ");
    scanf("%d", &n);

    // El numero de lados debe debe de ser un numero entero mayor o igual a 3
    if (n < 3) {
        printf("El número de lados debe ser mayor o igual a 3.\n");
        return 1;
    }

    printf("Ingrese el tamaño del lado del polígono regular: ");
    scanf("%lf", &l);

    // Fórmula del área de un polígono regular: (n * l^2) / (4 * tan(π/n))
    numerador = ((float) n) * pow(l, 2);
    denominador = 4 * tan(M_PI / ((float) n));
    area = numerador / denominador;

    printf("El área del polígono regular es: %.2lf\n", area);

    return 0;
}
