#include "OperacionesVehiculos.hpp"

#include <cctype>
#include <cstring>

namespace {

bool placaValidaNoVacia(const char* placa) {
    return placa != nullptr && placa[0] != '\0';
}

bool mismaPlacaCaseInsensitive(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    std::size_t i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        unsigned char ca = static_cast<unsigned char>(a[i]);
        unsigned char cb = static_cast<unsigned char>(b[i]);
        if (std::tolower(ca) != std::tolower(cb)) {
            return false;
        }
        ++i;
    }
    return a[i] == '\0' && b[i] == '\0';
}

int obtenerIdVehiculo(const Vehiculo& v) {
    return v.getId();
}

const char* obtenerPlacaVehiculo(const Vehiculo& v) {
    return v.getPlaca();
}

bool vehiculoEstaActivo(const Vehiculo& v) {
    return !v.isEliminado();
}

void establecerEstadoActivoVehiculo(Vehiculo& v, bool activo) {
    v.setEliminado(!activo);
}

void asignarIdInternoVehiculo(Vehiculo& v, int id) {
    v.setId(id);
}

}

ResultadoPersistencia OperacionesVehiculo::inicializarArchivo(const char* rutaArchivo) {
    return GestorArchivos::asegurarArchivoConHeader(rutaArchivo);
}

ResultadoPersistencia OperacionesVehiculo::registrarVehiculo(
    const char* rutaArchivo,
    Vehiculo& vehiculo,
    int* idAsignado) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }
    if (!placaValidaNoVacia(obtenerPlacaVehiculo(vehiculo))) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    ResultadoPersistencia initRes = inicializarArchivo(rutaArchivo);
    if (initRes != ResultadoPersistencia::Correcto) {
        return initRes;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Vehiculo>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    Vehiculo existente{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Vehiculo>(rutaArchivo, i, existente);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (vehiculoEstaActivo(existente) &&
            mismaPlacaCaseInsensitive(obtenerPlacaVehiculo(existente),
                                      obtenerPlacaVehiculo(vehiculo))) {
            return ResultadoPersistencia::ParametrosInvalidos;
        }
    }

    const bool activoInicial = vehiculoEstaActivo(vehiculo);
    ResultadoPersistencia anexRes =
        GestorArchivos::anexarRegistro<Vehiculo>(rutaArchivo, vehiculo, activoInicial);
    if (anexRes != ResultadoPersistencia::Correcto) {
        return anexRes;
    }

    if (idAsignado != nullptr) {
        *idAsignado = header.proximoID;
    }
    return ResultadoPersistencia::Correcto;
}

ResultadoPersistencia OperacionesVehiculo::buscarPorId(
    const char* rutaArchivo,
    int idVehiculo,
    Vehiculo& vehiculoSalida,
    int* indiceSalida) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0' || idVehiculo <= 0) {
        return ResultadoPersistencia::IdInvalido;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Vehiculo>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    const int indice = idVehiculo - 1;
    if (indice < 0 || indice >= header.cantidadRegistros) {
        return ResultadoPersistencia::IdInvalido;
    }

    Vehiculo candidato{};
    ResultadoPersistencia readRes =
        GestorArchivos::leerRegistroPorIndice<Vehiculo>(rutaArchivo, indice, candidato);
    if (readRes != ResultadoPersistencia::Correcto) {
        return readRes;
    }
    if (!vehiculoEstaActivo(candidato) || obtenerIdVehiculo(candidato) != idVehiculo) {
        return ResultadoPersistencia::RegistroNoEncontrado;
    }

    vehiculoSalida = candidato;
    if (indiceSalida != nullptr) {
        *indiceSalida = indice;
    }
    return ResultadoPersistencia::Correcto;
}

ResultadoPersistencia OperacionesVehiculo::buscarPorPlaca(
    const char* rutaArchivo,
    const char* placa,
    Vehiculo& vehiculoSalida,
    int* indiceSalida) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }
    if (!placaValidaNoVacia(placa)) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Vehiculo>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    Vehiculo candidato{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Vehiculo>(rutaArchivo, i, candidato);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (vehiculoEstaActivo(candidato) &&
            mismaPlacaCaseInsensitive(obtenerPlacaVehiculo(candidato), placa)) {
            vehiculoSalida = candidato;
            if (indiceSalida != nullptr) {
                *indiceSalida = i;
            }
            return ResultadoPersistencia::Correcto;
        }
    }

    return ResultadoPersistencia::RegistroNoEncontrado;
}

ResultadoPersistencia OperacionesVehiculo::listarVehiculos(
    const char* rutaArchivo,
    std::vector<Vehiculo>& vehiculosSalida,
    bool soloActivos) {
    vehiculosSalida.clear();
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0') {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Vehiculo>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    if (soloActivos) {
        vehiculosSalida.reserve(static_cast<std::size_t>(header.registrosActivos));
    } else {
        vehiculosSalida.reserve(static_cast<std::size_t>(header.cantidadRegistros));
    }

    Vehiculo actual{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Vehiculo>(rutaArchivo, i, actual);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (!soloActivos || vehiculoEstaActivo(actual)) {
            vehiculosSalida.push_back(actual);
        }
    }

    return ResultadoPersistencia::Correcto;
}

ResultadoPersistencia OperacionesVehiculo::actualizarVehiculo(
    const char* rutaArchivo,
    int idVehiculo,
    const Vehiculo& datosActualizados) {
    if (rutaArchivo == nullptr || rutaArchivo[0] == '\0' || idVehiculo <= 0) {
        return ResultadoPersistencia::IdInvalido;
    }
    if (!placaValidaNoVacia(obtenerPlacaVehiculo(datosActualizados))) {
        return ResultadoPersistencia::ParametrosInvalidos;
    }

    Vehiculo actual{};
    int indice = -1;
    ResultadoPersistencia findRes =
        buscarPorId(rutaArchivo, idVehiculo, actual, &indice);
    if (findRes != ResultadoPersistencia::Correcto) {
        return findRes;
    }

    ArchivoHeader header{};
    ResultadoPersistencia hdrRes = GestorArchivos::leerHeader<Vehiculo>(rutaArchivo, header);
    if (hdrRes != ResultadoPersistencia::Correcto) {
        return hdrRes;
    }

    Vehiculo otro{};
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        if (i == indice) {
            continue;
        }
        ResultadoPersistencia readRes =
            GestorArchivos::leerRegistroPorIndice<Vehiculo>(rutaArchivo, i, otro);
        if (readRes != ResultadoPersistencia::Correcto) {
            return readRes;
        }
        if (vehiculoEstaActivo(otro) &&
            mismaPlacaCaseInsensitive(obtenerPlacaVehiculo(otro),
                                      obtenerPlacaVehiculo(datosActualizados))) {
            return ResultadoPersistencia::ParametrosInvalidos;
        }
    }

    const bool estadoAnterior = vehiculoEstaActivo(actual);
    Vehiculo aGuardar = datosActualizados;
    asignarIdInternoVehiculo(aGuardar, idVehiculo);
    const bool estadoNuevo = vehiculoEstaActivo(aGuardar);

    int deltaActivos = 0;
    if (estadoAnterior && !estadoNuevo) {
        deltaActivos = -1;
    } else if (!estadoAnterior && estadoNuevo) {
        deltaActivos = 1;
    }

    return GestorArchivos::sobrescribirRegistroPorIndice<Vehiculo>(
        rutaArchivo, indice, aGuardar, deltaActivos);
}

ResultadoPersistencia OperacionesVehiculo::eliminarLogicoPorId(
    const char* rutaArchivo,
    int idVehiculo) {
    Vehiculo actual{};
    int indice = -1;
    ResultadoPersistencia findRes =
        buscarPorId(rutaArchivo, idVehiculo, actual, &indice);
    if (findRes != ResultadoPersistencia::Correcto) {
        return findRes;
    }

    establecerEstadoActivoVehiculo(actual, false);
    return GestorArchivos::sobrescribirRegistroPorIndice<Vehiculo>(
        rutaArchivo, indice, actual, -1);
}