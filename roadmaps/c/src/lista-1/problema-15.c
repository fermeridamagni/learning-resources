/**
 * 15. En un universo paralelo, la escalera de N peldaños del problema anterior toma una
 * topología toroidal en donde el último peldaño se une con el primero: a) si se encuentra en
 * el último peldaño (N - 1) y avanza al siguiente, regresa al primero (cero 0) e inversamente
 * b) si se encuentra en el primer peldaño (0) y retrocede, llega al último (N - 1). Considere
 * N = 360, y comienza en el primer peldaño, ¿en qué peldaño se encontrará después de "subir"
 * 2026 peldaños? Sitúese en el peldaño 60 y "baja" 90 peldaños, ¿en cuál peldaño se encuentra?
 * ¿Cómo se relaciona este problema con el conjunto Z_60? Escriba el algoritmo para ascender
 * y descender en la escalera.
 */

#include <stdio.h>

// Asciende 'pasos' peldaños en una escalera circular de N peldaños
int ascender(int inicio, int pasos, int n) {
    int pos = (inicio + pasos) % n;
    if (pos < 0) {
        pos += n;
    }
    return pos;
}

// Desciende 'pasos' peldaños en una escalera circular de N peldaños
int descender(int inicio, int pasos, int n) {
    int pos = (inicio - pasos) % n;
    if (pos < 0) {
        pos += n;
    }
    return pos;
}

int main(void) {
    int n = 360;
    int pos1, pos2;

    printf("=== Escalera con Topologia Toroidal (N = %d) ===\n\n", n);

    // Caso 1: empieza en el primer peldaño (0) y sube 2026 peldaños
    pos1 = ascender(0, 2026, n);
    printf("1. Inicio en 0, subir 2026 peldanos -> peldano actual: %d\n", pos1);

    // Caso 2: empieza en el peldaño 60 y baja 90 peldaños
    pos2 = descender(60, 90, n);
    printf("2. Inicio en 60, bajar 90 peldanos  -> peldano actual: %d\n\n", pos2);

    // Relación con Z_60
    printf("Relacion con el conjunto Z_60:\n");
    printf("  - Esta escalera funciona exactamente con aritmetica modular en Z_N (aqui Z_360).\n");
    printf("  - El conjunto Z_60 = {0, 1, ..., 59} tiene la misma estructura ciclica (como los\n");
    printf("    60 minutos o segundos de un reloj: despues de 59 vuelve a 0).\n");
    printf("  - Ademas, como 360 = 6 * 60, cada 60 peldanos se completa un ciclo de Z_60,\n");
    printf("    es decir, el residuo modulo 60 sigue el mismo comportamiento circular.\n");

    return 0;
}
