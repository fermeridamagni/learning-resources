/**
 * 13. Determine los siguientes 13 números de las siguientes secuencias. Deduzca una expresión
 * matemática que las genere y escriba el algoritmo correspondiente, utilizando ciclos, que las
 * reproduzca:
 *   a. 1 0 1 0 1 0 1 0 1 0 1 0 1 0 1 ...
 *   b. 111 0 1111 0 11111 0 111111 0 ...
 *   c. 0, -1, 1, -2, 2, -3, 3, -4, 4, -5, 5, -6, 6, ...
 *   d. 9, 12, 15, 18, 21, 24, 27, ...
 *   e. -19, -27, -35, -43, -51, -59, ...
 *   f. 2, 3, 5, 7, 4, 6, 10, 14, 6, 9, 15, 21, 8, 12, 20, 28, ...
 *   g. 0, -1, 2, -3, 4, -5, 6, -7, 8, -9, 10, ...
 *   h. 7, 3, 10, 13, 23, 36, 59, 95, 154, 249, 403, ...
 */

#include <stdio.h>

int main(void) {
    int i, j;

    // a) 1 0 1 0 ... (dados 15 términos -> siguientes 13 desde i = 15 hasta 27)
    printf("a) Formula: a(i) = (i + 1) mod 2  (para i = 0, 1, 2, ...)\n");
    printf("   Siguientes 13: ");
    for (i = 15; i < 15 + 13; i++) {
        printf("%d ", (i + 1) % 2);
    }
    printf("\n\n");

    // b) 111 0 1111 0 11111 0 111111 0 ... (dados 8 elementos -> siguientes 13 desde i = 8..20)
    // En posiciones pares imprime (3 + i/2) unos; en posiciones impares imprime 0
    printf("b) Formula: si i es par -> bloque de (3 + i/2) unos; si i es impar -> 0\n");
    printf("   Siguientes 13:\n   ");
    for (i = 8; i < 8 + 13; i++) {
        if (i % 2 == 0) {
            int cant_unos = 3 + i / 2;
            for (j = 0; j < cant_unos; j++) {
                printf("1");
            }
            printf(" ");
        } else {
            printf("0 ");
        }
    }
    printf("\n\n");

    // c) 0, -1, 1, -2, 2, -3, 3, -4, 4, -5, 5, -6, 6 (dados 13 términos -> i = 13..25)
    printf("c) Formula: a(0) = 0; si i impar -> -(i+1)/2; si i par -> i/2\n");
    printf("   Siguientes 13: ");
    for (i = 13; i < 13 + 13; i++) {
        int val = (i % 2 == 1) ? -((i + 1) / 2) : (i / 2);
        printf("%d ", val);
    }
    printf("\n\n");

    // d) 9, 12, 15, 18, 21, 24, 27 (dados 7 términos -> i = 7..19)
    printf("d) Formula: a(i) = 9 + 3*i\n");
    printf("   Siguientes 13: ");
    for (i = 7; i < 7 + 13; i++) {
        printf("%d ", 9 + 3 * i);
    }
    printf("\n\n");

    // e) -19, -27, -35, -43, -51, -59 (dados 6 términos -> i = 6..18)
    printf("e) Formula: a(i) = -19 - 8*i\n");
    printf("   Siguientes 13: ");
    for (i = 6; i < 6 + 13; i++) {
        printf("%d ", -19 - 8 * i);
    }
    printf("\n\n");

    // f) 2, 3, 5, 7, 4, 6, 10, 14, 6, 9, 15, 21, 8, 12, 20, 28 (dados 16 términos -> i = 16..28)
    printf("f) Formula: a(i) = primos[i mod 4] * (i/4 + 1), con primos = {2, 3, 5, 7}\n");
    printf("   Siguientes 13: ");
    {
        int primos[4] = {2, 3, 5, 7};
        for (i = 16; i < 16 + 13; i++) {
            printf("%d ", primos[i % 4] * (i / 4 + 1));
        }
    }
    printf("\n\n");

    // g) 0, -1, 2, -3, 4, -5, 6, -7, 8, -9, 10 (dados 11 términos -> i = 11..23)
    printf("g) Formula: a(i) = (-1)^i * i\n");
    printf("   Siguientes 13: ");
    for (i = 11; i < 11 + 13; i++) {
        int val = (i % 2 == 0) ? i : -i;
        printf("%d ", val);
    }
    printf("\n\n");

    // h) 7, 3, 10, 13, 23, 36, 59, 95, 154, 249, 403 (dados 11 términos -> siguientes 13)
    printf("h) Formula: a(0) = 7, a(1) = 3, a(i) = a(i-1) + a(i-2)\n");
    printf("   Siguientes 13: ");
    {
        long long anterior = 249;
        long long actual = 403;
        long long siguiente;
        for (i = 0; i < 13; i++) {
            siguiente = anterior + actual;
            printf("%lld ", siguiente);
            anterior = actual;
            actual = siguiente;
        }
    }
    printf("\n");

    return 0;
}
