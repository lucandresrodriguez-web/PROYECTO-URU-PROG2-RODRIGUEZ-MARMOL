#include "OperacionesRepuestos.hpp"
#include "../utilidades/validaciones.hpp"

#include <cctype>
#include <cstddef>
#include <cstring>

namespace {

bool mismoTextoCaseInsensitive(const char* a, const char* b) {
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

void asignarIdInternoRepuesto(Repuesto& r, int id) {
    std::memcpy(&r, &id, sizeof(id));
}

} // namespace

ResultadoPersistencia OperacionesRepuesto::inicializarArchivo(const char* rutaArchivo) {
    return GestorArchivos::asegurarArchivoConHeader(rutaArchivo);
}

ResultadoPersistencia OperacionesRepuesto::registrarRepuesto(
    const char* rutaArchivo,
    Repuesto& repuesto,
    int* idAsignado,
    std::time_t ahora) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }
    if (!Validaciones::textoNoVacio(repuesto.getCodigo()) ||
        !Validaciones::textoNoVacio(repuesto.getNombre()) ||
        !Validaciones::textoNoVacio(repuesto.getMarca()) ||
        repuesto.getPrecio() <= 0.0f ||
        repuesto.getStock() < 0 ||
        repuesto.getStockMinimo() < 0) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    ResultadoPersistencia initRes = inicializarArchivo(rutaArchivo);
    if (initRes != ResultadoPersistencia::Correcto) {
        return initRes;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Repuesto>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    Repuesto existente{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Repuesto>(rutaArchivo, i, existente);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (!existente.isEliminado() &&
            mismoTextoCaseInsensitive(existente.getCodigo(), repuesto.getCodigo())) {
            return ResultadoPersistencia::ParametrosInvalidos;
        }
    }

    const int idNuevo = header.proximoID;
    asignarIdInternoRepuesto(repuesto, idNuevo);
    if (ahora != static_cast<std::time_t>(-1)) {
        repuesto.actualizarFechaUltimaModificacion(ahora);
    }

    const bool activoInicial = !repuesto.isEliminado();
    ResultadoPersistencia anexRes =
        GestorArchivos::anexarRegistro<Repuesto>(rutaArchivo, repuesto, activoInicial);
    if (anexRes != ResultadoPersistencia::Correcto) {
        return anexRes;
    }

    if (idAsignado != nullptr) {
        *idAsignado = idNuevo;
    }
    return ResultadoPersistencia::Correcto;
}

ResultadoPersistencia OperacionesRepuesto::buscarPorId(
    const char* rutaArchivo,
    int idRepuesto,
    Repuesto& repuestoSalida,
    int* indiceSalida) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0' || idRepuesto <= 0) {
        return ResultadoPersistencia::IdInvalido;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Repuesto>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    const int indice = idRepuesto - 1;
    if (indice < 0 || indice >= header.cantidadRegistros) {
        return ResultadoPersistencia::IdInvalido;
    }

    Repuesto candidato{};
    ResultadoPersistencia readRes =
        GestorArchivos::leerRegistroPorIndice<Repuesto>(rutaArchivo, indice, candidato);
    if (readRes != ResultadoPersistencia::Correcto) {
        return readRes;
    }
    if (candidato.isEliminado() || candidato.getId() != idRepuesto) {
        return ResultadoPersistencia::RegistroNoEncontrado;
    }

    repuestoSalida = candidato;
    if (indiceSalida != nullptr) {
        *indiceSalida = indice;
    }
    return ResultadoPersistencia::Correcto;
}

ResultadoPersistencia OperacionesRepuesto::buscarPorCodigo(
    const char* rutaArchivo,
    const char* codigo,
    Repuesto& repuestoSalida,
    int* indiceSalida) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }
    if (!Validaciones::textoNoVacio(codigo)) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Repuesto>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    Repuesto candidato{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Repuesto>(rutaArchivo, i, candidato);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (!candidato.isEliminado() &&
            mismoTextoCaseInsensitive(candidato.getCodigo(), codigo)) {
            repuestoSalida = candidato;
            if (indiceSalida != nullptr) {
                *indiceSalida = i;
            }
            return ResultadoPersistencia::Correcto;
        }
    }

    return ResultadoPersistencia::RegistroNoEncontrado;
}

ResultadoPersistencia OperacionesRepuesto::listarRepuestos(
    const char* rutaArchivo,
    std::vector<Repuesto>& repuestosSalida,
    bool soloActivos) {
    repuestosSalida.clear();
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Repuesto>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    repuestosSalida.reserve(static_cast<std::size_t>(
        soloActivos ? header.registrosActivos : header.cantidadRegistros));

    Repuesto actual{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Repuesto>(rutaArchivo, i, actual);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (!soloActivos || !actual.isEliminado()) {
            repuestosSalida.push_back(actual);
        }
    }

    return ResultadoPersistencia::Correcto;
}

ResultadoPersistencia OperacionesRepuesto::actualizarRepuesto(
    const char* rutaArchivo,
    int idRepuesto,
    const Repuesto& datosActualizados,
    std::time_t ahora) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0' || idRepuesto <= 0) {
        return ResultadoPersistencia::IdInvalido;
    }
    if (!Validaciones::textoNoVacio(datosActualizados.getCodigo()) ||
        !Validaciones::textoNoVacio(datosActualizados.getNombre()) ||
        !Validaciones::textoNoVacio(datosActualizados.getMarca()) ||
        datosActualizados.getPrecio() <= 0.0f ||
        datosActualizados.getStock() < 0 ||
        datosActualizados.getStockMinimo() < 0) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    Repuesto actual{};
    int indice = -1;
    ResultadoPersistencia findRes =
        buscarPorId(rutaArchivo, idRepuesto, actual, &indice);
    if (findRes != ResultadoPersistencia::Correcto) {
        return findRes;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Repuesto>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    Repuesto otro{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        if (i == indice) {
            continue;
        }
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Repuesto>(rutaArchivo, i, otro);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (!otro.isEliminado() &&
            mismoTextoCaseInsensitive(otro.getCodigo(), datosActualizados.getCodigo())) {
            return ResultadoPersistencia::ParametrosInvalidos;
        }
    }

    const bool estabaActivo = !actual.isEliminado();
    Repuesto aGuardar = datosActualizados;
    asignarIdInternoRepuesto(aGuardar, idRepuesto);
    if (ahora != static_cast<std::time_t>(-1)) {
        aGuardar.actualizarFechaUltimaModificacion(ahora);
    }
    const bool quedaActivo = !aGuardar.isEliminado();

    int deltaActivos = 0;
    if (estabaActivo && !quedaActivo) {
        deltaActivos = -1;
    } else if (!estabaActivo && quedaActivo) {
        deltaActivos = 1;
    }

    return GestorArchivos::sobrescribirRegistroPorIndice<Repuesto>(
        rutaArchivo, indice, aGuardar, deltaActivos);
}

ResultadoPersistencia OperacionesRepuesto::ajustarStockPorId(
    const char* rutaArchivo,
    int idRepuesto,
    int deltaStock,
    std::time_t ahora) {
    if (deltaStock == 0) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    Repuesto actual{};
    int indice = -1;
    ResultadoPersistencia findRes =
        buscarPorId(rutaArchivo, idRepuesto, actual, &indice);
    if (findRes != ResultadoPersistencia::Correcto) {
        return findRes;
    }

    bool okStock = false;
    if (deltaStock > 0) {
        okStock = actual.agregarStock(deltaStock);
    } else {
        okStock = actual.quitarStock(-deltaStock);
    }
    if (!okStock) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    if (ahora != static_cast<std::time_t>(-1)) {
        actual.actualizarFechaUltimaModificacion(ahora);
    }

    return GestorArchivos::sobrescribirRegistroPorIndice<Repuesto>(
        rutaArchivo, indice, actual, 0);
}

ResultadoPersistencia OperacionesRepuesto::eliminarLogicoPorId(
    const char* rutaArchivo,
    int idRepuesto,
    std::time_t ahora) {
    Repuesto actual{};
    int indice = -1;
    ResultadoPersistencia findRes =
        buscarPorId(rutaArchivo, idRepuesto, actual, &indice);
    if (findRes != ResultadoPersistencia::Correcto) {
        return findRes;
    }

    actual.marcarEliminado();
    if (ahora != static_cast<std::time_t>(-1)) {
        actual.actualizarFechaUltimaModificacion(ahora);
    }

    return GestorArchivos::sobrescribirRegistroPorIndice<Repuesto>(
        rutaArchivo, indice, actual, -1);
}