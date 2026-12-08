/**
 * 17. Codifique un programa para que lea/escriba una secuencia de números desde un archivo.
 * Codifique una función para duplicar los valores de la secuencia de entrada.
 *    int *leer(char *nombre, int *N);
 *    void escribir(char *nombre, int *arr, int N);
 *    void duplicar(int *arr, int N);
 */

#include <stdio.h>
#include <stdlib.h>

int *crearArreglo(int N) {
    if (N <= 0) {
        return NULL;
    }
    return (int *) malloc((size_t) N * sizeof(int));
}

// Lee primero la cantidad N y luego N enteros desde un archivo de texto
// (Corregido del PDF: fscanf necesita 'archivo' y '&lim', además de cerrar el archivo)
int *leer(char *nombre, int *N) {
    FILE *archivo = NULL;
    int *arr = NULL;
    int k = 0, x = 0, lim = 0;

    archivo = fopen(nombre, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir %s para lectura.\n", nombre);
        *N = 0;
        return NULL;
    }

    if (fscanf(archivo, "%d", &lim) != 1 || lim <= 0) {
        fclose(archivo);
        *N = 0;
        return NULL;
    }

    *N = lim;
    arr = crearArreglo(lim);
    if (arr == NULL) {
        fclose(archivo);
        *N = 0;
        return NULL;
    }

    for (k = 0; k < lim; k++) {
        if (fscanf(archivo, "%d", &x) == 1) {
            arr[k] = x;
        } else {
            arr[k] = 0;
        }
    }

    fclose(archivo);
    return arr;
}

// Escribe la cantidad N y los N enteros en un archivo de texto
// (Corregido del PDF: fprintf necesita 'archivo', k < N en vez de lim, ';' en x = arr[k] y fclose)
void escribir(char *nombre, int *arr, int N) {
    FILE *archivo = NULL;
    int k = 0, x = 0;

    if (arr == NULL || N <= 0) {
        return;
    }

    archivo = fopen(nombre, "w");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir %s para escritura.\n", nombre);
        return;
    }

    fprintf(archivo, "%d\n", N);
    for (k = 0; k < N; k++) {
        x = arr[k];
        fprintf(archivo, "%d\n", x);
    }

    fclose(archivo);
}

// Duplica cada elemento del arreglo
void duplicar(int *arr, int N) {
    int k;
    if (arr == NULL) {
        return;
    }
    for (k = 0; k < N; k++) {
        arr[k] = arr[k] * 2;
    }
}

void imprimirArreglo(const char *titulo, const int *arr, int N) {
    int k;
    printf("%s: [", titulo);
    for (k = 0; k < N; k++) {
        printf("%d", arr[k]);
        if (k < N - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

int main(void) {
    char archivo_entrada[] = "/tmp/lista3_p17_entrada.txt";
    char archivo_salida[] = "/tmp/lista3_p17_salida.txt";
    int datos_iniciales[6] = {3, 7, 12, 25, 40, 100};
    int *leidos = NULL;
    int *verificacion = NULL;
    int N = 0;

    printf("=== Lectura, Duplicacion y Escritura de Secuencia en Archivo ===\n\n");

    // Creamos un archivo de entrada con la secuencia inicial
    escribir(archivo_entrada, datos_iniciales, 6);

    // Leemos los números desde el archivo
    leidos = leer(archivo_entrada, &N);
    imprimirArreglo("Secuencia leida del archivo     ", leidos, N);

    // Duplicamos los valores y los guardamos en el archivo de salida
    duplicar(leidos, N);
    escribir(archivo_salida, leidos, N);

    // Volvemos a leer el archivo de salida para comprobar que se guardó correctamente
    verificacion = leer(archivo_salida, &N);
    imprimirArreglo("Secuencia duplicada y guardada  ", verificacion, N);

    // Liberamos memoria y limpiamos archivos temporales
    free(leidos);
    free(verificacion);
    remove(archivo_entrada);
    remove(archivo_salida);

    return 0;
}
