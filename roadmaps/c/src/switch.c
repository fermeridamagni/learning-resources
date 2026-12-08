#include <stdio.h>
#include <stdlib.h>

int main() {
    int opcion;

    printf("0. Soda Stereo\n");
    printf("1. Cuarteto de Nos\n");
    printf("2. Zoe\n");
    printf("3. Caifanes\n");
    printf("4. Deftones\n");
    printf("5. The cure\n");

    printf("Introduce una opción: ");
    scanf("%d", &opcion);

    switch (opcion) {
    case 0:
        printf("Soda Stereo\n");
        break;
    case 1:
        printf("Cuarteto de Nos\n");
        break;
    case 2:
        printf("Zoe\n");
        break;
    case 3:
        printf("Caifanes\n");
        break;
    case 4:
        printf("Deftones\n");
        break;
    case 5:
        printf("The cure\n");
        break;
    default:
        printf("Opción inválida\n");
    }

    return 0;
}
