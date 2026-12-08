/**
 * 12. Un avión tiene 3 turbinas en el ala izquierda y 3 turbinas en el ala derecha. El estado
 * de cada turbina puede modelarse con un bit en donde 0 = APAGADO y 1 = ENCENDIDO. El avión
 * despega al encender todas las turbinas. Durante el vuelo puede ocurrir alguna avería en las
 * turbinas, provocando que la turbina averiada se apague. El avión se mantiene en el aire
 * cuando al menos 2 turbinas de cada ala están prendidas, en caso contrario realizará un
 * descenso de emergencia. Al aterrizar apaga todas las turbinas. Codifique un algoritmo para
 * modelar la dinámica del avión en las fases de despegue, vuelo y aterrizaje.
 */

#include <stdio.h>
#include <stdlib.h>

// Cuenta cuántas turbinas están encendidas en un ala
int contarEncendidas(const int ala[3]) {
    return ala[0] + ala[1] + ala[2];
}

// Imprime el estado actual de las 6 turbinas
void mostrarEstado(const int izq[3], const int der[3]) {
    printf("  Ala izquierda: [%d %d %d] (activas: %d) | Ala derecha: [%d %d %d] (activas: %d)\n",
           izq[0], izq[1], izq[2], contarEncendidas(izq), der[0], der[1], der[2],
           contarEncendidas(der));
}

// Fase de despegue: enciende todas las turbinas
void despegar(int izq[3], int der[3]) {
    int i;
    printf("[DESPEGUE] Encendiendo todas las turbinas...\n");
    for (i = 0; i < 3; i++) {
        izq[i] = 1;
        der[i] = 1;
    }
    mostrarEstado(izq, der);
}

// Verifica si el avión puede seguir volando (al menos 2 turbinas por ala)
int puedeVolar(const int izq[3], const int der[3]) {
    return (contarEncendidas(izq) >= 2) && (contarEncendidas(der) >= 2);
}

// Fase de aterrizaje: apaga todas las turbinas
void aterrizar(int izq[3], int der[3], int emergencia) {
    int i;
    if (emergencia) {
        printf("[ATERRIZAJE DE EMERGENCIA] Descendiendo de inmediato y apagando turbinas...\n");
    } else {
        printf("[ATERRIZAJE NORMAL] El avion llego a su destino. Apagando turbinas...\n");
    }
    for (i = 0; i < 3; i++) {
        izq[i] = 0;
        der[i] = 0;
    }
    mostrarEstado(izq, der);
}

// Simula un vuelo completo con una semilla para averías aleatorias
void simularVuelo(unsigned int semilla, int pasos_vuelo) {
    int izq[3] = {0, 0, 0};
    int der[3] = {0, 0, 0};
    int paso;
    int emergencia = 0;

    srand(semilla);
    despegar(izq, der);

    printf("[VUELO] Iniciando recorrido de %d etapas...\n", pasos_vuelo);
    for (paso = 1; paso <= pasos_vuelo; paso++) {
        printf("  Etapa %d:\n", paso);

        // Probabilidad de avería en una turbina aleatoria (1 de cada 3 etapas)
        if (rand() % 3 == 0) {
            int ala = rand() % 2;
            int num = rand() % 3;
            if (ala == 0 && izq[num] == 1) {
                izq[num] = 0;
                printf("    ! Averia en turbina %d del ala izquierda (apagada)\n", num + 1);
            } else if (ala == 1 && der[num] == 1) {
                der[num] = 0;
                printf("    ! Averia en turbina %d del ala derecha (apagada)\n", num + 1);
            }
        }

        mostrarEstado(izq, der);

        if (!puedeVolar(izq, der)) {
            printf("    ! Alerta: menos de 2 turbinas activas en un ala.\n");
            emergencia = 1;
            break;
        }
    }

    aterrizar(izq, der, emergencia);
    printf("\n");
}

int main(void) {
    printf("=== Simulacion de Dinamica de Turbinas de un Avion ===\n\n");

    printf("--- Vuelo 1 ---\n");
    simularVuelo(7, 5);

    printf("--- Vuelo 2 ---\n");
    simularVuelo(42, 8);

    return 0;
}
