#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

#include <cstddef>

class Validaciones {
public:
    Validaciones() = delete;
    Validaciones(const Validaciones&) = delete;
    Validaciones& operator=(const Validaciones&) = delete;

     static bool textoNoVacio(const char* texto);
     static bool placaValida(const char* placa);
     static bool telefonoValido(const char* telefono);
     static bool cedulaValida(const char* cedula);
     static bool fechaValida(const char* fecha);

    static bool enteroEnRango(int valor, int minimo, int maximo);
    static bool decimalEnRango(double valor, double minimo, double maximo);
};

#endif