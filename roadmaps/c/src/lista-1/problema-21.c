/**
 * 21. Escriba un algoritmo para jugar una partida de dominó de 28 fichas entre 4 jugadores.
 * Cada ficha tiene dos caras, cada cara tiene de 0 a 6 puntos. Inicialmente se reparten 7
 * fichas a cada jugador al azar. Comienza el jugador que tenga la ficha con 6 puntos en ambas
 * caras y continúan jugando en el sentido contrario a las manecillas del reloj. En cada ronda
 * el jugador que tenga el turno coloca una ficha cuya cara coincida con la cara de uno de los
 * extremos de la línea de dominó. Si aún le quedan fichas, pero no tiene fichas que coincidan,
 * cede su turno al siguiente jugador. El ganador del juego es aquel que haya colocado todas
 * sus fichas en la línea del dominó, concluyendo la partida.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int a;
    int b;
} Ficha;

int main(void) {
    Ficha mazo[28];
    Ficha mano[4][7];
    int usadas[4][7];
    int restantes[4] = {7, 7, 7, 7};
    int i, j, idx = 0;
    int turno = 0;
    int izq = 6, der = 6;
    int pases_seguidos = 0;
    int ganador = -1;

    srand((unsigned int) time(NULL));

    // Creamos las 28 fichas del dominó doble 6
    for (i = 0; i <= 6; i++) {
        for (j = i; j <= 6; j++) {
            mazo[idx].a = i;
            mazo[idx].b = j;
            idx++;
        }
    }

    // Barajeamos el mazo al azar
    for (i = 27; i > 0; i--) {
        int r = rand() % (i + 1);
        Ficha aux = mazo[i];
        mazo[i] = mazo[r];
        mazo[r] = aux;
    }

    // Repartimos 7 fichas a cada uno de los 4 jugadores y buscamos el [6|6]
    idx = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 7; j++) {
            mano[i][j] = mazo[idx++];
            usadas[i][j] = 0;
            if (mano[i][j].a == 6 && mano[i][j].b == 6) {
                turno = i;
                usadas[i][j] = 1;
                restantes[i]--;
            }
        }
    }

    printf("=== Partida de Domino (4 Jugadores, 28 Fichas) ===\n\n");
    printf("Jugador %d tiene [6|6] y abre la partida. Extremos: [6 ... 6]\n", turno + 1);

    // Avanzamos en sentido antihorario: 0 -> 1 -> 2 -> 3 -> 0
    turno = (turno + 1) % 4;

    while (ganador == -1 && pases_seguidos < 4) {
        int coloco = 0;

        // Buscamos la primera ficha disponible que coincida con algún extremo
        for (j = 0; j < 7; j++) {
            if (!usadas[turno][j]) {
                Ficha f = mano[turno][j];
                if (f.a == izq) {
                    izq = f.b;
                    usadas[turno][j] = 1;
                    restantes[turno]--;
                    coloco = 1;
                    printf("Jugador %d coloca [%d|%d] por la izquierda -> Extremos: [%d ... %d]\n",
                           turno + 1, f.b, f.a, izq, der);
                    break;
                } else if (f.b == izq) {
                    izq = f.a;
                    usadas[turno][j] = 1;
                    restantes[turno]--;
                    coloco = 1;
                    printf("Jugador %d coloca [%d|%d] por la izquierda -> Extremos: [%d ... %d]\n",
                           turno + 1, f.a, f.b, izq, der);
                    break;
                } else if (f.a == der) {
                    der = f.b;
                    usadas[turno][j] = 1;
                    restantes[turno]--;
                    coloco = 1;
                    printf("Jugador %d coloca [%d|%d] por la derecha   -> Extremos: [%d ... %d]\n",
                           turno + 1, f.a, f.b, izq, der);
                    break;
                } else if (f.b == der) {
                    der = f.a;
                    usadas[turno][j] = 1;
                    restantes[turno]--;
                    coloco = 1;
                    printf("Jugador %d coloca [%d|%d] por la derecha   -> Extremos: [%d ... %d]\n",
                           turno + 1, f.b, f.a, izq, der);
                    break;
                }
            }
        }

        if (coloco) {
            pases_seguidos = 0;
            if (restantes[turno] == 0) {
                ganador = turno;
            }
        } else {
            printf("Jugador %d pasa turno (le quedan %d fichas).\n", turno + 1, restantes[turno]);
            pases_seguidos++;
        }

        turno = (turno + 1) % 4;
    }

    printf("\n=== Fin de la Partida ===\n");
    if (ganador != -1) {
        printf("Gano el Jugador %d al quedarse sin fichas!\n", ganador + 1);
    } else {
        // Si el juego se cierra, gana quien tenga menos puntos en la mano
        int min_puntos = 1000;
        int mejor = 0;
        printf("Juego cerrado (los 4 jugadores pasaron).\n");
        for (i = 0; i < 4; i++) {
            int pts = 0;
            for (j = 0; j < 7; j++) {
                if (!usadas[i][j]) {
                    pts += mano[i][j].a + mano[i][j].b;
                }
            }
            printf("  Jugador %d: %d puntos restantes\n", i + 1, pts);
            if (pts < min_puntos) {
                min_puntos = pts;
                mejor = i;
            }
        }
        printf("Gana el Jugador %d con %d puntos!\n", mejor + 1, min_puntos);
    }

    return 0;
}
