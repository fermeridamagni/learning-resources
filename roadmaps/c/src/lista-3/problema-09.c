/**
 * 9. Codifique las funciones que realicen las siguientes operaciones:
 *   a) buscar un carácter dentro de la cadena (regresa la posición o -1 si no lo encuentra):
 *      int buscarCaracter(char *cadena, char caracter);
 *   b) encontrar la longitud de la cadena (regresa el número de caracteres antes de '\0'):
 *      int obtenerLongitudCadena(char *cadena);
 * Escriba un programa para probar sus funciones.
 */

#include <stdio.h>

// Regresa la longitud de la cadena (sin contar '\0')
int obtenerLongitudCadena(char *cadena) {
    int len = 0;
    if (cadena == NULL) {
        return -1;
    }
    while (cadena[len] != '\0') {
        len++;
    }
    return len;
}

// Regresa el índice de la primera aparición de 'caracter' en 'cadena', o -1 si no existe
int buscarCaracter(char *cadena, char caracter) {
    int i = 0;
    if (cadena == NULL) {
        return -1;
    }
    while (cadena[i] != '\0') {
        if (cadena[i] == caracter) {
            return i;
        }
        i++;
    }
    return -1;
}

int main(void) {
    char frase[50] = "Lenguaje C";
    int pos;

    printf("Cadena de prueba: \"%s\"\n", frase);
    printf("Longitud de la cadena: %d\n\n", obtenerLongitudCadena(frase));

    pos = buscarCaracter(frase, 'g');
    printf("Buscar 'g' -> posicion: %d\n", pos);

    pos = buscarCaracter(frase, 'C');
    printf("Buscar 'C' -> posicion: %d\n", pos);

    pos = buscarCaracter(frase, 'z');
    printf("Buscar 'z' -> posicion: %d (no encontrado)\n", pos);

    return 0;
}
