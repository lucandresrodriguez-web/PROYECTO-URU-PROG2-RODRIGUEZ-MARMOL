#include "formato.hpp"

#include <cctype>
#include <cstdio>
#include <cstring>
#include <iomanip>

bool Formatos::igualSinMayusculas(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    while (*a != '\0' && *b != '\0') {
        const unsigned char ca = static_cast<unsigned char>(*a);
        const unsigned char cb = static_cast<unsigned char>(*b);
        if (std::toupper(ca) != std::toupper(cb)) {
            return false;
        }
        ++a;
        ++b;
    }
    return *a == '\0' && *b == '\0';
}

bool Formatos::contieneSinMayusculas(const char* texto, const char* fragmento) {
    if (texto == nullptr || fragmento == nullptr) {
        return false;
    }
    const std::size_t largoTexto = std::strlen(texto);
    const std::size_t largoFragmento = std::strlen(fragmento);
    if (largoFragmento == 0) {
        return true;
    }
    if (largoFragmento > largoTexto) {
        return false;
    }
    for (std::size_t inicio = 0; inicio + largoFragmento <= largoTexto; ++inicio) {
        std::size_t j = 0;
        while (j < largoFragmento &&
               std::toupper(static_cast<unsigned char>(texto[inicio + j])) ==
                   std::toupper(static_cast<unsigned char>(fragmento[j]))) {
            ++j;
        }
        if (j == largoFragmento) {
            return true;
        }
    }
    return false;
}

void Formatos::convertirAMayusculas(char* texto) {
    if (texto == nullptr) {
        return;
    }
    for (std::size_t i = 0; texto[i] != '\0'; ++i) {
        texto[i] = static_cast<char>(
            std::toupper(static_cast<unsigned char>(texto[i])));
    }
}

void Formatos::formatearFechaHora(std::time_t tiempo, char* destino, std::size_t capacidad) {
    if (destino == nullptr || capacidad == 0) {
        return;
    }
    destino[0] = '\0';
    if (tiempo == static_cast<std::time_t>(-1)) {
        return;
    }
    std::tm fechaLocal{};
#if defined(_WIN32)
    if (localtime_s(&fechaLocal, &tiempo) != 0) {
        return;
    }
#else
    if (std::localtime_r(&tiempo, &fechaLocal) == nullptr) {
        return;
    }
#endif
    if (std::strftime(destino, capacidad, "%Y-%m-%d %H:%M:%S", &fechaLocal) == 0) {
        destino[0] = '\0';
    }
}

void Formatos::formatearFechaCorta(std::time_t tiempo, char* destino, std::size_t capacidad) {
    if (destino == nullptr || capacidad == 0) {
        return;
    }
    destino[0] = '\0';
    if (tiempo == static_cast<std::time_t>(-1)) {
        return;
    }
    std::tm fechaLocal{};
#if defined(_WIN32)
    if (localtime_s(&fechaLocal, &tiempo) != 0) {
        return;
    }
#else
    if (std::localtime_r(&tiempo, &fechaLocal) == nullptr) {
        return;
    }
#endif
    if (std::strftime(destino, capacidad, "%Y-%m-%d", &fechaLocal) == 0) {
        destino[0] = '\0';
    }
}

void Formatos::imprimirColumna(std::ostream& out, const char* texto, int ancho) {
    if (ancho <= 0) {
        return;
    }
    const char* seguro = (texto != nullptr) ? texto : "";
    out << std::left << std::setw(ancho) << seguro;
}

void Formatos::imprimirColumnaEntero(std::ostream& out, int valor, int ancho) {
    if (ancho <= 0) {
        return;
    }
    out << std::left << std::setw(ancho) << valor;
}

void Formatos::imprimirColumnaDecimal(
    std::ostream& out, double valor, int ancho, int decimales) {
    if (ancho <= 0) {
        return;
    }
    const int dec = (decimales >= 0) ? decimales : 2;
    out << std::left << std::setw(ancho) << std::fixed << std::setprecision(dec)
        << valor;
}

void Formatos::imprimirSeparador(std::ostream& out, int anchoTotal, char caracter) {
    if (anchoTotal <= 0) {
        return;
    }
    const char relleno =
        (std::iscntrl(static_cast<unsigned char>(caracter)) == 0) ? caracter : '-';
    for (int i = 0; i < anchoTotal; ++i) {
        out << relleno;
    }
    out << '\n';
}