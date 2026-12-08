/**
 * 10. Escriba un programa para generar las siguientes secuencias y almacenarlas en un arreglo
 * de 100 números (en caso de desborde, utilice una sentencia break para terminar el ciclo):
 *   a. 1, 4, 7, 10, 13, 16, 19, 22, 25, ...
 *   b. 2, 4, 8, 16, 32, 64, 128, 256, ...
 *   c. 1, 3, 6, 10, 15, 21, 28, 36, 45, ...
 *   d. 1, 4, 9, 16, 25, 36, 49, 64, 81, ...
 *   e. La secuencia de Fibonacci
 *   f. Los números primos
 */

#include <limits.h>
#include <stdio.h>

#define MAX 100

// Imprime los elementos almacenados (primeros 10 y últimos 3 si hay muchos, o todos si son pocos)
void mostrarSecuencia(const char *titulo, const long long arr[], int cantidad, int desborde) {
    int i;
    printf("%s (%d elementos%s):\n  ", titulo, cantidad,
           desborde ? ", detenido por desborde de long long" : "");
    for (i = 0; i < cantidad; i++) {
        if (i < 10 || i >= cantidad - 3) {
            printf("%lld", arr[i]);
            if (i < cantidad - 1) {
                printf(", ");
            }
        } else if (i == 10) {
            printf("..., ");
        }
    }
    printf("\n\n");
}

// Verifica si un número es primo
int esPrimo(long long num) {
    long long d;
    if (num < 2) {
        return 0;
    }
    for (d = 2; d * d <= num; d++) {
        if (num % d == 0) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    long long arr[MAX];
    int i, count, desborde;

    printf("=== Secuencias en Arreglo de 100 Elementos ===\n\n");

    // a) 1, 4, 7, 10, ... (progresión aritmética +3)
    count = 0;
    desborde = 0;
    for (i = 0; i < MAX; i++) {
        arr[i] = 1 + 3LL * (long long) i;
        count++;
    }
    mostrarSecuencia("a) Aritmetica (+3)", arr, count, desborde);

    // b) 2, 4, 8, 16, ... (potencias de 2)
    count = 0;
    desborde = 0;
    arr[0] = 2;
    count = 1;
    for (i = 1; i < MAX; i++) {
        // Verificamos antes de multiplicar para evitar desborde
        if (arr[i - 1] > LLONG_MAX / 2) {
            desborde = 1;
            break;
        }
        arr[i] = arr[i - 1] * 2;
        count++;
    }
    mostrarSecuencia("b) Potencias de 2", arr, count, desborde);

    // c) 1, 3, 6, 10, 15, ... (números triangulares)
    count = 0;
    desborde = 0;
    for (i = 0; i < MAX; i++) {
        long long n = (long long) (i + 1);
        arr[i] = (n * (n + 1)) / 2;
        count++;
    }
    mostrarSecuencia("c) Numeros triangulares", arr, count, desborde);

    // d) 1, 4, 9, 16, 25, ... (cuadrados perfectos)
    count = 0;
    desborde = 0;
    for (i = 0; i < MAX; i++) {
        long long n = (long long) (i + 1);
        arr[i] = n * n;
        count++;
    }
    mostrarSecuencia("d) Cuadrados perfectos", arr, count, desborde);

    // e) Secuencia de Fibonacci: 0, 1, 1, 2, 3, 5, ...
    count = 0;
    desborde = 0;
    arr[0] = 0;
    arr[1] = 1;
    count = 2;
    for (i = 2; i < MAX; i++) {
        if (arr[i - 1] > LLONG_MAX - arr[i - 2]) {
            desborde = 1;
            break;
        }
        arr[i] = arr[i - 1] + arr[i - 2];
        count++;
    }
    mostrarSecuencia("e) Fibonacci", arr, count, desborde);

    // f) Los primeros 100 números primos
    count = 0;
    desborde = 0;
    {
        long long candidato = 2;
        while (count < MAX) {
            if (esPrimo(candidato)) {
                arr[count] = candidato;
                count++;
            }
            candidato++;
        }
    }
    mostrarSecuencia("f) Numeros primos", arr, count, desborde);

    return 0;
}
