/**
 * 14. Una escalera tiene N peldaños. A cada peldaño se le asigna como índice un número natural
 * consecutivo, comenzando por el primer peldaño, el cual tiene asignado el número 0, hasta
 * el último, cuyo índice es N - 1. Proponga un pseudocódigo para subir/bajar la escalera,
 * desde el primer al último peldaño (y viceversa), en incrementos/decrementos de k peldaños.
 * ¿Cuántos pasos le toma subir una escalera de N = 100 peldaños, con incrementos/decrementos
 * de k = 1, 2, 3, 5, 7, 11, 13?
 */

#include <stdio.h>

/*
 * Pseudocodigo:
 *
 * Funcion subirEscalera(N, k):
 *   posicion = 0
 *   pasos = 0
 *   Mientras posicion < N - 1 hacer:
 *     posicion = posicion + k
 *     Si posicion > N - 1 entonces posicion = N - 1
 *     pasos = pasos + 1
 *   Regresar pasos
 *
 * Funcion bajarEscalera(N, k):
 *   posicion = N - 1
 *   pasos = 0
 *   Mientras posicion > 0 hacer:
 *     posicion = posicion - k
 *     Si posicion < 0 entonces posicion = 0
 *     pasos = pasos + 1
 *   Regresar pasos
 */

// Simula subir desde el peldaño 0 hasta el peldaño N - 1 en saltos de k
int subirEscalera(int n, int k) {
    int posicion = 0;
    int pasos = 0;

    while (posicion < n - 1) {
        posicion += k;
        if (posicion > n - 1) {
            posicion = n - 1;
        }
        pasos++;
    }

    return pasos;
}

// Simula bajar desde el peldaño N - 1 hasta el peldaño 0 en saltos de k
int bajarEscalera(int n, int k) {
    int posicion = n - 1;
    int pasos = 0;

    while (posicion > 0) {
        posicion -= k;
        if (posicion < 0) {
            posicion = 0;
        }
        pasos++;
    }

    return pasos;
}

int main(void) {
    int n = 100;
    int incrementos[7] = {1, 2, 3, 5, 7, 11, 13};
    int i, k, pasos_subir, pasos_bajar;

    printf("=== Escalera de N = %d peldanos (indices 0 a %d) ===\n\n", n, n - 1);
    printf("Nota: si el ultimo salto no cae exacto en el extremo, se cuenta como paso final.\n\n");

    for (i = 0; i < 7; i++) {
        k = incrementos[i];
        pasos_subir = subirEscalera(n, k);
        pasos_bajar = bajarEscalera(n, k);
        printf("  k = %2d -> Subir: %2d pasos | Bajar: %2d pasos\n", k, pasos_subir, pasos_bajar);
    }

    return 0;
}
