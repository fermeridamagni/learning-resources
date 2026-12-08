/**
 * 7. Codifique las funciones que realicen las siguientes operaciones, utilizando memoria
 * dinámica:
 *   a) crear una cadena de N caracteres:      char *crearCadena(int N);
 *   b) destruir una cadena de caracteres:     void destruirCadena(char *cadena);
 *   c) desplegar una cadena de caracteres:    void desplegarCadena(char *cadena);
 * Codifique un programa para probar sus funciones, agregue el código que sea necesario.
 */

#include <stdio.h>
#include <stdlib.h>

// a) Crea una cadena dinámica con espacio para N caracteres más el '\0'
char *crearCadena(int N) {
    char *cadena = NULL;
    if (N < 0) {
        return NULL;
    }
    cadena = (char *) malloc((size_t) (N + 1) * sizeof(char));
    if (cadena != NULL) {
        cadena[0] = '\0';
    }
    return cadena;
}

// b) Libera la memoria de la cadena dinámica
void destruirCadena(char *cadena) {
    free(cadena);
}

// c) Imprime la cadena carácter por carácter hasta encontrar '\0'
void desplegarCadena(char *cadena) {
    int i = 0;
    if (cadena == NULL) {
        printf("(cadena nula)\n");
        return;
    }
    while (cadena[i] != '\0') {
        printf("%c", cadena[i]);
        i++;
    }
    printf("\n");
}

int main(void) {
    const char *texto = "Hola, memoria dinamica en C!";
    int len = 0;
    int i;
    char *mi_cadena = NULL;

    // Contamos cuántos caracteres tiene el texto de prueba
    while (texto[len] != '\0') {
        len++;
    }

    mi_cadena = crearCadena(len);
    if (mi_cadena == NULL) {
        printf("Error al reservar memoria.\n");
        return 1;
    }

    // Copiamos el texto en la cadena dinámica
    for (i = 0; i < len; i++) {
        mi_cadena[i] = texto[i];
    }
    mi_cadena[len] = '\0';

    printf("Cadena desplegada: ");
    desplegarCadena(mi_cadena);

    destruirCadena(mi_cadena);
    return 0;
}
