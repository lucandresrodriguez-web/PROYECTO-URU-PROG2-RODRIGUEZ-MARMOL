#include "repuestos.hpp"
#include "../utilidades/validaciones.hpp"

#include <cctype>
#include <cstring>
#include <cmath>
#include <limits>

namespace {

    template <size_t N>
    bool cadenaTerminada(const char (&valor)[N]) {
        return std::memchr(valor, '\0', N) != nullptr;
    }
}

Repuesto::Repuesto()
    : id(0),
      codigo{},
      nombre{},
      marca{},
      precio(0.0f),
      stock(0),
      stockMinimo(0),
      fechaRegistro{},
      eliminado(false),
      fechaCreacion(0),
      fechaUltimaModificacion(0) {
}

Repuesto::Repuesto(const char* codigoArg,
                   const char* nombreArg,
                   const char* marcaArg,
                   float precioArg,
                   int stockArg,
                   int stockMinimoArg,
                   const char* fechaRegistroArg)
    : Repuesto() {
    setCodigo(codigoArg);
    setNombre(nombreArg);
    setMarca(marcaArg);
    setPrecio(precioArg);
    setStock(stockArg);
    setStockMinimo(stockMinimoArg);
    setFechaRegistro(fechaRegistroArg);
}

Repuesto::Repuesto(int idArg,
                   const char* codigoArg,
                   const char* nombreArg,
                   const char* marcaArg,
                   float precioArg,
                   int stockArg,
                   int stockMinimoArg,
                   const char* fechaRegistroArg,
                   bool eliminadoArg,
                   time_t fechaCreacionArg,
                   time_t fechaUltimaModificacionArg)
    : Repuesto(codigoArg, nombreArg, marcaArg, precioArg,
               stockArg, stockMinimoArg, fechaRegistroArg) {
    id = idArg;
    eliminado = eliminadoArg;
    fechaCreacion = fechaCreacionArg;
    fechaUltimaModificacion = fechaUltimaModificacionArg;
}

int Repuesto::getId() const {
    return id;
}

int Repuesto::getStock() const {
    return stock;
}

int Repuesto::getStockMinimo() const {
    return stockMinimo;
}

float Repuesto::getPrecio() const {
    return precio;
}

const char* Repuesto::getCodigo() const {
    return codigo;
}

const char* Repuesto::getNombre() const {
    return nombre;
}

const char* Repuesto::getMarca() const {
    return marca;
}

const char* Repuesto::getFechaRegistro() const {
    return fechaRegistro;
}

bool Repuesto::isEliminado() const {
    return eliminado;
}

time_t Repuesto::getFechaCreacion() const {
    return fechaCreacion;
}

time_t Repuesto::getFechaUltimaModificacion() const {
    return fechaUltimaModificacion;
}

bool Repuesto::setCodigo(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(codigo) ||
        !Validaciones::textoNoVacio(valor)) {
        return false;
    }

    char temporal[sizeof(codigo)]{};
    std::memcpy(temporal, valor, std::strlen(valor) + 1);

    for (size_t i = 0; temporal[i] != '\0'; ++i) {
        temporal[i] = static_cast<char>(
            std::toupper(static_cast<unsigned char>(temporal[i])));
    }

    std::strcpy(codigo, temporal);
    return true;
}

bool Repuesto::setNombre(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(nombre) ||
        !Validaciones::textoNoVacio(valor)) {
        return false;
    }

    std::strcpy(nombre, valor);
    return true;
}

bool Repuesto::setMarca(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(marca) ||
        !Validaciones::textoNoVacio(valor)) {
        return false;
    }

    std::strcpy(marca, valor);
    return true;
}

bool Repuesto::setPrecio(float valor) {
    if (!std::isfinite(valor) || valor <= 0.0f) {
        return false;
    }

    precio = valor;
    return true;
}

bool Repuesto::setStock(int valor) {
    if (valor < 0) {
        return false;
    }

    stock = valor;
    return true;
}

bool Repuesto::setStockMinimo(int valor) {
    if (valor < 0) {
        return false;
    }

    stockMinimo = valor;
    return true;
}

bool Repuesto::setFechaRegistro(const char* valor) {
    if (valor == nullptr ||
        std::strlen(valor) >= sizeof(fechaRegistro) ||
        (valor[0] != '\0' && !Validaciones::fechaValida(valor))) {
        return false;
    }

    std::strcpy(fechaRegistro, valor);
    return true;
}

bool Repuesto::agregarStock(int cantidad) {
    if (cantidad <= 0 || stock < 0 ||
        stock > std::numeric_limits<int>::max() - cantidad) {
        return false;
    }

    stock += cantidad;
    return true;
}

bool Repuesto::quitarStock(int cantidad) {
    if (cantidad <= 0 || cantidad > stock) {
        return false;
    }

    stock -= cantidad;
    return true;
}

bool Repuesto::bajoStock() const {
    return stock <= stockMinimo;
}

bool Repuesto::estaCompleto() const {
    return cadenaTerminada(codigo) &&
           cadenaTerminada(nombre) &&
           cadenaTerminada(marca) &&
           cadenaTerminada(fechaRegistro) &&
           Validaciones::textoNoVacio(codigo) &&
           Validaciones::textoNoVacio(nombre) &&
           Validaciones::textoNoVacio(marca) &&
           (fechaRegistro[0] == '\0' || Validaciones::fechaValida(fechaRegistro)) &&
           std::isfinite(precio) && precio > 0.0f &&
           stock >= 0 &&
           stockMinimo >= 0;
}

void Repuesto::marcarEliminado() {
    eliminado = true;
}

void Repuesto::actualizarFechaUltimaModificacion(time_t fecha) {
    fechaUltimaModificacion = fecha;
}

