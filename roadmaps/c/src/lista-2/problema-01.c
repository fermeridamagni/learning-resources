/**
 * 1. Escriba el valor de z para los siguientes casos:
 *    a) x = 0, y = 0   b) x = 0, y = 1   c) x = 1, y = 0   d) x = 1, y = 1
 *    para las siguientes estructuras condicionales:
 *    a. if (((x==0) && (y==1)) || ((x==1) && (y==0))) z = 1; else z = 0;
 *    b. if (((x==1) || (y==0)) && ((x==0) && (y==1))) z = 1; else z = 0;
 *    c. if (x==0) { if (y==0) z = 0; else z = 1; } else { if (y==0) z = 2; else z = 3; }
 */

#include <stdio.h>

int main(void) {
    int casos_x[4] = {0, 0, 1, 1};
    int casos_y[4] = {0, 1, 0, 1};
    const char *etiquetas[4] = {"a)", "b)", "c)", "d)"};
    int i;

    printf("=== Evaluacion de Estructuras Condicionales ===\n\n");
    printf("Caso | x | y | z (inciso a) | z (inciso b) | z (inciso c)\n");
    printf("-----+---+---+--------------+--------------+-------------\n");

    for (i = 0; i < 4; i++) {
        int x = casos_x[i];
        int y = casos_y[i];
        int za, zb, zc;

        // Estructura a (equivale a XOR)
        if (((x == 0) && (y == 1)) || ((x == 1) && (y == 0))) {
            za = 1;
        } else {
            za = 0;
        }

        // Estructura b (siempre da 0 porque x==0 && y==1 contradice x==1 || y==0)
        if (((x == 1) || (y == 0)) && ((x == 0) && (y == 1))) {
            zb = 1;
        } else {
            zb = 0;
        }

        // Estructura c (codifica los 4 pares binarios como 0, 1, 2, 3)
        if (x == 0) {
            if (y == 0) {
                zc = 0;
            } else {
                zc = 1;
            }
        } else {
            if (y == 0) {
                zc = 2;
            } else {
                zc = 3;
            }
        }

        printf(" %s  | %d | %d |      %d       |      %d       |      %d\n", etiquetas[i], x, y, za,
               zb, zc);
    }

    return 0;
}
