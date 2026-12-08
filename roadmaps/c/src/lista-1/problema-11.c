/**
 * 11. Las compuertas lógicas x NAND y = (x . y)' y x NOR y = (x + y)' son compuertas
 * universales que permiten construir cualquier función lógica utilizando únicamente estos
 * operadores. Represente las funciones lógicas del problema anterior utilizando a)
 * exclusivamente compuertas NAND y b) solamente compuertas NOR.
 */

#include <stdio.h>

// Compuertas universales básicas
int opNAND(int a, int b) {
    return !(a && b);
}

int opNOR(int a, int b) {
    return !(a || b);
}

// Operadores construidos usando SOLO NAND
int notNAND(int a) {
    return opNAND(a, a);
}

int andNAND(int a, int b) {
    return opNAND(opNAND(a, b), opNAND(a, b));
}

int orNAND(int a, int b) {
    return opNAND(opNAND(a, a), opNAND(b, b));
}

// Operadores construidos usando SOLO NOR
int notNOR(int a) {
    return opNOR(a, a);
}

int orNOR(int a, int b) {
    return opNOR(opNOR(a, b), opNOR(a, b));
}

int andNOR(int a, int b) {
    return opNOR(opNOR(a, a), opNOR(b, b));
}

int main(void) {
    int w, x, y, z;
    int orig, r_nand, r_nor;
    int todo_ok = 1;

    printf("=== Funciones Logicas con Compuertas Universales (NAND y NOR) ===\n\n");

    printf("Equivalencias basicas con NAND:\n");
    printf("  NOT(x)    = x NAND x\n");
    printf("  AND(x, y) = (x NAND y) NAND (x NAND y)\n");
    printf("  OR(x, y)  = (x NAND x) NAND (y NAND y)\n\n");

    printf("Equivalencias basicas con NOR:\n");
    printf("  NOT(x)    = x NOR x\n");
    printf("  OR(x, y)  = (x NOR y) NOR (x NOR y)\n");
    printf("  AND(x, y) = (x NOR x) NOR (y NOR y)\n\n");

    // Verificamos a) f(x, y) = x + y
    printf("a) f(x, y) = x + y\n");
    printf("   Solo NAND: (x NAND x) NAND (y NAND y)\n");
    printf("   Solo NOR : (x NOR y) NOR (x NOR y)\n");
    printf("   x y | orig | NAND | NOR\n");
    for (x = 0; x <= 1; x++) {
        for (y = 0; y <= 1; y++) {
            orig = (x || y) ? 1 : 0;
            r_nand = orNAND(x, y);
            r_nor = orNOR(x, y);
            printf("   %d %d |  %d   |  %d   |  %d\n", x, y, orig, r_nand, r_nor);
            if (orig != r_nand || orig != r_nor) {
                todo_ok = 0;
            }
        }
    }

    // Verificamos b) g(x, y) = x . y
    printf("\nb) g(x, y) = x . y\n");
    printf("   Solo NAND: (x NAND y) NAND (x NAND y)\n");
    printf("   Solo NOR : (x NOR x) NOR (y NOR y)\n");
    printf("   x y | orig | NAND | NOR\n");
    for (x = 0; x <= 1; x++) {
        for (y = 0; y <= 1; y++) {
            orig = (x && y) ? 1 : 0;
            r_nand = andNAND(x, y);
            r_nor = andNOR(x, y);
            printf("   %d %d |  %d   |  %d   |  %d\n", x, y, orig, r_nand, r_nor);
            if (orig != r_nand || orig != r_nor) {
                todo_ok = 0;
            }
        }
    }

    // Verificamos c) h(x, y) = x.y' + x'.y
    printf("\nc) h(x, y) = x.y' + x'.y\n");
    printf("   Solo NAND: orNAND(andNAND(x, notNAND(y)), andNAND(notNAND(x), y))\n");
    printf("   Solo NOR : orNOR(andNOR(x, notNOR(y)), andNOR(notNOR(x), y))\n");
    printf("   x y | orig | NAND | NOR\n");
    for (x = 0; x <= 1; x++) {
        for (y = 0; y <= 1; y++) {
            orig = ((x && !y) || (!x && y)) ? 1 : 0;
            r_nand = orNAND(andNAND(x, notNAND(y)), andNAND(notNAND(x), y));
            r_nor = orNOR(andNOR(x, notNOR(y)), andNOR(notNOR(x), y));
            printf("   %d %d |  %d   |  %d   |  %d\n", x, y, orig, r_nand, r_nor);
            if (orig != r_nand || orig != r_nor) {
                todo_ok = 0;
            }
        }
    }

    // Verificamos d) p(x, y, z)
    printf("\nd) p(x, y, z) = (x' + y).(x.z') + (z.y').(z + x')\n");
    printf("   x y z | orig | NAND | NOR\n");
    for (x = 0; x <= 1; x++) {
        for (y = 0; y <= 1; y++) {
            for (z = 0; z <= 1; z++) {
                orig = (((!x || y) && (x && !z)) || ((z && !y) && (z || !x))) ? 1 : 0;
                r_nand = orNAND(andNAND(orNAND(notNAND(x), y), andNAND(x, notNAND(z))),
                                andNAND(andNAND(z, notNAND(y)), orNAND(z, notNAND(x))));
                r_nor = orNOR(andNOR(orNOR(notNOR(x), y), andNOR(x, notNOR(z))),
                              andNOR(andNOR(z, notNOR(y)), orNOR(z, notNOR(x))));
                printf("   %d %d %d |  %d   |  %d   |  %d\n", x, y, z, orig, r_nand, r_nor);
                if (orig != r_nand || orig != r_nor) {
                    todo_ok = 0;
                }
            }
        }
    }

    // Verificamos e) q(w, x, y, z)
    printf("\ne) q(w, x, y, z) = (w.y' + z.x').(x + y) + (w.z)\n");
    printf("   w x y z | orig | NAND | NOR\n");
    for (w = 0; w <= 1; w++) {
        for (x = 0; x <= 1; x++) {
            for (y = 0; y <= 1; y++) {
                for (z = 0; z <= 1; z++) {
                    orig = ((((w && !y) || (z && !x)) && (x || y)) || (w && z)) ? 1 : 0;
                    r_nand = orNAND(andNAND(orNAND(andNAND(w, notNAND(y)), andNAND(z, notNAND(x))),
                                            orNAND(x, y)),
                                    andNAND(w, z));
                    r_nor = orNOR(
                        andNOR(orNOR(andNOR(w, notNOR(y)), andNOR(z, notNOR(x))), orNOR(x, y)),
                        andNOR(w, z));
                    printf("   %d %d %d %d |  %d   |  %d   |  %d\n", w, x, y, z, orig, r_nand,
                           r_nor);
                    if (orig != r_nand || orig != r_nor) {
                        todo_ok = 0;
                    }
                }
            }
        }
    }

    printf("\nVerificacion final: %s\n",
           todo_ok ? "TODAS las tablas coinciden exactamente." : "Hubo una diferencia.");

    return 0;
}
