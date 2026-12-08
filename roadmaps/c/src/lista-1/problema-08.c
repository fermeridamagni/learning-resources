/**
 * 8. Dibuje los grafos de los autómatas que modelan las estructuras de control if-else,
 * while y for.
 */

#include <stdio.h>

int main(void) {
    int x = 5;
    int contador = 0;
    int i;

    printf("=== Grafos de Automatas para Estructuras de Control ===\n\n");

    // 1. Estructura if-else
    printf("1. Automata de if-else:\n\n");
    printf("   (Inicio) --> [ Evaluar condicion ]\n");
    printf("                  |              |\n");
    printf("             Verdadero         Falso\n");
    printf("                  |              |\n");
    printf("                  v              v\n");
    printf("            [ Bloque IF ]  [ Bloque ELSE ]\n");
    printf("                  |              |\n");
    printf("                  +------+-------+\n");
    printf("                         |\n");
    printf("                         v\n");
    printf("                      ((Fin))\n\n");

    // Traza breve de if-else
    printf("   Ejemplo if-else (x = %d): ", x);
    if (x > 3) {
        printf("Inicio -> Condicion(V) -> Bloque IF -> Fin\n\n");
    } else {
        printf("Inicio -> Condicion(F) -> Bloque ELSE -> Fin\n\n");
    }

    // 2. Estructura while
    printf("2. Automata de while:\n\n");
    printf("                      +-------------------------+\n");
    printf("                      |                         |\n");
    printf("                      v                         |\n");
    printf("   (Inicio) --> [ Evaluar condicion ] --(V)--> [ Cuerpo del while ]\n");
    printf("                         |\n");
    printf("                       Falso\n");
    printf("                         |\n");
    printf("                         v\n");
    printf("                      ((Fin))\n\n");

    // Traza breve de while
    printf("   Ejemplo while (contador < 3): Inicio");
    while (contador < 3) {
        printf(" -> Cond(V) -> Cuerpo(%d)", contador);
        contador++;
    }
    printf(" -> Cond(F) -> Fin\n\n");

    // 3. Estructura for
    printf("3. Automata de for:\n\n");
    printf("   (Inicio) --> [ Inicializacion ]\n");
    printf("                        |\n");
    printf("                        v\n");
    printf("              +--> [ Evaluar condicion ] --(F)--> ((Fin))\n");
    printf("              |            |\n");
    printf("              |        Verdadero\n");
    printf("              |            |\n");
    printf("              |            v\n");
    printf("   [ Actualizacion ] <-- [ Cuerpo del for ]\n\n");

    // Traza breve de for
    printf("   Ejemplo for (i = 0; i < 3; i++): Inicio -> Init(i=0)");
    for (i = 0; i < 3; i++) {
        printf(" -> Cond(V) -> Cuerpo(%d) -> Act(i=%d)", i, i + 1);
    }
    printf(" -> Cond(F) -> Fin\n");

    return 0;
}
