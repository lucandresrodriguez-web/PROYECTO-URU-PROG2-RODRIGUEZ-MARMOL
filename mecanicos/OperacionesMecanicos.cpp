#include "OperacionesMecanicos.hpp"
#include "../utilidades/validaciones.hpp"

#include <cctype>
#include <cstddef>
#include <cstring>

namespace{

bool mismaCedulaNormalizada(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    std::size_t i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        const unsigned char ca = static_cast<unsigned char>(a[i]);
        const unsigned char cb = static_cast<unsigned char>(b[i]);
        if (std::toupper(ca) != std::toupper(cb)) {
            return false;
        }
        ++i;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void asignarIdInternoMecanico(Mecanico& m, int id) {
    std::memcpy(&m, &id, sizeof(id));
}

}

ResultadoPersistencia OperacionesMecanico::inicializarArchivo(const char* rutaArchivo) {
    return GestorArchivos::asegurarArchivoConHeader(rutaArchivo);
}

ResultadoPersistencia OperacionesMecanico::registrarMecanico(
    const char* rutaArchivo,
    Mecanico& mecanico,
    int* idAsignado,
    std::time_t ahora) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }
    if (!mecanico.estaCompleto()) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    ResultadoPersistencia initRes = inicializarArchivo(rutaArchivo);
    if (initRes != ResultadoPersistencia::Correcto) {
        return initRes;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Mecanico>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    Mecanico existente{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Mecanico>(rutaArchivo, i, existente);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (!existente.isEliminado() &&
            mismaCedulaNormalizada(existente.getCedula(), mecanico.getCedula())) {
            return ResultadoPersistencia::ParametrosInvalidos;
        }
    }

    const int idNuevo = header.proximoID;
    asignarIdInternoMecanico(mecanico, idNuevo);
    if (ahora != static_cast<std::time_t>(-1)) {
        mecanico.actualizarFechaModificacion(ahora);
    }

    const bool activoInicial = !mecanico.isEliminado();
    ResultadoPersistencia anexRes =
        GestorArchivos::anexarRegistro<Mecanico>(rutaArchivo, mecanico, activoInicial);
    if (anexRes != ResultadoPersistencia::Correcto) {
        return anexRes;
    }

    if (idAsignado != nullptr) {
        *idAsignado = idNuevo;
    }
    return ResultadoPersistencia::Correcto;
}

ResultadoPersistencia OperacionesMecanico::buscarPorId(
    const char* rutaArchivo,
    int idMecanico,
    Mecanico& mecanicoSalida,
    int* indiceSalida) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0' || idMecanico <= 0) {
        return ResultadoPersistencia::IdInvalido;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Mecanico>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    const int indice = idMecanico - 1;
    if (indice < 0 || indice >= header.cantidadRegistros) {
        return ResultadoPersistencia::IdInvalido;
    }

    Mecanico candidato{};
    ResultadoPersistencia readRes =
        GestorArchivos::leerRegistroPorIndice<Mecanico>(rutaArchivo, indice, candidato);
    if (readRes != ResultadoPersistencia::Correcto) {
        return readRes;
    }
    if (candidato.isEliminado() || candidato.getId() != idMecanico) {
        return ResultadoPersistencia::RegistroNoEncontrado;
    }

    mecanicoSalida = candidato;
    if (indiceSalida != nullptr) {
        *indiceSalida = indice;
    }
    return ResultadoPersistencia::Correcto;
}

ResultadoPersistencia OperacionesMecanico::buscarPorCedula(
    const char* rutaArchivo,
    const char* cedula,
    Mecanico& mecanicoSalida,
    int* indiceSalida) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }
    if (!Validaciones::cedulaValida(cedula)) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Mecanico>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    Mecanico candidato{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Mecanico>(rutaArchivo, i, candidato);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (!candidato.isEliminado() &&
            mismaCedulaNormalizada(candidato.getCedula(), cedula)) {
            mecanicoSalida = candidato;
            if (indiceSalida != nullptr) {
                *indiceSalida = i;
            }
            return ResultadoPersistencia::Correcto;
        }
    }

    return ResultadoPersistencia::RegistroNoEncontrado;
}

ResultadoPersistencia OperacionesMecanico::listarMecanicos(
    const char* rutaArchivo,
    std::vector<Mecanico>& mecanicosSalida,
    bool soloActivos) {
    mecanicosSalida.clear();
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Mecanico>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    mecanicosSalida.reserve(static_cast<std::size_t>(
        soloActivos ? header.registrosActivos : header.cantidadRegistros));

    Mecanico actual{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Mecanico>(rutaArchivo, i, actual);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (!soloActivos || !actual.isEliminado()) {
            mecanicosSalida.push_back(actual);
        }
    }

    return ResultadoPersistencia::Correcto;
}

ResultadoPersistencia OperacionesMecanico::actualizarMecanico(
    const char* rutaArchivo,
    int idMecanico,
    const Mecanico& datosActualizados,
    std::time_t ahora) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0' || idMecanico <= 0) {
        return ResultadoPersistencia::IdInvalido;
    }
    if (!datosActualizados.estaCompleto()) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    Mecanico actual{};
    int indice = -1;
    ResultadoPersistencia findRes =
        buscarPorId(rutaArchivo, idMecanico, actual, &indice);
    if (findRes != ResultadoPersistencia::Correcto) {
        return findRes;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Mecanico>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    Mecanico otro{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        if (i == indice) {
            continue;
        }
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Mecanico>(rutaArchivo, i, otro);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (!otro.isEliminado() &&
            mismaCedulaNormalizada(otro.getCedula(), datosActualizados.getCedula())) {
            return ResultadoPersistencia::ParametrosInvalidos;
        }
    }

    const bool estabaActivo = !actual.isEliminado();
    Mecanico aGuardar = datosActualizados;
    asignarIdInternoMecanico(aGuardar, idMecanico);
    if (ahora != static_cast<std::time_t>(-1)) {
        aGuardar.actualizarFechaModificacion(ahora);
    }
    const bool quedaActivo = !aGuardar.isEliminado();

    int deltaActivos = 0;
    if (estabaActivo && !quedaActivo) {
        deltaActivos = -1;
    } else if (!estabaActivo && quedaActivo) {
        deltaActivos = 1;
    }

    return GestorArchivos::sobrescribirRegistroPorIndice<Mecanico>(
        rutaArchivo, indice, aGuardar, deltaActivos);
}

ResultadoPersistencia OperacionesMecanico::eliminarLogicoPorId(
    const char* rutaArchivo,
    int idMecanico,
    std::time_t ahora) {
    Mecanico actual{};
    int indice = -1;
    ResultadoPersistencia findRes =
        buscarPorId(rutaArchivo, idMecanico, actual, &indice);
    if (findRes != ResultadoPersistencia::Correcto) {
        return findRes;
    }

    actual.marcarEliminado();
    if (ahora != static_cast<std::time_t>(-1)) {
        actual.actualizarFechaModificacion(ahora);
    }

    return GestorArchivos::sobrescribirRegistroPorIndice<Mecanico>(
        rutaArchivo, indice, actual, -1);
}