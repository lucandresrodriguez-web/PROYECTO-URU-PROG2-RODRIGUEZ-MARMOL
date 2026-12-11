#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>

#include "interfaz/interfaz.hpp"
#include "mecanicos/OperacionesMecanicos.hpp"
#include "ordenes/OrdenesModelos.hpp"
#include "ordenes/OperacionesOrdenes.hpp"
#include "persistencia/Persistencia.hpp"
#include "persistencia/ResultadoArchivoDetalles.hpp"
#include "repuestos/OperacionesRepuestos.hpp"
#include "taller/OperacionesTaller.hpp"
#include "taller/taller.hpp"
#include "utilidades/formato.hpp"
#include "utilidades/validaciones.hpp"
#include "vehiculos/OperacionesVehiculos.hpp"

struct SistemaTaller {
    Taller taller;
};

const char* ARCHIVO_VEHICULOS = "datos/vehiculos.bin";
const char* ARCHIVO_MECANICOS = "datos/mecanicos.bin";
const char* ARCHIVO_REPUESTOS = "datos/repuestos.bin";
const char* ARCHIVO_ORDENES   = "datos/ordenes.bin";
const char* ARCHIVO_DETALLES  = "datos/detalles.bin";
const char* ARCHIVO_TALLER    = "datos/taller.bin";

bool entradaConSaltoPendiente = false;

void limpiarTerminal() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void pausarParaContinuar() {
    std::cout << "\nPresione Enter para volver al menu..." << std::endl;
    if (entradaConSaltoPendiente) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        entradaConSaltoPendiente = false;
    }
    std::cin.get();
}

bool confirmarAccion(const char* mensaje) {
    char respuesta = '\0';
    while (true) {
        std::cout << mensaje << " (S/N): ";
        if (!(std::cin >> respuesta)) {
            if (std::cin.eof()) {
                return false;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            entradaConSaltoPendiente = false;
            continue;
        }
        entradaConSaltoPendiente = true;
        respuesta = static_cast<char>(
            std::toupper(static_cast<unsigned char>(respuesta)));
        if (respuesta == 'S') {
            return true;
        }
        if (respuesta == 'N') {
            return false;
        }
        std::cout << "[!] Responda S o N." << std::endl;
    }
}

namespace {

ResultadoPersistencia prepararArchivosEntidades() {
    ResultadoPersistencia res = OperacionesVehiculo::inicializarArchivo(ARCHIVO_VEHICULOS);
    if (res != ResultadoPersistencia::Correcto) {
        return res;
    }

    res = OperacionesMecanico::inicializarArchivo(ARCHIVO_MECANICOS);
    if (res != ResultadoPersistencia::Correcto) {
        return res;
    }

    res = OperacionesRepuesto::inicializarArchivo(ARCHIVO_REPUESTOS);
    if (res != ResultadoPersistencia::Correcto) {
        return res;
    }

    res = GestorArchivos::asegurarArchivoConHeader(ARCHIVO_ORDENES);
    if (res != ResultadoPersistencia::Correcto) {
        return res;
    }

    res = GestorArchivos::asegurarArchivoConHeader(ARCHIVO_DETALLES);
    if (res != ResultadoPersistencia::Correcto) {
        return res;
    }

    return ResultadoPersistencia::Correcto;
}

} // namespace

int main() {
    SistemaTaller sistema{};
    Taller taller{};

    const ResultadoPersistencia estadoTaller =
        OperacionesTaller::cargarTaller(ARCHIVO_TALLER, taller);

    if (estadoTaller == ResultadoPersistencia::Correcto) {
        std::cout << "[OK] Datos del taller cargados desde disco ("
                  << taller.getNombre() << ")." << std::endl;
    } else if (estadoTaller == ResultadoPersistencia::ArchivoNoDisponible) {
        char nombre[100] = {};
        char rif[20] = {};
        char direccion[200] = {};
        char telefono[20] = {};

        if (!Interfaz::capturarDatosTaller(
                nombre, sizeof(nombre),
                rif, sizeof(rif),
                direccion, sizeof(direccion),
                telefono, sizeof(telefono))) {
            std::cout << "[!] No se pudieron capturar los datos del taller." << std::endl;
            return 1;
        }

        if (!taller.setNombre(nombre) ||
            !taller.setRif(rif) ||
            !taller.setDireccion(direccion) ||
            !taller.setTelefono(telefono)) {
            std::cout << "[!] Los datos ingresados del taller no son validos." << std::endl;
            return 1;
        }

        const std::time_t ahora = std::time(nullptr);
        taller.establecerFechasCreacionModificacion(ahora, ahora);

        const ResultadoPersistencia estadoGuardado =
            OperacionesTaller::guardarTaller(ARCHIVO_TALLER, taller, ahora);
        if (estadoGuardado == ResultadoPersistencia::Correcto) {
            std::cout << "[OK] Archivo taller.bin creado exitosamente." << std::endl;
        } else {
            std::cout << "[!] No se pudo guardar taller.bin." << std::endl;
            return 1;
        }
    } else {
        std::cout << "[!] taller.bin esta danado o no se pudo leer." << std::endl;
        return 1;
    }

    sistema.taller = taller;

    const ResultadoPersistencia estadoArchivos = prepararArchivosEntidades();
    if (estadoArchivos != ResultadoPersistencia::Correcto) {
        std::cout << "[!] No se pudieron inicializar los archivos de datos." << std::endl;
        return 1;
    }

    Interfaz::iniciar(&sistema, sistema.taller.getNombre());
    return 0;
}