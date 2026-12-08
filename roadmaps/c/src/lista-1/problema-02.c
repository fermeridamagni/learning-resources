/**
 * 2. Enuncie el Teorema Fundamental de la Aritmética y el Teorema Fundamental del Álgebra.
 * Señale su importancia en la búsqueda de soluciones enteras a Ecuaciones Diofantinas.
 */

#include <stdio.h>

// Calcula el máximo común divisor con el algoritmo de Euclides
int mcd(int a, int b) {
    int resto;

    if (a < 0) {
        a = -a;
    }
    if (b < 0) {
        b = -b;
    }

    while (b != 0) {
        resto = a % b;
        a = b;
        b = resto;
    }

    return a;
}

// Factoriza un número entero positivo en factores primos
void factorizarEnPrimos(int n) {
    int d = 2;
    int primero = 1;

    printf("%d = ", n);
    while (d * d <= n) {
        while (n % d == 0) {
            if (!primero) {
                printf(" * ");
            }
            printf("%d", d);
            primero = 0;
            n = n / d;
        }
        d++;
    }
    if (n > 1) {
        if (!primero) {
            printf(" * ");
        }
        printf("%d", n);
    }
    printf("\n");
}

int main(void) {
    int g;

    printf("=== Teoremas Fundamentales y Ecuaciones Diofantinas ===\n\n");

    printf("1. Teorema Fundamental de la Aritmetica:\n");
    printf("   Todo numero entero mayor que 1 se puede expresar de manera unica\n");
    printf("   (salvo el orden) como un producto de numeros primos.\n\n");

    printf("2. Teorema Fundamental del Algebra:\n");
    printf("   Todo polinomio de grado n >= 1 con coeficientes complejos tiene\n");
    printf("   al menos una raiz compleja (y exactamente n raices contando\n");
    printf("   multiplicidades en el plano complejo).\n\n");

    printf("3. Importancia en Ecuaciones Diofantinas:\n");
    printf("   - Una ecuacion diofantina busca soluciones exclusivamente ENTERAS\n");
    printf("     para ecuaciones polinomiales con coeficientes enteros.\n");
    printf("   - El Teorema Fundamental del Algebra garantiza que un polinomio\n");
    printf("     tiene raices en los complejos, pero NO garantiza que sean enteras.\n");
    printf("   - El Teorema Fundamental de la Aritmetica permite usar divisibilidad,\n");
    printf("     MCD y factorizacion unica para decidir cuando existen soluciones\n");
    printf("     enteras. Por ejemplo, ax + by = c tiene solucion entera si y solo\n");
    printf("     si mcd(a, b) divide a c.\n\n");

    // Pequeña demostración práctica
    printf("=== Ejemplo practico ===\n");
    printf("Factorizacion unica de 360: ");
    factorizarEnPrimos(360);

    // Ecuación 12x + 18y = 30
    g = mcd(12, 18);
    printf("Ecuacion 12x + 18y = 30 -> mcd(12, 18) = %d. ", g);
    if (30 % g == 0) {
        printf("30 es divisible entre %d, SI tiene soluciones enteras.\n", g);
    } else {
        printf("NO tiene soluciones enteras.\n");
    }

    // Ecuación 12x + 18y = 25
    printf("Ecuacion 12x + 18y = 25 -> mcd(12, 18) = %d. ", g);
    if (25 % g == 0) {
        printf("SI tiene soluciones enteras.\n");
    } else {
        printf("25 no es divisible entre %d, NO tiene soluciones enteras.\n", g);
    }

    return 0;
}
