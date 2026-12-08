/**
 * 0. Indique, paso a paso, qué valores tienen las variables a, b, c, d, e y f y los apuntadores
 * u, v, w, x, y, z. Asuma que las variables y los apuntadores enteros se encuentran en las
 * direcciones de memoria: a (#1256), b (#A598), c (#06F2), d (#9CE0), e (#B837), f (#1A4D),
 * u (#00A3), v (#E842), w (#35C1), x (#93D7), y (#F7A2), z (#5B00).
 */

#include <stdio.h>

// Devuelve la dirección simbólica del enunciado según a qué variable apunta el puntero
const char *dirSimbolica(const int *ptr, const int *pa, const int *pb, const int *pc, const int *pd,
                         const int *pe, const int *pf) {
    if (ptr == NULL) {
        return "NULL ";
    }
    if (ptr == pa) {
        return "#1256";
    }
    if (ptr == pb) {
        return "#A598";
    }
    if (ptr == pc) {
        return "#06F2";
    }
    if (ptr == pd) {
        return "#9CE0";
    }
    if (ptr == pe) {
        return "#B837";
    }
    if (ptr == pf) {
        return "#1A4D";
    }
    return "?????";
}

// Imprime una fila con el paso ejecutado y el estado actual de todas las variables y apuntadores
void mostrarEstado(int paso, const char *instr, int a, int b, int c, int d, int e, int f,
                   const int *u, const int *v, const int *w, const int *x, const int *y,
                   const int *z, const int *pa, const int *pb, const int *pc, const int *pd,
                   const int *pe, const int *pf) {
    printf(
        "%2d | %-20s | a=%-4d b=%-5d c=%-4d d=%-5d e=%-4d f=%-4d | u=%s v=%s w=%s x=%s y=%s z=%s\n",
        paso, instr, a, b, c, d, e, f, dirSimbolica(u, pa, pb, pc, pd, pe, pf),
        dirSimbolica(v, pa, pb, pc, pd, pe, pf), dirSimbolica(w, pa, pb, pc, pd, pe, pf),
        dirSimbolica(x, pa, pb, pc, pd, pe, pf), dirSimbolica(y, pa, pb, pc, pd, pe, pf),
        dirSimbolica(z, pa, pb, pc, pd, pe, pf));
}

int main(void) {
    int *u = NULL, *v = NULL, *w = NULL, *x = NULL, *y = NULL, *z = NULL;
    int a = 2, b = 3, c = 5, d = 7, e = 11, f = 13;

    printf("=== Traza Paso a Paso de Variables y Apuntadores ===\n");
    printf("Direcciones: a(#1256) b(#A598) c(#06F2) d(#9CE0) e(#B837) f(#1A4D)\n");
    printf("             u(#00A3) v(#E842) w(#35C1) x(#93D7) y(#F7A2) z(#5B00)\n\n");

    mostrarEstado(0, "Inicio", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    u = &a;
    mostrarEstado(1, "u = &a;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    *u = 90;
    mostrarEstado(2, "*u = 90;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    v = &e;
    mostrarEstado(3, "v = &e;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    e++;
    mostrarEstado(4, "e++;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    x = v;
    mostrarEstado(5, "x = v;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    // Nota: En el PDF aparece "*u = (*u)--;", que en C es comportamiento no secuenciado.
    // Aqui aplicamos el post-decremento (*u)-- para que pase de 90 a 89 de forma segura.
    (*u)--;
    mostrarEstado(6, "(*u)--; (era *u=(*u)--)", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d,
                  &e, &f);

    *x = (*u) + 23;
    mostrarEstado(7, "*x = (*u) + 23;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    y = &c;
    mostrarEstado(8, "y = &c;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    w = &b;
    mostrarEstado(9, "w = &b;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    d *= e;
    mostrarEstado(10, "d *= e;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    f--;
    mostrarEstado(11, "f--;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    z = &d;
    mostrarEstado(12, "z = &d;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    (*z) += 0;
    mostrarEstado(13, "(*z) += 0;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    u = v;
    mostrarEstado(14, "u = v;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    (*z) *= 6;
    mostrarEstado(15, "(*z) *= 6;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    z = u;
    mostrarEstado(16, "z = u;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    *w = a + b + c + d + e + f;
    mostrarEstado(17, "*w = a+b+c+d+e+f;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e,
                  &f);

    *w -= 2019;
    mostrarEstado(18, "*w -= 2019;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    c++;
    mostrarEstado(19, "c++;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    e--;
    mostrarEstado(20, "e--;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    u = &a;
    mostrarEstado(21, "u = &a;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    v = &b;
    mostrarEstado(22, "v = &b;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    w = &c;
    mostrarEstado(23, "w = &c;", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    *x = d + (*u);
    mostrarEstado(24, "*x = d + (*u);", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    *y = e + (*v);
    mostrarEstado(25, "*y = e + (*v);", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    *z = f + (*w);
    mostrarEstado(26, "*z = f + (*w);", a, b, c, d, e, f, u, v, w, x, y, z, &a, &b, &c, &d, &e, &f);

    return 0;
}
