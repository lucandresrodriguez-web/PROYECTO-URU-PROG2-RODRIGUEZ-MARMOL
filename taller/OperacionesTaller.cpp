#include "OperacionesTaller.hpp"

ResultadoPersistencia OperacionesTaller::cargarTaller(
    const char* rutaArchivo,
    Taller& tallerSalida) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }
    return GestorArchivos::leerRegistroUnico<Taller>(rutaArchivo, tallerSalida); 
}

ResultadoPersistencia OperacionesTaller::guardarTaller(
    const char* rutaArchivo,
    const Taller& datosTaller,
    std::time_t ahora) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }
    if (!datosTaller.estaCompleto()) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    Taller aGuardar = datosTaller;
    Taller existente{};
    if (GestorArchivos::leerRegistroUnico<Taller>(rutaArchivo, existente) ==
        ResultadoPersistencia::Correcto) {
        const std::time_t creacion = 
            (existente.getFechaCreacion() != 0)
                ? existente.getFechaCreacion()
                : datosTaller.getFechaCreacion();
        const std::time_t mod =
            (ahora != static_cast<std::time_t>(-1))
                ? ahora
                : datosTaller.getFechaUltimaModificacion();
        aGuardar.establecerFechasCreacionModificacion(creacion, mod);
    } else if (ahora != static_cast<std::time_t>(-1)) {
        const std::time_t creacion =
            (datosTaller.getFechaCreacion() != 0) ? datosTaller.getFechaCreacion() : ahora;
        aGuardar.establecerFechasCreacionModificacion(creacion, ahora);
    }

    return GestorArchivos::escribirRegistroUnico<Taller>(rutaArchivo, aGuardar);
}

ResultadoPersistencia OperacionesTaller::inicializarSiNoExiste(
    const char* rutaArchivo,
    const Taller& tallerInicial,
    std::time_t ahora) {
    if (!tallerInicial.estaCompleto()) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    Taller existente{};
    ResultadoPersistencia lectRes =
        GestorArchivos::leerRegistroUnico<Taller>(rutaArchivo, existente);
    if (lectRes == ResultadoPersistencia::Correcto) {
        return ResultadoPersistencia::Correcto;
    }
    if (lectRes != ResultadoPersistencia::ArchivoNoDisponible) {
        return lectRes;
    }

    return guardarTaller(rutaArchivo, tallerInicial, ahora);
}