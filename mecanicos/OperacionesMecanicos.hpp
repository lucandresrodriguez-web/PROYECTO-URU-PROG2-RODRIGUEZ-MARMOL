#ifndef OPERACIONES_MECANICO_HPP
#define OPERACIONES_MECANICO_HPP

#include <ctime>
#include <vector>

#include "../persistencia/Persistencia.hpp"
#include "mecanicos.hpp"

class OperacionesMecanico {
public:
    OperacionesMecanico() = delete;
    OperacionesMecanico(const OperacionesMecanico&) = delete;
    OperacionesMecanico& operator=(const OperacionesMecanico&) = delete;

    static ResultadoPersistencia inicializarArchivo(const char* rutaArchivo);

    static ResultadoPersistencia registrarMecanico(
        const char* rutaArchivo,
        Mecanico& mecanico,
        int* idAsignado = nullptr,
        std::time_t ahora = std::time(nullptr));

    static ResultadoPersistencia buscarPorId(
        const char* rutaArchivo,
        int idMecanico,
        Mecanico& mecanicoSalida,
        int* indiceSalida = nullptr);

    static ResultadoPersistencia buscarPorCedula(
        const char* rutaArchivo,
        const char* cedula,
        Mecanico& mecanicoSalida,
        int* indiceSalida = nullptr);

    static ResultadoPersistencia listarMecanicos(
        const char* rutaArchivo,
        std::vector<Mecanico>& mecanicoSalida,
        bool soloActivos = true);

    static ResultadoPersistencia actualizarMecanico(
        const char* rutaArchivo,
        int idMecanico,
        const Mecanico& datosActualizados,
        std::time_t ahora = std::time(nullptr));

    static ResultadoPersistencia eliminarLogicoPorId(
        const char* rutaArchivo,
        int idMecanico,
        std::time_t ahora = std::time(nullptr));
};

#endif