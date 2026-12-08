/**
 * 6. Proponga un algoritmo para convertir números de base n (Z_n) a base m (Z_m) y viceversa.
 */

#include <stdio.h>

// Convierte un carácter ('0'-'9' o 'A'-'Z') a su valor numérico
int caracterAValor(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'Z') {
        return 10 + (c - 'A');
    }
    if (c >= 'a' && c <= 'z') {
        return 10 + (c - 'a');
    }
    return -1;
}

// Convierte un valor numérico (0-35) a carácter
char valorACaracter(int v) {
    if (v < 10) {
        return (char) ('0' + v);
    }
    return (char) ('A' + (v - 10));
}

// Convierte una cadena en base n a base 10
unsigned long long baseNADecimal(const char numero[], int base_n) {
    unsigned long long decimal = 0;
    int i = 0;
    int digito;

    while (numero[i] != '\0') {
        digito = caracterAValor(numero[i]);
        decimal = decimal * (unsigned long long) base_n + (unsigned long long) digito;
        i++;
    }

    return decimal;
}

// Convierte un número en base 10 a una cadena en base m
void decimalABaseM(unsigned long long decimal, int base_m, char salida[]) {
    char temp[65];
    int n = 0;
    int i;

    if (decimal == 0) {
        salida[0] = '0';
        salida[1] = '\0';
        return;
    }

    // Obtenemos los residuos en orden inverso
    while (decimal > 0) {
        temp[n] = valorACaracter((int) (decimal % (unsigned long long) base_m));
        decimal = decimal / (unsigned long long) base_m;
        n++;
    }

    // Invertimos la cadena resultante
    for (i = 0; i < n; i++) {
        salida[i] = temp[n - 1 - i];
    }
    salida[n] = '\0';
}

// Convierte de base n a base m usando base 10 como puente
void convertirBase(const char entrada[], int base_n, int base_m, char salida[]) {
    unsigned long long dec = baseNADecimal(entrada, base_n);
    decimalABaseM(dec, base_m, salida);
}

int main(void) {
    char resultado[65];
    char regreso[65];

    printf("=== Conversion de Base n a Base m y Viceversa ===\n\n");

    // Ejemplo 1: base 2 <-> base 16
    convertirBase("10110110", 2, 16, resultado);
    convertirBase(resultado, 16, 2, regreso);
    printf("10110110 (base 2) -> %s (base 16) -> %s (base 2)\n", resultado, regreso);

    // Ejemplo 2: base 16 <-> base 8
    convertirBase("7E3", 16, 8, resultado);
    convertirBase(resultado, 8, 16, regreso);
    printf("7E3 (base 16) -> %s (base 8) -> %s (base 16)\n", resultado, regreso);

    // Ejemplo 3: base 10 <-> base 20
    convertirBase("2019", 10, 20, resultado);
    convertirBase(resultado, 20, 10, regreso);
    printf("2019 (base 10) -> %s (base 20) -> %s (base 10)\n", resultado, regreso);

    // Ejemplo 4: base 5 <-> base 12
    convertirBase("4321", 5, 12, resultado);
    convertirBase(resultado, 12, 5, regreso);
    printf("4321 (base 5) -> %s (base 12) -> %s (base 5)\n", resultado, regreso);

    return 0;
}
