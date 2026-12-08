/**
 * 19. Un nuevo juego tiene fichas cuadradas cuyos bordes están coloreados. Dos fichas pueden
 * colocarse contiguamente, lado a lado, si el color de sus bordes es el mismo. Cuenta con
 * varias alternativas para colocar una ficha junto a otra, si la ficha tiene más de un lado
 * con el mismo color (puede rotarla) o si hay varias fichas que tienen algún borde con el
 * color deseado. Indique una forma de construir circuitos lógicos (reconstruyendo compuertas
 * AND, OR, y NOT) con un kit que contiene N fichas.
 */

#include <stdio.h>

// Convención de colores para representar bits:
// Color 0 (ROJO) = valor logico 0
// Color 1 (AZUL) = valor logico 1
// Cada ficha cuadrada tiene 4 bordes: arriba (entrada A), izquierda (entrada B),
// abajo (salida), derecha (salida o auxiliar).

typedef struct {
    int arriba;
    int izquierda;
    int abajo;
    int derecha;
} Ficha;

const char *nombreBitColor(int c) {
    return (c == 0) ? "ROJO(0)" : "AZUL(1)";
}

// Busca en un kit de fichas aquella cuyos bordes de entrada (arriba e izquierda) coincidan
// y regresa el color del borde inferior (que representa la salida de la compuerta)
int evaluarKit(const Ficha kit[], int tam, int entrada_a, int entrada_b) {
    int i;
    for (i = 0; i < tam; i++) {
        if (kit[i].arriba == entrada_a && kit[i].izquierda == entrada_b) {
            return kit[i].abajo;
        }
    }
    return -1;
}

int main(void) {
    // Kit de 4 fichas para compuerta AND: salida = arriba AND izquierda
    Ficha kit_and[4] = {
        {0, 0, 0, 0},
        {0, 1, 0, 0},
        {1, 0, 0, 0},
        {1, 1, 1, 1},
    };

    // Kit de 4 fichas para compuerta OR: salida = arriba OR izquierda
    Ficha kit_or[4] = {
        {0, 0, 0, 0},
        {0, 1, 1, 1},
        {1, 0, 1, 1},
        {1, 1, 1, 1},
    };

    // Kit de 2 fichas para compuerta NOT: usa el borde superior como entrada y el inferior
    // como salida negada (izquierda y derecha quedan en color neutro 0)
    Ficha kit_not[2] = {
        {0, 0, 1, 0},
        {1, 0, 0, 0},
    };

    int a, b, salida;

    printf("=== Circuitos Logicos con Fichas de Bordes Coloreados ===\n\n");
    printf("Idea de construccion:\n");
    printf("  - Asignamos ROJO = 0 y AZUL = 1.\n");
    printf("  - Las entradas entran por los bordes SUPERIOR e IZQUIERDO de la ficha.\n");
    printf("  - La salida de la compuerta se lee en el borde INFERIOR, el cual puede\n");
    printf("    conectarse directamente al borde superior de la siguiente ficha.\n\n");

    printf("1. Compuerta AND (kit de 4 fichas):\n");
    for (a = 0; a <= 1; a++) {
        for (b = 0; b <= 1; b++) {
            salida = evaluarKit(kit_and, 4, a, b);
            printf("   A=%s, B=%s -> Salida=%s\n", nombreBitColor(a), nombreBitColor(b),
                   nombreBitColor(salida));
        }
    }

    printf("\n2. Compuerta OR (kit de 4 fichas):\n");
    for (a = 0; a <= 1; a++) {
        for (b = 0; b <= 1; b++) {
            salida = evaluarKit(kit_or, 4, a, b);
            printf("   A=%s, B=%s -> Salida=%s\n", nombreBitColor(a), nombreBitColor(b),
                   nombreBitColor(salida));
        }
    }

    printf("\n3. Compuerta NOT (kit de 2 fichas):\n");
    for (a = 0; a <= 1; a++) {
        salida = evaluarKit(kit_not, 2, a, 0);
        printf("   A=%s -> Salida=%s\n", nombreBitColor(a), nombreBitColor(salida));
    }

    return 0;
}
