#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int dado;
    int numero;

    // Inicializar la semilla para la generación de números aleatorios
    srand(time(NULL));

    // Comparar el número ingresado con el número del dado
    while (dado != numero) {
        printf("El dado salió: %d. Intenta de nuevo.\n", dado);

        printf("Introduce un número entre 1 y 6: ");
        scanf("%d", &numero);

        // Validar que el número esté entre 1 y 6
        if (numero < 1 || numero > 6) {
            printf("Número inválido. Debe estar entre 1 y 6.\n");
            return 1;
        }

        // Generar un número aleatorio entre 1 y 6
        dado = (rand() % 6) + 1; // se le suma 1 para que el rango sea de 1 a 6 en lugar de 0 a 5

        printf("El dado salió: %d. Intenta de nuevo.\n", dado);
    }

    printf("¡Felicidades! El dado salió: %d. Has acertado.\n", dado);

    return 0;
}
