/**
 * 22. Ha adquirido un nuevo juego de naipes que tiene 54 cartas compuestas por 4 grupos de 13
 * cartas y 2 comodines. Los grupos se identifican por una figura y un color: espadas (negro),
 * tréboles (negro), corazones (rojo) y diamantes (rojo). Cada grupo contiene las siguientes
 * cartas: números del 2 al 10, jack, reina, rey y 1 as. Escriba un algoritmo para "barajear"
 * las cartas y repartirlas entre 4 jugadores (cada jugador debe tener 5 cartas). Excluyendo
 * los comodines, ¿cuántas posibles "manos" diferentes de 5 cartas pueden existir? De este
 * número calculado, ¿cuántos pókeres de 4 cartas (misma carta, diferente figura) hay?
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int palo;  // 0: Espadas, 1: Treboles, 2: Corazones, 3: Diamantes, 4: Comodin
    int valor; // 0..12 para 2..10, J, Q, K, As
} Carta;

// Calcula el coeficiente binomial C(n, k)
unsigned long long combinaciones(int n, int k) {
    unsigned long long res = 1;
    int i;
    if (k > n - k) {
        k = n - k;
    }
    for (i = 1; i <= k; i++) {
        res = (res * (unsigned long long) (n - k + i)) / (unsigned long long) i;
    }
    return res;
}

// Imprime una carta en formato legible
void imprimirCarta(Carta c) {
    const char *palos[4] = {"Espadas (negro)", "Treboles (negro)", "Corazones (rojo)",
                            "Diamantes (rojo)"};
    const char *valores[13] = {"2", "3",  "4",    "5",     "6",   "7", "8",
                               "9", "10", "Jack", "Reina", "Rey", "As"};

    if (c.palo == 4) {
        printf("Comodin %d", c.valor + 1);
    } else {
        printf("%s de %s", valores[c.valor], palos[c.palo]);
    }
}

int main(void) {
    Carta baraja[54];
    int i, j, idx = 0;
    unsigned long long manos_posibles;
    unsigned long long pokeres;

    srand((unsigned int) time(NULL));

    // Construimos las 52 cartas normales
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 13; j++) {
            baraja[idx].palo = i;
            baraja[idx].valor = j;
            idx++;
        }
    }
    // Agregamos los 2 comodines
    baraja[52].palo = 4;
    baraja[52].valor = 0;
    baraja[53].palo = 4;
    baraja[53].valor = 1;

    // Barajeamos las 54 cartas (algoritmo Fisher-Yates)
    for (i = 53; i > 0; i--) {
        int r = rand() % (i + 1);
        Carta aux = baraja[i];
        baraja[i] = baraja[r];
        baraja[r] = aux;
    }

    // Repartimos 5 cartas a cada uno de los 4 jugadores
    printf("=== Reparto de 5 Cartas a 4 Jugadores (Baraja de 54 Cartas) ===\n\n");
    idx = 0;
    for (i = 0; i < 4; i++) {
        printf("Jugador %d:\n", i + 1);
        for (j = 0; j < 5; j++) {
            printf("  - ");
            imprimirCarta(baraja[idx++]);
            printf("\n");
        }
        printf("\n");
    }

    // Cálculos combinatorios excluyendo comodines (52 cartas)
    manos_posibles = combinaciones(52, 5);
    // Para un póker de 4 cartas: elegimos 1 valor de 13 (con sus 4 figuras) y 1 carta extra de 48
    pokeres = 13ULL * 48ULL;

    printf("=== Combinatoria (sin comodines, 52 cartas) ===\n");
    printf("Total de manos posibles de 5 cartas C(52, 5): %llu\n", manos_posibles);
    printf("Total de pokeres de 4 cartas (13 * 48):       %llu\n", pokeres);

    return 0;
}
