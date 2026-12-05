#include "mecanicos.hpp"
#include "../utilidades/validaciones.hpp"

#include <cctype>
#include <cstring>

namespace {

template <size_t N>
bool cadenaTerminada(const char (&valor)[N]) {
    return std::memchr(valor, '\0', N) != nullptr;
}

bool normalizarEspecialidad(const char* valor, char* destino, size_t capacidad) {
    if (valor == nullptr) {
        return false;
    }

    const size_t largo = std::strlen(valor);
    if (largo == 0 || largo >= capacidad) {
        return false;
    }

    for (size_t i = 0; i <= largo; ++i) {
        destino[i] = static_cast<char>(
            std::toupper(static_cast<unsigned char>(valor[i])));
    }

    const char* opciones[] = {
        "MOTOR", "FRENOS", "ELECTRICIDAD", "SUSPENSION", "GENERAL"
    };
    for (size_t i = 0; i < sizeof(opciones) / sizeof(opciones[0]); ++i) {
        if (std::strcmp(destino, opciones[i]) == 0) {
            return true;
        }
    }
    return false;
}

}

Mecanico::Mecanico()
    : id(0),
      nombre{},
      cedula{},
      especialidad{},
      fechaIngreso{},
      eliminado(false),
      fechadeCreacion(0),
      fechadeModificacion(0) {
}

Mecanico::Mecanico(const char* nombreArg,
                   const char* cedulaArg,
                   const char* especialidadArg,
                   const char* fechaIngresoArg)
    : Mecanico() {
    setNombre(nombreArg);
    setCedula(cedulaArg);
    setEspecialidad(especialidadArg);
    setFechaIngreso(fechaIngresoArg);
}

Mecanico::Mecanico(int idArg,
                   const char* nombreArg,
                   const char* cedulaArg,
                   const char* especialidadArg,
                   const char* fechaIngresoArg,
                   bool eliminadoArg,
                   time_t fechaCreacionArg,
                   time_t fechaModificacionArg)
    : Mecanico(nombreArg, cedulaArg, especialidadArg, fechaIngresoArg) {
    id = idArg;
    eliminado = eliminadoArg;
    fechadeCreacion = fechaCreacionArg;
    fechadeModificacion = fechaModificacionArg;
}

int Mecanico::getId() const {
    return id;
}

const char* Mecanico::getNombre() const {
    return nombre;
}

const char* Mecanico::getCedula() const {
    return cedula;
}

const char* Mecanico::getEspecialidad() const {
    return especialidad;
}

const char* Mecanico::getFechaIngreso() const {
    return fechaIngreso;
}

bool Mecanico::isEliminado() const {
    return eliminado;
}

time_t Mecanico::getFechadeCreacion() const {
    return fechadeCreacion;
}

time_t Mecanico::getFechadeModificacion() const {
    return fechadeModificacion;
}

bool Mecanico::setFechaIngreso(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(fechaIngreso) ||
        !Validaciones::fechaValida(valor)) {
        return false;
    }
    std::strcpy(fechaIngreso, valor);
    return true;
}

bool Mecanico::setNombre(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(nombre) ||
        !Validaciones::textoNoVacio(valor)) {
        return false;
    }
    std::strcpy(nombre, valor);
    return true;
}

bool Mecanico::setCedula(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(cedula) ||
        !Validaciones::cedulaValida(valor)) {
        return false;
    }

    char temporal[sizeof(cedula)];
    std::strcpy(temporal, valor);
    for (size_t i = 0; temporal[i] != '\0'; ++i) {
        temporal[i] = static_cast<char>(
            std::toupper(static_cast<unsigned char>(temporal[i])));
    }

    std::strcpy(cedula, temporal);
    return true;
}

bool Mecanico::setEspecialidad(const char* valor) {
    char temporal[sizeof(especialidad)];
    if (!normalizarEspecialidad(valor, temporal, sizeof(temporal))) {
        return false;
    }
    std::strcpy(especialidad, temporal);
    return true;
}

bool Mecanico::estaCompleto() const {
    if (!cadenaTerminada(nombre) ||
        !cadenaTerminada(cedula) ||
        !cadenaTerminada(especialidad) ||
        !cadenaTerminada(fechaIngreso)) {
        return false;
    }

    char especialidadNormalizada[sizeof(especialidad)];
    return Validaciones::textoNoVacio(nombre) &&
           Validaciones::cedulaValida(cedula) &&
           normalizarEspecialidad(especialidad, especialidadNormalizada,
                                  sizeof(especialidadNormalizada)) &&
           Validaciones::fechaValida(fechaIngreso);
}

void Mecanico::marcarEliminado() {
    eliminado = true;
}

void Mecanico::actualizarFechaModificacion(time_t fecha) {
    fechadeModificacion = fecha;
}
