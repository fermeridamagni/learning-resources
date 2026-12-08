/**
 * 26. Está a punto de ir a dar una vuelta por el mundo y cuenta con una mochila que permite
 * llevar consigo un volumen y pesos máximos V y W, respectivamente. Proponga un algoritmo para
 * introducir los artículos necesarios para el viaje a escoger de entre N objetos, con pesos
 * w_k, volúmenes v_k y utilidad u_k, tal que no sobrepasen la capacidad de la mochila y
 * maximicen su utilidad.
 */

#include <stdio.h>

#define MAX_OBJ 8

typedef struct {
    const char *nombre;
    int peso;
    int volumen;
    int utilidad;
} Objeto;

// Variables para guardar la mejor solución encontrada
int mejor_utilidad = 0;
int mejor_seleccion[MAX_OBJ];
int seleccion_actual[MAX_OBJ];

// Explora todas las combinaciones válidas de objetos mediante búsqueda recursiva (backtracking)
void buscarMejorMochila(const Objeto objs[], int n, int idx, int peso_act, int vol_act,
                        int util_act, int W, int V) {
    int i;

    if (idx == n) {
        if (util_act > mejor_utilidad) {
            mejor_utilidad = util_act;
            for (i = 0; i < n; i++) {
                mejor_seleccion[i] = seleccion_actual[i];
            }
        }
        return;
    }

    // Opción 1: no llevar el objeto actual
    seleccion_actual[idx] = 0;
    buscarMejorMochila(objs, n, idx + 1, peso_act, vol_act, util_act, W, V);

    // Opción 2: llevar el objeto actual (si no excede el peso W ni el volumen V)
    if (peso_act + objs[idx].peso <= W && vol_act + objs[idx].volumen <= V) {
        seleccion_actual[idx] = 1;
        buscarMejorMochila(objs, n, idx + 1, peso_act + objs[idx].peso, vol_act + objs[idx].volumen,
                           util_act + objs[idx].utilidad, W, V);
    }
}

int main(void) {
    Objeto articulos[MAX_OBJ] = {
        {"Pasaporte y dinero", 1, 1, 100},
        {"Botiquin", 2, 3, 75},
        {"Ropa termica", 4, 6, 85},
        {"Laptop", 3, 4, 70},
        {"Camara", 2, 3, 55},
        {"Casa de campana", 6, 9, 90},
        {"Linterna y pilas", 1, 2, 45},
        {"Guia de viaje", 2, 2, 40},
    };
    int W = 12; // peso máximo (kg)
    int V = 16; // volumen máximo (litros)
    int i;
    int peso_total = 0;
    int vol_total = 0;

    printf("=== Problema de la Mochila (Peso maximo W = %d, Volumen maximo V = %d) ===\n\n", W, V);

    printf("Articulos disponibles:\n");
    for (i = 0; i < MAX_OBJ; i++) {
        printf("  %d. %-20s | peso: %2d | vol: %2d | utilidad: %3d\n", i + 1, articulos[i].nombre,
               articulos[i].peso, articulos[i].volumen, articulos[i].utilidad);
    }

    // Ejecutamos el algoritmo de búsqueda
    buscarMejorMochila(articulos, MAX_OBJ, 0, 0, 0, 0, W, V);

    printf("\nSeleccion optima para maximizar utilidad:\n");
    for (i = 0; i < MAX_OBJ; i++) {
        if (mejor_seleccion[i]) {
            printf("  [X] %-20s (w=%d, v=%d, u=%d)\n", articulos[i].nombre, articulos[i].peso,
                   articulos[i].volumen, articulos[i].utilidad);
            peso_total += articulos[i].peso;
            vol_total += articulos[i].volumen;
        }
    }

    printf("\nResumen -> Peso usado: %d/%d | Volumen usado: %d/%d | Utilidad maxima: %d\n",
           peso_total, W, vol_total, V, mejor_utilidad);

    return 0;
}
