/**
 * 27. Usted se encuentra en una ciudad que tiene M calles horizontales y N avenidas verticales,
 * las cuales se cruzan y forman una cuadrícula de M x N. Considerando que las vías permiten el
 * paso libre de un extremo a otro, escriba un algoritmo para recorrer las calles y avenidas
 * para ir de una esquina de la ciudad a la contra esquina diagonal. La ciudad se reconfigura,
 * bloqueando algunas de las vías y construyendo un laberinto. Describa la forma de cómo
 * atravesar la ciudad. ¿Hay siempre un camino para salir del laberinto?
 */

#include <stdio.h>

#define M 5
#define N 6

// Parte 1: recorre la cuadrícula libre desde (0, 0) hasta (M-1, N-1)
void recorrerCiudadLibre(int m, int n) {
    int f = 0, c = 0;
    printf("1. Recorrido en ciudad libre (%d x %d) de (0,0) a (%d,%d):\n  ", m, n, m - 1, n - 1);
    printf("(%d,%d)", f, c);
    while (c < n - 1) {
        c++;
        printf(" -> (%d,%d)", f, c);
    }
    while (f < m - 1) {
        f++;
        printf(" -> (%d,%d)", f, c);
    }
    printf("\n\n");
}

// Parte 2: búsqueda recursiva con retroceso (backtracking) en un laberinto (0 = libre, 1 = muro)
int resolverLaberinto(const int lab[M][N], int visitado[M][N], int camino[M][N], int f, int c) {
    // Verificamos límites, muros y casillas ya visitadas
    if (f < 0 || f >= M || c < 0 || c >= N) {
        return 0;
    }
    if (lab[f][c] == 1 || visitado[f][c] == 1) {
        return 0;
    }

    visitado[f][c] = 1;
    camino[f][c] = 1;

    // Si llegamos a la esquina opuesta (M-1, N-1), encontramos salida
    if (f == M - 1 && c == N - 1) {
        return 1;
    }

    // Probamos movernos en las 4 direcciones: derecha, abajo, izquierda, arriba
    if (resolverLaberinto(lab, visitado, camino, f, c + 1) ||
        resolverLaberinto(lab, visitado, camino, f + 1, c) ||
        resolverLaberinto(lab, visitado, camino, f, c - 1) ||
        resolverLaberinto(lab, visitado, camino, f - 1, c)) {
        return 1;
    }

    // Si ninguna dirección funcionó, retrocedemos desmarcando del camino
    camino[f][c] = 0;
    return 0;
}

void mostrarLaberinto(const int lab[M][N], const int camino[M][N]) {
    int i, j;
    for (i = 0; i < M; i++) {
        printf("  ");
        for (j = 0; j < N; j++) {
            if (lab[i][j] == 1) {
                printf("# ");
            } else if (camino[i][j] == 1) {
                printf("* ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main(void) {
    // Laberinto A: tiene solución
    int lab_con_salida[M][N] = {
        {0, 0, 1, 0, 0, 0}, {1, 0, 1, 0, 1, 0}, {0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 0}, {0, 0, 0, 0, 0, 0},
    };
    // Laberinto B: sin salida (muro completo bloquea el paso)
    int lab_sin_salida[M][N] = {
        {0, 0, 1, 0, 0, 0}, {0, 0, 1, 0, 0, 0}, {0, 0, 1, 0, 0, 0},
        {0, 0, 1, 0, 0, 0}, {0, 0, 1, 0, 0, 0},
    };
    int visitado[M][N] = {{0}};
    int camino[M][N] = {{0}};
    int visitado2[M][N] = {{0}};
    int camino2[M][N] = {{0}};

    printf("=== Recorrido de Ciudad en Cuadricula y Laberinto ===\n\n");
    recorrerCiudadLibre(M, N);

    printf("2. Ciudad convertida en laberinto (# = bloqueo, . = libre, * = camino):\n");
    printf("   Algoritmo: busqueda en profundidad con retroceso (backtracking), marcando\n");
    printf("   casillas visitadas para no repetir ciclos.\n\n");

    printf("   Caso A (laberinto con solucion):\n");
    if (resolverLaberinto(lab_con_salida, visitado, camino, 0, 0)) {
        mostrarLaberinto(lab_con_salida, camino);
        printf("   -> Si se encontro camino a la esquina opuesta.\n\n");
    }

    printf("   Caso B (laberinto bloqueado):\n");
    if (!resolverLaberinto(lab_sin_salida, visitado2, camino2, 0, 0)) {
        mostrarLaberinto(lab_sin_salida, camino2);
        printf("   -> NO existe camino posible.\n\n");
    }

    printf("Respuesta: NO siempre hay un camino para salir del laberinto; si los bloqueos\n");
    printf("forman una barrera que desconecta el inicio de la salida, el laberinto no tiene\n");
    printf("solucion.\n");

    return 0;
}
