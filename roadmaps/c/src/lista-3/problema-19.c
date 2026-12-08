/**
 * 19. Analice el comportamiento del siguiente código recursivo (arbolBinario y arbolBaseB).
 */

#include <stdio.h>

void arbolBinario(int nivel, int nodo, int limite);
void arbolBaseB(int nivel, int nodo, int limite, int base);

int main(void) {
    int N = 0, n = 0, lim = 4, base = 3;

    printf("=== 1. Recorrido de arbolBinario (limite = %d) ===\n", lim);
    arbolBinario(N, n, lim);

    printf("\n=== 2. Recorrido de arbolBaseB (limite = %d, base = %d) ===\n", lim, base);
    arbolBaseB(N, n, lim, base);

    printf("\n=== Analisis del Comportamiento ===\n");
    printf("- Ambas funciones hacen un recorrido en PREORDEN (primero imprimen el nodo actual\n");
    printf("  y luego visitan recursivamente a sus hijos) hasta que nivel == limite.\n");
    printf("- Las tabulaciones ('\\t') muestran visualmente la profundidad de cada nivel.\n");
    printf(
        "- En arbolBinario cada nodo genera 2 hijos: 2*nodo + 0 y 2*nodo + 1 (en total 2^L - 1\n");
    printf("  nodos para limite L; para L = 4 son 15 nodos).\n");
    printf("- En arbolBaseB cada nodo genera 'base' hijos: base*nodo + k (k = 0..base-1).\n");
    printf("  Para base = 3 y limite = 4 se visitan 1 + 3 + 9 + 27 = 40 nodos.\n");

    return 0;
}

void arbolBinario(int nivel, int nodo, int limite) {
    int k = 0;
    if (nivel >= limite) {
        return;
    }

    for (k = 0; k < nivel; k++) {
        printf("\t");
    }
    printf("nivel= %d, nodo= %d\n", nivel, nodo);

    arbolBinario(nivel + 1, 2 * nodo + 0, limite);
    arbolBinario(nivel + 1, 2 * nodo + 1, limite);
}

void arbolBaseB(int nivel, int nodo, int limite, int base) {
    int k = 0;
    if (nivel >= limite) {
        return;
    }

    for (k = 0; k < nivel; k++) {
        printf("\t");
    }
    printf("nivel= %d, nodo= %d\n", nivel, nodo);

    for (k = 0; k < base; k++) {
        arbolBaseB(nivel + 1, base * nodo + k, limite, base);
    }
}
