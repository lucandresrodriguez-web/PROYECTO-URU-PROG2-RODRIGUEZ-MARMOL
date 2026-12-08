#ifndef OPERACIONES_REPUESTO_HPP
#define OPERACIONES_REPUESTO_HPP

#include <vector>

#include "../persistencia/Persistencia.hpp"
#include "repuestos.hpp"

class OperacionesRepuesto {
public:
    OperacionesRepuesto() = delete;
    OperacionesRepuesto(const OperacionesRepuesto&) = delete;
    OperacionesRepuesto& operator=(const OperacionesRepuesto&) = delete;

    static ResultadoPersistencia inicializarArchivo(const char* rutaArchivo);

    static ResultadoPersistencia registrarRepuesto(
        const char* rutaArchivo,
        Repuesto& repuesto,
        int* idAsignado = nullptr);

    static ResultadoPersistencia buscarPorId(
        const char* rutaArchivo,
        int idRepuesto,
        Repuesto& repuestoSalida,
        int* indiceSalida = nullptr);

    static ResultadoPersistencia buscarPorCodigo(
        const char* rutaArchivo,
        const char* codigo,
        Repuesto& repuestoSalida,
        int* indiceSalida = nullptr);

    static ResultadoPersistencia listarRepuestos(
        const char* rutaArchivo,
        std::vector<Repuesto>& repuestoSalida,
        bool soloActivos = true);

    static ResultadoPersistencia actualizarRepuesto(
        const char* rutaArchivo,
        int idRepuesto,
        const Repuesto& datosActualizados);

    static ResultadoPersistencia ajustarStockPorId(
        const char* rutaArchivo,
        int idRepuesto,
        int deltaStock);

    static ResultadoPersistencia eliminarLogicoPorId(
        const char* rutaArchivo,
        int idRepuesto);
};

#endif