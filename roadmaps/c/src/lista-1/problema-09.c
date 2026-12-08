/**
 * 9. Genere un árbol de q ramas y profundidad L. Recorra el árbol de la raíz a las hojas para
 * generar todas las palabras de longitud L = 3 y q = 0, 1, 2, 3, 4. ¿Cuántas palabras podrán
 * generarse para L = 6 y q = 5, 6, 7, 8 y 9?
 */

#include <stdio.h>

// Recorre el árbol recursivamente desde la raíz (nivel 0) hasta las hojas (nivel L)
void generarPalabras(int q, int L, int nivel, char palabra[], int *contador) {
    int rama;

    // Caso base: llegamos a una hoja, imprimimos la palabra formada
    if (nivel == L) {
        palabra[L] = '\0';
        printf("%s ", palabra);
        (*contador)++;
        if (*contador % 12 == 0) {
            printf("\n");
        }
        return;
    }

    // Exploramos cada una de las q ramas del nodo actual
    for (rama = 0; rama < q; rama++) {
        palabra[nivel] = (char) ('0' + rama);
        generarPalabras(q, L, nivel + 1, palabra, contador);
    }
}

// Calcula q^L usando multiplicaciones simples
unsigned long long potenciaEntera(unsigned long long base, int exp) {
    unsigned long long res = 1;
    int i;
    for (i = 0; i < exp; i++) {
        res *= base;
    }
    return res;
}

int main(void) {
    int q;
    int L = 3;
    char palabra[16];
    int contador;

    printf("=== Generacion de Palabras con Arbol de q Ramas y Profundidad L = %d ===\n\n", L);

    for (q = 0; q <= 4; q++) {
        contador = 0;
        printf("q = %d, L = %d:\n", q, L);

        if (q == 0) {
            printf("  (No hay ramas, por lo tanto se generan 0 palabras)\n");
        } else {
            generarPalabras(q, L, 0, palabra, &contador);
            if (contador % 12 != 0) {
                printf("\n");
            }
        }
        printf("  Total de palabras generadas: %d\n\n", contador);
    }

    printf("=== Cantidad de Palabras para L = 6 (formula q^L) ===\n");
    for (q = 5; q <= 9; q++) {
        printf("  q = %d, L = 6 -> %d^6 = %llu palabras\n", q, q,
               potenciaEntera((unsigned long long) q, 6));
    }

    return 0;
}
