#ifndef VEHICULO_HPP
#define VEHICULO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Vehiculo {
private:
    int id;
    char placa[10];
    char marca [50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    char fechaRegistro[11];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public: 
    Vehiculo();
    Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje, const char* nombrePropietario, const char*cedulaPropietario, const char* telefonoPropietario, const char* fechaRegistro = "");

    int getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int getAnio() const;
    int getKilometraje() const;
    const char* getNombrePropietario() const;
    const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    const char* getFechaRegistro() const;
    bool isEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    bool estaCompleto() const;
    static constexpr size_t tamanoBytes() { return sizeof(Vehiculo); }

    void setId(int nuevoId);
    bool setMarca(const char* nuevaMarca);
    bool setModelo(const char* nuevoModelo);
    bool setAnio(int nuevoAnio);
    bool setKilometraje(int nuevoKilometraje);
    bool setNombrePropietario(const char* nuevoNombre);
    bool setCedulaPropietario(const char* nuevaCedula);
    bool setTelefonoPropietario(const char* nuevoTelefono);
    bool setFechaRegistro(const char* fecha);
    void setEliminado(bool estado);
    void setFechaCreacion(time_t fecha);
    void setFechaUltimaModificacion(time_t fecha);
};

static_assert(sizeof(Vehiculo) == 296,
              "Tamanio de vehiculo del proyecto 2");
static_assert(std::is_standard_layout<Vehiculo>::value,
              "Vehiculo debe conservar un layout estandar");
static_assert(std::is_trivially_copyable<Vehiculo>::value,
            "Vehiculo debe poder escribirse byte a byte");

#endif