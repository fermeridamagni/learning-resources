/**
 * 29. Describa los componentes, así como el funcionamiento, de una Máquina Turing y bosqueje
 * la demostración del Problema de Detención. ¿Todos los problemas computacionales son
 * computables?
 */

#include <stdio.h>

// Simulación simple de una Máquina de Turing que suma 1 a un número binario en la cinta
void simularMaquinaTuring(char cinta[], int tam) {
    // Estados: 0 = avanzar al final del número, 1 = sumar 1 con acarreo hacia la izquierda,
    // 2 = estado de aceptación (HALT)
    int estado = 0;
    int cabezal = 1; // comenzamos después del espacio inicial '_'

    printf("  Cinta inicial: %s\n", cinta);

    while (estado != 2 && cabezal >= 0 && cabezal < tam) {
        char simbolo = cinta[cabezal];

        if (estado == 0) {
            if (simbolo == '0' || simbolo == '1') {
                cabezal++; // seguimos a la derecha hasta el blanco
            } else {
                cabezal--;  // retrocedemos al bit menos significativo
                estado = 1; // pasamos a sumar 1
            }
        } else if (estado == 1) {
            if (simbolo == '0') {
                cinta[cabezal] = '1';
                estado = 2; // terminamos (sin acarreo)
            } else if (simbolo == '1') {
                cinta[cabezal] = '0';
                cabezal--; // propagamos el acarreo a la izquierda
            } else {
                // Si llegamos al blanco de la izquierda, escribimos el nuevo '1'
                cinta[cabezal] = '1';
                estado = 2;
            }
        }
    }

    printf("  Cinta final  : %s  (estado HALT alcanzado)\n", cinta);
}

int main(void) {
    char cinta[10] = "_1011_";

    printf("=== Maquina de Turing y Problema de Detencion ===\n\n");

    printf("1. Componentes de una Maquina de Turing:\n");
    printf("   - Cinta infinita dividida en celdas que guardan simbolos de un alfabeto.\n");
    printf("   - Cabezal de lectura/escritura que se mueve a la izquierda (L) o derecha (R).\n");
    printf("   - Conjunto finito de estados internos (con estado inicial y estados de paro).\n");
    printf("   - Funcion de transicion: segun (estado actual, simbolo leido), indica que\n");
    printf("     simbolo escribir, hacia donde mover el cabezal y a que estado pasar.\n\n");

    printf("2. Bosquejo de la demostracion del Problema de Detencion (Halting Problem):\n");
    printf("   - Pregunta: Existe un programa H(P, x) que siempre termine y diga si el\n");
    printf("     programa P se detiene al recibir la entrada x?\n");
    printf("   - Supongamos por contradiccion que H existe.\n");
    printf("   - Construimos un programa D(P) que llama a H(P, P):\n");
    printf("       * Si H(P, P) dice 'SE DETIENE', entonces D(P) entra en un ciclo infinito.\n");
    printf("       * Si H(P, P) dice 'NO SE DETIENE', entonces D(P) se detiene.\n");
    printf("   - Ahora evaluamos D(D):\n");
    printf("       * Si D(D) se detiene -> H(D, D) dice 'SE DETIENE' -> D(D) entra en ciclo!\n");
    printf("       * Si D(D) no se detiene -> H(D, D) dice 'NO SE DETIENE' -> D(D) se detiene!\n");
    printf("   - Contradiccion! Por lo tanto, H no puede existir.\n\n");

    printf("3. Son todos los problemas computacionales computables?\n");
    printf("   NO. El Problema de Detencion demuestra que existen problemas bien definidos\n");
    printf("   que ningun algoritmo (ni ninguna Maquina de Turing) puede resolver en general.\n\n");

    printf("4. Ejemplo practico: Maquina de Turing que suma 1 en binario (1011 -> 1100):\n");
    simularMaquinaTuring(cinta, 6);

    return 0;
}
