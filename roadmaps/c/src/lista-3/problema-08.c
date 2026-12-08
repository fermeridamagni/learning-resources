/**
 * 8. Codifique las funciones que realicen las siguientes operaciones:
 *   a) copiar una cadena fuente a una cadena destino:
 *      int copiarCadenas(char *destino, char *fuente);
 *   b) concatenar dos cadenas, colocando la concatenación en una tercera cadena resultante:
 *      int concatenarCadenas(char *sol, char *cadA, char *cadB);
 * Las funciones deben regresar un entero indicando si la operación pudo realizarse con éxito
 * (EXITO = 1) o no (ERROR = 0). Escriba un programa para probar sus funciones.
 */

#include <stdio.h>
#include <stdlib.h>

#define EXITO 1
#define ERROR 0

// a) Copia la cadena 'fuente' en 'destino'
int copiarCadenas(char *destino, char *fuente) {
    int i = 0;
    if (destino == NULL || fuente == NULL) {
        return ERROR;
    }
    while (fuente[i] != '\0') {
        destino[i] = fuente[i];
        i++;
    }
    destino[i] = '\0';
    return EXITO;
}

// b) Concatena cadA y cadB dentro de sol
int concatenarCadenas(char *sol, char *cadA, char *cadB) {
    int i = 0, j = 0;
    if (sol == NULL || cadA == NULL || cadB == NULL) {
        return ERROR;
    }
    while (cadA[i] != '\0') {
        sol[j] = cadA[i];
        i++;
        j++;
    }
    i = 0;
    while (cadB[i] != '\0') {
        sol[j] = cadB[i];
        i++;
        j++;
    }
    sol[j] = '\0';
    return EXITO;
}

int main(void) {
    char cadA[30] = "Fundamentos de ";
    char cadB[30] = "Programacion";
    char copia[60];
    char concatenada[80];
    int estado;

    // Prueba de copiarCadenas
    estado = copiarCadenas(copia, cadA);
    printf("copiarCadenas -> estado: %d | resultado: \"%s\"\n", estado, copia);

    // Prueba de concatenarCadenas
    estado = concatenarCadenas(concatenada, cadA, cadB);
    printf("concatenarCadenas -> estado: %d | resultado: \"%s\"\n", estado, concatenada);

    // Prueba de error con puntero NULL
    estado = copiarCadenas(NULL, cadA);
    printf("copiarCadenas con NULL -> estado: %d (ERROR esperado = 0)\n", estado);

    return 0;
}
