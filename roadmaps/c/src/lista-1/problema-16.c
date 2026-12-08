/**
 * 16. Usted tiene un reloj Z_24 que marca las 24 horas que dura un "día" (una rotación
 * completa de un astro sobre su eje) en la Tierra y un reloj Z_655 que marca las 655 horas
 * que dura un "día" en la Luna. Viaja a la Luna y durante su estancia vislumbra 6 amaneceres
 * lunares ¿cuántos días y horas han transcurrido en la Tierra? Escriba un algoritmo para
 * convertir horas de su reloj-terrestre al reloj-lunar, y viceversa.
 */

#include <stdio.h>

#define HORAS_DIA_TIERRA 24
#define HORAS_DIA_LUNA 655

// Convierte un tiempo expresado en (dias_tierra, horas_tierra) a (dias_luna, horas_luna)
void tierraALuna(int dias_t, int horas_t, int *dias_l, int *horas_l) {
    int total_horas = dias_t * HORAS_DIA_TIERRA + horas_t;
    *dias_l = total_horas / HORAS_DIA_LUNA;
    *horas_l = total_horas % HORAS_DIA_LUNA;
}

// Convierte un tiempo expresado en (dias_luna, horas_luna) a (dias_tierra, horas_tierra)
void lunaATierra(int dias_l, int horas_l, int *dias_t, int *horas_t) {
    int total_horas = dias_l * HORAS_DIA_LUNA + horas_l;
    *dias_t = total_horas / HORAS_DIA_TIERRA;
    *horas_t = total_horas % HORAS_DIA_TIERRA;
}

int main(void) {
    int dias_t, horas_t;
    int dias_l, horas_l;

    printf("=== Conversion entre Reloj Terrestre (Z_24) y Reloj Lunar (Z_655) ===\n\n");

    // 6 días lunares completos (6 amaneceres tras iniciar)
    lunaATierra(6, 0, &dias_t, &horas_t);
    printf("6 dias lunares (%d horas) equivalen en la Tierra a:\n", 6 * HORAS_DIA_LUNA);
    printf("  %d dias terrestres y %d horas.\n\n", dias_t, horas_t);

    // Prueba de conversión de regreso: Tierra -> Luna
    tierraALuna(dias_t, horas_t, &dias_l, &horas_l);
    printf("Comprobacion (Tierra -> Luna):\n");
    printf("  %d dias y %d horas terrestres = %d dias lunares y %d horas lunares.\n\n", dias_t,
           horas_t, dias_l, horas_l);

    // Otro ejemplo: 100 días terrestres y 15 horas -> Luna -> Tierra
    tierraALuna(100, 15, &dias_l, &horas_l);
    printf("Ejemplo adicional:\n");
    printf("  100 dias y 15 horas terrestres = %d dias lunares y %d horas lunares.\n", dias_l,
           horas_l);
    lunaATierra(dias_l, horas_l, &dias_t, &horas_t);
    printf("  De vuelta a la Tierra: %d dias y %d horas terrestres.\n", dias_t, horas_t);

    return 0;
}
