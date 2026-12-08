#ifndef FORMATO_HPP
#define FORMATO_HPP

#include <cstddef>
#include <ctime>
#include <ostream>

class Formatos {
public:
    Formatos() = delete;
    Formatos(const Formatos&) = delete;
    Formatos& operator=(const Formatos&) = delete;

    static bool contieneSinMayusculas(const char* texto, const char* fragmento);
    static bool igualSinMayusculas(const char* a, const char* b);
    static void convertirAMayusculas(char* texto);

    static void formatearFechaHora(std::time_t tiempo, char* destino, std::size_t capacidad);
    static void formatearFechaCorta(std::time_t tiempo, char* destino, std::size_t capacidad);

    static void imprimirColumna(std::ostream& out, const char* texto, int ancho);
    static void imprimirColumnaEntera(std::ostream& out, int valor, int ancho);
    static void imprimirColumnaDecimal(std::ostream& out, double valor, int ancho, int decimales = 2);
    static void imprimirSeparador(std::ostream& out, int anchoTotal, char caracter = '-');
};

#endif 