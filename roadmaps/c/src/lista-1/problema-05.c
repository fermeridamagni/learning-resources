/**
 * 5. Convierta las siguientes palabras de bits a base 10: 10110110_2, 10001011_2 y 10011001_2.
 * Y los números en base 10 a base 2: 111_10, 1024_10, 2019_10.
 */

#include <stdio.h>

// Convierte una cadena binaria a un entero en base 10
int binarioADecimal(const char bits[]) {
    int resultado = 0;
    int i = 0;

    while (bits[i] != '\0') {
        resultado = resultado * 2 + (bits[i] - '0');
        i++;
    }

    return resultado;
}

// Convierte un número en base 10 a binario y lo imprime
void imprimirEnBinario(int num) {
    int bits[32];
    int n = 0;
    int i;

    if (num == 0) {
        printf("0");
        return;
    }

    // Obtenemos los bits mediante divisiones sucesivas entre 2
    while (num > 0) {
        bits[n] = num % 2;
        num = num / 2;
        n++;
    }

    // Imprimimos los bits en orden inverso
    for (i = n - 1; i >= 0; i--) {
        printf("%d", bits[i]);
    }
}

int main(void) {
    const char *palabras[3] = {"10110110", "10001011", "10011001"};
    int decimales[3] = {111, 1024, 2019};
    int i;

    printf("=== Binario a Base 10 ===\n");
    for (i = 0; i < 3; i++) {
        printf("  %s_2 = %d_10\n", palabras[i], binarioADecimal(palabras[i]));
    }

    printf("\n=== Base 10 a Binario ===\n");
    for (i = 0; i < 3; i++) {
        printf("  %d_10 = ", decimales[i]);
        imprimirEnBinario(decimales[i]);
        printf("_2\n");
    }

    return 0;
}
