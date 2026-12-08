/**
 * 15. Codifique un programa para generar las N raíces de la ecuación z^N = 1. Auxíliese del
 * código dado (crearArregloComplejo, destruirArregloComplejo, calcularRaicesComplejas).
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

void convertirPolar(float *rho, float *phi, float re, float im) {
    *rho = sqrtf(re * re + im * im);
    *phi = atan2f(im, re);
}

void convertirCartesiano(float *re, float *im, float rho, float phi) {
    *re = rho * cosf(phi);
    *im = rho * sinf(phi);
}

Complejo crearNumeroComplejoCartesiano(float re, float im) {
    Complejo z = (Complejo) malloc(sizeof(t_complejo));
    float rho = 0.0f, phi = 0.0f;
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

Complejo *crearArregloComplejo(int N) {
    Complejo *arr = NULL;
    int k = 0;

    arr = (Complejo *) malloc((size_t) N * sizeof(Complejo));
    if (arr == NULL) {
        return NULL;
    }

    for (k = 0; k < N; k++) {
        arr[k] = crearNumeroComplejoCartesiano(0.0f, 0.0f);
    }
    return arr;
}

// Corregido del PDF: faltaba declarar 'int k = 0;'
void destruirArregloComplejo(Complejo *arr, int N) {
    int k = 0;
    if (arr == NULL) {
        return;
    }
    for (k = 0; k < N; k++) {
        if (arr[k] != NULL) {
            free(arr[k]);
        }
    }
    free(arr);
}

// Calcula las N raíces de z^N = 1 y las guarda en el arreglo 'raices'
// (Corregido del PDF: usaba w->real en vez de magnitud 1.0 y no guardaba el resultado en raices[k])
void calcularRaicesComplejas(Complejo *raices, Complejo z, int N) {
    float phi = 0.0f;
    float radio = 1.0f;
    int k = 0;

    if (raices == NULL || N <= 0) {
        return;
    }

    if (z != NULL && z->magnitud > 0.0f) {
        radio = powf(z->magnitud, 1.0f / (float) N);
    }

    phi = (2.0f * PI) / (float) N;
    for (k = 0; k < N; k++) {
        raices[k]->magnitud = radio;
        raices[k]->fase = (float) k * phi;
        convertirCartesiano(&(raices[k]->real), &(raices[k]->imaginario), raices[k]->magnitud,
                            raices[k]->fase);
    }
}

void desplegarRaices(Complejo *raices, int N) {
    int k;
    for (k = 0; k < N; k++) {
        float re = raices[k]->real;
        float im = raices[k]->imaginario;
        if (fabsf(re) < 1e-6f) {
            re = 0.0f;
        }
        if (fabsf(im) < 1e-6f) {
            im = 0.0f;
        }
        printf("  z_%d = %7.4f %+7.4fi  (r = %.2f, fase = %.4f rad)\n", k, (double) re, (double) im,
               (double) raices[k]->magnitud, (double) raices[k]->fase);
    }
}

int main(void) {
    int pruebas[2] = {4, 6};
    int i;
    Complejo unidad = crearNumeroComplejoCartesiano(1.0f, 0.0f);

    printf("=== Raices Complejas de z^N = 1 ===\n\n");

    for (i = 0; i < 2; i++) {
        int N = pruebas[i];
        Complejo *raices = crearArregloComplejo(N);

        calcularRaicesComplejas(raices, unidad, N);
        printf("Para N = %d:\n", N);
        desplegarRaices(raices, N);
        printf("\n");

        destruirArregloComplejo(raices, N);
    }

    free(unidad);
    return 0;
}
