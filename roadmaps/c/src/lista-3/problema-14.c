/**
 * 14. Implemente el siguiente código. Complete las funciones faltantes.
 * (Estructura Complejo/t_complejo con creación cartesiana y polar, conversión entre ambas
 * representaciones, suma, multiplicación, despliegue y destrucción.)
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265358979323846f

typedef struct complejo {
    float real;
    float imaginario;
    float magnitud;
    float fase;
} *Complejo, t_complejo;

// Convierte coordenadas cartesianas (re, im) a polares (rho, phi)
void convertirPolar(float *rho, float *phi, float re, float im) {
    *rho = sqrtf(re * re + im * im);
    *phi = atan2f(im, re);
}

// Convierte coordenadas polares (rho, phi) a cartesianas (re, im)
void convertirCartesiano(float *re, float *im, float rho, float phi) {
    *re = rho * cosf(phi);
    *im = rho * sinf(phi);
}

Complejo crearNumeroComplejoCartesiano(float re, float im) {
    Complejo z = NULL;
    float rho = 0.0f, phi = 0.0f;

    z = (Complejo) malloc(sizeof(t_complejo));
    if (z == NULL) {
        return NULL;
    }

    convertirPolar(&rho, &phi, re, im);
    z->real = re;
    z->imaginario = im;
    z->magnitud = rho;
    z->fase = phi;
    return z;
}

Complejo crearNumeroComplejoPolar(float rho, float phi) {
    Complejo z = NULL;
    float re = 0.0f, im = 0.0f;

    z = (Complejo) malloc(sizeof(t_complejo));
    if (z == NULL) {
        return NULL;
    }

    convertirCartesiano(&re, &im, rho, phi);
    z->real = re;
    z->imaginario = im;
    z->magnitud = rho;
    z->fase = phi;
    return z;
}

void destruirComplejo(Complejo z) {
    free(z);
}

// Corregido del PDF: campo 'imaginary' -> 'imaginario'
void sumarComplejos(Complejo w, Complejo z0, Complejo z1) {
    if (w == NULL || z0 == NULL || z1 == NULL) {
        return;
    }
    w->real = z0->real + z1->real;
    w->imaginario = z0->imaginario + z1->imaginario;
    convertirPolar(&(w->magnitud), &(w->fase), w->real, w->imaginario);
}

void multiplicarComplejos(Complejo w, Complejo z0, Complejo z1) {
    if (w == NULL || z0 == NULL || z1 == NULL) {
        return;
    }
    w->magnitud = z0->magnitud * z1->magnitud;
    w->fase = z0->fase + z1->fase;
    convertirCartesiano(&(w->real), &(w->imaginario), w->magnitud, w->fase);
}

void desplegarNumeroComplejo(Complejo z) {
    if (z == NULL) {
        printf("(complejo nulo)\n");
        return;
    }
    printf("z = %.4f %+.4fi  |  polar: r = %.4f, phi = %.4f rad\n", (double) z->real,
           (double) z->imaginario, (double) z->magnitud, (double) z->fase);
}

int main(void) {
    Complejo a = NULL, b = NULL, c = NULL;

    a = crearNumeroComplejoCartesiano(1.0f, 3.0f);
    b = crearNumeroComplejoPolar(2.0f, PI / 3.0f);
    c = crearNumeroComplejoCartesiano(0.0f, 0.0f);

    printf("a: ");
    desplegarNumeroComplejo(a);
    printf("b: ");
    desplegarNumeroComplejo(b);

    sumarComplejos(c, a, b);
    printf("a + b: ");
    desplegarNumeroComplejo(c);

    multiplicarComplejos(c, a, b);
    printf("a * b: ");
    desplegarNumeroComplejo(c);

    destruirComplejo(a);
    destruirComplejo(b);
    destruirComplejo(c);

    return 0;
}
