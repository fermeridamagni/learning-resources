/**
 * 14. Considere que cuenta con un arreglo unidimensional de caracteres, de longitud arbitraria,
 * pero cuyo final de cadena está denotado por el carácter especial '\0'. Codifique un programa
 * que realice las siguientes actividades:
 *   a. Encontrar la longitud de la cadena.
 *   b. Ordenar alfabéticamente, en orden ascendente y descendente, las letras de la cadena.
 *   c. Desordenar aleatoriamente los caracteres de la cadena.
 *   d. Invertir el orden de los caracteres de la cadena.
 *   e. Cambiar las letras de mayúsculas a minúsculas y viceversa.
 *   f. Insertar un espacio entre dos caracteres (todos los caracteres originales deben estar
 *      presentes al final del espaciado, esto causará que la longitud de la cadena aumente).
 * Al final de todas las operaciones, las cadenas resultantes deben encontrarse delimitadas al
 * final por el carácter de fin de cadena '\0'.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// a) Encuentra la longitud de la cadena contando hasta '\0'
int longitudCadena(const char cad[]) {
    int len = 0;
    while (cad[len] != '\0') {
        len++;
    }
    return len;
}

// Copia manualmente una cadena en otra
void copiarCadena(char dest[], const char orig[]) {
    int i = 0;
    while (orig[i] != '\0') {
        dest[i] = orig[i];
        i++;
    }
    dest[i] = '\0';
}

// b) Ordena los caracteres alfabéticamente (asc = 1 ascendente, asc = 0 descendente)
void ordenarCadena(char cad[], int asc) {
    int n = longitudCadena(cad);
    int i, j;
    char aux;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            int intercambiar = asc ? (cad[j] > cad[j + 1]) : (cad[j] < cad[j + 1]);
            if (intercambiar) {
                aux = cad[j];
                cad[j] = cad[j + 1];
                cad[j + 1] = aux;
            }
        }
    }
    cad[n] = '\0';
}

// c) Desordena aleatoriamente los caracteres
void desordenarCadena(char cad[]) {
    int n = longitudCadena(cad);
    int i, pos;
    char aux;

    for (i = n - 1; i > 0; i--) {
        pos = rand() % (i + 1);
        aux = cad[i];
        cad[i] = cad[pos];
        cad[pos] = aux;
    }
    cad[n] = '\0';
}

// d) Invierte el orden de los caracteres
void invertirCadena(char cad[]) {
    int n = longitudCadena(cad);
    int i;
    char aux;

    for (i = 0; i < n / 2; i++) {
        aux = cad[i];
        cad[i] = cad[n - 1 - i];
        cad[n - 1 - i] = aux;
    }
    cad[n] = '\0';
}

// e) Cambia mayúsculas a minúsculas y viceversa
void cambiarMayusMinus(char cad[]) {
    int i = 0;
    while (cad[i] != '\0') {
        if (cad[i] >= 'A' && cad[i] <= 'Z') {
            cad[i] = (char) (cad[i] + ('a' - 'A'));
        } else if (cad[i] >= 'a' && cad[i] <= 'z') {
            cad[i] = (char) (cad[i] - ('a' - 'A'));
        }
        i++;
    }
}

// f) Inserta un espacio entre cada par de caracteres consecutivos
void espaciarCadena(const char orig[], char dest[]) {
    int n = longitudCadena(orig);
    int i, j = 0;

    for (i = 0; i < n; i++) {
        dest[j++] = orig[i];
        if (i < n - 1) {
            dest[j++] = ' ';
        }
    }
    dest[j] = '\0';
}

int main(void) {
    char original[64] = "ProgramacionC";
    char trabajo[64];
    char espaciada[128];

    srand((unsigned int) time(NULL));

    printf("Cadena original: \"%s\"\n\n", original);

    // a) Longitud
    printf("a) Longitud: %d\n", longitudCadena(original));

    // b) Orden ascendente y descendente
    copiarCadena(trabajo, original);
    ordenarCadena(trabajo, 1);
    printf("b) Orden ascendente:  \"%s\"\n", trabajo);

    copiarCadena(trabajo, original);
    ordenarCadena(trabajo, 0);
    printf("   Orden descendente: \"%s\"\n", trabajo);

    // c) Desordenar
    copiarCadena(trabajo, original);
    desordenarCadena(trabajo);
    printf("c) Desordenada:       \"%s\"\n", trabajo);

    // d) Invertir
    copiarCadena(trabajo, original);
    invertirCadena(trabajo);
    printf("d) Invertida:         \"%s\"\n", trabajo);

    // e) Cambiar mayúsculas y minúsculas
    copiarCadena(trabajo, original);
    cambiarMayusMinus(trabajo);
    printf("e) Mayus/Minus:       \"%s\"\n", trabajo);

    // f) Insertar un espacio entre cada dos caracteres
    espaciarCadena(original, espaciada);
    printf("f) Espaciada:         \"%s\" (nueva longitud: %d)\n", espaciada,
           longitudCadena(espaciada));

    return 0;
}
