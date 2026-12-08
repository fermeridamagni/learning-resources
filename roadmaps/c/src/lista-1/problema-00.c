/**
 * 0. La aritmética Maya utiliza un sistema numérico posicional base 20, en donde un caracol
 * equivale a un 0, un punto equivale a un 1 y una barra es equivalente a 5 puntos. Las barras,
 * puntos y caracoles permiten representar números del 0 al 19.
 * Un número natural en general puede representarse a partir del conjunto de valores Z_20 =
 * {0, 1, 2, ..., 19} mediante n_10 = sumatoria_{k=0}^{M-1} x_k * 20^k.
 * a) Divise un algoritmo para realizar la operación inversa de convertir de base 10 a base 20.
 * b) Convierta los números 169_10, 2019_10, 66234_10, 3141592_10 y 1380273_10 a base 20.
 * c) Represente gráficamente estos 5 números utilizando la convención maya de barras, puntos
 *    y caracoles.
 * d) Finalmente convierta de vuelta estas cantidades de base 20 a base 10.
 */

#include <stdio.h>

// Convierte un número de base 10 a base 20 mediante divisiones sucesivas
// Guarda los dígitos desde el menos significativo (posición 0) y regresa la cantidad de niveles
int decimalABase20(long long num, int digitos[]) {
    int n = 0;

    if (num == 0) {
        digitos[0] = 0;
        return 1;
    }

    while (num > 0) {
        digitos[n] = (int) (num % 20);
        num = num / 20;
        n++;
    }

    return n;
}

// Convierte un arreglo de dígitos en base 20 de regreso a base 10
long long base20ADecimal(const int digitos[], int niveles) {
    long long resultado = 0;
    long long potencia = 1;
    int k;

    for (k = 0; k < niveles; k++) {
        resultado += (long long) digitos[k] * potencia;
        potencia *= 20;
    }

    return resultado;
}

// Dibuja un dígito maya (del 0 al 19) con caracol, puntos y barras
void dibujarDigitoMaya(int valor) {
    int barras;
    int puntos;
    int i;

    if (valor == 0) {
        printf("    (0)   [caracol = 0]\n");
        return;
    }

    barras = valor / 5;
    puntos = valor % 5;

    // Primero imprimimos los puntos arriba (si hay)
    if (puntos > 0) {
        printf("    ");
        for (i = 0; i < puntos; i++) {
            printf("o ");
        }
        printf("\n");
    }

    // Después imprimimos las barras debajo
    for (i = 0; i < barras; i++) {
        printf("    =====\n");
    }
}

int main(void) {
    long long numeros[5] = {169, 2019, 66234, 3141592, 1380273};
    int digitos[32];
    int i, j, niveles;
    long long comprobacion;

    printf("=== Conversion de Base 10 a Numeracion Maya (Base 20) ===\n\n");

    for (i = 0; i < 5; i++) {
        // Paso 1: convertir de base 10 a base 20
        niveles = decimalABase20(numeros[i], digitos);

        printf("Numero original (base 10): %lld\n", numeros[i]);

        // Mostramos los dígitos en base 20 de mayor a menor nivel
        printf("Digitos en base 20 (nivel mas alto a mas bajo): [");
        for (j = niveles - 1; j >= 0; j--) {
            printf("%d", digitos[j]);
            if (j > 0) {
                printf(", ");
            }
        }
        printf("]\n");

        // Paso 2: representación gráfica maya vertical
        printf("Representacion Maya:\n");
        for (j = niveles - 1; j >= 0; j--) {
            printf("  Nivel %d (20^%d) -> valor %d:\n", j + 1, j, digitos[j]);
            dibujarDigitoMaya(digitos[j]);
        }

        // Paso 3: convertir de vuelta a base 10
        comprobacion = base20ADecimal(digitos, niveles);
        printf("Reconversion a base 10: %lld\n", comprobacion);
        printf("-------------------------------------------------\n\n");
    }

    return 0;
}
