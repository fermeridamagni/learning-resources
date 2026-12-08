/**
 * 16. Complete el siguiente código para convertir una secuencia de dígitos de base 10 a base N
 * y viceversa (estructura Codice / t_codice).
 */

#include <stdio.h>
#include <stdlib.h>

// Corregido del PDF: faltaba la palabra 'struct' en typedef struct codice
typedef struct codice {
    int *digitos;
    int base;
    int decimal;
    int N;
} *Codice, t_codice;

// Crea un arreglo dinámico de N enteros inicializados en 0
int *crearArreglo(int N) {
    int *arr = NULL;
    int i;
    if (N <= 0) {
        return NULL;
    }
    arr = (int *) malloc((size_t) N * sizeof(int));
    if (arr != NULL) {
        for (i = 0; i < N; i++) {
            arr[i] = 0;
        }
    }
    return arr;
}

void destruirArreglo(int *arr) {
    free(arr);
}

// Convierte un arreglo de dígitos (digitos[0] = LSB) de 'base' a base 10
int convertirBase10(int *arr, int base, int N) {
    int k = 0, x = 0, potencia = 1;

    if (arr == NULL) {
        return -1;
    }

    for (k = 0; k < N; k++) {
        x += arr[k] * potencia;
        potencia *= base;
    }

    return x;
}

// Convierte un entero 'x' en base 10 a 'base' y guarda los dígitos en 'arr' (LSB en arr[0])
void convertirBaseB(int *arr, int x, int base, int N) {
    int lim = 0, k = 0, q = 0, r = 0;
    int dec = x;

    if (arr == NULL || base < 2) {
        return;
    }

    while (1) {
        dec = dec / base;
        lim++;
        if (dec == 0) {
            break;
        }
    }

    if (lim > N) {
        return;
    }

    // Limpiamos el arreglo antes de guardar los nuevos dígitos
    for (k = 0; k < N; k++) {
        arr[k] = 0;
    }

    dec = x;
    k = 0;
    while (1) {
        q = dec / base;
        r = dec % base;
        arr[k] = r;
        k++;
        if (q == 0) {
            break;
        }
        dec = q;
    }
}

// Corregido del PDF: (Codice) malloc(sizeof(t_codice)) en vez de Codigo/t_codigo
void crearCodiceBase(Codice *code, int *arr, int base, int N) {
    Codice glifo = NULL;
    int k = 0;

    glifo = (Codice) malloc(sizeof(t_codice));
    if (glifo == NULL) {
        return;
    }

    glifo->digitos = crearArreglo(N);
    for (k = 0; k < N; k++) {
        glifo->digitos[k] = arr[k];
    }

    glifo->base = base;
    glifo->N = N;
    glifo->decimal = convertirBase10(arr, base, N);
    *code = glifo;
}

// Corregido del PDF: glifo->digitos en vez de glifo->digito
void crearCodiceDecimal(Codice *code, int dec, int base, int N) {
    Codice glifo = NULL;

    glifo = (Codice) malloc(sizeof(t_codice));
    if (glifo == NULL) {
        return;
    }

    glifo->digitos = crearArreglo(N);
    glifo->decimal = dec;
    glifo->base = base;
    glifo->N = N;

    convertirBaseB(glifo->digitos, dec, base, N);
    *code = glifo;
}

// Despliega los campos de un Codice
void desplegarCodice(Codice code) {
    int k;
    if (code == NULL) {
        return;
    }

    printf("Base %d (N = %d) -> digitos [LSB..MSB]: {", code->base, code->N);
    for (k = 0; k < code->N; k++) {
        printf("%d", code->digitos[k]);
        if (k < code->N - 1) {
            printf(", ");
        }
    }
    printf("} | escrito normal: ");
    for (k = code->N - 1; k >= 0; k--) {
        printf("%d", code->digitos[k]);
    }
    printf(" | decimal = %d\n", code->decimal);
}

// Corregido del PDF: if (q->digitos != NULL) y q->decimal = 0
void destruirCodice(Codice *code) {
    Codice q = NULL;

    if (code == NULL) {
        return;
    }
    q = *code;
    if (q == NULL) {
        return;
    }

    if (q->digitos != NULL) {
        destruirArreglo(q->digitos);
    }

    q->decimal = 0;
    q->base = 0;
    q->N = 0;
    free(q);
    *code = NULL;
}

int main(void) {
    Codice codex = NULL, escrito = NULL;
    int sec[8] = {1, 3, 2, 0, 1, 1, 1, 3};
    int num = 2019, b = 4, L = 8;

    printf("=== Conversion con Estructura Codice ===\n\n");

    crearCodiceBase(&codex, sec, b, L);
    desplegarCodice(codex);

    crearCodiceDecimal(&escrito, num, b, L);
    desplegarCodice(escrito);

    destruirCodice(&codex);
    destruirCodice(&escrito);

    return 0;
}
