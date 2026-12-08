/**
 * 24. Un instrumento musical está formado por un conjunto de osciladores armónicos cuyos
 * modos de vibraciones reproducen las notas musicales. Se quiere reproducir una melodía
 * compuesta por las notas musicales DO, RE, MI, FA, SOL, LA y SI, cuyas frecuencias
 * fundamentales son: 261.63 Hz, 293.66 Hz, 329.63 Hz, 349.23 Hz, 392.00 Hz, 440.00 Hz y
 * 493.88 Hz, respectivamente. El instrumento permite reproducir notas que corresponden a
 * modos de vibraciones de n semitonos arriba (n > 0) o debajo (n < 0) de la nota central:
 *   f_n = 2^(n/12) * f_0
 * Escriba un algoritmo que reproduzca los sonidos correspondientes a las notas musicales:
 *   F(w_n, t) = A * sin(w_n * t + phi_0)
 *   G(w_n, t) = B * cos(w_n * t + phi_1)
 * Donde A y B son las amplitudes del sonido, w_n = 2*pi*f_n representa la frecuencia angular,
 * t el tiempo, phi_0 y phi_1 los desfasamientos (en radianes). Componga una breve melodía
 * compuesta por 20 notas.
 */

#include <math.h>
#include <stdio.h>

#define PI 3.14159265358979323846

typedef struct {
    int nota_base; // 0=DO, 1=RE, 2=MI, 3=FA, 4=SOL, 5=LA, 6=SI
    int semitonos; // desplazamiento n en semitonos
    double duracion;
} NotaMelodia;

int main(void) {
    const char *nombres[7] = {"DO", "RE", "MI", "FA", "SOL", "LA", "SI"};
    double frec_base[7] = {261.63, 293.66, 329.63, 349.23, 392.00, 440.00, 493.88};

    // Parámetros de los osciladores armónicos
    double A = 1.0;
    double B = 0.8;
    double phi0 = 0.0;
    double phi1 = PI / 4.0;
    double tiempo_actual = 0.0;

    // Melodía compuesta de 20 notas (inspirada en Estrellita + variación con semitonos)
    NotaMelodia melodia[20] = {
        {0, 0, 0.25}, {0, 0, 0.25},  {4, 0, 0.25},  {4, 0, 0.25}, {5, 0, 0.25},
        {5, 0, 0.25}, {4, 0, 0.50},  {3, 0, 0.25},  {3, 0, 0.25}, {2, 0, 0.25},
        {2, 0, 0.25}, {1, 0, 0.25},  {1, 0, 0.25},  {0, 0, 0.50}, {4, 1, 0.25},
        {5, 0, 0.25}, {6, -1, 0.25}, {0, 12, 0.25}, {4, 0, 0.25}, {0, 0, 0.50},
    };

    int i;

    printf("=== Sintetizador de Melodia de 20 Notas (Osciladores Armonicos) ===\n\n");
    printf(" # | Nota (n)   |  f_n (Hz) | w_n (rad/s) |  t (s) | F(w_n, t) | G(w_n, t)\n");
    printf("---+------------+-----------+-------------+--------+-----------+----------\n");

    for (i = 0; i < 20; i++) {
        int nb = melodia[i].nota_base;
        int n = melodia[i].semitonos;

        // Calculamos la frecuencia desplazada n semitonos y la frecuencia angular
        double fn = pow(2.0, (double) n / 12.0) * frec_base[nb];
        double wn = 2.0 * PI * fn;

        // Evaluamos las señales F y G en el punto medio de la nota
        double t = tiempo_actual + melodia[i].duracion * 0.5;
        double F = A * sin(wn * t + phi0);
        double G = B * cos(wn * t + phi1);

        printf("%2d | %-3s (%+3d)  | %9.2f | %11.2f | %6.3f | %+9.4f | %+8.4f\n", i + 1,
               nombres[nb], n, fn, wn, t, F, G);

        tiempo_actual += melodia[i].duracion;
    }

    printf("\nDuracion total de la melodia: %.2f segundos.\n", tiempo_actual);

    return 0;
}
