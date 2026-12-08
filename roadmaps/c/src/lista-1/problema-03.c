/**
 * 3. Sume y multiplique los siguientes números complejos y grafique el resultado en el plano
 * de Argand:
 *   a) z1 = x1 + i*y1,      z2 = x2 + i*y2
 *   b) z1 = r1*e^(i*th1),   z2 = r2*e^(i*th2)
 *   c) z1 = 5*e^(i*pi/3),   z2 = 23 + i*17
 *   d) z1 = sqrt(2) + i*3,  z2 = sqrt(11)*e^(i*pi/6)
 */

#include <math.h>
#include <stdio.h>

#define PI 3.14159265358979323846

typedef struct {
    double re;
    double im;
} Complejo;

// Crea un número complejo desde forma polar (r, theta)
Complejo desdePolar(double r, double theta) {
    Complejo z;
    z.re = r * cos(theta);
    z.im = r * sin(theta);
    return z;
}

// Suma de dos números complejos
Complejo sumar(Complejo a, Complejo b) {
    Complejo res;
    res.re = a.re + b.re;
    res.im = a.im + b.im;
    return res;
}

// Multiplicación de dos números complejos
Complejo multiplicar(Complejo a, Complejo b) {
    Complejo res;
    res.re = a.re * b.re - a.im * b.im;
    res.im = a.re * b.im + a.im * b.re;
    return res;
}

// Imprime un número complejo en forma cartesiana y polar
void imprimirComplejo(const char *nombre, Complejo z) {
    double r = sqrt(z.re * z.re + z.im * z.im);
    double theta = atan2(z.im, z.re);
    printf("  %s = %.4f %+.4fi  (polar: r = %.4f, theta = %.4f rad)\n", nombre, z.re, z.im, r,
           theta);
}

// Dibuja un plano de Argand sencillo en ASCII con dos puntos (S = suma, P = producto)
void graficarArgand(Complejo s, Complejo p) {
    const int FILAS = 15;
    const int COLS = 31;
    double max_val = 1.0;
    int rs, cs, rp, cp;
    int i, j;

    // Buscamos la escala máxima para que ambos puntos quepan en el plano
    if (fabs(s.re) > max_val) {
        max_val = fabs(s.re);
    }
    if (fabs(s.im) > max_val) {
        max_val = fabs(s.im);
    }
    if (fabs(p.re) > max_val) {
        max_val = fabs(p.re);
    }
    if (fabs(p.im) > max_val) {
        max_val = fabs(p.im);
    }
    max_val *= 1.1;

    // Convertimos coordenadas (re, im) a índices de la cuadrícula
    cs = (int) round((s.re / max_val) * (COLS / 2) + (COLS / 2));
    rs = (int) round((FILAS / 2) - (s.im / max_val) * (FILAS / 2));
    cp = (int) round((p.re / max_val) * (COLS / 2) + (COLS / 2));
    rp = (int) round((FILAS / 2) - (p.im / max_val) * (FILAS / 2));

    printf("  Plano de Argand (escala +/- %.2f, S = suma, P = producto):\n", max_val);
    for (i = 0; i < FILAS; i++) {
        printf("  ");
        for (j = 0; j < COLS; j++) {
            if (i == rs && j == cs && i == rp && j == cp) {
                printf("*");
            } else if (i == rs && j == cs) {
                printf("S");
            } else if (i == rp && j == cp) {
                printf("P");
            } else if (i == FILAS / 2 && j == COLS / 2) {
                printf("+");
            } else if (i == FILAS / 2) {
                printf("-");
            } else if (j == COLS / 2) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main(void) {
    Complejo z1, z2, s, p;

    // Inciso a)
    printf("a) Forma cartesiana general:\n");
    printf("   z1 + z2 = (x1 + x2) + i(y1 + y2)\n");
    printf("   z1 * z2 = (x1*x2 - y1*y2) + i(x1*y2 + y1*x2)\n\n");

    // Inciso b)
    printf("b) Forma polar general:\n");
    printf("   z1 + z2 = (r1*cos(th1) + r2*cos(th2)) + i(r1*sin(th1) + r2*sin(th2))\n");
    printf("   z1 * z2 = (r1 * r2) * e^(i*(th1 + th2))\n\n");

    // Inciso c)
    printf("c) z1 = 5*e^(i*pi/3), z2 = 23 + i*17:\n");
    z1 = desdePolar(5.0, PI / 3.0);
    z2.re = 23.0;
    z2.im = 17.0;
    s = sumar(z1, z2);
    p = multiplicar(z1, z2);
    imprimirComplejo("z1", z1);
    imprimirComplejo("z2", z2);
    imprimirComplejo("Suma", s);
    imprimirComplejo("Producto", p);
    graficarArgand(s, p);

    // Inciso d)
    printf("d) z1 = sqrt(2) + i*3, z2 = sqrt(11)*e^(i*pi/6):\n");
    z1.re = sqrt(2.0);
    z1.im = 3.0;
    z2 = desdePolar(sqrt(11.0), PI / 6.0);
    s = sumar(z1, z2);
    p = multiplicar(z1, z2);
    imprimirComplejo("z1", z1);
    imprimirComplejo("z2", z2);
    imprimirComplejo("Suma", s);
    imprimirComplejo("Producto", p);
    graficarArgand(s, p);

    return 0;
}
