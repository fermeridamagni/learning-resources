#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
using namespace std;

// ---------- Configuracion de la presentacion ----------
const int ANCHO = 80;   // ancho de la consola (columnas)
const int CAJA  = 60;   // ancho de las reglas horizontales

// ---------- Funciones de apariencia ----------
string espacios(int n) {
    return string(n > 0 ? n : 0, ' ');
}

void margen() {
    cout << espacios((ANCHO - CAJA) / 2);
}

void textoCentrado(const string& texto) {           // centrado respecto a la pantalla
    cout << espacios((ANCHO - (int)texto.size()) / 2) << texto << "\n";
}

void pedir(const string& texto) {                   // mensaje centrado sin salto de linea
    cout << espacios((ANCHO - (int)texto.size()) / 2) << texto;
}

void regla(char c) {                                // linea horizontal centrada
    margen();
    cout << string(CAJA, c) << "\n";
}

void titulo(const string& texto) {                  // titulo centrado dentro de la regla
    margen();
    cout << espacios((CAJA - (int)texto.size()) / 2) << texto << "\n";
}

void opcion(const string& numero, const string& texto) {   // fila de menu: "1.  Suma"
    margen();
    cout << espacios(18) << numero << "." << "   " << texto << "\n";
}

void continuacion(const string& texto) {                    // segunda linea de una opcion
    margen();
    cout << espacios(18) << "     " << texto << "\n";
}

// ---------- Entrada de datos ----------
double leerNumero(const string& mensaje) {
    double n;
    pedir(mensaje);
    while (!(cin >> n)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        textoCentrado("Entrada no valida.");
        pedir(mensaje);
    }
    return n;
}

int leerOpcion(int minimo, int maximo) {
    int op;
    while (!(cin >> op) || op < minimo || op > maximo) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        ostringstream aviso;
        aviso << "Opcion no valida. Escriba un numero del " << minimo << " al " << maximo;
        textoCentrado(aviso.str());
        pedir("Opcion: ");
    }
    return op;
}

// ---------- Pantallas ----------
void mostrarBienvenida() {
    cout << "\n";
    regla('=');
    titulo("CALCULADORA");
    regla('-');
    titulo("Bienvenido");
    regla('=');
}

void mostrarMenuOperaciones() {
    cout << "\n";
    regla('=');
    titulo("QUE DESEA CALCULAR");
    regla('-');
    cout << "\n";
    opcion("1", "Suma");
    opcion("2", "Resta");
    opcion("3", "Multiplicacion");
    opcion("4", "Division");
    cout << "\n";
    regla('-');
    pedir("Escriba el numero de la operacion que desee realizar: ");
}

void mostrarResultado(double a, char simbolo, double b, double resultado) {
    ostringstream texto;
    texto << setprecision(10) << a << " " << simbolo << " " << b << " = " << resultado;
    cout << "\n";
    regla('=');
    titulo("RESULTADO");
    regla('-');
    cout << "\n";
    titulo(texto.str());
    cout << "\n";
    regla('=');
}

void mostrarMenuFinal() {
    cout << "\n";
    regla('-');
    titulo("OPCIONES");
    regla('-');
    cout << "\n";
    opcion("1", "Realizar una operacion nueva");
    opcion("2", "Realizar una operacion con");
    continuacion("el numero anterior");
    opcion("3", "Terminar programa");
    cout << "\n";
    regla('-');
    pedir("Seleccione una opcion: ");
}

int main() {
    mostrarBienvenida();

    bool usarAnterior = false;   // true cuando se elige "operacion con el numero anterior"
    double anterior = 0;         // ultimo resultado
    bool continuar = true;

    while (continuar) {
        if (usarAnterior) {
            ostringstream ant;
            ant << setprecision(10) << "Numero anterior: " << anterior;
            cout << "\n";
            textoCentrado(ant.str());
        }
        mostrarMenuOperaciones();
        int operacion = leerOpcion(1, 4);

        double a, b;
        cout << "\n";
        if (usarAnterior) {
            a = anterior;
            b = leerNumero("Escriba el numero: ");
        } else {
            a = leerNumero("Escriba el primer numero: ");
            b = leerNumero("Escriba el segundo numero: ");
        }

        double resultado = 0;
        char simbolo = '+';
        bool valido = true;

        switch (operacion) {
            case 1: resultado = a + b; simbolo = '+'; break;
            case 2: resultado = a - b; simbolo = '-'; break;
            case 3: resultado = a * b; simbolo = '*'; break;
            case 4:
                simbolo = '/';
                if (b == 0) {
                    cout << "\n";
                    textoCentrado("Error: no se puede dividir entre cero.");
                    valido = false;
                } else {
                    resultado = a / b;
                }
                break;
        }

        if (!valido) {
            usarAnterior = false;   // se vuelve a empezar una operacion nueva
            continue;
        }

        mostrarResultado(a, simbolo, b, resultado);
        anterior = resultado;

        mostrarMenuFinal();
        int op = leerOpcion(1, 3);
        if (op == 1) {
            usarAnterior = false;
        } else if (op == 2) {
            usarAnterior = true;
        } else {
            continuar = false;
        }
    }

    cout << "\n";
    regla('=');
    titulo("Programa terminado. Hasta luego.");
    regla('=');
    cout << "\n";
    return 0;
}
