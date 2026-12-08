/**
 * 25. En una feria se realiza un concurso de trompos. Nueve concursantes (A, B, C, D, E, F,
 * G, H, I) participan con trompos que tienen diferentes velocidades angulares de giro y un
 * número máximo de vueltas que pueden dar antes de caerse debido a los efectos de la gravedad.
 * Los primeros 6 trompos (A-F) giran en sentido contrario a las manecillas del reloj con
 * velocidades de 2, 3, 5, 7, 11 y 13 rev/s y se derrumban después de 765, 540, 334, 675, 296
 * y 861 vueltas, respectivamente. Los trompos G, H e I giran en el sentido de las manecillas
 * del reloj con velocidades de -17, -19 y -23 rev/s, cayendo después de 1000, 897 y 290 vueltas.
 *   a) Después de 60 segundos, ¿cuántas revoluciones han dado los primeros 6 trompos?
 *   b) En el segundo 79, se lanzan G contra B y C, y H contra E y F, reduciendo la velocidad
 *      de B, C, E y F en 2 rev/s menos. ¿Cuántas revoluciones han dado los 9 trompos después
 *      de 120 segundos (indique el sentido de rotación)?
 *   c) En el segundo 169 se lanza I contra A, C y E, invirtiendo las velocidades angulares de
 *      los trompos involucrados. ¿Cuántas revoluciones han dado después de 180 segundos?
 *   d) Después de 360 segundos, gana el jugador cuyo trompo sigue en pie y ha dado más vueltas
 *      (en cualquier sentido). ¿Cuál jugador ganó?
 *   e) Repita el análisis de los incisos previos, esta vez desactivando la gravedad.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char nombre;
    int vel;         // velocidad angular actual (rev/s); >0 antihorario, <0 horario
    int max_vueltas; // límite antes de caer
    int vueltas;     // vueltas totales acumuladas (magnitud)
    int activo;      // 1 si ya fue lanzado y sigue girando, 0 si no ha salido o ya cayó
    int caido;       // 1 si ya se derrumbó
} Trompo;

const char *sentidoGiro(int vel) {
    if (vel > 0) {
        return "antihorario (+)";
    }
    if (vel < 0) {
        return "horario (-)";
    }
    return "detenido";
}

void imprimirReporte(const Trompo t[9], int cantidad, int segundo) {
    int i;
    printf("  Estado en t = %d s:\n", segundo);
    for (i = 0; i < cantidad; i++) {
        printf("    Trompo %c: %4d vueltas | vel = %+3d rev/s (%-15s) | %s\n", t[i].nombre,
               t[i].vueltas, t[i].vel, sentidoGiro(t[i].vel),
               t[i].caido ? "CAIDO" : (t[i].activo ? "EN PIE" : "NO LANZADO"));
    }
    printf("\n");
}

void simularConcurso(int con_gravedad) {
    // Índices: 0=A, 1=B, 2=C, 3=D, 4=E, 5=F, 6=G, 7=H, 8=I
    Trompo t[9] = {
        {'A', 2, 765, 0, 1, 0},    {'B', 3, 540, 0, 1, 0},   {'C', 5, 334, 0, 1, 0},
        {'D', 7, 675, 0, 1, 0},    {'E', 11, 296, 0, 1, 0},  {'F', 13, 861, 0, 1, 0},
        {'G', -17, 1000, 0, 0, 0}, {'H', -19, 897, 0, 0, 0}, {'I', -23, 290, 0, 0, 0},
    };
    int seg, i;
    int ganador = -1;
    int max_v = -1;

    printf("============================================================\n");
    printf("SIMULACION %s\n",
           con_gravedad ? "CON GRAVEDAD (incisos a - d)" : "SIN GRAVEDAD (inciso e)");
    printf("============================================================\n\n");

    for (seg = 1; seg <= 360; seg++) {
        // Evento en el segundo 79: se lanzan G (contra B, C) y H (contra E, F)
        if (seg == 79) {
            t[6].activo = 1; // G
            t[7].activo = 1; // H
            // B, C, E, F reducen su velocidad en 2 rev/s menos (si siguen en pie)
            int afectados[4] = {1, 2, 4, 5};
            for (i = 0; i < 4; i++) {
                int idx = afectados[i];
                if (t[idx].activo && !t[idx].caido) {
                    if (t[idx].vel > 0) {
                        t[idx].vel -= 2;
                        if (t[idx].vel < 0) {
                            t[idx].vel = 0;
                        }
                    } else if (t[idx].vel < 0) {
                        t[idx].vel += 2;
                        if (t[idx].vel > 0) {
                            t[idx].vel = 0;
                        }
                    }
                }
            }
        }

        // Evento en el segundo 169: se lanza I contra A, C y E (se invierten velocidades)
        if (seg == 169) {
            t[8].activo = 1; // I
            // Los trompos involucrados (A, C, E e I) invierten el signo de su velocidad
            int colision[4] = {0, 2, 4, 8};
            for (i = 0; i < 4; i++) {
                int idx = colision[i];
                if (t[idx].activo && !t[idx].caido) {
                    t[idx].vel = -t[idx].vel;
                }
            }
        }

        // Avanzamos 1 segundo de giro para cada trompo activo
        for (i = 0; i < 9; i++) {
            if (t[i].activo && !t[i].caido) {
                t[i].vueltas += abs(t[i].vel);
                if (con_gravedad && t[i].vueltas >= t[i].max_vueltas) {
                    t[i].vueltas = t[i].max_vueltas;
                    t[i].caido = 1;
                    t[i].activo = 0;
                }
            }
        }

        // Reportes en los instantes pedidos
        if (seg == 60) {
            printf("a) Despues de 60 segundos (primeros 6 trompos):\n");
            imprimirReporte(t, 6, seg);
        } else if (seg == 120) {
            printf("b) Despues de 120 segundos (los 9 trompos):\n");
            imprimirReporte(t, 9, seg);
        } else if (seg == 180) {
            printf("c) Despues de 180 segundos (los 9 trompos):\n");
            imprimirReporte(t, 9, seg);
        } else if (seg == 360) {
            printf("d) Despues de 360 segundos (resultado final):\n");
            imprimirReporte(t, 9, seg);
        }
    }

    // Determinamos al ganador entre los trompos que siguen en pie
    for (i = 0; i < 9; i++) {
        if (t[i].activo && !t[i].caido) {
            if (t[i].vueltas > max_v) {
                max_v = t[i].vueltas;
                ganador = i;
            }
        }
    }

    if (ganador != -1) {
        printf("  >>> GANADOR: Jugador %c con %d vueltas en pie!\n\n", t[ganador].nombre, max_v);
    } else {
        printf("  >>> Ningun trompo quedo en pie a los 360 segundos.\n\n");
    }
}

int main(void) {
    simularConcurso(1);
    simularConcurso(0);
    return 0;
}
