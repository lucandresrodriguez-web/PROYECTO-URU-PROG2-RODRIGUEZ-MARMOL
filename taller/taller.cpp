#include "taller.hpp"
#include "../utilidades/validaciones.hpp"

#include <cctype>
#include <cstring>

namespace {

template <std::size_t N>
void copiarCadenaSegura(char (&destino)[N], const char* origen) {
    std::memset(destino, 0, N);
    if (origen == nullptr || N == 0) {
        return;
    }
    const std::size_t largo = std::strlen(origen);
    const std::size_t aCopiar = (largo < N - 1) ? largo : (N - 1);
    std::memcpy(destino, origen, aCopiar);
    destino[aCopiar] = '\0';
}

template <std::size_t N>
bool cadenaTerminada(const char (&valor)[N]) {
    return std::memchr(valor, '\0', N) != nullptr;
}

bool rifBasicoValido(const char* rif) {
    if (rif == nullptr) {
        return false;
    }
    const std::size_t largo = std::strlen(rif);
    if (largo < 3) {
        return false;
    }
    const char letra = static_cast<char>(
        std::toupper(static_cast<unsigned char>(rif[0])));
    if (letra != 'J' && letra != 'G' && letra != 'V' && letra != 'E' && letra != 'P') {
        return false;
    }
    std::size_t idx = 1;
    if (rif[idx] == '-') {
        ++idx;
    }
    if (rif[idx] == '\0') {
        return false;
    }
    int digitos = 0;
    for (std::size_t i = idx; i < largo; ++i) {
        const unsigned char c = static_cast<unsigned char>(rif[i]);
        if (std::isdigit(c)) {
            ++digitos;
        } else if (rif[i] != '-') {
            return false;
        }
    }
    return digitos >= 3;
}

bool telefonoTallerValido(const char* telefono) {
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
    return digitos >= 3 && digitos <= 15;
}

}

Taller::Taller()
    : nombre{},
      rif{},
      direccion{},
      telefono{},
      fechaCreacion(0),
      fechaUltimaModificacion(0) {
}

Taller::Taller(const char* nombreArg,
               const char* rifArg,
               const char* direccionArg,
               const char* telefonoArg)
    :Taller() {
    setNombre(nombreArg);
    setRif(rifArg);
    setDireccion(direccionArg);
    setTelefono(telefonoArg);
}

const char* Taller::getNombre() const {
    return nombre;
}

const char* Taller::getRif() const {
    return rif;
}

const char* Taller::getDireccion() const {
    return direccion;
}

const char* Taller::getTelefono() const {
    return telefono;
}

std::time_t Taller::getFechaCreacion() const {
    return fechaCreacion;
}

std::time_t Taller::getFechaUltimaModificacion() const {
    return fechaUltimaModificacion;
}

bool Taller::setNombre(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(nombre) ||
        !Validaciones::textoNoVacio(valor)) {
        return false;
    }
    copiarCadenaSegura(nombre, valor);
    return true;
}

bool Taller::setRif(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(rif) ||
        !rifBasicoValido(valor)) {
        return false;
    }
    copiarCadenaSegura(rif, valor);
    for (std::size_t i = 0; rif[i] != '\0'; ++i) {
        rif[i] = static_cast <char>(
            std::toupper(static_cast<unsigned char>(rif[i])));
    }
    return true;
}

bool Taller::setDireccion(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(direccion) ||
        !Validaciones::textoNoVacio(valor)) {
        return false;
    }
    copiarCadenaSegura(direccion, valor);
    return true;
} 

bool Taller::setTelefono(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(telefono) ||
        !telefonoTallerValido(valor)) {
        return false;
    }
    copiarCadenaSegura(telefono, valor);
    return true;
}

void Taller::establecerFechasCreacionModificacion(std::time_t creacion, std::time_t modificacion) {
    fechaCreacion = creacion;
    fechaUltimaModificacion = modificacion;
}

void Taller::actualizarFechaModificacion(std::time_t fecha) {
    if (fecha != static_cast<std::time_t>(-1)) {
        fechaUltimaModificacion = fecha;
        if (fechaCreacion == 0) {
            fechaCreacion = fecha;
        }
    }
}

bool Taller::estaCompleto() const {
    return cadenaTerminada(nombre) &&
           cadenaTerminada(rif) &&
           cadenaTerminada(direccion) &&
           cadenaTerminada(telefono) &&
           Validaciones::textoNoVacio(nombre) &&
           rifBasicoValido(rif) &&
           Validaciones::textoNoVacio(direccion) &&
           telefonoTallerValido(telefono);
}