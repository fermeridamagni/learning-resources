/**
 * 13. Analice el siguiente código. ¿Qué valores tienen el apuntador a apuntador hyper, los
 * apuntadores p y q y la variable entera x en cada paso? Considere que los datos residen en
 * las siguientes direcciones de memoria: hyper (#A001), p (#B002), q (#C003), x (#D004).
 *    int **hyper = NULL;
 *    int *p = NULL, *q = NULL;
 *    int x = 2020;
 *    p = &x;
 *    hyper = &p;
 *    q = *hyper;
 *    *q = 2021;
 */

#include <stdio.h>

const char *dirPtrInt(const int *ptr, const int *px) {
    if (ptr == NULL) {
        return "NULL ";
    }
    if (ptr == px) {
        return "#D004";
    }
    return "?????";
}

const char *dirPtrPtr(int *const *ptr, int *const *pp) {
    if (ptr == NULL) {
        return "NULL ";
    }
    if (ptr == pp) {
        return "#B002";
    }
    return "?????";
}

int main(void) {
    // Corregida la declaracion del PDF ("int *p=NULL, int *q=NULL;" -> "int *p=NULL, *q=NULL;")
    int **hyper = NULL;
    int *p = NULL, *q = NULL;
    int x = 2020;

    printf("=== Analisis Paso a Paso de Apuntador a Apuntador (hyper) ===\n");
    printf("Direcciones supuestas: hyper(#A001), p(#B002), q(#C003), x(#D004)\n\n");

    printf("Paso 0 (Inicializacion): hyper = %s | p = %s | q = %s | x = %d\n", dirPtrPtr(hyper, &p),
           dirPtrInt(p, &x), dirPtrInt(q, &x), x);

    p = &x;
    printf("Paso 1 (p = &x;)       : hyper = %s | p = %s | q = %s | x = %d\n", dirPtrPtr(hyper, &p),
           dirPtrInt(p, &x), dirPtrInt(q, &x), x);

    hyper = &p;
    printf("Paso 2 (hyper = &p;)   : hyper = %s | p = %s | q = %s | x = %d\n", dirPtrPtr(hyper, &p),
           dirPtrInt(p, &x), dirPtrInt(q, &x), x);

    q = *hyper;
    printf("Paso 3 (q = *hyper;)   : hyper = %s | p = %s | q = %s | x = %d\n", dirPtrPtr(hyper, &p),
           dirPtrInt(p, &x), dirPtrInt(q, &x), x);

    *q = 2021;
    printf("Paso 4 (*q = 2021;)    : hyper = %s | p = %s | q = %s | x = %d\n", dirPtrPtr(hyper, &p),
           dirPtrInt(p, &x), dirPtrInt(q, &x), x);

    printf("\nComprobacion final: x = %d, *p = %d, *q = %d, **hyper = %d\n", x, *p, *q, **hyper);

    return 0;
}
