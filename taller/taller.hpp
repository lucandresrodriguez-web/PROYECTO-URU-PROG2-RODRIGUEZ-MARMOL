#ifndef TALLER_HPP
#define TALLER_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

struct Taller {
    char nombre[100]; 
    char rif[20];
    char direccion[200];
    char telefono[20];
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;

public:
    Taller();
    Taller(const char* nombreArg,
           const char* rifArg,
           const char* direccionArg,
           const char* telefonoArg);

    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    bool setNombre(const char* valor);
    bool setRif(const char* valor);
    bool setDireccion(const char* valor);
    bool setTelefono(const char* valor);

    void establecerFechasCreacionModificacion(std::time_t creacion, std::time_t modificacion);
    void actualizarFechaModificacion(std::time_t fecha);

    bool estaCompleto() const;

    static constexpr std::size_t tamanioBytes() {
        return sizeof(Taller);
    }
};

static_assert(std::is_standard_layout<Taller>::value,
              "Taller debe conservar un layout estandar");
static_assert(std::is_trivially_copyable<Taller>::value,
              "Taller debe ser totally copyable para E/S binaria");

#endif
            