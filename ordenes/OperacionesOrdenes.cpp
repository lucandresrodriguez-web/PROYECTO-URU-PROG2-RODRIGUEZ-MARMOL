#include "OperacionesOrdenes.hpp"

#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../utilidades/formato.hpp"
#include "../utilidades/validaciones.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"

#include <cstring>
#include <ctime>
#include <fstream>
#include <limits>

extern const char* ARCHIVO_VEHICULOS;
extern const char* ARCHIVO_MECANICOS;
extern const char* ARCHIVO_REPUESTOS;
extern const char* ARCHIVO_ORDENES;
extern const char* ARCHIVO_DETALLES;

namespace {
    const std::size_t MAX_DETALLES_POR_CONSULTA = 100;

    bool headerValidoBasico(const ArchivoHeader& header) {
        return header.cantidadRegistros >= 0 &&
               header.cantidadRegistros < std::numeric_limits<int>::max() &&
               header.proximoID == header.cantidadRegistros + 1 &&
               header.registrosActivos <= header.cantidadRegistros &&
               header.registrosActivos >= 0 &&
               header.version == VERSION_ARCHIVO_BINARIO;
    }

    ResultadoArchivoDetalles traducirResultado(ResultadoPersistencia resultado) {
        switch (resultado) {
            case ResultadoPersistencia::Correcto:
                return ResultadoArchivoDetalles::Correcto;
            case ResultadoPersistencia::ArchivoNoDisponible:
                return ResultadoArchivoDetalles::ArchivoNoDisponible;
            case ResultadoPersistencia::EncabezadoInvalido:
                return ResultadoArchivoDetalles::EncabezadoInvalido;
            case ResultadoPersistencia::IdInvalido:
                return ResultadoArchivoDetalles::IdInvalido;
            case ResultadoPersistencia::ParametrosInvalidos:
                return ResultadoArchivoDetalles::ParametrosInvalidos;
            case ResultadoPersistencia::RegistroInconsistente:
                return ResultadoArchivoDetalles::RegistroInconsistente;
            case ResultadoPersistencia::RegistroNoEncontrado:
                return ResultadoArchivoDetalles::RegistroNoEncontrado;
            case ResultadoPersistencia::ErrorLectura:
                return ResultadoArchivoDetalles::ErrorLectura;
            case ResultadoPersistencia::ErrorEscritura:
                return ResultadoArchivoDetalles::ErrorEscritura;
        }
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }
}

ResultadoArchivoDetalles OperacionesOrdenes::leerHeaderOrdenes(ArchivoHeader& header) {
    std::ifstream archivo(ARCHIVO_ORDENES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (!headerValidoBasico(header)) return ResultadoArchivoDetalles::EncabezadoInvalido;

    archivo.seekg(0, std::ios::end);
    const std::streamoff tamEsperado =
        static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
        static_cast<std::streamoff>(header.cantidadRegistros) *
            static_cast<std::streamoff>(sizeof(OrdenServicio));
    if (!archivo || archivo.tellg() != tamEsperado) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::listarOrdenes(
    std::vector<OrdenServicio>& resultados, bool soloActivas) {
    resultados.clear();
    ArchivoHeader header{};
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_ORDENES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        OrdenServicio orden{};
        archivo.read(reinterpret_cast<char*>(&orden), sizeof(OrdenServicio));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (orden.id != indice + 1 || !ordenCadenasTerminadas(orden)) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (!soloActivas || !orden.eliminado) resultados.push_back(orden);
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::buscarOrdenPorID(
    int id, OrdenServicio& orden, bool incluirEliminado) {
    if (id < 1) return ResultadoArchivoDetalles::IdInvalido;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (id > header.cantidadRegistros) return ResultadoArchivoDetalles::RegistroNoEncontrado;

    const std::streamoff posicion =
        static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
        static_cast<std::streamoff>(id - 1) * static_cast<std::streamoff>(sizeof(OrdenServicio));
    std::ifstream archivo(ARCHIVO_ORDENES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.seekg(posicion, std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&orden), sizeof(OrdenServicio));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (orden.id != id || !ordenCadenasTerminadas(orden)) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }
    if (orden.eliminado && !incluirEliminado) {
        return ResultadoArchivoDetalles::RegistroNoEncontrado;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::guardarOrden(const OrdenServicio& orden) {
    if (orden.id < 1 || !ordenCadenasTerminadas(orden)) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (orden.id > header.cantidadRegistros) return ResultadoArchivoDetalles::IdInvalido;

    const std::streamoff posicion =
        static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
        static_cast<std::streamoff>(orden.id - 1) * static_cast<std::streamoff>(sizeof(OrdenServicio));
    std::fstream archivo(ARCHIVO_ORDENES, std::ios::in | std::ios::out | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.seekg(posicion, std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    OrdenServicio existente;
    archivo.read(reinterpret_cast<char*>(&existente), sizeof(OrdenServicio));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (existente.id != orden.id) return ResultadoArchivoDetalles::RegistroInconsistente;

    OrdenServicio actualizado = orden;
    actualizado.fechaCreacion = existente.fechaCreacion;
    actualizado.fechaUltimaModificacion = std::time(nullptr);

    bool actualizarHeader = false;
    if (!existente.eliminado && actualizado.eliminado) {
        if (header.registrosActivos == 0) return ResultadoArchivoDetalles::EncabezadoInvalido;
        --header.registrosActivos;
        actualizarHeader = true;
    } else if (existente.eliminado && !actualizado.eliminado) {
        if (header.registrosActivos >= header.cantidadRegistros) {
            return ResultadoArchivoDetalles::EncabezadoInvalido;
        }
        ++header.registrosActivos;
        actualizarHeader = true;
    }

    archivo.clear();
    archivo.seekp(posicion, std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&actualizado), sizeof(OrdenServicio));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.flush();
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;

    if (actualizarHeader) {
        archivo.seekp(0, std::ios::beg);
        if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
        archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::agregarOrden(OrdenServicio& orden) {
    if (!ordenCadenasTerminadas(orden) ||
        orden.idVehiculo < 1 || orden.idMecanico < 1 ||
        orden.kilometrajeIngreso < 0 || orden.manoObra < 0.0f) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (header.proximoID == std::numeric_limits<int>::max()) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    const std::streamoff posicionFinalEsperada =
        static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
        static_cast<std::streamoff>(header.cantidadRegistros) *
            static_cast<std::streamoff>(sizeof(OrdenServicio));
    std::fstream archivo(ARCHIVO_ORDENES, std::ios::in | std::ios::out | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.seekp(0, std::ios::end);
    if (!archivo || archivo.tellp() != posicionFinalEsperada) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }

    orden.id = header.proximoID;
    orden.eliminado = false;
    orden.fechaCreacion = std::time(nullptr);
    orden.fechaUltimaModificacion = orden.fechaCreacion;

    archivo.write(reinterpret_cast<const char*>(&orden), sizeof(OrdenServicio));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.flush();
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.close();
    if (archivo.fail()) return ResultadoArchivoDetalles::ErrorEscritura;

    ++header.cantidadRegistros;
    ++header.registrosActivos;
    ++header.proximoID;

    std::fstream archivoHeader(ARCHIVO_ORDENES, std::ios::in | std::ios::out | std::ios::binary);
    if (!archivoHeader.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivoHeader.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    return archivoHeader ? ResultadoArchivoDetalles::Correcto
                         : ResultadoArchivoDetalles::ErrorEscritura;
}

ResultadoArchivoDetalles OperacionesOrdenes::existeOrdenPorVehiculo(
    int idVehiculo, bool soloAbiertas, bool& existe) {
    existe = false;
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_ORDENES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        OrdenServicio orden;
        archivo.read(reinterpret_cast<char*>(&orden), sizeof(OrdenServicio));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (orden.id != indice + 1 ||
            std::memchr(orden.estado, '\0', sizeof(orden.estado)) == nullptr) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (!orden.eliminado && orden.idVehiculo == idVehiculo &&
            (!soloAbiertas || Formatos::igualSinMayusculas(orden.estado, "Abierta"))) {
            existe = true;
            return ResultadoArchivoDetalles::Correcto;
        }
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::contarOrdenesAbiertasMecanico(
    int idMecanico, int& cantidad) {
    cantidad = 0;
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_ORDENES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        OrdenServicio orden;
        archivo.read(reinterpret_cast<char*>(&orden), sizeof(OrdenServicio));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (orden.id != indice + 1 ||
            std::memchr(orden.estado, '\0', sizeof(orden.estado)) == nullptr) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (!orden.eliminado && orden.idMecanico == idMecanico &&
            Formatos::igualSinMayusculas(orden.estado, "Abierta")) {
            ++cantidad;
        }
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::leerHeaderDetalles(ArchivoHeader& header) {
    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (!headerValidoBasico(header)) return ResultadoArchivoDetalles::EncabezadoInvalido;

    archivo.seekg(0, std::ios::end);
    const std::streamoff tamEsperado =
        static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
        static_cast<std::streamoff>(header.cantidadRegistros) *
            static_cast<std::streamoff>(sizeof(DetalleArchivo));
    if (!archivo || archivo.tellg() != tamEsperado) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::listarDetalles(
    std::vector<DetalleArchivo>& resultados, bool soloActivos) {
    resultados.clear();
    ArchivoHeader header{};
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        DetalleArchivo detalle{};
        archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (detalle.idDetalle != indice + 1 || !detalleCadenasTerminadas(detalle)) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (!soloActivos || !detalle.eliminado) resultados.push_back(detalle);
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::actualizarHeaderDetalles(const ArchivoHeader& header) {
    if (!headerValidoBasico(header)) return ResultadoArchivoDetalles::EncabezadoInvalido;

    std::fstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::out | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.seekp(0, std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    return archivo ? ResultadoArchivoDetalles::Correcto : ResultadoArchivoDetalles::ErrorEscritura;
}

ResultadoArchivoDetalles OperacionesOrdenes::crearDetalleArchivo(DetalleArchivo& detalle) {
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::fstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::out | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.seekg(0, std::ios::end);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    const std::streamoff posicionFinalEsperada =
        static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
        static_cast<std::streamoff>(header.cantidadRegistros) *
            static_cast<std::streamoff>(sizeof(DetalleArchivo));
    if (archivo.tellg() != posicionFinalEsperada) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }

    DetalleArchivo nuevo = detalle;
    nuevo.idDetalle = header.proximoID;
    nuevo.eliminado = false;
    nuevo.fechaCreacion = std::time(nullptr);
    nuevo.fechaUltimaModificacion = nuevo.fechaCreacion;

    archivo.clear();
    archivo.seekp(posicionFinalEsperada, std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&nuevo), sizeof(DetalleArchivo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.close();
    if (archivo.fail()) return ResultadoArchivoDetalles::ErrorEscritura;

    ++header.cantidadRegistros;
    ++header.registrosActivos;
    ++header.proximoID;
    resultado = actualizarHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    detalle = nuevo;
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::leerDetallePorID(int id, DetalleArchivo& detalle) {
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (id < 1 || id > header.cantidadRegistros || id >= header.proximoID) {
        return ResultadoArchivoDetalles::IdInvalido;
    }

    const std::streamoff posicion =
        static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
        static_cast<std::streamoff>(id - 1) * static_cast<std::streamoff>(sizeof(DetalleArchivo));
    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.seekg(posicion, std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (detalle.idDetalle != id) return ResultadoArchivoDetalles::RegistroInconsistente;

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::buscarDetallesDeOrden(
    int idOrden,
    DetalleArchivo* resultados,
    std::size_t capacidad,
    std::size_t& cantidad,
    bool& hayMas) {
    cantidad = 0;
    hayMas = false;
    if (idOrden < 1 || resultados == nullptr || capacidad == 0) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    const std::size_t limite =
        capacidad < MAX_DETALLES_POR_CONSULTA ? capacidad : MAX_DETALLES_POR_CONSULTA;
    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        DetalleArchivo detalle;
        archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (detalle.idDetalle != indice + 1) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (detalle.idOrden != idOrden || detalle.eliminado) continue;

        if (cantidad == limite) {
            hayMas = true;
            break;
        }
        resultados[cantidad++] = detalle;
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::listarDetallesDeOrden(
    int idOrden, std::vector<DetalleArchivo>& resultados) {
    resultados.clear();
    if (idOrden < 1) return ResultadoArchivoDetalles::ParametrosInvalidos;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        DetalleArchivo detalle{};
        archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (detalle.idDetalle != indice + 1 ||
            !detalleCadenasTerminadas(detalle)) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (detalle.idOrden == idOrden && !detalle.eliminado) {
            resultados.push_back(detalle);
        }
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::buscarDetalleOrdenRepuesto(
    int idOrden, int idRepuesto, DetalleArchivo& encontrado) {
    if (idOrden < 1 || idRepuesto < 1) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        DetalleArchivo detalle;
        archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (detalle.idDetalle != indice + 1) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (detalle.idOrden == idOrden && detalle.idRepuesto == idRepuesto &&
            !detalle.eliminado) {
            encontrado = detalle;
            return ResultadoArchivoDetalles::Correcto;
        }
    }

    return ResultadoArchivoDetalles::RegistroNoEncontrado;
}

ResultadoArchivoDetalles OperacionesOrdenes::contarDetallesDeOrden(
    int idOrden, std::size_t& cantidad) {
    cantidad = 0;
    if (idOrden < 1) return ResultadoArchivoDetalles::ParametrosInvalidos;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        DetalleArchivo detalle;
        archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (detalle.idDetalle != indice + 1) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (detalle.idOrden == idOrden && !detalle.eliminado) ++cantidad;
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::calcularCostoRepuestosOrden(
    int idOrden, float& total) {
    total = 0.0f;
    if (idOrden < 1) return ResultadoArchivoDetalles::ParametrosInvalidos;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        DetalleArchivo detalle;
        archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (detalle.idDetalle != indice + 1) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (detalle.idOrden == idOrden && !detalle.eliminado) {
            total += detalle.precioUnitario * detalle.cantidad;
        }
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::existeDetalleDeRepuesto(
    int idRepuesto, bool& existe) {
    existe = false;
    if (idRepuesto < 1) return ResultadoArchivoDetalles::ParametrosInvalidos;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        DetalleArchivo detalle;
        archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (detalle.idDetalle != indice + 1) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (detalle.idRepuesto == idRepuesto && !detalle.eliminado) {
            existe = true;
            return ResultadoArchivoDetalles::Correcto;
        }
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::validarRestitucionStockOrden(
    SistemaTaller* s, int idOrden) {
    (void)s;
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        DetalleArchivo detalle;
        archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (detalle.idDetalle != indice + 1) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (detalle.idOrden != idOrden || detalle.eliminado) continue;
        if (detalle.cantidad <= 0) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }

        Repuesto repuesto;
        resultado = traducirResultado(OperacionesRepuesto::buscarPorId(
            ARCHIVO_REPUESTOS, detalle.idRepuesto, repuesto));
        if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
        if (repuesto.getStock() > std::numeric_limits<int>::max() - detalle.cantidad) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::restituirStockOrden(
    SistemaTaller* s, int idOrden) {
    (void)s;
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        DetalleArchivo detalle;
        archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (detalle.idDetalle != indice + 1) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (detalle.idOrden == idOrden && !detalle.eliminado) {
            if (detalle.cantidad <= 0) return ResultadoArchivoDetalles::RegistroInconsistente;
            Repuesto repuesto;
            resultado = traducirResultado(OperacionesRepuesto::buscarPorId(
                ARCHIVO_REPUESTOS, detalle.idRepuesto, repuesto));
            if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
            if (repuesto.getStock() > std::numeric_limits<int>::max() - detalle.cantidad) {
                return ResultadoArchivoDetalles::RegistroInconsistente;
            }
            resultado = traducirResultado(OperacionesRepuesto::ajustarStockPorId(
                ARCHIVO_REPUESTOS, detalle.idRepuesto, detalle.cantidad));
            if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
        }
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::actualizarDetallePorID(
    int id, const DetalleArchivo& detalle) {
    if (detalle.idDetalle != id) return ResultadoArchivoDetalles::IdInvalido;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (id < 1 || id > header.cantidadRegistros || id >= header.proximoID) {
        return ResultadoArchivoDetalles::IdInvalido;
    }

    const std::streamoff posicion =
        static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
        static_cast<std::streamoff>(id - 1) * static_cast<std::streamoff>(sizeof(DetalleArchivo));
    std::fstream archivo(ARCHIVO_DETALLES, std::ios::in | std::ios::out | std::ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    DetalleArchivo existente;
    archivo.seekg(posicion, std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&existente), sizeof(DetalleArchivo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (existente.idDetalle != id) return ResultadoArchivoDetalles::RegistroInconsistente;
    if (existente.idOrden != detalle.idOrden) return ResultadoArchivoDetalles::RegistroInconsistente;

    DetalleArchivo actualizado = detalle;
    actualizado.idDetalle = id;
    actualizado.fechaCreacion = existente.fechaCreacion;
    actualizado.fechaUltimaModificacion = std::time(nullptr);

    bool actualizarEncabezado = false;
    if (!existente.eliminado && actualizado.eliminado) {
        if (header.registrosActivos == 0) return ResultadoArchivoDetalles::EncabezadoInvalido;
        --header.registrosActivos;
        actualizarEncabezado = true;
    } else if (existente.eliminado && !actualizado.eliminado) {
        if (header.registrosActivos >= header.cantidadRegistros) {
            return ResultadoArchivoDetalles::EncabezadoInvalido;
        }
        ++header.registrosActivos;
        actualizarEncabezado = true;
    }

    archivo.clear();
    archivo.seekp(posicion, std::ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&actualizado), sizeof(DetalleArchivo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.close();

    if (actualizarEncabezado) return actualizarHeaderDetalles(header);
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::abrirOrden(
    SistemaTaller* s,
    int idVehiculo,
    int idMecanico,
    const char* descripcionFalla,
    int kilometrajeIngreso,
    const char* fechaActual,
    int& idOrdenCreada) {
    (void)s;
    idOrdenCreada = 0;

    OrdenServicio nuevaO = {};
    Vehiculo vehiculo;
    Mecanico mecanico;

    ResultadoArchivoDetalles resultado = traducirResultado(
        OperacionesVehiculo::buscarPorId(ARCHIVO_VEHICULOS, idVehiculo, vehiculo));
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    resultado = traducirResultado(
        OperacionesMecanico::buscarPorId(ARCHIVO_MECANICOS, idMecanico, mecanico));
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    if (descripcionFalla == nullptr ||
        std::memchr(descripcionFalla, '\0', sizeof(nuevaO.descripcionFalla)) == nullptr ||
        descripcionFalla[0] == '\0' || fechaActual == nullptr ||
        !Validaciones::fechaValida(fechaActual) ||
        kilometrajeIngreso < vehiculo.getKilometraje()) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    int ordenesAbiertas = 0;
    resultado = contarOrdenesAbiertasMecanico(idMecanico, ordenesAbiertas);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (ordenesAbiertas >= 3) return ResultadoArchivoDetalles::ParametrosInvalidos;

    bool existeOrdenAbierta = false;
    resultado = existeOrdenPorVehiculo(idVehiculo, true, existeOrdenAbierta);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (existeOrdenAbierta) return ResultadoArchivoDetalles::ParametrosInvalidos;

    nuevaO.idVehiculo = idVehiculo;
    nuevaO.idMecanico = idMecanico;
    std::strcpy(nuevaO.descripcionFalla, descripcionFalla);
    nuevaO.kilometrajeIngreso = kilometrajeIngreso;
    std::strcpy(nuevaO.fechaApertura, fechaActual);
    std::strcpy(nuevaO.fechaCierre, "Pendiente");
    std::strcpy(nuevaO.estado, "Abierta");
    nuevaO.manoObra = 0.0f;

    const Vehiculo vehiculoAnterior = vehiculo;
    if (!vehiculo.setKilometraje(kilometrajeIngreso)) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }
    resultado = traducirResultado(OperacionesVehiculo::actualizarVehiculo(
        ARCHIVO_VEHICULOS, idVehiculo, vehiculo));
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    resultado = agregarOrden(nuevaO);
    if (resultado != ResultadoArchivoDetalles::Correcto) {
        ResultadoArchivoDetalles resultadoRestauracion = traducirResultado(
            OperacionesVehiculo::actualizarVehiculo(
                ARCHIVO_VEHICULOS, idVehiculo, vehiculoAnterior));
        if (resultadoRestauracion != ResultadoArchivoDetalles::Correcto) {
            return resultadoRestauracion;
        }
        return resultado;
    }

    idOrdenCreada = nuevaO.id;
    return ResultadoArchivoDetalles::Correcto;
}

bool OperacionesOrdenes::agregarRepuestoAOrden(
    SistemaTaller* s, int idOrden, int idRepuesto, int cantidad) {
    (void)s;
    OrdenServicio orden;
    if (buscarOrdenPorID(idOrden, orden) != ResultadoArchivoDetalles::Correcto ||
        std::strcmp(orden.estado, "Abierta") != 0 || cantidad <= 0) {
        return false;
    }

    Repuesto repuesto;
    if (OperacionesRepuesto::buscarPorId(
            ARCHIVO_REPUESTOS, idRepuesto, repuesto) != ResultadoPersistencia::Correcto ||
        repuesto.getStock() < cantidad) {
        return false;
    }

    DetalleArchivo detalle;
    ResultadoArchivoDetalles resultado =
        buscarDetalleOrdenRepuesto(idOrden, idRepuesto, detalle);
    if (resultado == ResultadoArchivoDetalles::Correcto) {
        if (detalle.cantidad > std::numeric_limits<int>::max() - cantidad) return false;
        detalle.cantidad += cantidad;
        resultado = actualizarDetallePorID(detalle.idDetalle, detalle);
    } else if (resultado == ResultadoArchivoDetalles::RegistroNoEncontrado) {
        DetalleArchivo nuevo = {};
        nuevo.idOrden = idOrden;
        nuevo.idRepuesto = repuesto.getId();
        std::strcpy(nuevo.codigoRepuesto, repuesto.getCodigo());
        std::strcpy(nuevo.nombreRepuesto, repuesto.getNombre());
        nuevo.precioUnitario = repuesto.getPrecio();
        nuevo.cantidad = cantidad;
        resultado = crearDetalleArchivo(nuevo);
    }

    if (resultado != ResultadoArchivoDetalles::Correcto) return false;
    return OperacionesRepuesto::ajustarStockPorId(
        ARCHIVO_REPUESTOS, idRepuesto, -cantidad) == ResultadoPersistencia::Correcto;
}

bool OperacionesOrdenes::quitarRepuestoDeOrden(
    SistemaTaller* s, int idOrden, int idRepuesto) {
    (void)s;
    OrdenServicio orden;
    if (buscarOrdenPorID(idOrden, orden) != ResultadoArchivoDetalles::Correcto ||
        std::strcmp(orden.estado, "Abierta") != 0) {
        return false;
    }

    DetalleArchivo detalle;
    if (buscarDetalleOrdenRepuesto(idOrden, idRepuesto, detalle) !=
        ResultadoArchivoDetalles::Correcto) {
        return false;
    }

    Repuesto repuesto;
    if (OperacionesRepuesto::buscarPorId(
            ARCHIVO_REPUESTOS, idRepuesto, repuesto) != ResultadoPersistencia::Correcto ||
        detalle.cantidad <= 0 ||
        repuesto.getStock() > std::numeric_limits<int>::max() - detalle.cantidad) {
        return false;
    }

    detalle.eliminado = true;
    if (actualizarDetallePorID(detalle.idDetalle, detalle) !=
        ResultadoArchivoDetalles::Correcto) {
        return false;
    }

    return OperacionesRepuesto::ajustarStockPorId(
        ARCHIVO_REPUESTOS, idRepuesto, detalle.cantidad) == ResultadoPersistencia::Correcto;
}

bool OperacionesOrdenes::cerrarOrden(
    SistemaTaller* s, int idOrden, float manoObra, const char* fechaActual) {
    (void)s;
    OrdenServicio orden;
    if (buscarOrdenPorID(idOrden, orden) != ResultadoArchivoDetalles::Correcto ||
        std::strcmp(orden.estado, "Abierta") != 0 || manoObra < 0.0f ||
        fechaActual == nullptr || !Validaciones::fechaValida(fechaActual)) {
        return false;
    }

    std::size_t cantidadDetalles = 0;
    if (contarDetallesDeOrden(idOrden, cantidadDetalles) !=
            ResultadoArchivoDetalles::Correcto ||
        (manoObra == 0.0f && cantidadDetalles == 0)) {
        return false;
    }

    orden.manoObra = manoObra;
    std::strcpy(orden.fechaCierre, fechaActual);
    std::strcpy(orden.estado, "Cerrada");
    return guardarOrden(orden) == ResultadoArchivoDetalles::Correcto;
}

bool OperacionesOrdenes::anularOrden(SistemaTaller* s, int idOrden) {
    OrdenServicio orden;
    if (buscarOrdenPorID(idOrden, orden) != ResultadoArchivoDetalles::Correcto ||
        (std::strcmp(orden.estado, "Abierta") != 0 &&
         std::strcmp(orden.estado, "Cerrada") != 0)) {
        return false;
    }
    if (validarRestitucionStockOrden(s, idOrden) != ResultadoArchivoDetalles::Correcto ||
        restituirStockOrden(s, idOrden) != ResultadoArchivoDetalles::Correcto) {
        return false;
    }
    std::strcpy(orden.estado, "Anulada");
    return guardarOrden(orden) == ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles OperacionesOrdenes::calcularTotalOrden(
    const OrdenServicio* orden, float& total) {
    total = 0.0f;
    if (orden == nullptr) return ResultadoArchivoDetalles::ParametrosInvalidos;

    float costoRepuestos = 0.0f;
    ResultadoArchivoDetalles resultado =
        calcularCostoRepuestosOrden(orden->id, costoRepuestos);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    total = orden->manoObra + costoRepuestos;
    return ResultadoArchivoDetalles::Correcto;
}
