#include "validaciones.hpp"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>

bool Validaciones::textoNoVacio(const char* texto) {
    if (texto == nullptr) {
        return false;
    }
    bool tieneVisible = false;
    for (std::size_t i = 0; texto[i] != '\0'; ++i) {
        const unsigned char c = static_cast<unsigned char>(texto[i]);
        if (std::iscntrl(c)) {
            return false;
        }
        if (!std::isspace(c)) {
            tieneVisible = true;
        }
    }
    return tieneVisible;
}

bool Validaciones::placaValida(const char* placa) {
    if (placa == nullptr) {
        return false;
    }
    const std::size_t largo = std::strlen(placa);
    if (largo < 6 || largo > 7) {
        return false;
    }
    for (std::size_t i = 0; i < largo; ++i) {
        if (!std::isalnum(static_cast<unsigned char>(placa[i]))) {
            return false;
        }
    }
    return true;
}

bool Validaciones::telefonoValido(const char* telefono) {
    if (telefono == nullptr) {
        return false;
    }
    int digitos = 0;
    for (std::size_t i = 0; telefono[i] != '\0'; ++i) {
        const unsigned char caracter = static_cast<unsigned char>(telefono[i]);
        if (std::isdigit(caracter)) {
            ++digitos;
        } else if (telefono[i] != '+' && telefono[i] != '-' &&
                   telefono[i] != '(' && telefono[i] != ')' &&
                   !std::isspace(caracter)) {
            return false;
        }
    }
    return digitos >= 7 && digitos <= 15;
}

bool Validaciones::cedulaValida(const char* cedula) {
    if (cedula == nullptr) {
        return false;
    }
    const char* digitos = cedula;
    const char prefijo = static_cast<char>(
        std::toupper(static_cast<unsigned char>(cedula[0])));
    if ((prefijo == 'V' || prefijo == 'E') && cedula[1] == '-') {
        digitos += 2;
    }
    if (*digitos == '\0') {
        return false;
    }
    for (const char* p = digitos; *p != '\0'; ++p) {
        if (!std::isdigit(static_cast<unsigned char>(*p))) {
            return false;
        }
    }
    return true;
}

bool Validaciones::fechaValida(const char* fecha) {
    if (fecha == nullptr || std::strlen(fecha) != 10 ||
        fecha[4] != '-' || fecha[7] != '-') {
        return false;
    }
    for (int i = 0; i < 10; ++i) {
        if (i != 4 && i != 7 &&
            !std::isdigit(static_cast<unsigned char>(fecha[i]))) {
            return false;
        }
    }
    const int anio = std::atoi(fecha);
    const int mes = std::atoi(fecha + 5);
    const int dia = std::atoi(fecha + 8);
    if (mes < 1 || mes > 12) {
        return false;
    }
    const int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDia = diasMes[mes - 1];
    const bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
    if (mes == 2 && bisiesto) {
        maxDia = 29;
    }
    return dia >= 1 && dia <= maxDia;
}

bool Validaciones::enteroEnRango(int valor, int minimo, int maximo) {
    if (minimo > maximo) {
        return false;
    }
    return valor >= minimo && valor <= maximo;
}

bool Validaciones::decimalEnRango(double valor, double minimo, double maximo) {
    if (!std::isfinite(valor) || !std::isfinite(minimo) ||
        !std::isfinite(maximo) || minimo > maximo) {
        return false;
    }
    return valor >= minimo && valor <= maximo;
}