#ifndef OPERACIONES_VEHICULO_HPP
#define OPERACIONES_VEHICULO_HPP

#include <cstddef>
#include <vector>

#include "../persistencia/Persistencia.hpp"
#include "vehiculos.hpp"

class OperacionesVehiculo {
public:
    OperacionesVehiculo() = delete;
    OperacionesVehiculo(const OperacionesVehiculo&) = delete;
    OperacionesVehiculo& operator=(const OperacionesVehiculo&) = delete;

    static ResultadoPersistencia inicializarArchivo(const char* rutaArchivo);

    static ResultadoPersistencia registrarVehiculo(
        const char* rutaArchivo,
        Vehiculo& Vehiculo,
        int* idAsignado = nullptr);

    static ResultadoPersistencia buscarPorId(
        const char* rutaArchivo,
        int idVehiculo,
        Vehiculo& vehiculoSalida,
        int* indiceSalida = nullptr);
    
    static ResultadoPersistencia buscarPorPlaca(
        const char* rutaArchivo,
        const char* placa,
        Vehiculo& vehiculoSalida,
        int* indiceSalida = nullptr);
    
    static ResultadoPersistencia listarVehiculos(
        const char* rutaArchivo,
        std::vector<Vehiculo>& vehiculosSalida,
        bool soloActivos = true);

    static ResultadoPersistencia actualizarVehiculo(
        const char* rutaArchivo,
        int idVehiculo,
        const Vehiculo& datosActualizados);
    
    static ResultadoPersistencia eliminarLogicoPorId(
        const char* rutaArchivo,
        int idVehiculo);
};

#endif
