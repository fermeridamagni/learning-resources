/**
 * 20. Usted cuenta con un tablero de ajedrez de 8 x 8 casillas. Escriba un algoritmo para mover
 * las piezas: rey, reina, alfil, caballo, torre y peón a través del tablero. Si hay 16 piezas
 * blancas y 16 piezas negras, ¿cuántas configuraciones potenciales distintas pueden generarse
 * en un juego? Las mismas piezas son transportadas a un tablero tridimensional de 8 x 8 x 8
 * casillas, ¿cuántas configuraciones distintas pueden existir ahora? Proponga un algoritmo para
 * que las piezas se desplacen en el tablero tridimensional.
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Verifica si una casilla 2D está dentro del tablero 8x8
int dentro2D(int f, int c) {
    return (f >= 0 && f < 8 && c >= 0 && c < 8);
}

// Verifica si una casilla 3D está dentro del tablero 8x8x8
int dentro3D(int x, int y, int z) {
    return (x >= 0 && x < 8 && y >= 0 && y < 8 && z >= 0 && z < 8);
}

// Revisa si un movimiento 2D es válido para la pieza indicada
// pieza: 'R' rey, 'D' reina/dama, 'A' alfil, 'C' caballo, 'T' torre, 'P' peón (blanco avanza f+1)
int movimientoValido2D(char pieza, int f1, int c1, int f2, int c2) {
    int df, dc;

    if (!dentro2D(f1, c1) || !dentro2D(f2, c2)) {
        return 0;
    }
    if (f1 == f2 && c1 == c2) {
        return 0;
    }

    df = abs(f2 - f1);
    dc = abs(c2 - c1);

    switch (pieza) {
    case 'R':
        return (df <= 1 && dc <= 1);
    case 'T':
        return (df == 0 || dc == 0);
    case 'A':
        return (df == dc);
    case 'D':
        return (df == 0 || dc == 0 || df == dc);
    case 'C':
        return ((df == 2 && dc == 1) || (df == 1 && dc == 2));
    case 'P':
        return (c1 == c2 && ((f2 - f1 == 1) || (f1 == 1 && f2 - f1 == 2)));
    default:
        return 0;
    }
}

// Revisa si un movimiento 3D es válido en un tablero 8x8x8
int movimientoValido3D(char pieza, int x1, int y1, int z1, int x2, int y2, int z2) {
    int dx, dy, dz;

    if (!dentro3D(x1, y1, z1) || !dentro3D(x2, y2, z2)) {
        return 0;
    }
    if (x1 == x2 && y1 == y2 && z1 == z2) {
        return 0;
    }

    dx = abs(x2 - x1);
    dy = abs(y2 - y1);
    dz = abs(z2 - z1);

    switch (pieza) {
    case 'R':
        // Se mueve 1 casilla en cualquier dirección 3D
        return (dx <= 1 && dy <= 1 && dz <= 1);
    case 'T':
        // Se mueve a lo largo de un solo eje (x, y o z)
        return ((dx > 0 && dy == 0 && dz == 0) || (dy > 0 && dx == 0 && dz == 0) ||
                (dz > 0 && dx == 0 && dy == 0));
    case 'A':
        // Diagonales en cualquiera de los 3 planos o diagonal espacial
        return ((dx == dy && dz == 0) || (dx == dz && dy == 0) || (dy == dz && dx == 0) ||
                (dx == dy && dy == dz));
    case 'D':
        // Combina torre y alfil en 3D
        return movimientoValido3D('T', x1, y1, z1, x2, y2, z2) ||
               movimientoValido3D('A', x1, y1, z1, x2, y2, z2);
    case 'C':
        // Salto en L (2 en un eje, 1 en otro eje y 0 en el tercero)
        return ((dx == 2 && dy == 1 && dz == 0) || (dx == 1 && dy == 2 && dz == 0) ||
                (dx == 2 && dz == 1 && dy == 0) || (dx == 1 && dz == 2 && dy == 0) ||
                (dy == 2 && dz == 1 && dx == 0) || (dy == 1 && dz == 2 && dx == 0));
    case 'P':
        // Avanza 1 casilla en el eje y o en el eje z
        return ((dx == 0 && y2 - y1 == 1 && dz == 0) || (dx == 0 && dy == 0 && z2 - z1 == 1));
    default:
        return 0;
    }
}

// Cuenta cuántos movimientos válidos tiene una pieza desde (f, c) en 2D
int contarMovimientos2D(char pieza, int f, int c) {
    int f2, c2, total = 0;
    for (f2 = 0; f2 < 8; f2++) {
        for (c2 = 0; c2 < 8; c2++) {
            if (movimientoValido2D(pieza, f, c, f2, c2)) {
                total++;
            }
        }
    }
    return total;
}

// Cuenta cuántos movimientos válidos tiene una pieza desde (x, y, z) en 3D
int contarMovimientos3D(char pieza, int x, int y, int z) {
    int x2, y2, z2, total = 0;
    for (x2 = 0; x2 < 8; x2++) {
        for (y2 = 0; y2 < 8; y2++) {
            for (z2 = 0; z2 < 8; z2++) {
                if (movimientoValido3D(pieza, x, y, z, x2, y2, z2)) {
                    total++;
                }
            }
        }
    }
    return total;
}

// Calcula log10 del número de configuraciones de las 32 piezas en C casillas:
// P(C, 32) / (8! * 2! * 2! * 2!)^2
double log10Configuraciones(int casillas) {
    double ln_perm = lgamma((double) casillas + 1.0) - lgamma((double) (casillas - 32) + 1.0);
    double ln_rep_un_color = lgamma(9.0) + 3.0 * lgamma(3.0); // 8! * 2! * 2! * 2!
    double ln_total = ln_perm - 2.0 * ln_rep_un_color;
    return ln_total / log(10.0);
}

int main(void) {
    char piezas[6] = {'R', 'D', 'A', 'C', 'T', 'P'};
    const char *nombres[6] = {"Rey", "Reina", "Alfil", "Caballo", "Torre", "Peon"};
    int i;
    double log2d, log3d;

    printf("=== Ajedrez 2D (8x8) y 3D (8x8x8) ===\n\n");

    printf("Movimientos posibles desde el centro (3, 3) en 2D y (3, 3, 3) en 3D:\n");
    for (i = 0; i < 6; i++) {
        int m2d = contarMovimientos2D(piezas[i], 3, 3);
        int m3d = contarMovimientos3D(piezas[i], 3, 3, 3);
        printf("  %-8s -> 2D: %2d movimientos | 3D: %3d movimientos\n", nombres[i], m2d, m3d);
    }

    // Cálculo combinatorio para las 32 piezas (16 blancas y 16 negras, considerando piezas
    // repetidas)
    log2d = log10Configuraciones(64);
    log3d = log10Configuraciones(512);

    printf("\nConfiguraciones potenciales con las 32 piezas (todas en el tablero):\n");
    printf("  Tablero 8x8   (64 casillas):  ~ %.4f x 10^%d\n", pow(10.0, log2d - floor(log2d)),
           (int) floor(log2d));
    printf("  Tablero 8x8x8 (512 casillas): ~ %.4f x 10^%d\n", pow(10.0, log3d - floor(log3d)),
           (int) floor(log3d));

    return 0;
}
