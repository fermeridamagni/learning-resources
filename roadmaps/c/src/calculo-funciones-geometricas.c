#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

typedef struct {
    double radio;
} Circulo;

typedef struct {
    double base;
    double altura;
} Rectangulo;

typedef struct {
    double lado_a;
    double lado_b;
    double lado_c;
} Triangulo;

/* --- Fórmulas: Círculo --- */
// Área = π * r²
double area_circulo(Circulo c) {
    return PI * pow(c.radio, 2);
}

// Perímetro = 2 * π * r
double perimetro_circulo(Circulo c) {
    return 2 * PI * c.radio;
}

/* --- Fórmulas: Rectángulo --- */
// Área = base * altura
double area_rectangulo(Rectangulo r) {
    return r.base * r.altura;
}

// Perímetro = 2 * (base + altura)
double perimetro_rectangulo(Rectangulo r) {
    return 2 * (r.base + r.altura);
}

/* --- Fórmulas: Triángulo (Fórmula de Herón) --- */
// Perímetro = a + b + c
double perimetro_triangulo(Triangulo t) {
    return t.lado_a + t.lado_b + t.lado_c;
}

// Área mediante semiperímetro: s = (a+b+c)/2; Área = √(s(s-a)(s-b)(s-c))
double area_triangulo(Triangulo t) {
    double s = perimetro_triangulo(t) / 2.0;
    return sqrt(s * (s - t.lado_a) * (s - t.lado_b) * (s - t.lado_c));
}

int main(void) {
    int opcion = 0;
    printf("Seleccione una figura geométrica:\n");
    printf("1. Círculo\n");
    printf("2. Rectángulo\n");
    printf("3. Triángulo\n");
    scanf("%d", &opcion);

    switch (opcion) {
    case 1: {
        Circulo c;
        printf("Ingrese el radio del círculo: ");
        scanf("%lf", &c.radio);
        printf("Área del círculo: %f\n", area_circulo(c));
        printf("Perímetro del círculo: %f\n", perimetro_circulo(c));
        break;
    }
    case 2: {
        Rectangulo r;
        printf("Ingrese la base del rectángulo: ");
        scanf("%lf", &r.base);
        printf("Ingrese la altura del rectángulo: ");
        scanf("%lf", &r.altura);
        printf("Área del rectángulo: %f\n", area_rectangulo(r));
        printf("Perímetro del rectángulo: %f\n", perimetro_rectangulo(r));
        break;
    }
    case 3: {
        Triangulo t;
        printf("Ingrese el lado a del triángulo: ");
        scanf("%lf", &t.lado_a);
        printf("Ingrese el lado b del triángulo: ");
        scanf("%lf", &t.lado_b);
        printf("Ingrese el lado c del triángulo: ");
        scanf("%lf", &t.lado_c);
        printf("Área del triángulo: %f\n", area_triangulo(t));
        printf("Perímetro del triángulo: %f\n", perimetro_triangulo(t));
        break;
    }
    default:
        printf("Opción no válida.\n");
    }

    return 0;
}
