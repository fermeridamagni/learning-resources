/**
 * 10. Codifique las funciones que realicen las siguientes operaciones:
 *   a) comparar si dos cadenas son iguales (regresa el número de diferencias, 0 si son iguales):
 *      int compararCadenas(char *cadena, char *cadenaB);
 *   b) invertir la cadena (regresa 1 si la inversión se realizó con éxito, 0 en caso contrario):
 *      int invertirCadena(char *inversion, char *original);
 * Escriba un programa para probar sus funciones.
 */

#include <stdio.h>

// a) Cuenta cuántas posiciones difieren entre dos cadenas (0 si son idénticas)
int compararCadenas(char *cadena, char *cadenaB) {
    int i = 0;
    int diferencias = 0;

    if (cadena == NULL || cadenaB == NULL) {
        return -1;
    }

    // Comparamos mientras ambas cadenas tengan caracteres
    while (cadena[i] != '\0' && cadenaB[i] != '\0') {
        if (cadena[i] != cadenaB[i]) {
            diferencias++;
        }
        i++;
    }

    // Sumamos los caracteres sobrantes si una cadena es más larga que la otra
    while (cadena[i] != '\0') {
        diferencias++;
        i++;
    }
    while (cadenaB[i] != '\0') {
        diferencias++;
        i++;
    }

    return diferencias;
}

// b) Invierte 'original' y guarda el resultado en 'inversion'
int invertirCadena(char *inversion, char *original) {
    int len = 0;
    int i;

    if (inversion == NULL || original == NULL) {
        return 0;
    }

    while (original[len] != '\0') {
        len++;
    }

    for (i = 0; i < len; i++) {
        inversion[i] = original[len - 1 - i];
    }
    inversion[len] = '\0';

    return 1;
}

int main(void) {
    char cad1[30] = "computadora";
    char cad2[30] = "computadora";
    char cad3[30] = "computacion";
    char invertida[30];
    int ok;

    printf("=== Comparacion e Inversion de Cadenas ===\n\n");

    printf("Comparar \"%s\" y \"%s\" -> diferencias: %d\n", cad1, cad2,
           compararCadenas(cad1, cad2));
    printf("Comparar \"%s\" y \"%s\" -> diferencias: %d\n\n", cad1, cad3,
           compararCadenas(cad1, cad3));

    ok = invertirCadena(invertida, cad1);
    printf("Invertir \"%s\" -> estado: %d | resultado: \"%s\"\n", cad1, ok, invertida);

    return 0;
}
