/**
 * 6. Indique el estado de las cadenas antes y después de invocar cada función. Codifique y/o
 * complete las funciones que sean necesarias.
 * (Programa de Rayuela, Julio Cortázar con crearArreglo, concatenar, relatar, redactar y
 * destruirArreglo.)
 */

#include <stdio.h>
#include <stdlib.h>

// Crea una cadena dinámica de N caracteres e inicializa el primer carácter en '\0'
char *crearArreglo(int N) {
    char *arr = NULL;
    if (N <= 0) {
        return NULL;
    }
    arr = (char *) malloc((size_t) N * sizeof(char));
    if (arr != NULL) {
        arr[0] = '\0';
    }
    return arr;
}

void destruirArreglo(char *arr) {
    free(arr);
}

// Corrige el original: cadena[c] != '\0' (en vez de '0') y printf("%c", cadena[c])
void relatar(const char *cadena) {
    int c = 0;
    if (cadena == NULL) {
        return;
    }
    for (c = 0; cadena[c] != '\0'; c++) {
        printf("%c", cadena[c]);
    }
    printf("\n");
}

// Escribe en 'nuevo' la concatenación de prefijo + sufijo
void concatenar(char *nuevo, const char *prefijo, const char *sufijo) {
    int k = 0, q = 0;
    if (nuevo == NULL || prefijo == NULL || sufijo == NULL) {
        return;
    }
    for (k = 0, q = 0; prefijo[k] != '\0'; k++, q++) {
        nuevo[q] = prefijo[k];
    }
    for (k = 0; sufijo[k] != '\0'; k++, q++) {
        nuevo[q] = sufijo[k];
    }
    nuevo[q] = '\0';
}

// Agrega 'cadena' al final de 'texto'
void redactar(char *texto, const char *cadena) {
    int k = 0, q = 0;
    if (texto == NULL || cadena == NULL) {
        return;
    }
    for (q = 0; texto[q] != '\0'; q++) {}
    for (k = 0; cadena[k] != '\0'; k++, q++) {
        texto[q] = cadena[k];
    }
    texto[q] = '\0';
}

int main(void) {
    // Corregidos los punto y coma faltantes en linea0 y linea1 del enunciado
    char linea0[60] = "¿Encontraria a la Maga? ";
    char linea1[60] = "Andabamos sin buscarnos ";
    char linea2[60] = "pero sabiendo que andabamos para encontrarnos. ";
    char linea3[60] = "Rayuela, Julio Cortazar";
    char *rayuela = NULL;

    printf("=== Estado de la Cadena 'rayuela' Antes y Despues de Cada Funcion ===\n\n");

    rayuela = crearArreglo(339);
    printf("Despues de crearArreglo(339): \"%s\"\n\n", rayuela);

    // Nota: en el enunciado concatenar se llamaba con 2 argumentos, pero su definicion lleva 3
    // (nuevo, prefijo, sufijo). Aqui usamos los 3 argumentos correctamente.
    printf("Antes de concatenar(rayuela, linea0, linea1): \"%s\"\n", rayuela);
    concatenar(rayuela, linea0, linea1);
    printf("Despues -> ");
    relatar(rayuela);

    printf("\nAntes de concatenar(rayuela, linea1, linea2): \"%s\"\n", rayuela);
    concatenar(rayuela, linea1, linea2);
    printf("Despues -> ");
    relatar(rayuela);

    printf("\nAntes de concatenar(rayuela, linea0, linea3): \"%s\"\n", rayuela);
    concatenar(rayuela, linea0, linea3);
    printf("Despues -> ");
    relatar(rayuela);

    // Limpiamos rayuela para redactar el parrafo completo con las 4 lineas
    rayuela[0] = '\0';
    printf("\nLimpiando rayuela antes de redactar las 4 lineas:\n");

    redactar(rayuela, linea0);
    printf("Tras redactar linea0: ");
    relatar(rayuela);

    redactar(rayuela, linea1);
    printf("Tras redactar linea1: ");
    relatar(rayuela);

    redactar(rayuela, linea2);
    printf("Tras redactar linea2: ");
    relatar(rayuela);

    redactar(rayuela, linea3);
    printf("Tras redactar linea3: ");
    relatar(rayuela);

    destruirArreglo(rayuela);
    return 0;
}
