#include "vehiculos.hpp"

#include "../utilidades/formato.hpp"
#include "../utilidades/validaciones.hpp"

#include <cctype>
#include <cstring>

namespace {

    void copiarCadenaSegura(char* destino, size_t capacidad, const char* origen) {
        if (destino == nullptr || capacidad == 0) return;
        std::memset(destino, 0, capacidad);
        if (origen == nullptr) return;
        const size_t largo = std::strlen(origen);
        const size_t copiar = (largo < capacidad) ? largo : (capacidad - 1);
        std::memcpy(destino, origen, copiar);
        destino[copiar] = '\0';
    }

    void normalizarInicialCedula(char* cedula) {
        if (cedula == nullptr) return;
        if (cedula[0] == 'v' || cedula[0] == 'e') {
            cedula[0] = static_cast<char>(
                std::toupper(static_cast<unsigned char>(cedula[0])));
        }
    }
}

Vehiculo::Vehiculo() {
    std::memset(this, 0, sizeof(Vehiculo));
    eliminado = false;
}

Vehiculo::Vehiculo(const char* placaArg,
                   const char* marcaArg,
                   const char* modeloArg,
                   int anioArg,
                   int kilometrajeArg,
                   const char* nombrePropietarioArg,
                   const char* cedulaPropietarioArg,
                   const char* telefonoPropietarioArg,
                   const char* fechaRegistroArg) {
    std::memset(this, 0, sizeof(Vehiculo));
    eliminado = false;

    if (placaArg != nullptr && Validaciones::placaValida(placaArg) &&
        std::strlen(placaArg) < sizeof(placa)) {
        copiarCadenaSegura(placa, sizeof(placa), placaArg);
        Formatos::convertirAMayusculas(placa);
    }

    setMarca(marcaArg);
    setModelo(modeloArg);
    setAnio(anioArg);
    setKilometraje(kilometrajeArg);
    setNombrePropietario(nombrePropietarioArg);
    setCedulaPropietario(cedulaPropietarioArg);
    setTelefonoPropietario(telefonoPropietarioArg);
    if (fechaRegistroArg != nullptr && fechaRegistroArg[0] != '\0') {
        setFechaRegistro(fechaRegistroArg);
    }
}

int Vehiculo::getId() const { return id; }
const char* Vehiculo::getPlaca() const { return placa; }
const char* Vehiculo::getMarca() const { return marca; }
const char* Vehiculo::getModelo() const { return modelo; }
int Vehiculo::getAnio() const { return anio; }
int Vehiculo::getKilometraje() const { return kilometraje; }
const char* Vehiculo::getNombrePropietario() const { return nombrePropietario; }
const char* Vehiculo::getCedulaPropietario() const { return cedulaPropietario; }
const char* Vehiculo::getTelefonoPropietario() const { return telefonoPropietario; }
const char* Vehiculo::getFechaRegistro() const { return fechaRegistro; }
bool Vehiculo::isEliminado() const { return eliminado; }
time_t Vehiculo::getFechaCreacion() const { return fechaCreacion; }
time_t Vehiculo::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Vehiculo::setMarca(const char* nuevaMarca) {
    if (nuevaMarca == nullptr || std::strlen(nuevaMarca) >= sizeof(marca) ||
        !Validaciones::textoNoVacio(nuevaMarca)) {
        return false;
    }
    copiarCadenaSegura(marca, sizeof(marca), nuevaMarca);
    return true;
}

bool Vehiculo::setModelo(const char* nuevoModelo) {
    if (nuevoModelo == nullptr || std::strlen(nuevoModelo) >= sizeof(modelo) ||
        !Validaciones::textoNoVacio(nuevoModelo)) {
        return false;
    }
    copiarCadenaSegura(modelo, sizeof(modelo), nuevoModelo);
    return true;
}

bool Vehiculo::setAnio(int nuevoAnio) {
    if (nuevoAnio < 1950 || nuevoAnio > 2027) {
        return false;
    }
    anio = nuevoAnio;
    return true;
}

bool Vehiculo::setKilometraje(int nuevoKilometraje) {
    if (nuevoKilometraje < 0) {
        return false;
    }
    kilometraje = nuevoKilometraje;
    return true;
}

bool Vehiculo::setNombrePropietario(const char* nuevoNombre) {
    if (nuevoNombre == nullptr ||
        std::strlen(nuevoNombre) >= sizeof(nombrePropietario) ||
        !Validaciones::textoNoVacio(nuevoNombre)) {
        return false;
    }
    copiarCadenaSegura(nombrePropietario, sizeof(nombrePropietario), nuevoNombre);
    return true;
}

bool Vehiculo::setCedulaPropietario(const char* nuevaCedula) {
    if (nuevaCedula == nullptr ||
        std::strlen(nuevaCedula) >= sizeof(cedulaPropietario) ||
        !Validaciones::cedulaValida(nuevaCedula)) {
        return false;
    }
    copiarCadenaSegura(cedulaPropietario, sizeof(cedulaPropietario), nuevaCedula);
    normalizarInicialCedula(cedulaPropietario);
    return true;
}

bool Vehiculo::setTelefonoPropietario(const char* nuevoTelefono) {
    if (nuevoTelefono == nullptr ||
        std::strlen(nuevoTelefono) >= sizeof(telefonoPropietario) ||
        !Validaciones::telefonoValido(nuevoTelefono)) {
        return false;
    }
    copiarCadenaSegura(telefonoPropietario, sizeof(telefonoPropietario), nuevoTelefono);
    return true;
}

bool Vehiculo::setFechaRegistro(const char* fecha) {
    if (fecha == nullptr || std::strlen(fecha) >= sizeof(fechaRegistro) ||
        !Validaciones::fechaValida(fecha)) {
        return false;
    }
    copiarCadenaSegura(fechaRegistro, sizeof(fechaRegistro), fecha);
    return true;
}

bool Vehiculo::estaCompleto() const {
    return Validaciones::placaValida(placa) &&
           Validaciones::textoNoVacio(marca) &&
           Validaciones::textoNoVacio(modelo) &&
           (anio >= 1950 && anio <= 2027) &&
           (kilometraje >= 0) &&
           Validaciones::textoNoVacio(nombrePropietario) &&
           Validaciones::cedulaValida(cedulaPropietario) &&
           Validaciones::telefonoValido(telefonoPropietario);
}

void Vehiculo::setId(int nuevoId) { id = nuevoId; }
void Vehiculo::setEliminado(bool estado) { eliminado = estado; }
void Vehiculo::setFechaCreacion(time_t fecha) { fechaCreacion = fecha; }
void Vehiculo::setFechaUltimaModificacion(time_t fecha) {
    fechaUltimaModificacion = fecha;
}