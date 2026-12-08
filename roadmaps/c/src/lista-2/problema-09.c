/**
 * 9. Calcule el número decimal correspondiente al arreglo de bits (el dígito menos significativo
 * es el digito[0]):
 *    digito = {1, 0, 0, 1, 0, 1, 0, 1}
 * Modifique el código para que pueda convertir de cualquier base a decimal y calcule el número
 * correspondiente para:
 *    a) base 4:  {3, 2, 0, 2, 1, 1, 0, 3}
 *    b) base 16: {5, E, 9, C, 2, 3, F, A}
 *    c) base 20: {15, 9, 7, 1, 3, 10, 5, 2}
 * Escriba el código respectivo para convertir de nuevo el número decimal a otra base distinta.
 */

#include <stdio.h>

#define N 8

// Convierte un arreglo de dígitos (con digito[0] menos significativo) en cualquier base a decimal
unsigned long long baseADecimal(const int digito[], int tam, int base) {
    unsigned long long num = 0;
    unsigned long long potencia = 1;
    int k;

    for (k = 0; k < tam; k++) {
        num += (unsigned long long) digito[k] * potencia;
        potencia *= (unsigned long long) base;
    }

    return num;
}

// Convierte un número decimal a otra base distinta y lo guarda en 'salida' (LSB en salida[0])
int decimalABase(unsigned long long num, int base, int salida[]) {
    int n = 0;

    if (num == 0) {
        salida[0] = 0;
        return 1;
    }

    while (num > 0) {
        salida[n] = (int) (num % (unsigned long long) base);
        num = num / (unsigned long long) base;
        n++;
    }

    return n;
}

// Imprime un número representado en un arreglo de dígitos (desde el más significativo)
void imprimirDigitos(const int dig[], int tam, int base) {
    int i;
    for (i = tam - 1; i >= 0; i--) {
        if (base <= 16) {
            if (dig[i] < 10) {
                printf("%d", dig[i]);
            } else {
                printf("%c", 'A' + (dig[i] - 10));
            }
        } else {
            printf("%d", dig[i]);
            if (i > 0) {
                printf(":");
            }
        }
    }
}

int main(void) {
    // Arreglo original del problema (base 2, digito[0] es el menos significativo)
    int bin[N] = {1, 0, 0, 1, 0, 1, 0, 1};
    // a) Base 4
    int base4[N] = {3, 2, 0, 2, 1, 1, 0, 3};
    // b) Base 16: {5, E(14), 9, C(12), 2, 3, F(15), A(10)}
    int base16[N] = {5, 14, 9, 12, 2, 3, 15, 10};
    // c) Base 20
    int base20[N] = {15, 9, 7, 1, 3, 10, 5, 2};

    int convertido[64];
    int tam;
    unsigned long long dec;

    printf("=== Conversion de Arreglo de Digitos (digito[0] = LSB) a Decimal ===\n\n");

    // Caso base 2 original
    dec = baseADecimal(bin, N, 2);
    printf("Original (base 2)  -> decimal = %llu\n", dec);
    tam = decimalABase(dec, 16, convertido);
    printf("  Convertido a base 16: ");
    imprimirDigitos(convertido, tam, 16);
    printf("\n\n");

    // a) Base 4
    dec = baseADecimal(base4, N, 4);
    printf("a) Base 4  {3,2,0,2,1,1,0,3}       -> decimal = %llu\n", dec);
    tam = decimalABase(dec, 8, convertido);
    printf("   Convertido a base 8:  ");
    imprimirDigitos(convertido, tam, 8);
    printf("\n\n");

    // b) Base 16
    dec = baseADecimal(base16, N, 16);
    printf("b) Base 16 {5,E,9,C,2,3,F,A}       -> decimal = %llu\n", dec);
    tam = decimalABase(dec, 2, convertido);
    printf("   Convertido a base 2:  ");
    imprimirDigitos(convertido, tam, 2);
    printf("\n\n");

    // c) Base 20
    dec = baseADecimal(base20, N, 20);
    printf("c) Base 20 {15,9,7,1,3,10,5,2}     -> decimal = %llu\n", dec);
    tam = decimalABase(dec, 16, convertido);
    printf("   Convertido a base 16: ");
    imprimirDigitos(convertido, tam, 16);
    printf("\n");

    return 0;
}
