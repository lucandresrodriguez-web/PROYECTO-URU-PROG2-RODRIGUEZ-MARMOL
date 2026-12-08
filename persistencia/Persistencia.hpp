#ifndef PERSISTENCIA_HPP
#define PERSISTENCIA_HPP

#include <cstddef>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <limits>
#include <type_traits>

constexpr int VERSION_ARCHIVO_BINARIO = 1;

struct ArchivoHeader {
    int cantidadRegistros;
    int proximoID;
    int registrosActivos;
    int version;
};

enum class ResultadoPersistencia {
    Correcto,
    ArchivoNoDisponible,
    EncabezadoInvalido,
    IdInvalido,
    ParametrosInvalidos,
    RegistroInconsistente,
    RegistroNoEncontrado,
    ErrorLectura,
    ErrorEscritura
};

class GestorArchivos {
public:
    GestorArchivos() = delete;
    GestorArchivos(const GestorArchivos&) = delete;
    GestorArchivos& operator=(const GestorArchivos&) = delete;

    static bool headerValido(const ArchivoHeader& header) {
        return header.cantidadRegistros >= 0 &&
               header.cantidadRegistros < std::numeric_limits<int>::max() &&
               header.proximoID == header.cantidadRegistros + 1 &&
               header.registrosActivos >= 0 &&
               header.registrosActivos <= header.cantidadRegistros &&
               header.version == VERSION_ARCHIVO_BINARIO;
    }

    template <typename Registro>
    static ResultadoPersistencia leerHeader(const char* ruta, ArchivoHeader& header) {
        static_assert(std::is_trivially_copyable<Registro>::value,
                      "Registro debe ser trivially copyable para E/S binaria");
        if (ruta == nullptr || ruta[0] == '\0') {
            return ResultadoPersistencia::ParametrosInvalidos;
        }

        std::ifstream archivo(ruta, std::ios::in | std::ios::binary);
        if (!archivo.is_open()) {
            return ResultadoPersistencia::ArchivoNoDisponible;
        }

        archivo.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
        if (!archivo) {
            return ResultadoPersistencia::ErrorLectura;
        }
        if (!headerValido(header)) {
            return ResultadoPersistencia::EncabezadoInvalido;
        }

        archivo.seekg(0, std::ios::end);
        const std::streamoff tamEsperado =
            static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
            static_cast<std::streamoff>(header.cantidadRegistros) *
                static_cast<std::streamoff>(sizeof(Registro));
        if (!archivo || archivo.tellg() != tamEsperado) {
            return ResultadoPersistencia::RegistroInconsistente;
        }
        return ResultadoPersistencia::Correcto;
    }

    static ResultadoPersistencia escribirHeader(const char* ruta, const ArchivoHeader& header) {
        if (ruta == nullptr || ruta[0] == '\0') {
            return ResultadoPersistencia::ParametrosInvalidos;
        }
        if (!headerValido(header)) {
            return ResultadoPersistencia::EncabezadoInvalido;
        }

        std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!archivo.is_open()) {
            return ResultadoPersistencia::ArchivoNoDisponible;
        }

        archivo.seekp(0, std::ios::beg);
        if (!archivo) {
            return ResultadoPersistencia::ErrorEscritura;
        }
        archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        archivo.flush();
        return archivo ? ResultadoPersistencia::Correcto
                       : ResultadoPersistencia::ErrorEscritura;
    }

    static ResultadoPersistencia asegurarArchivoConHeader(const char* ruta) {
        if (ruta == nullptr || ruta[0] == '\0') {
            return ResultadoPersistencia::ParametrosInvalidos;
        }

        std::ifstream existente(ruta, std::ios::in | std::ios::binary);
        if (existente.is_open()) {
            return ResultadoPersistencia::Correcto;
        }

        std::ofstream nuevo(ruta, std::ios::out | std::ios::binary);
        if (!nuevo.is_open()) {
            return ResultadoPersistencia::ArchivoNoDisponible;
        }

        ArchivoHeader header{0, 1, 0, VERSION_ARCHIVO_BINARIO};
        nuevo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        nuevo.flush();
        if (!nuevo) {
            return ResultadoPersistencia::ErrorEscritura;
        }
        nuevo.close();
        return nuevo.fail() ? ResultadoPersistencia::ErrorEscritura
                            : ResultadoPersistencia::Correcto;
    }

    template <typename Registro>
    static ResultadoPersistencia leerRegistroPorIndice(
        const char* ruta, int indiceBaseCero, Registro& registro) {
        static_assert(std::is_trivially_copyable<Registro>::value,
                      "Registro debe ser trivially copyable para E/S binaria");
        if (ruta == nullptr || ruta[0] == '\0') {
            return ResultadoPersistencia::ParametrosInvalidos;
        }

        ArchivoHeader header{};
        ResultadoPersistencia res = leerHeader<Registro>(ruta, header);
        if (res != ResultadoPersistencia::Correcto) {
            return res;
        }
        if (indiceBaseCero < 0 || indiceBaseCero >= header.cantidadRegistros) {
            return ResultadoPersistencia::IdInvalido;
        }

        const std::streamoff posicion =
            static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
            static_cast<std::streamoff>(indiceBaseCero) *
                static_cast<std::streamoff>(sizeof(Registro));

        std::ifstream archivo(ruta, std::ios::in | std::ios::binary);
        if (!archivo.is_open()) {
            return ResultadoPersistencia::ArchivoNoDisponible;
        }
        archivo.seekg(posicion, std::ios::beg);
        if (!archivo) {
            return ResultadoPersistencia::ErrorLectura;
        }
        archivo.read(reinterpret_cast<char*>(&registro), sizeof(Registro));
        if (!archivo) {
            return ResultadoPersistencia::ErrorLectura;
        }

        int idLeido = 0;
        std::memcpy(&idLeido, &registro, sizeof(idLeido));
        if (idLeido != indiceBaseCero + 1) {
            return ResultadoPersistencia::RegistroInconsistente;
        }
        return ResultadoPersistencia::Correcto;
    }

    template <typename Registro>
    static ResultadoPersistencia anexarRegistro(
        const char* ruta, Registro& registro, bool activoInicial = true) {
        static_assert(std::is_trivially_copyable<Registro>::value,
                      "Registro debe ser trivially copyable para E/S binaria");
        if (ruta == nullptr || ruta[0] == '\0') {
            return ResultadoPersistencia::ParametrosInvalidos;
        }

        ArchivoHeader header{};
        ResultadoPersistencia res = leerHeader<Registro>(ruta, header);
        if (res != ResultadoPersistencia::Correcto) {
            return res;
        }
        if (header.proximoID == std::numeric_limits<int>::max() ||
            header.cantidadRegistros == std::numeric_limits<int>::max() - 1) {
            return ResultadoPersistencia::EncabezadoInvalido;
        }

        const std::streamoff posicionFinalEsperada =
            static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
            static_cast<std::streamoff>(header.cantidadRegistros) *
                static_cast<std::streamoff>(sizeof(Registro));

        std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!archivo.is_open()) {
            return ResultadoPersistencia::ArchivoNoDisponible;
        }
        archivo.seekp(0, std::ios::end);
        if (!archivo || archivo.tellp() != posicionFinalEsperada) {
            return ResultadoPersistencia::RegistroInconsistente;
        }

        const int nuevoId = header.proximoID;
        std::memcpy(&registro, &nuevoId, sizeof(nuevoId));

        archivo.clear();
        archivo.seekp(posicionFinalEsperada, std::ios::beg);
        if (!archivo) {
            return ResultadoPersistencia::ErrorEscritura;
        }
        archivo.write(reinterpret_cast<const char*>(&registro), sizeof(Registro));
        archivo.flush();
        if (!archivo) {
            return ResultadoPersistencia::ErrorEscritura;
        }
        archivo.close();
        if (archivo.fail()) {
            return ResultadoPersistencia::ErrorEscritura;
        }

        ++header.cantidadRegistros;
        ++header.proximoID;
        if (activoInicial) {
            ++header.registrosActivos;
        }
        return escribirHeader(ruta, header);
    }

    template <typename Registro>
    static ResultadoPersistencia sobrescribirRegistroPorIndice(
        const char* ruta, int indiceBaseCero, const Registro& registro, int deltaActivos = 0) {
        static_assert(std::is_trivially_copyable<Registro>::value,
                      "Registro debe ser trivially copyable para E/S binaria");
        if (ruta == nullptr || ruta[0] == '\0') {
            return ResultadoPersistencia::ParametrosInvalidos;
        }

        ArchivoHeader header{};
        ResultadoPersistencia res = leerHeader<Registro>(ruta, header);
        if (res != ResultadoPersistencia::Correcto) {
            return res;
        }
        if (indiceBaseCero < 0 || indiceBaseCero >= header.cantidadRegistros) {
            return ResultadoPersistencia::IdInvalido;
        }

        int idNuevo = 0;
        std::memcpy(&idNuevo, &registro, sizeof(idNuevo));
        if (idNuevo != indiceBaseCero + 1) {
            return ResultadoPersistencia::RegistroInconsistente;
        }

        const int nuevosActivos = header.registrosActivos + deltaActivos;
        if (nuevosActivos < 0 || nuevosActivos > header.cantidadRegistros) {
            return ResultadoPersistencia::EncabezadoInvalido;
        }

        const std::streamoff posicion =
            static_cast<std::streamoff>(sizeof(ArchivoHeader)) +
            static_cast<std::streamoff>(indiceBaseCero) *
                static_cast<std::streamoff>(sizeof(Registro));

        std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
        if (!archivo.is_open()) {
            return ResultadoPersistencia::ArchivoNoDisponible;
        }
        archivo.seekp(posicion, std::ios::beg);
        if (!archivo) {
            return ResultadoPersistencia::ErrorEscritura;
        }
        archivo.write(reinterpret_cast<const char*>(&registro), sizeof(Registro));
        archivo.flush();
        if (!archivo) {
            return ResultadoPersistencia::ErrorEscritura;
        }
        archivo.close();
        if (archivo.fail()) {
            return ResultadoPersistencia::ErrorEscritura;
        }

        if (deltaActivos != 0) {
            header.registrosActivos = nuevosActivos;
            return escribirHeader(ruta, header);
        }
        return ResultadoPersistencia::Correcto;
    }

    template <typename Registro>
    static ResultadoPersistencia leerRegistroUnico(const char* ruta, Registro& registro) {
        static_assert(std::is_trivially_copyable<Registro>::value,
                      "Registro debe ser trivially copyable para E/S binaria");
        if (ruta == nullptr || ruta[0] == '\0') {
            return ResultadoPersistencia::ParametrosInvalidos;
        }

        std::ifstream archivo(ruta, std::ios::in | std::ios::binary);
        if (!archivo.is_open()) {
            return ResultadoPersistencia::ArchivoNoDisponible;
        }

        archivo.read(reinterpret_cast<char*>(&registro), sizeof(Registro));
        if (!archivo) {
            return ResultadoPersistencia::ErrorLectura;
        }
        archivo.seekg(0, std::ios::end);
        if (!archivo || archivo.tellg() != static_cast<std::streamoff>(sizeof(Registro))) {
            return ResultadoPersistencia::RegistroInconsistente;
        }
        return ResultadoPersistencia::Correcto;
    }

    template <typename Registro>
    static ResultadoPersistencia escribirRegistroUnico(const char* ruta, const Registro& registro) {
        static_assert(std::is_trivially_copyable<Registro>::value,
                      "Registro debe ser trivially copyable para E/S binaria");
        if (ruta == nullptr || ruta[0] == '\0') {
            return ResultadoPersistencia::ParametrosInvalidos;
        }

        std::ofstream archivo(ruta, std::ios::out | std::ios::binary | std::ios::trunc);
        if (!archivo.is_open()) {
            return ResultadoPersistencia::ArchivoNoDisponible;
        }
        archivo.write(reinterpret_cast<const char*>(&registro), sizeof(Registro));
        archivo.flush();
        if (!archivo) {
            return ResultadoPersistencia::ErrorEscritura;
        }
        archivo.close();
        return archivo.fail() ? ResultadoPersistencia::ErrorEscritura
                              : ResultadoPersistencia::Correcto;
    }
};

#endif 