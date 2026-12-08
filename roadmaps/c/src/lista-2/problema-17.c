/**
 * 17. Utilizando arreglos, escriba un programa que convierta un número de base N a base M
 * y viceversa.
 */

#include <stdio.h>

// Convierte un arreglo de dígitos (digitos[0] = menos significativo) de base N a decimal
unsigned long long arregloADecimal(const int digitos[], int tam, int base_n) {
    unsigned long long decimal = 0;
    unsigned long long potencia = 1;
    int i;

    for (i = 0; i < tam; i++) {
        decimal += (unsigned long long) digitos[i] * potencia;
        potencia *= (unsigned long long) base_n;
    }

    return decimal;
}

// Convierte un número decimal a un arreglo de dígitos en base M (digitos[0] = menos significativo)
int decimalAArreglo(unsigned long long decimal, int base_m, int salida[]) {
    int n = 0;

    if (decimal == 0) {
        salida[0] = 0;
        return 1;
    }

    while (decimal > 0) {
        salida[n] = (int) (decimal % (unsigned long long) base_m);
        decimal = decimal / (unsigned long long) base_m;
        n++;
    }

    return n;
}

// Convierte un arreglo de dígitos de base N a base M
int convertirArregloBase(const int entrada[], int tam_in, int base_n, int base_m, int salida[]) {
    unsigned long long decimal = arregloADecimal(entrada, tam_in, base_n);
    return decimalAArreglo(decimal, base_m, salida);
}

// Imprime el número representado en el arreglo (del dígito más significativo al menos)
void imprimirNumeroBase(const int digitos[], int tam, int base) {
    int i;
    for (i = tam - 1; i >= 0; i--) {
        if (digitos[i] < 10) {
            printf("%d", digitos[i]);
        } else if (digitos[i] < 36) {
            printf("%c", 'A' + (digitos[i] - 10));
        } else {
            printf("[%d]", digitos[i]);
        }
    }
    printf(" (base %d)", base);
}

int main(void) {
    // Ejemplo 1: 10110110 en base 2 (LSB primero: {0, 1, 1, 0, 1, 1, 0, 1}) -> base 16 -> base 2
    int num1[8] = {0, 1, 1, 0, 1, 1, 0, 1};
    int res1[64], vuelta1[64];
    int tam_r1, tam_v1;

    // Ejemplo 2: 2019 en base 10 (LSB primero: {9, 1, 0, 2}) -> base 4 -> base 10
    int num2[4] = {9, 1, 0, 2};
    int res2[64], vuelta2[64];
    int tam_r2, tam_v2;

    printf("=== Conversion de Base N a Base M y Viceversa usando Arreglos ===\n\n");

    tam_r1 = convertirArregloBase(num1, 8, 2, 16, res1);
    tam_v1 = convertirArregloBase(res1, tam_r1, 16, 2, vuelta1);
    printf("Ejemplo 1: ");
    imprimirNumeroBase(num1, 8, 2);
    printf(" -> ");
    imprimirNumeroBase(res1, tam_r1, 16);
    printf(" -> ");
    imprimirNumeroBase(vuelta1, tam_v1, 2);
    printf("\n");

    tam_r2 = convertirArregloBase(num2, 4, 10, 4, res2);
    tam_v2 = convertirArregloBase(res2, tam_r2, 4, 10, vuelta2);
    printf("Ejemplo 2: ");
    imprimirNumeroBase(num2, 4, 10);
    printf(" -> ");
    imprimirNumeroBase(res2, tam_r2, 4);
    printf(" -> ");
    imprimirNumeroBase(vuelta2, tam_v2, 10);
    printf("\n");

    return 0;
}
