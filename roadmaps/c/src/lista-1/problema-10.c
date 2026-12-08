/**
 * 10. Evalúe las siguientes funciones lógicas, construyendo la tabla de verdad que le corresponde
 * (los operadores +, ., x' denotan las operaciones lógicas OR, AND y NOT, respectivamente):
 *   a) f(x, y) = x + y
 *   b) g(x, y) = x . y
 *   c) h(x, y) = x . y' + x' . y
 *   d) p(x, y, z) = (x' + y) . (x . z') + (z . y')(z + x')
 *   e) q(w, x, y, z) = (w . y' + z . x') . (x + y) + (w . z)
 */

#include <stdio.h>

int main(void) {
    int w, x, y, z;
    int res;

    // a) f(x, y) = x + y
    printf("a) f(x, y) = x + y\n");
    printf(" x | y | f\n---+---+---\n");
    for (x = 0; x <= 1; x++) {
        for (y = 0; y <= 1; y++) {
            res = (x || y) ? 1 : 0;
            printf(" %d | %d | %d\n", x, y, res);
        }
    }

    // b) g(x, y) = x . y
    printf("\nb) g(x, y) = x . y\n");
    printf(" x | y | g\n---+---+---\n");
    for (x = 0; x <= 1; x++) {
        for (y = 0; y <= 1; y++) {
            res = (x && y) ? 1 : 0;
            printf(" %d | %d | %d\n", x, y, res);
        }
    }

    // c) h(x, y) = x . y' + x' . y (XOR)
    printf("\nc) h(x, y) = x . y' + x' . y\n");
    printf(" x | y | h\n---+---+---\n");
    for (x = 0; x <= 1; x++) {
        for (y = 0; y <= 1; y++) {
            res = ((x && !y) || (!x && y)) ? 1 : 0;
            printf(" %d | %d | %d\n", x, y, res);
        }
    }

    // d) p(x, y, z) = (x' + y) . (x . z') + (z . y') . (z + x')
    printf("\nd) p(x, y, z) = (x' + y) . (x . z') + (z . y') . (z + x')\n");
    printf(" x | y | z | p\n---+---+---+---\n");
    for (x = 0; x <= 1; x++) {
        for (y = 0; y <= 1; y++) {
            for (z = 0; z <= 1; z++) {
                res = (((!x || y) && (x && !z)) || ((z && !y) && (z || !x))) ? 1 : 0;
                printf(" %d | %d | %d | %d\n", x, y, z, res);
            }
        }
    }

    // e) q(w, x, y, z) = (w . y' + z . x') . (x + y) + (w . z)
    printf("\ne) q(w, x, y, z) = (w . y' + z . x') . (x + y) + (w . z)\n");
    printf(" w | x | y | z | q\n---+---+---+---+---\n");
    for (w = 0; w <= 1; w++) {
        for (x = 0; x <= 1; x++) {
            for (y = 0; y <= 1; y++) {
                for (z = 0; z <= 1; z++) {
                    res = ((((w && !y) || (z && !x)) && (x || y)) || (w && z)) ? 1 : 0;
                    printf(" %d | %d | %d | %d | %d\n", w, x, y, z, res);
                }
            }
        }
    }

    return 0;
}
