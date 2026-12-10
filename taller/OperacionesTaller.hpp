#ifndef OPERACIONES_TALLER_HPP
#define OPERACIONES_TALLER_HPP

#include <ctime>

#include "../persistencia/Persistencia.hpp"
#include "Taller.cpp"

class OperacionesTaller {
public:
    OperacionesTaller() = delete;
    OperacionesTaller(const OperacionesTaller&) = delete;
    OperacionesTaller& operator=(const OperacionesTaller&) = delete;

    static ResultadoPersistencia cargarTaller(
        const char* rutaArchivo,
        Taller& tallerSalida);

    static ResultadoPersistencia guardarTaller(
        const char* rutaArchivo,
        const Taller& datosTaller,
        std::time_t ahora = std::time(nullptr));
    
    static ResultadoPersistencia inicializarSiNoExiste (
        const char* rutaArchivo,
        const Taller& tallerInicial,
        std::time_t ahora = std::time(nullptr));
};

#endif