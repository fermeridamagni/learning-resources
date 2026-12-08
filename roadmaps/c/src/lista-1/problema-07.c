/**
 * 7. Proponga una codificación binaria de un número de punto flotante de N bits. Considere que
 * debe haber 1 bit para el signo, n bits para la parte entera, m bits para la mantisa, q bits
 * para el exponente y 1 bit adicional para el signo de la potencia. ¿Cuántos números distintos
 * puedo almacenar con esta codificación? Con la codificación propuesta, represente los números
 * h = 6.62607004 x 10^-34 (constante de Planck), k = 1.38064852 x 10^-23 (constante de
 * Boltzmann) y c = 299792458 (velocidad de la luz).
 */

#include <math.h>
#include <stdio.h>

// Definimos nuestra codificación de N = 43 bits en notación científica base 10:
// - 1 bit: signo del número (0 = positivo, 1 = negativo)
// - n = 4 bits: parte entera (un dígito del 0 al 9)
// - m = 30 bits: mantisa fraccionaria (almacena hasta 8 dígitos decimales, 0..99999999)
// - 1 bit: signo del exponente (0 = positivo, 1 = negativo)
// - q = 7 bits: magnitud del exponente (0..127)
// Total: N = 1 + 4 + 30 + 1 + 7 = 43 bits

typedef struct {
    int signo;
    int parte_entera;
    unsigned long long mantisa;
    int signo_exp;
    int exponente;
} FlotantePersonalizado;

// Imprime un entero en binario usando exactamente 'num_bits' bits
void imprimirBits(unsigned long long valor, int num_bits) {
    int i;
    for (i = num_bits - 1; i >= 0; i--) {
        printf("%llu", (valor >> i) & 1ULL);
    }
}

// Muestra la representación binaria y reconstruye el valor aproximado
void mostrarCodificacion(const char *nombre, FlotantePersonalizado num) {
    double valor;
    int exp_con_signo = num.signo_exp ? -num.exponente : num.exponente;

    printf("%s:\n", nombre);
    printf("  Notacion normalizada: %c%d.%08llu x 10^(%+d)\n", num.signo ? '-' : '+',
           num.parte_entera, num.mantisa, exp_con_signo);
    printf("  Bits [signo(1) | entera(4) | mantisa(30) | signo_exp(1) | exp(7)]:\n  ");
    imprimirBits((unsigned long long) num.signo, 1);
    printf(" | ");
    imprimirBits((unsigned long long) num.parte_entera, 4);
    printf(" | ");
    imprimirBits(num.mantisa, 30);
    printf(" | ");
    imprimirBits((unsigned long long) num.signo_exp, 1);
    printf(" | ");
    imprimirBits((unsigned long long) num.exponente, 7);
    printf("\n");

    valor = ((double) num.parte_entera + (double) num.mantisa / 100000000.0) *
            pow(10.0, (double) exp_con_signo);
    if (num.signo) {
        valor = -valor;
    }
    printf("  Valor reconstruido: %.8e\n\n", valor);
}

int main(void) {
    int n = 4;
    int m = 30;
    int q = 7;
    int total_bits = 1 + n + m + 1 + q;
    unsigned long long combinaciones = 1ULL << total_bits;

    // h = 6.62607004 x 10^-34
    FlotantePersonalizado h = {0, 6, 62607004ULL, 1, 34};
    // k = 1.38064852 x 10^-23
    FlotantePersonalizado k = {0, 1, 38064852ULL, 1, 23};
    // c = 299792458 = 2.99792458 x 10^8
    FlotantePersonalizado c = {0, 2, 99792458ULL, 0, 8};

    printf("=== Codificacion Binaria de Punto Flotante de N Bits ===\n\n");
    printf("Estructura propuesta: 1 + n(%d) + m(%d) + 1 + q(%d) = %d bits.\n", n, m, q, total_bits);
    printf("Total teorico de combinaciones binarias (2^N): %llu\n", combinaciones);
    printf("(Nota: algunas combinaciones pueden representar el mismo valor, como +0 y -0,\n");
    printf(" o valores con parte entera mayor a 9 si se restringe a un solo digito decimal.)\n\n");

    mostrarCodificacion("Constante de Planck (h)", h);
    mostrarCodificacion("Constante de Boltzmann (k)", k);
    mostrarCodificacion("Velocidad de la luz (c)", c);

    return 0;
}
