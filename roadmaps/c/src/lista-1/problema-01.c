/**
 * 1. Describa las Ecuaciones de Maxwell de electromagnetismo en términos de una maquinaria
 * de engranes y explique los efectos físicos de cada ecuación.
 */

#include <stdio.h>

int main(void) {
    printf("=== Ecuaciones de Maxwell como una Maquinaria de Engranes ===\n\n");

    printf("Analogia mecanica (modelo de vortices y engranes de Maxwell):\n");
    printf("- El espacio se imagina lleno de pequenas celdas o engranes giratorios.\n");
    printf("- La velocidad de giro de los engranes representa el campo magnetico (B).\n");
    printf("- Entre los engranes hay pequenas ruedas locas (bolitas) que pueden\n");
    printf("  desplazarse y transmiten el movimiento: representan las cargas y\n");
    printf("  corrientes electricas (rho y J).\n");
    printf("- La deformacion elastica del mecanismo representa el campo electrico (E).\n\n");

    printf("1. Ley de Gauss para el campo electrico: div(E) = rho / eps0\n");
    printf("   - Engranes: Cuando se acumulan ruedas locas en una region, presionan\n");
    printf("     y deforman elasticamente a los engranes vecinos hacia afuera o adentro.\n");
    printf("   - Efecto fisico: Las cargas electricas son fuentes y sumideros del\n");
    printf("     campo electrico (cargas positivas generan lineas salientes y negativas\n");
    printf("     entrantes).\n\n");

    printf("2. Ley de Gauss para el magnetismo: div(B) = 0\n");
    printf("   - Engranes: Los ejes de giro de los engranes forman bucles cerrados;\n");
    printf("     no existe un punto donde nazcan o mueran ejes de rotacion aislados.\n");
    printf("   - Efecto fisico: No existen monopolos magneticos; las lineas de campo\n");
    printf("     magnetico siempre se cierran sobre si mismas.\n\n");

    printf("3. Ley de induccion de Faraday: rot(E) = -dB/dt\n");
    printf("   - Engranes: Si cambiamos la velocidad de giro de un engrane, empuja a\n");
    printf("     las ruedas locas alrededor suyo haciendo que giren o se desplacen en\n");
    printf("     circulo.\n");
    printf("   - Efecto fisico: Un campo magnetico que cambia en el tiempo induce un\n");
    printf("     campo electrico rotacional (principio de los generadores electricos).\n\n");

    printf("4. Ley de Ampere-Maxwell: rot(B) = mu0 * J + mu0 * eps0 * dE/dt\n");
    printf("   - Engranes: Si movemos las ruedas locas en fila (corriente J) o si\n");
    printf("     deformamos rapidamente los engranes (corriente de desplazamiento dE/dt),\n");
    printf("     hacemos que los engranes adyacentes comiencen a girar.\n");
    printf("   - Efecto fisico: Tanto las corrientes electricas como los campos\n");
    printf("     electricos variables en el tiempo generan campos magneticos.\n");
    printf("     Junto con Faraday, este acoplamiento permite la propagacion de ondas\n");
    printf("     electromagneticas (como la luz).\n");

    return 0;
}
