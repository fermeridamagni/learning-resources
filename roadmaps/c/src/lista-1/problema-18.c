/**
 * 18. Tiene frente a usted 4 torres de fichas circulares de 4 colores distintos (azul, verde,
 * amarillo, rojo). Las fichas dentro de cada torre tienen el mismo color y diferentes torres
 * tienen diferentes colores. Escriba un algoritmo para formar una sola torre que intercale las
 * fichas con las siguientes secuencias:
 *   a) azul-verde-amarillo-rojo
 *   b) azul-azul-amarillo-rojo-rojo-verde
 *   c) verde-amarillo-amarillo-amarillo-verde-azul-azul-rojo
 */

#include <stdio.h>

// Códigos para los 4 colores de las torres
#define AZUL 0
#define VERDE 1
#define AMARILLO 2
#define ROJO 3

// Regresa el nombre del color
const char *nombreColor(int color) {
    switch (color) {
    case AZUL:
        return "azul";
    case VERDE:
        return "verde";
    case AMARILLO:
        return "amarillo";
    case ROJO:
        return "rojo";
    default:
        return "desconocido";
    }
}

// Construye una sola torre repitiendo el patrón mientras haya fichas suficientes
void formarTorre(const int patron[], int tam_patron, int fichas_por_torre, int ciclos_max) {
    int torres[4] = {fichas_por_torre, fichas_por_torre, fichas_por_torre, fichas_por_torre};
    int torre_final[100];
    int total = 0;
    int ciclo, i, color;

    for (ciclo = 0; ciclo < ciclos_max; ciclo++) {
        for (i = 0; i < tam_patron; i++) {
            color = patron[i];
            // Si la torre de ese color se quedó sin fichas, nos detenemos
            if (torres[color] <= 0) {
                ciclo = ciclos_max;
                break;
            }
            torres[color]--;
            torre_final[total] = color;
            total++;
        }
    }

    // Imprimimos la torre construida desde la base hasta la cima
    printf("  Torre formada (%d fichas): ", total);
    for (i = 0; i < total; i++) {
        printf("%s", nombreColor(torre_final[i]));
        if (i < total - 1) {
            printf(" - ");
        }
    }
    printf("\n");
    printf("  Fichas restantes -> azul: %d, verde: %d, amarillo: %d, rojo: %d\n\n", torres[AZUL],
           torres[VERDE], torres[AMARILLO], torres[ROJO]);
}

int main(void) {
    int patron_a[4] = {AZUL, VERDE, AMARILLO, ROJO};
    int patron_b[6] = {AZUL, AZUL, AMARILLO, ROJO, ROJO, VERDE};
    int patron_c[8] = {VERDE, AMARILLO, AMARILLO, AMARILLO, VERDE, AZUL, AZUL, ROJO};

    printf("=== Formacion de Torre Intercalada con 4 Torres de Colores ===\n\n");

    printf("a) Secuencia: azul-verde-amarillo-rojo (2 ciclos, 10 fichas iniciales por color)\n");
    formarTorre(patron_a, 4, 10, 2);

    printf("b) Secuencia: azul-azul-amarillo-rojo-rojo-verde (2 ciclos, 10 fichas iniciales)\n");
    formarTorre(patron_b, 6, 10, 2);

    printf("c) Secuencia: verde-amarillo-amarillo-amarillo-verde-azul-azul-rojo (2 ciclos)\n");
    formarTorre(patron_c, 8, 10, 2);

    return 0;
}
