/**
 * 18. Estudie el siguiente programa recursivo que resuelve el problema de Las Torres de Hanoi.
 * Pruebe el programa con N = 3, 4, 5, 6, 7, 8 y 9 discos.
 */

#include <stdio.h>

// Función recursiva original de Las Torres de Hanoi (imprime cada movimiento si imprimir == 1)
void moverDisco(char dest, char aux, char fte, int N, int *cont, int imprimir) {
    if (N == 0) {
        return;
    }

    // Paso 1: movemos los N-1 discos superiores de la torre fuente a la auxiliar
    moverDisco(aux, dest, fte, N - 1, cont, imprimir);

    // Paso 2: movemos el disco N directamente a la torre destino
    if (imprimir) {
        printf("  %d. Mover disco %d: de %c a %c\n", *cont, N, fte, dest);
    }
    (*cont)++;

    // Paso 3: movemos los N-1 discos desde la auxiliar hasta la torre destino
    moverDisco(dest, fte, aux, N - 1, cont, imprimir);
}

int main(void) {
    char fuente = 'A', auxiliar = 'B', destino = 'C';
    int N, contador;

    printf("=== Torres de Hanoi (N = 3 a 9 discos) ===\n\n");

    // Para N = 3 mostramos todos los movimientos paso a paso
    printf("Movimientos detallados para N = 3:\n");
    contador = 0;
    moverDisco(destino, auxiliar, fuente, 3, &contador, 1);
    printf("Total de movimientos para N = 3: %d\n\n", contador);

    // Probamos recursivamente para N = 3, 4, 5, 6, 7, 8 y 9 (fórmula esperada: 2^N - 1)
    printf("Resumen de pruebas para N = 3..9:\n");
    for (N = 3; N <= 9; N++) {
        contador = 0;
        moverDisco(destino, auxiliar, fuente, N, &contador, 0);
        printf("  N = %d discos -> %3d movimientos (2^%d - 1 = %d)\n", N, contador, N,
               (1 << N) - 1);
    }

    return 0;
}
