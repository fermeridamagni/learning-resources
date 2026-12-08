/**
 * 11. Codifique una función que:
 *   a) represente un número entero en una cadena de caracteres en donde cada carácter representa
 *      el signo ('+' o '-') y los dígitos del número:
 *      int convertirEnteroACadena(char *numero, int n);
 *   b) de un número representado por una cadena de caracteres calcule el número entero
 *      correspondiente (el resultado lo regresa por referencia en la lista de parámetros):
 *      int convertirCadenaANumero(int *n, char *numero);
 * Ambas funciones regresan un entero que indica si la operación se realizó con éxito (1) o no (0).
 */

#include <stdio.h>

// a) Convierte un entero 'n' a cadena con signo explícito ('+' o '-') seguido de sus dígitos
int convertirEnteroACadena(char *numero, int n) {
    char temp[32];
    int len = 0;
    int pos = 0;
    int i;
    long long valor = (long long) n;

    if (numero == NULL) {
        return 0;
    }

    if (valor < 0) {
        numero[pos++] = '-';
        valor = -valor;
    } else {
        numero[pos++] = '+';
    }

    if (valor == 0) {
        numero[pos++] = '0';
        numero[pos] = '\0';
        return 1;
    }

    // Extraemos los dígitos de derecha a izquierda
    while (valor > 0) {
        temp[len++] = (char) ('0' + (valor % 10));
        valor = valor / 10;
    }

    // Los copiamos en orden correcto
    for (i = len - 1; i >= 0; i--) {
        numero[pos++] = temp[i];
    }
    numero[pos] = '\0';

    return 1;
}

// b) Convierte una cadena con signo opcional ('+' o '-') y dígitos a entero
int convertirCadenaANumero(int *n, char *numero) {
    int i = 0;
    int signo = 1;
    long long acum = 0;
    int hay_digitos = 0;

    if (n == NULL || numero == NULL || numero[0] == '\0') {
        return 0;
    }

    if (numero[0] == '+') {
        signo = 1;
        i = 1;
    } else if (numero[0] == '-') {
        signo = -1;
        i = 1;
    }

    while (numero[i] != '\0') {
        if (numero[i] < '0' || numero[i] > '9') {
            return 0; // carácter inválido
        }
        acum = acum * 10 + (numero[i] - '0');
        hay_digitos = 1;
        i++;
    }

    if (!hay_digitos) {
        return 0;
    }

    *n = (int) (signo * acum);
    return 1;
}

int main(void) {
    int pruebas[3] = {2026, -458, 0};
    char cadena[32];
    int recuperado = 0;
    int i, ok;
    char invalida[16] = "+12a4";

    printf("=== Conversion entre Enteros y Cadenas ===\n\n");

    for (i = 0; i < 3; i++) {
        ok = convertirEnteroACadena(cadena, pruebas[i]);
        printf("Entero %5d -> cadena \"%s\" (exito=%d)", pruebas[i], cadena, ok);
        ok = convertirCadenaANumero(&recuperado, cadena);
        printf(" -> de vuelta a entero: %5d (exito=%d)\n", recuperado, ok);
    }

    ok = convertirCadenaANumero(&recuperado, invalida);
    printf("\nPrueba con cadena invalida \"%s\" -> exito = %d (esperado 0)\n", invalida, ok);

    return 0;
}
