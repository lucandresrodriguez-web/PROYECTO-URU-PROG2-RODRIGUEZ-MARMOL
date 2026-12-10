#ifndef ORDENES_MODELOS_HPP
#define ORDENES_MODELOS_HPP

#include <cstddef>
#include <cstring>
#include <ctime>
#include <type_traits>

struct DetalleArchivo {
    int idDetalle;
    int idOrden;
    int idRepuesto;
    char codigoRepuesto[20];
    char nombreRepuesto[100];
    int cantidad;
    float precioUnitario;
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};

struct OrdenServicio {
    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12];
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};

static_assert(std::is_standard_layout<DetalleArchivo>::value,
              "DetalleArchivo debe tener layout estandar");
static_assert(std::is_trivially_copyable<DetalleArchivo>::value,
              "DetalleArchivo deber ser trivially copyable");

static_assert(std::is_standard_layout<OrdenServicio>::value,
              "OrdenServicio debe tener layout estandar");
static_assert(std::is_trivially_copyable<OrdenServicio>::value,
              "OrdenServicio debe ser trivially copyable");

inline bool ordenCadenasTerminadas(const OrdenServicio& orden) {
    return std::memchr(orden.fechaApertura, '\0', sizeof(orden.fechaApertura)) != nullptr &&
           std::memchr(orden.fechaCierre, '\0', sizeof(orden.fechaCierre)) != nullptr &&
           std::memchr(orden.estado, '\0', sizeof(orden.estado)) != nullptr &&
           std::memchr(orden.descripcionFalla, '\0', sizeof(orden.descripcionFalla)) != nullptr;   
}

inline bool detalleCadenasTerminadas(const DetalleArchivo& detalle) {
    return std::memchr(detalle.codigoRepuesto, '\0', sizeof(detalle.codigoRepuesto)) != nullptr &&
           std::memchr(detalle.nombreRepuesto, '\0', sizeof(detalle.nombreRepuesto)) != nullptr;
}

#endif