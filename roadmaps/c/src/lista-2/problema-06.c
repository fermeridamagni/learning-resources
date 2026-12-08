/**
 * 6. ¿Cuál es la salida del siguiente código?
 *    Función convertir(int a, int b, int c, int d) invocada dentro de 4 ciclos anidados de 0 a 1
 *    con (u, v, w, x) y (x, w, v, u).
 */

#include <stdio.h>

// Prototipo de la función convertir
int convertir(int a, int b, int c, int d);

int main(void) {
    int u = 0, v = 0, w = 0, x = 0, y = 0, z = 0;

    printf("=== Salida del Codigo (Paso por Valor y Bits de 4 Digitos) ===\n");
    printf("Nota: El codigo original no tenia printf, asi que imprimimos y y z en cada paso.\n");
    printf("      Las asignaciones a=1, b=2, c=3, d=4 dentro de convertir NO modifican u,v,w,x\n");
    printf("      porque los parametros se pasan por valor.\n\n");

    printf(" u v w x | y = (uvwx)_2 | z = (xwvu)_2\n");
    printf("---------+--------------+-------------\n");

    for (u = 0; u <= 1; u++) {
        for (v = 0; v <= 1; v++) {
            for (w = 0; w <= 1; w++) {
                for (x = 0; x <= 1; x++) {
                    y = convertir(u, v, w, x);
                    z = convertir(x, w, v, u);
                    printf(" %d %d %d %d |      %2d      |      %2d\n", u, v, w, x, y, z);
                }
            }
        }
    }

    return 0;
}

// Convierte 4 bits en su valor decimal (8*a + 4*b + 2*c + 1*d)
int convertir(int a, int b, int c, int d) {
    int e = 0;
    e = 8 * a + 4 * b + 2 * c + 1 * d;
    // Estas modificaciones solo afectan a las copias locales
    a = 1;
    b = 2;
    c = 3;
    d = 4;
    (void) a;
    (void) b;
    (void) c;
    (void) d;
    return e;
}
