#include "interfaz.hpp"

#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../persistencia/Persistencia.hpp"
#include "../persistencia/ResultadoArchivoDetalles.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../utilidades/formato.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"

#include <algorithm>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <vector>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

using namespace std;

extern bool entradaConSaltoPendiente;

void limpiarTerminal();
void pausarParaContinuar();
bool confirmarAccion(const char* mensaje);

namespace {

const char* const RUTA_VEHICULOS = "datos/vehiculos.bin";
const char* const RUTA_MECANICOS = "datos/mecanicos.bin";
const char* const RUTA_REPUESTOS = "datos/repuestos.bin";

void mostrarDetalleOrdenInterfaz(const OrdenServicio& orden);

bool leerTexto(const char* prompt, char* destino, size_t capacidad) {
    if (destino == nullptr || capacidad == 0) return false;
    if (entradaConSaltoPendiente) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        entradaConSaltoPendiente = false;
    }

    cout << prompt;
    if (cin.getline(destino, static_cast<streamsize>(capacidad))) return true;
    if (cin.eof()) return false;

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "[!] El texto ingresado es demasiado largo." << endl;
    return false;
}

template <typename T>
bool leerNumero(const char* prompt, T& valor) {
    if (prompt != nullptr) cout << prompt;
    if (!(cin >> valor)) {
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        entradaConSaltoPendiente = false;
        cout << "[!] Ingrese un valor numerico valido." << endl;
        return false;
    }
    entradaConSaltoPendiente = true;
    return true;
}

bool obtenerFechaActual(char* destino, size_t capacidad) {
    if (destino == nullptr || capacidad < 11) return false;
    Formatos::formatearFechaCorta(time(nullptr), destino, capacidad);
    return destino[0] != '\0';
}

const char* mensajeResultadoOrden(ResultadoArchivoDetalles resultado) {
    switch (resultado) {
        case ResultadoArchivoDetalles::Correcto: return "Correcto";
        case ResultadoArchivoDetalles::ArchivoNoDisponible: return "Archivo no disponible";
        case ResultadoArchivoDetalles::EncabezadoInvalido: return "Encabezado invalido";
        case ResultadoArchivoDetalles::IdInvalido: return "ID invalido";
        case ResultadoArchivoDetalles::ParametrosInvalidos: return "Datos invalidos";
        case ResultadoArchivoDetalles::RegistroInconsistente: return "Registro inconsistente";
        case ResultadoArchivoDetalles::RegistroNoEncontrado: return "Registro no encontrado";
        case ResultadoArchivoDetalles::ErrorLectura: return "Error al leer el archivo";
        case ResultadoArchivoDetalles::ErrorEscritura: return "Error al escribir el archivo";
    }
    return "Resultado desconocido";
}

const char* mensajeResultado(ResultadoPersistencia resultado) {
    switch (resultado) {
        case ResultadoPersistencia::Correcto: return "Correcto";
        case ResultadoPersistencia::ArchivoNoDisponible: return "Archivo no disponible";
        case ResultadoPersistencia::EncabezadoInvalido: return "Encabezado invalido";
        case ResultadoPersistencia::IdInvalido: return "ID invalido";
        case ResultadoPersistencia::ParametrosInvalidos: return "Datos invalidos o duplicados";
        case ResultadoPersistencia::RegistroInconsistente: return "Registro inconsistente";
        case ResultadoPersistencia::RegistroNoEncontrado: return "Registro no encontrado";
        case ResultadoPersistencia::ErrorLectura: return "Error al leer el archivo";
        case ResultadoPersistencia::ErrorEscritura: return "Error al escribir el archivo";
    }
    return "Resultado desconocido";
}

void mostrarResultado(const char* accion, ResultadoPersistencia resultado) {
    if (resultado == ResultadoPersistencia::Correcto) {
        cout << "[OK] " << accion << " correctamente." << endl;
    } else {
        cout << "[!] No se pudo " << accion << ": "
             << mensajeResultado(resultado) << "." << endl;
    }
}

bool cargarVehiculos(vector<Vehiculo>& vehiculos, bool soloActivos = true) {
    const ResultadoPersistencia resultado =
        OperacionesVehiculo::listarVehiculos(RUTA_VEHICULOS, vehiculos, soloActivos);
    if (resultado != ResultadoPersistencia::Correcto) {
        mostrarResultado("consultar vehiculos", resultado);
        return false;
    }
    return true;
}

bool cargarMecanicos(vector<Mecanico>& mecanicos, bool soloActivos = true) {
    const ResultadoPersistencia resultado =
        OperacionesMecanico::listarMecanicos(RUTA_MECANICOS, mecanicos, soloActivos);
    if (resultado != ResultadoPersistencia::Correcto) {
        mostrarResultado("consultar mecanicos", resultado);
        return false;
    }
    return true;
}

bool cargarRepuestos(vector<Repuesto>& repuestos, bool soloActivos = true) {
    const ResultadoPersistencia resultado =
        OperacionesRepuesto::listarRepuestos(RUTA_REPUESTOS, repuestos, soloActivos);
    if (resultado != ResultadoPersistencia::Correcto) {
        mostrarResultado("consultar repuestos", resultado);
        return false;
    }
    return true;
}

bool cargarOrdenes(vector<OrdenServicio>& ordenes, bool soloActivas = true) {
    const ResultadoArchivoDetalles resultado =
        OperacionesOrdenes::listarOrdenes(ordenes, soloActivas);
    if (resultado != ResultadoArchivoDetalles::Correcto) {
        cout << "[!] No se pudieron consultar las ordenes: "
             << mensajeResultadoOrden(resultado) << "." << endl;
        return false;
    }
    return true;
}

bool cargarDetalles(vector<DetalleArchivo>& detalles, bool soloActivos = true) {
    const ResultadoArchivoDetalles resultado =
        OperacionesOrdenes::listarDetalles(detalles, soloActivos);
    if (resultado != ResultadoArchivoDetalles::Correcto) {
        cout << "[!] No se pudieron consultar los detalles: "
             << mensajeResultadoOrden(resultado) << "." << endl;
        return false;
    }
    return true;
}

template <typename T>
bool contieneId(const vector<T>& registros, int id) {
    for (size_t i = 0; i < registros.size(); ++i) {
        if (registros[i].getId() == id) return true;
    }
    return false;
}

void mostrarVehiculo(const Vehiculo& vehiculo) {
    cout << "\nID: " << vehiculo.getId()
         << "\nPlaca: " << vehiculo.getPlaca()
         << "\nMarca: " << vehiculo.getMarca()
         << "\nModelo: " << vehiculo.getModelo()
         << "\nAnio: " << vehiculo.getAnio()
         << "\nKilometraje: " << vehiculo.getKilometraje()
         << "\nPropietario: " << vehiculo.getNombrePropietario()
         << "\nCedula: " << vehiculo.getCedulaPropietario()
         << "\nTelefono: " << vehiculo.getTelefonoPropietario()
         << "\nFecha de registro: " << vehiculo.getFechaRegistro()
         << endl;
}

void mostrarMecanico(const Mecanico& mecanico) {
    cout << "\nID: " << mecanico.getId()
         << "\nNombre: " << mecanico.getNombre()
         << "\nCedula: " << mecanico.getCedula()
         << "\nEspecialidad: " << mecanico.getEspecialidad()
         << "\nFecha de ingreso: " << mecanico.getFechaIngreso()
         << endl;
}

void mostrarRepuesto(const Repuesto& repuesto) {
    cout << "\nID: " << repuesto.getId()
         << "\nCodigo: " << repuesto.getCodigo()
         << "\nNombre: " << repuesto.getNombre()
         << "\nMarca: " << repuesto.getMarca()
         << "\nPrecio: " << repuesto.getPrecio()
         << "\nStock: " << repuesto.getStock()
         << "\nStock minimo: " << repuesto.getStockMinimo()
         << "\nFecha de registro: " << repuesto.getFechaRegistro()
         << endl;
}

}

bool Interfaz::capturarDatosTaller(
    char* nombre,
    size_t capacidadNombre,
    char* rif,
    size_t capacidadRif,
    char* direccion,
    size_t capacidadDireccion,
    char* telefono,
    size_t capacidadTelefono) {
    cout << "\n[!] Primer arranque detectado. Ingrese los datos del taller:\n";
    return leerTexto("Nombre del taller: ", nombre, capacidadNombre) &&
           leerTexto("RIF: ", rif, capacidadRif) &&
           leerTexto("Direccion: ", direccion, capacidadDireccion) &&
           leerTexto("Telefono: ", telefono, capacidadTelefono);
}

void Interfaz::iniciar(SistemaTaller* sistema, const char* nombreTaller) {
    int opcion = -1;
    bool salir = false;
    while (!salir) {
        limpiarTerminal();

        vector<Vehiculo> vehiculos;
        vector<Mecanico> mecanicos;
        vector<Repuesto> repuestos;
        const ResultadoPersistencia lecturaVehiculos =
            OperacionesVehiculo::listarVehiculos(RUTA_VEHICULOS, vehiculos);
        const ResultadoPersistencia lecturaMecanicos =
            OperacionesMecanico::listarMecanicos(RUTA_MECANICOS, mecanicos);
        const ResultadoPersistencia lecturaRepuestos =
            OperacionesRepuesto::listarRepuestos(RUTA_REPUESTOS, repuestos);
        const bool archivosRequeridosDisponibles =
            lecturaVehiculos == ResultadoPersistencia::Correcto &&
            lecturaMecanicos == ResultadoPersistencia::Correcto &&
            lecturaRepuestos == ResultadoPersistencia::Correcto;
        const bool puedeGestionarOrdenes = archivosRequeridosDisponibles &&
            !vehiculos.empty() && !mecanicos.empty() && !repuestos.empty();

        if (!puedeGestionarOrdenes) {
            if (!archivosRequeridosDisponibles) {
                cout << "[!] No se pudo verificar los archivos requeridos para gestionar ordenes."
                     << endl;
            } else {
                cout << "[!] Registre al menos un vehiculo, mecanico y repuesto activo "
                     << "para habilitar Ordenes de servicio." << endl;
            }
        }

        cout << "\n=== " << nombreTaller << " ===\n"
             << "1. Vehiculos\n2. Mecanicos\n3. Repuestos\n";
        if (puedeGestionarOrdenes) cout << "4. Ordenes de servicio\n";
        cout << "5. Reportes\n6. Mantenimiento\n0. Salir\nOpcion: ";
        if (!(cin >> opcion)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            entradaConSaltoPendiente = false;
            cout << "[!] Ingrese un numero." << endl;
            continue;
        }
        entradaConSaltoPendiente = true;
        switch (opcion) {
            case 1: menuVehiculos(sistema); break;
            case 2: menuMecanicos(sistema); break;
            case 3: menuRepuestos(sistema); break;
            case 4:
                if (puedeGestionarOrdenes) {
                    menuOrdenes(sistema);
                } else {
                    cout << "[!] Registre al menos un vehiculo, mecanico y repuesto activo "
                         << "para gestionar ordenes." << endl;
                    pausarParaContinuar();
                }
                break;
            case 5: menuReportes(sistema); break;
            case 6: menuMantenimiento(sistema); break;
            case 0: salir = confirmarAccion("Salir del sistema"); break;
            default: cout << "[!] Opcion invalida." << endl;
        }
    }
}

void Interfaz::menuVehiculos(SistemaTaller* sistema) {
    int opcion = -1;
    while (opcion != 0) {
        limpiarTerminal();
        vector<Vehiculo> vehiculos;
        if (!cargarVehiculos(vehiculos, false)) {
            pausarParaContinuar();
            return;
        }

        int activos = 0;
        for (size_t i = 0; i < vehiculos.size(); ++i) {
            if (!vehiculos[i].isEliminado()) ++activos;
        }

        cout << "\n--- VEHICULOS ---\n1. Registrar\n";
        if (!vehiculos.empty()) cout << "2. Buscar\n";
        if (activos > 0) cout << "3. Actualizar\n4. Eliminar\n5. Listar\n";
        cout << "0. Volver\nOpcion: ";
        if (!leerNumero(nullptr, opcion)) {
            pausarParaContinuar();
            continue;
        }
        if ((opcion == 2 && vehiculos.empty()) ||
            (opcion >= 3 && opcion <= 5 && activos == 0)) {
            cout << "[!] Opcion no disponible." << endl;
            continue;
        }
        switch (opcion) {
            case 1: menuRegistrarVehiculo(sistema); pausarParaContinuar(); break;
            case 2: menuBuscarVehiculo(sistema); pausarParaContinuar(); break;
            case 3: menuActualizarVehiculo(sistema); pausarParaContinuar(); break;
            case 4: menuEliminarVehiculo(sistema); pausarParaContinuar(); break;
            case 5: menuListarVehiculos(sistema); pausarParaContinuar(); break;
            case 0: break;
            default: cout << "[!] Opcion invalida." << endl;
        }
    }
}

void Interfaz::menuRegistrarVehiculo(SistemaTaller* sistema) {
    (void)sistema;
    char placa[10] = {};
    char marca[50] = {};
    char modelo[50] = {};
    char nombre[100] = {};
    char cedula[20] = {};
    char telefono[20] = {};
    char fechaRegistro[11] = {};
    int anio = 0;
    int kilometraje = 0;

    if (!leerTexto("Placa: ", placa, sizeof(placa)) ||
        !leerTexto("Marca: ", marca, sizeof(marca)) ||
        !leerTexto("Modelo: ", modelo, sizeof(modelo)) ||
        !leerNumero("Anio: ", anio) ||
        !leerNumero("Kilometraje: ", kilometraje) ||
        !leerTexto("Nombre del propietario: ", nombre, sizeof(nombre)) ||
        !leerTexto("Cedula del propietario: ", cedula, sizeof(cedula)) ||
        !leerTexto("Telefono del propietario: ", telefono, sizeof(telefono)) ||
        !obtenerFechaActual(fechaRegistro, sizeof(fechaRegistro))) {
        cout << "[!] No se pudieron leer todos los datos del vehiculo." << endl;
        return;
    }

    Vehiculo vehiculo(
        placa, marca, modelo, anio, kilometraje, nombre, cedula, telefono, fechaRegistro);
    if (!vehiculo.estaCompleto()) {
        cout << "[!] Los datos ingresados no son validos." << endl;
        return;
    }
    const time_t ahora = time(nullptr);
    vehiculo.setFechaCreacion(ahora);
    vehiculo.setFechaUltimaModificacion(ahora);
    if (!confirmarAccion("Registrar vehiculo")) return;
    mostrarResultado(
        "registrar el vehiculo",
        OperacionesVehiculo::registrarVehiculo(RUTA_VEHICULOS, vehiculo));
}

void Interfaz::menuBuscarVehiculo(SistemaTaller* sistema) {
    (void)sistema;
    char placa[10] = {};
    if (!leerTexto("Placa del vehiculo: ", placa, sizeof(placa))) return;
    Vehiculo vehiculo;
    const ResultadoPersistencia resultado =
        OperacionesVehiculo::buscarPorPlaca(RUTA_VEHICULOS, placa, vehiculo);
    if (resultado != ResultadoPersistencia::Correcto) {
        mostrarResultado("buscar el vehiculo", resultado);
        return;
    }
    mostrarVehiculo(vehiculo);
}

void Interfaz::menuActualizarVehiculo(SistemaTaller* sistema) {
    (void)sistema;
    int id = 0;
    if (!leerNumero("ID del vehiculo: ", id)) return;
    Vehiculo actual;
    ResultadoPersistencia resultado =
        OperacionesVehiculo::buscarPorId(RUTA_VEHICULOS, id, actual);
    if (resultado != ResultadoPersistencia::Correcto) {
        mostrarResultado("buscar el vehiculo", resultado);
        return;
    }

    char placa[10] = {};
    char marca[50] = {};
    char modelo[50] = {};
    char nombre[100] = {};
    char cedula[20] = {};
    char telefono[20] = {};
    int anio = 0;
    int kilometraje = 0;
    if (!leerTexto("Nueva placa: ", placa, sizeof(placa)) ||
        !leerTexto("Nueva marca: ", marca, sizeof(marca)) ||
        !leerTexto("Nuevo modelo: ", modelo, sizeof(modelo)) ||
        !leerNumero("Nuevo anio: ", anio) ||
        !leerNumero("Nuevo kilometraje: ", kilometraje) ||
        !leerTexto("Nuevo propietario: ", nombre, sizeof(nombre)) ||
        !leerTexto("Nueva cedula: ", cedula, sizeof(cedula)) ||
        !leerTexto("Nuevo telefono: ", telefono, sizeof(telefono))) {
        cout << "[!] No se pudieron leer todos los datos." << endl;
        return;
    }

    Vehiculo actualizado(
        placa, marca, modelo, anio, kilometraje, nombre, cedula, telefono,
        actual.getFechaRegistro());
    if (!actualizado.estaCompleto()) {
        cout << "[!] Los datos ingresados no son validos." << endl;
        return;
    }
    actualizado.setFechaCreacion(actual.getFechaCreacion());
    actualizado.setFechaUltimaModificacion(time(nullptr));
    if (!confirmarAccion("Guardar cambios del vehiculo")) return;
    resultado = OperacionesVehiculo::actualizarVehiculo(RUTA_VEHICULOS, id, actualizado);
    mostrarResultado("actualizar el vehiculo", resultado);
}

void Interfaz::menuEliminarVehiculo(SistemaTaller* sistema) {
    (void)sistema;
    int id = 0;
    if (!leerNumero("ID del vehiculo: ", id)) return;
    if (!confirmarAccion("Eliminar vehiculo")) return;
    mostrarResultado(
        "eliminar el vehiculo",
        OperacionesVehiculo::eliminarLogicoPorId(RUTA_VEHICULOS, id));
}

void Interfaz::menuListarVehiculos(SistemaTaller* sistema) {
    (void)sistema;
    vector<Vehiculo> vehiculos;
    if (!cargarVehiculos(vehiculos)) return;
    if (vehiculos.empty()) {
        cout << "[!] No hay vehiculos activos." << endl;
        return;
    }
    for (size_t i = 0; i < vehiculos.size(); ++i) {
        cout << "\n------------------------------";
        mostrarVehiculo(vehiculos[i]);
    }
}

void Interfaz::menuMecanicos(SistemaTaller* sistema) {
    int opcion = -1;
    while (opcion != 0) {
        limpiarTerminal();
        vector<Mecanico> mecanicos;
        if (!cargarMecanicos(mecanicos, false)) {
            pausarParaContinuar();
            return;
        }
        int activos = 0;
        for (size_t i = 0; i < mecanicos.size(); ++i) {
            if (!mecanicos[i].isEliminado()) ++activos;
        }

        cout << "\n--- MECANICOS ---\n1. Registrar\n";
        if (!mecanicos.empty()) cout << "2. Listar\n";
        if (activos > 0) cout << "3. Eliminar\n";
        cout << "0. Volver\nOpcion: ";
        if (!leerNumero(nullptr, opcion)) {
            pausarParaContinuar();
            continue;
        }
        if ((opcion == 2 && mecanicos.empty()) || (opcion == 3 && activos == 0)) {
            cout << "[!] Opcion no disponible." << endl;
            continue;
        }
        switch (opcion) {
            case 1: menuRegistrarMecanico(sistema); pausarParaContinuar(); break;
            case 2: menuListarMecanico(sistema); pausarParaContinuar(); break;
            case 3: menuEliminarMecanico(sistema); pausarParaContinuar(); break;
            case 0: break;
            default: cout << "[!] Opcion invalida." << endl;
        }
    }
}

void Interfaz::menuRegistrarMecanico(SistemaTaller* sistema) {
    (void)sistema;
    char nombre[100] = {};
    char cedula[20] = {};
    char especialidad[20] = {};
    char fechaIngreso[11] = {};
    if (!leerTexto("Nombre: ", nombre, sizeof(nombre)) ||
        !leerTexto("Cedula: ", cedula, sizeof(cedula)) ||
        !leerTexto("Especialidad: ", especialidad, sizeof(especialidad)) ||
        !obtenerFechaActual(fechaIngreso, sizeof(fechaIngreso))) {
        cout << "[!] No se pudieron leer todos los datos del mecanico." << endl;
        return;
    }
    const time_t ahora = time(nullptr);
    Mecanico mecanico(
        0, nombre, cedula, especialidad, fechaIngreso, false, ahora, ahora);
    if (!mecanico.estaCompleto()) {
        cout << "[!] Los datos ingresados no son validos." << endl;
        return;
    }
    if (!confirmarAccion("Registrar mecanico")) return;
    mostrarResultado(
        "registrar el mecanico",
        OperacionesMecanico::registrarMecanico(RUTA_MECANICOS, mecanico));
}

void Interfaz::menuListarMecanico(SistemaTaller* sistema) {
    (void)sistema;
    vector<Mecanico> mecanicos;
    if (!cargarMecanicos(mecanicos)) return;
    if (mecanicos.empty()) {
        cout << "[!] No hay mecanicos activos." << endl;
        return;
    }
    for (size_t i = 0; i < mecanicos.size(); ++i) {
        cout << "\n------------------------------";
        mostrarMecanico(mecanicos[i]);
    }
}

void Interfaz::menuEliminarMecanico(SistemaTaller* sistema) {
    (void)sistema;
    int id = 0;
    if (!leerNumero("ID del mecanico: ", id)) return;
    if (!confirmarAccion("Eliminar mecanico")) return;
    mostrarResultado(
        "eliminar el mecanico",
        OperacionesMecanico::eliminarLogicoPorId(RUTA_MECANICOS, id));
}

void Interfaz::menuRepuestos(SistemaTaller* sistema) {
    int opcion = -1;
    while (opcion != 0) {
        limpiarTerminal();
        vector<Repuesto> repuestos;
        if (!cargarRepuestos(repuestos, false)) {
            pausarParaContinuar();
            return;
        }
        int activos = 0;
        for (size_t i = 0; i < repuestos.size(); ++i) {
            if (!repuestos[i].isEliminado()) ++activos;
        }

        cout << "\n--- REPUESTOS ---\n1. Registrar\n";
        if (activos > 0) {
            cout << "2. Buscar\n3. Entrada de mercancia\n4. Cambiar precio\n"
                 << "5. Eliminar\n6. Listar\n";
        }
        cout << "0. Volver\nOpcion: ";
        if (!leerNumero(nullptr, opcion)) {
            pausarParaContinuar();
            continue;
        }
        if (activos == 0 && opcion != 0 && opcion != 1) {
            cout << "[!] Opcion no disponible." << endl;
            continue;
        }
        switch (opcion) {
            case 1: menuRegistrarRepuesto(sistema); pausarParaContinuar(); break;
            case 2: menuBuscarRepuesto(sistema); pausarParaContinuar(); break;
            case 3: menuEntradaMercancia(sistema); pausarParaContinuar(); break;
            case 4: menuCambiarPrecio(sistema); pausarParaContinuar(); break;
            case 5: menuEliminarRepuesto(sistema); pausarParaContinuar(); break;
            case 6: menuListarRepuestos(sistema); pausarParaContinuar(); break;
            case 0: break;
            default: cout << "[!] Opcion invalida." << endl;
        }
    }
}

void Interfaz::menuRegistrarRepuesto(SistemaTaller* sistema) {
    (void)sistema;
    char codigo[20] = {};
    char nombre[100] = {};
    char marca[50] = {};
    char fechaRegistro[11] = {};
    float precio = 0.0f;
    int stock = 0;
    int stockMinimo = 0;
    if (!leerTexto("Codigo: ", codigo, sizeof(codigo)) ||
        !leerTexto("Nombre: ", nombre, sizeof(nombre)) ||
        !leerTexto("Marca: ", marca, sizeof(marca)) ||
        !leerNumero("Precio: ", precio) ||
        !leerNumero("Stock inicial: ", stock) ||
        !leerNumero("Stock minimo: ", stockMinimo) ||
        !obtenerFechaActual(fechaRegistro, sizeof(fechaRegistro))) {
        cout << "[!] No se pudieron leer todos los datos del repuesto." << endl;
        return;
    }
    const time_t ahora = time(nullptr);
    Repuesto repuesto(
        0, codigo, nombre, marca, precio, stock, stockMinimo, fechaRegistro,
        false, ahora, ahora);
    if (!repuesto.estaCompleto()) {
        cout << "[!] Los datos ingresados no son validos." << endl;
        return;
    }
    if (!confirmarAccion("Registrar repuesto")) return;
    mostrarResultado(
        "registrar el repuesto",
        OperacionesRepuesto::registrarRepuesto(RUTA_REPUESTOS, repuesto));
}

void Interfaz::menuBuscarRepuesto(SistemaTaller* sistema) {
    (void)sistema;
    char codigo[20] = {};
    if (!leerTexto("Codigo del repuesto: ", codigo, sizeof(codigo))) return;
    Repuesto repuesto;
    const ResultadoPersistencia resultado =
        OperacionesRepuesto::buscarPorCodigo(RUTA_REPUESTOS, codigo, repuesto);
    if (resultado != ResultadoPersistencia::Correcto) {
        mostrarResultado("buscar el repuesto", resultado);
        return;
    }
    mostrarRepuesto(repuesto);
}

void Interfaz::menuEntradaMercancia(SistemaTaller* sistema) {
    (void)sistema;
    int id = 0;
    int cantidad = 0;
    if (!leerNumero("ID del repuesto: ", id) ||
        !leerNumero("Cantidad que ingresa: ", cantidad)) return;
    if (cantidad <= 0) {
        cout << "[!] La cantidad debe ser mayor que cero." << endl;
        return;
    }
    if (!confirmarAccion("Registrar entrada de mercancia")) return;
    mostrarResultado(
        "registrar la entrada",
        OperacionesRepuesto::ajustarStockPorId(
            RUTA_REPUESTOS, id, cantidad, time(nullptr)));
}

void Interfaz::menuCambiarPrecio(SistemaTaller* sistema) {
    (void)sistema;
    int id = 0;
    float precio = 0.0f;
    if (!leerNumero("ID del repuesto: ", id) ||
        !leerNumero("Nuevo precio: ", precio)) return;
    Repuesto repuesto;
    ResultadoPersistencia resultado =
        OperacionesRepuesto::buscarPorId(RUTA_REPUESTOS, id, repuesto);
    if (resultado != ResultadoPersistencia::Correcto) {
        mostrarResultado("buscar el repuesto", resultado);
        return;
    }
    if (!repuesto.setPrecio(precio)) {
        cout << "[!] El precio debe ser valido y mayor que cero." << endl;
        return;
    }
    if (!confirmarAccion("Cambiar precio")) return;
    resultado = OperacionesRepuesto::actualizarRepuesto(RUTA_REPUESTOS, id, repuesto);
    mostrarResultado("cambiar el precio", resultado);
}

void Interfaz::menuEliminarRepuesto(SistemaTaller* sistema) {
    (void)sistema;
    int id = 0;
    if (!leerNumero("ID del repuesto: ", id)) return;
    if (!confirmarAccion("Eliminar repuesto")) return;
    mostrarResultado(
        "eliminar el repuesto",
        OperacionesRepuesto::eliminarLogicoPorId(
            RUTA_REPUESTOS, id, time(nullptr)));
}

void Interfaz::menuListarRepuestos(SistemaTaller* sistema) {
    (void)sistema;
    vector<Repuesto> repuestos;
    if (!cargarRepuestos(repuestos)) return;
    if (repuestos.empty()) {
        cout << "[!] No hay repuestos activos." << endl;
        return;
    }
    for (size_t i = 0; i < repuestos.size(); ++i) {
        cout << "\n------------------------------";
        mostrarRepuesto(repuestos[i]);
        if (repuestos[i].bajoStock()) {
            cout << "[!] Repuesto con stock bajo." << endl;
        }
    }
}

void Interfaz::menuOrdenes(SistemaTaller* sistema) {
    vector<Vehiculo> vehiculos;
    vector<Mecanico> mecanicos;
    const bool puedeAbrirOrden =
        cargarVehiculos(vehiculos) && !vehiculos.empty() &&
        cargarMecanicos(mecanicos) && !mecanicos.empty();

    int opcion = -1;
    while (opcion != 0) {
        limpiarTerminal();
        ArchivoHeader headerOrdenes{};
        const ResultadoArchivoDetalles lecturaOrdenes =
            OperacionesOrdenes::leerHeaderOrdenes(headerOrdenes);
        if (lecturaOrdenes != ResultadoArchivoDetalles::Correcto) {
            cout << "[!] No se pudo consultar ordenes.bin: "
                 << mensajeResultadoOrden(lecturaOrdenes) << "." << endl;
            pausarParaContinuar();
            return;
        }

        cout << "\n--- ORDENES DE SERVICIO ---\n";
        if (puedeAbrirOrden) cout << "1. Abrir orden\n";
        if (headerOrdenes.registrosActivos > 0) {
            cout << "2. Agregar repuesto\n3. Quitar repuesto\n4. Cerrar orden\n"
                 << "5. Anular orden\n6. Ver detalle\n7. Listar ordenes\n";
        }
        cout << "0. Volver\nOpcion: ";
        if (!leerNumero(nullptr, opcion)) {
            pausarParaContinuar();
            continue;
        }
        if ((opcion == 1 && !puedeAbrirOrden) ||
            (headerOrdenes.registrosActivos == 0 && opcion > 1 && opcion < 8)) {
            cout << "[!] Opcion no disponible." << endl;
            continue;
        }
        switch (opcion) {
            case 1: menuAbrirOrden(sistema); pausarParaContinuar(); break;
            case 2: menuAgregarRepuestoAOrden(sistema); pausarParaContinuar(); break;
            case 3: menuQuitarRepuestoDeOrden(sistema); pausarParaContinuar(); break;
            case 4: menuCerrarOrden(sistema); pausarParaContinuar(); break;
            case 5: menuAnularOrden(sistema); pausarParaContinuar(); break;
            case 6: menuVerDetalleOrden(sistema); pausarParaContinuar(); break;
            case 7: menuListarOrdenes(sistema); pausarParaContinuar(); break;
            case 0: break;
            default: cout << "[!] Opcion invalida." << endl;
        }
    }
}

void Interfaz::menuAbrirOrden(SistemaTaller* sistema) {
    limpiarTerminal();
    int idVehiculo = 0;
    int idMecanico = 0;
    int kilometraje = 0;
    char descripcion[200] = {};
    char fecha[11] = {};

    cout << "\n--- ABRIR NUEVA ORDEN DE SERVICIO ---\n";
    if (!leerNumero("ID del vehiculo (0 para volver): ", idVehiculo) ||
        idVehiculo == 0) return;
    if (!leerNumero("ID del mecanico (0 para volver): ", idMecanico) ||
        idMecanico == 0) return;
    if (!leerTexto("Descripcion de la falla (0 para volver): ",
                   descripcion, sizeof(descripcion)) ||
        strcmp(descripcion, "0") == 0) return;
    if (!leerNumero("Kilometraje de ingreso (0 para volver): ", kilometraje) ||
        kilometraje == 0) return;
    if (!obtenerFechaActual(fecha, sizeof(fecha))) {
        cout << "[!] No se pudo obtener la fecha actual." << endl;
        return;
    }
    if (!confirmarAccion("Abrir orden")) return;

    int idOrden = 0;
    const ResultadoArchivoDetalles resultado = OperacionesOrdenes::abrirOrden(
        sistema, idVehiculo, idMecanico, descripcion, kilometraje, fecha, idOrden);
    if (resultado != ResultadoArchivoDetalles::Correcto) {
        cout << "[!] No se pudo abrir la orden: "
             << mensajeResultadoOrden(resultado) << "." << endl;
        return;
    }
    cout << "[OK] Orden abierta con ID " << idOrden << "." << endl;
}

void Interfaz::menuAgregarRepuestoAOrden(SistemaTaller* sistema) {
    int idOrden = 0;
    int idRepuesto = 0;
    int cantidad = 0;
    cout << "\n--- AGREGAR REPUESTO A ORDEN ---\n";
    if (!leerNumero("ID de la orden (0 para volver): ", idOrden) || idOrden == 0 ||
        !leerNumero("ID del repuesto (0 para volver): ", idRepuesto) || idRepuesto == 0 ||
        !leerNumero("Cantidad (0 para volver): ", cantidad) || cantidad == 0) return;
    if (idOrden < 0 || idRepuesto < 0 || cantidad < 0) {
        cout << "[!] Los valores deben ser positivos." << endl;
        return;
    }
    if (!confirmarAccion("Agregar repuesto a la orden")) return;
    if (OperacionesOrdenes::agregarRepuestoAOrden(
            sistema, idOrden, idRepuesto, cantidad)) {
        cout << "[OK] Repuesto agregado a la orden." << endl;
    } else {
        cout << "[!] No se pudo agregar el repuesto. Verifique la orden y el stock." << endl;
    }
}

void Interfaz::menuQuitarRepuestoDeOrden(SistemaTaller* sistema) {
    int idOrden = 0;
    int idRepuesto = 0;
    cout << "\n--- QUITAR REPUESTO DE ORDEN ---\n";
    if (!leerNumero("ID de la orden (0 para volver): ", idOrden) || idOrden == 0 ||
        !leerNumero("ID del repuesto (0 para volver): ", idRepuesto) || idRepuesto == 0) {
        return;
    }
    if (idOrden < 0 || idRepuesto < 0) {
        cout << "[!] Los IDs deben ser positivos." << endl;
        return;
    }
    if (!confirmarAccion("Quitar repuesto de la orden")) return;
    if (OperacionesOrdenes::quitarRepuestoDeOrden(sistema, idOrden, idRepuesto)) {
        cout << "[OK] Repuesto retirado y devuelto al stock." << endl;
    } else {
        cout << "[!] No se pudo quitar el repuesto de la orden." << endl;
    }
}

void Interfaz::menuCerrarOrden(SistemaTaller* sistema) {
    int idOrden = 0;
    double manoObra = 0.0;
    char fecha[11] = {};
    cout << "\n--- CERRAR ORDEN DE SERVICIO ---\n";
    if (!leerNumero("ID de la orden (0 para volver): ", idOrden) || idOrden == 0 ||
        !leerNumero("Costo de mano de obra: ", manoObra)) return;
    if (idOrden < 0 || manoObra < 0.0 ||
        manoObra > static_cast<double>(numeric_limits<float>::max())) {
        cout << "[!] Ingrese un ID y un costo validos." << endl;
        return;
    }
    if (!obtenerFechaActual(fecha, sizeof(fecha))) {
        cout << "[!] No se pudo obtener la fecha actual." << endl;
        return;
    }
    if (!confirmarAccion("Cerrar orden")) return;
    if (OperacionesOrdenes::cerrarOrden(
            sistema, idOrden, static_cast<float>(manoObra), fecha)) {
        cout << "[OK] Orden cerrada correctamente." << endl;
    } else {
        cout << "[!] No se pudo cerrar la orden." << endl;
    }
}

void Interfaz::menuAnularOrden(SistemaTaller* sistema) {
    int idOrden = 0;
    cout << "\n--- ANULAR ORDEN DE SERVICIO ---\n";
    if (!leerNumero("ID de la orden (0 para volver): ", idOrden) || idOrden == 0) return;
    if (idOrden < 0) {
        cout << "[!] El ID debe ser positivo." << endl;
        return;
    }
    if (!confirmarAccion("Anular orden")) return;
    if (OperacionesOrdenes::anularOrden(sistema, idOrden)) {
        cout << "[OK] Orden anulada; los repuestos fueron devueltos al inventario." << endl;
    } else {
        cout << "[!] No se pudo anular la orden." << endl;
    }
}

void Interfaz::menuVerDetalleOrden(SistemaTaller*) {
    int idOrden = 0;
    cout << "\n--- CONSULTAR DETALLE DE ORDEN ---\n";
    if (!leerNumero("ID de la orden (0 para volver): ", idOrden) || idOrden == 0) return;
    OrdenServicio orden{};
    const ResultadoArchivoDetalles resultado =
        OperacionesOrdenes::buscarOrdenPorID(idOrden, orden);
    if (resultado != ResultadoArchivoDetalles::Correcto) {
        cout << "[!] No se pudo consultar la orden: "
             << mensajeResultadoOrden(resultado) << "." << endl;
        return;
    }
    mostrarDetalleOrdenInterfaz(orden);
}

void Interfaz::menuListarOrdenes(SistemaTaller*) {
    int opcion = 0;
    cout << "\n--- LISTAR ORDENES ---\n"
         << "1. Listar todas\n"
         << "2. Filtrar por estado\n"
         << "3. Filtrar por vehiculo\n"
         << "0. Volver\n";
    if (!leerNumero("Opcion: ", opcion) || opcion == 0) return;
    if (opcion == 1) {
        mostrarListaOrdenes(0, nullptr, 0);
    } else if (opcion == 2) {
        char estado[20] = {};
        if (!leerTexto("Estado (Abierta, Cerrada o Anulada): ", estado, sizeof(estado))) return;
        if (!Formatos::igualSinMayusculas(estado, "Abierta") &&
            !Formatos::igualSinMayusculas(estado, "Cerrada") &&
            !Formatos::igualSinMayusculas(estado, "Anulada")) {
            cout << "[!] Estado invalido." << endl;
            return;
        }
        mostrarListaOrdenes(1, estado, 0);
    } else if (opcion == 3) {
        int idVehiculo = 0;
        if (!leerNumero("ID del vehiculo: ", idVehiculo) || idVehiculo <= 0) return;
        mostrarListaOrdenes(2, nullptr, idVehiculo);
    } else {
        cout << "[!] Opcion invalida." << endl;
    }
}

namespace {

void mostrarDetalleOrdenInterfaz(const OrdenServicio& orden) {
    cout << "\n----------------------------------------\n"
         << "ORDEN DE SERVICIO #" << orden.id
         << "\nEstado: " << orden.estado
         << "\nFecha de apertura: " << orden.fechaApertura
         << "\nFecha de cierre: " << orden.fechaCierre
         << "\nKilometraje de ingreso: " << orden.kilometrajeIngreso
         << "\nFalla reportada: " << orden.descripcionFalla << endl;

    Vehiculo vehiculo;
    if (OperacionesVehiculo::buscarPorId(
            RUTA_VEHICULOS, orden.idVehiculo, vehiculo) == ResultadoPersistencia::Correcto) {
        cout << "Vehiculo: " << vehiculo.getPlaca() << " - "
             << vehiculo.getMarca() << " " << vehiculo.getModelo()
             << " (" << vehiculo.getAnio() << "), propietario: "
             << vehiculo.getNombrePropietario() << endl;
    } else {
        cout << "[!] No se pudo leer el vehiculo asociado." << endl;
    }

    Mecanico mecanico;
    if (OperacionesMecanico::buscarPorId(
            RUTA_MECANICOS, orden.idMecanico, mecanico) == ResultadoPersistencia::Correcto) {
        cout << "Mecanico: " << mecanico.getNombre()
             << " (" << mecanico.getEspecialidad() << ")" << endl;
    } else {
        cout << "[!] No se pudo leer el mecanico asignado." << endl;
    }

    vector<DetalleArchivo> detalles;
    const ResultadoArchivoDetalles lectura =
        OperacionesOrdenes::listarDetallesDeOrden(orden.id, detalles);
    if (lectura != ResultadoArchivoDetalles::Correcto) {
        cout << "[!] No se pudieron consultar los repuestos: "
             << mensajeResultadoOrden(lectura) << "." << endl;
        return;
    }
    cout << "Repuestos utilizados: " << detalles.size() << endl;
    for (size_t i = 0; i < detalles.size(); ++i) {
        cout << "  - " << detalles[i].nombreRepuesto << " x" << detalles[i].cantidad
             << " ($" << detalles[i].precioUnitario << " c/u)" << endl;
    }

    float total = 0.0f;
    const ResultadoArchivoDetalles calculo =
        OperacionesOrdenes::calcularTotalOrden(&orden, total);
    if (calculo == ResultadoArchivoDetalles::Correcto) {
        cout << "Mano de obra: $" << orden.manoObra << "\nTotal: $" << total << endl;
    } else {
        cout << "[!] No se pudo calcular el total: "
             << mensajeResultadoOrden(calculo) << "." << endl;
    }
    cout << "----------------------------------------" << endl;
}

}

void Interfaz::mostrarListaOrdenes(int tipoFiltro, const char* estado, int idVehiculo) {
    ArchivoHeader header{};
    ResultadoArchivoDetalles resultado = OperacionesOrdenes::leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) {
        cout << "[!] No se pudo leer ordenes.bin: "
             << mensajeResultadoOrden(resultado) << "." << endl;
        return;
    }
    int mostradas = 0;
    for (int id = 1; id <= header.cantidadRegistros; ++id) {
        OrdenServicio orden{};
        resultado = OperacionesOrdenes::buscarOrdenPorID(id, orden, true);
        if (resultado != ResultadoArchivoDetalles::Correcto) {
            cout << "[!] Error al leer la orden " << id << ": "
                 << mensajeResultadoOrden(resultado) << "." << endl;
            return;
        }
        if (orden.eliminado ||
            (tipoFiltro == 1 && !Formatos::igualSinMayusculas(orden.estado, estado)) ||
            (tipoFiltro == 2 && orden.idVehiculo != idVehiculo)) continue;

        ++mostradas;
        Vehiculo vehiculo;
        Mecanico mecanico;
        const bool vehiculoLeido = OperacionesVehiculo::buscarPorId(
            RUTA_VEHICULOS, orden.idVehiculo, vehiculo) == ResultadoPersistencia::Correcto;
        const bool mecanicoLeido = OperacionesMecanico::buscarPorId(
            RUTA_MECANICOS, orden.idMecanico, mecanico) == ResultadoPersistencia::Correcto;
        float total = 0.0f;
        const ResultadoArchivoDetalles calculo =
            OperacionesOrdenes::calcularTotalOrden(&orden, total);

        cout << "[Orden #" << orden.id << "] Vehiculo: "
             << (vehiculoLeido ? vehiculo.getPlaca() : "[no disponible]")
             << " | Mecanico: "
             << (mecanicoLeido ? mecanico.getNombre() : "[no disponible]")
             << " | Estado: " << orden.estado << " | Total: ";
        if (calculo == ResultadoArchivoDetalles::Correcto) cout << "$" << total << endl;
        else cout << "[no disponible: " << mensajeResultadoOrden(calculo) << "]" << endl;
    }
    if (mostradas == 0) cout << "[!] No hay ordenes para mostrar." << endl;
}

void Interfaz::menuReportes(SistemaTaller*) {
    int opcion = -1;
    while (opcion != 0) {
        limpiarTerminal();
        cout << "\n--- MODULO DE REPORTES ---\n"
             << "1. Historial de vehiculo por placa\n"
             << "2. Repuestos mas utilizados (Top 10)\n"
             << "3. Facturacion y carga por mecanico\n"
             << "4. Lista general de registros\n"
             << "0. Volver al menu principal\n"
             << "Opcion: ";

        if (!leerNumero(nullptr, opcion)) {
            pausarParaContinuar();
            continue;
        }
        switch (opcion) {
            case 1: reporteHistorialVehiculo(); pausarParaContinuar(); break;
            case 2: reporteRepuestosMasUtilizados(); pausarParaContinuar(); break;
            case 3: reporteFacturacionMecanicos(); pausarParaContinuar(); break;
            case 4: mostrarListaGeneral(); pausarParaContinuar(); break;
            case 0: break;
            default:
                cout << "[!] Opcion invalida." << endl;
                pausarParaContinuar();
        }
    }
}

void Interfaz::menuMantenimiento(SistemaTaller*) {
    int opcion = -1;
    while (opcion != 0) {
        limpiarTerminal();
        cout << "\n--- MANTENIMIENTO ---\n"
             << "1. Verificacion de integridad\n"
             << "2. Crear respaldo (Backup)\n"
             << "0. Volver\nOpcion: ";
        if (!leerNumero(nullptr, opcion)) {
            pausarParaContinuar();
            continue;
        }
        switch (opcion) {
            case 1: verificarIntegridad(); pausarParaContinuar(); break;
            case 2: crearBackup(); pausarParaContinuar(); break;
            case 0: break;
            default: cout << "[!] Opcion invalida." << endl;
        }
    }
}

void Interfaz::reporteHistorialVehiculo() {
    char placa[10] = {};
    cout << "\n--- HISTORIAL DE VEHICULO ---\n";
    if (!leerTexto("Placa: ", placa, sizeof(placa))) return;

    Vehiculo vehiculo;
    const ResultadoPersistencia lectura =
        OperacionesVehiculo::buscarPorPlaca(RUTA_VEHICULOS, placa, vehiculo);
    if (lectura != ResultadoPersistencia::Correcto) {
        mostrarResultado("consultar vehiculo", lectura);
        return;
    }

    vector<OrdenServicio> ordenes;
    if (!cargarOrdenes(ordenes)) return;
    mostrarVehiculo(vehiculo);
    bool encontrado = false;
    for (size_t i = 0; i < ordenes.size(); ++i) {
        if (ordenes[i].idVehiculo != vehiculo.getId()) continue;
        encontrado = true;
        mostrarDetalleOrdenInterfaz(ordenes[i]);
    }
    if (!encontrado) cout << "[!] El vehiculo no tiene ordenes registradas." << endl;
}

void Interfaz::reporteRepuestosMasUtilizados() {
    struct UsoRepuesto {
        int id;
        string codigo;
        string nombre;
        long long cantidad;
    };

    vector<OrdenServicio> ordenes;
    vector<DetalleArchivo> detalles;
    if (!cargarOrdenes(ordenes) || !cargarDetalles(detalles)) return;

    map<int, bool> ordenesCerradas;
    for (size_t i = 0; i < ordenes.size(); ++i) {
        if (Formatos::igualSinMayusculas(ordenes[i].estado, "Cerrada")) {
            ordenesCerradas[ordenes[i].id] = true;
        }
    }

    map<int, UsoRepuesto> usoPorId;
    for (size_t i = 0; i < detalles.size(); ++i) {
        if (ordenesCerradas.find(detalles[i].idOrden) == ordenesCerradas.end()) continue;
        if (detalles[i].cantidad <= 0) {
            cout << "[!] Cantidad inconsistente al calcular el reporte." << endl;
            return;
        }
        map<int, UsoRepuesto>::iterator uso = usoPorId.find(detalles[i].idRepuesto);
        if (uso == usoPorId.end()) {
            UsoRepuesto nuevo;
            nuevo.id = detalles[i].idRepuesto;
            nuevo.codigo = detalles[i].codigoRepuesto;
            nuevo.nombre = detalles[i].nombreRepuesto;
            nuevo.cantidad = detalles[i].cantidad;
            usoPorId[nuevo.id] = nuevo;
        } else {
            if (uso->second.cantidad >
                    numeric_limits<long long>::max() - detalles[i].cantidad) {
                cout << "[!] Cantidad inconsistente al calcular el reporte." << endl;
                return;
            }
            uso->second.cantidad += detalles[i].cantidad;
        }
    }

    vector<UsoRepuesto> usos;
    for (map<int, UsoRepuesto>::const_iterator it = usoPorId.begin();
         it != usoPorId.end(); ++it) {
        usos.push_back(it->second);
    }
    sort(usos.begin(), usos.end(), [](const UsoRepuesto& a, const UsoRepuesto& b) {
        if (a.cantidad != b.cantidad) return a.cantidad > b.cantidad;
        return a.nombre < b.nombre;
    });

    cout << "\n--- REPUESTOS MAS UTILIZADOS (TOP 10) ---\n";
    if (usos.empty()) {
        cout << "[!] No hay repuestos utilizados en ordenes cerradas." << endl;
        return;
    }
    const size_t limite = usos.size() < 10 ? usos.size() : 10;
    for (size_t i = 0; i < limite; ++i) {
        cout << i + 1 << ". " << usos[i].codigo << " - " << usos[i].nombre
             << ": " << usos[i].cantidad << " unidades" << endl;
    }
}

void Interfaz::reporteFacturacionMecanicos() {
    vector<Mecanico> mecanicos;
    vector<OrdenServicio> ordenes;
    vector<DetalleArchivo> detalles;
    if (!cargarMecanicos(mecanicos) ||
        !cargarOrdenes(ordenes) ||
        !cargarDetalles(detalles)) return;

    map<int, double> totalPorOrden;
    map<int, bool> ordenesCerradas;
    for (size_t i = 0; i < ordenes.size(); ++i) {
        if (!Formatos::igualSinMayusculas(ordenes[i].estado, "Cerrada")) continue;
        ordenesCerradas[ordenes[i].id] = true;
        totalPorOrden[ordenes[i].id] = ordenes[i].manoObra;
    }
    for (size_t i = 0; i < detalles.size(); ++i) {
        map<int, bool>::const_iterator cerrada = ordenesCerradas.find(detalles[i].idOrden);
        if (cerrada == ordenesCerradas.end()) continue;
        totalPorOrden[detalles[i].idOrden] +=
            static_cast<double>(detalles[i].precioUnitario) * detalles[i].cantidad;
    }

    cout << "\n--- FACTURACION Y CARGA POR MECANICO ---\n";
    if (mecanicos.empty()) {
        cout << "[!] No hay mecanicos activos." << endl;
        return;
    }
    for (size_t i = 0; i < mecanicos.size(); ++i) {
        int cantidadOrdenes = 0;
        double facturacion = 0.0;
        for (size_t j = 0; j < ordenes.size(); ++j) {
            if (ordenes[j].idMecanico != mecanicos[i].getId() ||
                ordenesCerradas.find(ordenes[j].id) == ordenesCerradas.end()) continue;
            ++cantidadOrdenes;
            facturacion += totalPorOrden[ordenes[j].id];
        }
        cout << mecanicos[i].getNombre()
             << " | Ordenes cerradas: " << cantidadOrdenes
             << " | Facturacion: $" << fixed << setprecision(2) << facturacion
             << defaultfloat << setprecision(6) << endl;
    }
}

void Interfaz::mostrarListaGeneral() {
    vector<Vehiculo> vehiculos;
    vector<Mecanico> mecanicos;
    vector<Repuesto> repuestos;
    vector<OrdenServicio> ordenes;

    cout << "\n=== LISTA GENERAL DE REGISTROS ===\n";
    if (cargarVehiculos(vehiculos, false)) {
        cout << "\nVehiculos registrados: " << vehiculos.size() << endl;
        for (size_t i = 0; i < vehiculos.size(); ++i) {
            mostrarVehiculo(vehiculos[i]);
            cout << "Estado: " << (vehiculos[i].isEliminado() ? "Eliminado" : "Activo") << endl;
        }
    }
    if (cargarMecanicos(mecanicos, false)) {
        cout << "\nMecanicos registrados: " << mecanicos.size() << endl;
        for (size_t i = 0; i < mecanicos.size(); ++i) {
            mostrarMecanico(mecanicos[i]);
            cout << "Estado: " << (mecanicos[i].isEliminado() ? "Eliminado" : "Activo") << endl;
        }
    }
    if (cargarRepuestos(repuestos, false)) {
        cout << "\nRepuestos registrados: " << repuestos.size() << endl;
        for (size_t i = 0; i < repuestos.size(); ++i) {
            mostrarRepuesto(repuestos[i]);
            cout << "Estado: " << (repuestos[i].isEliminado() ? "Eliminado" : "Activo") << endl;
        }
    }
    if (cargarOrdenes(ordenes, false)) {
        cout << "\nOrdenes registradas: " << ordenes.size() << endl;
        for (size_t i = 0; i < ordenes.size(); ++i) {
            if (!ordenes[i].eliminado) mostrarDetalleOrdenInterfaz(ordenes[i]);
        }
    }
}

void Interfaz::verificarIntegridad() {
    vector<Vehiculo> vehiculos;
    vector<Mecanico> mecanicos;
    vector<Repuesto> repuestos;
    vector<OrdenServicio> ordenes;
    vector<DetalleArchivo> detalles;
    if (!cargarVehiculos(vehiculos, false) ||
        !cargarMecanicos(mecanicos, false) ||
        !cargarRepuestos(repuestos, false) ||
        !cargarOrdenes(ordenes, false) ||
        !cargarDetalles(detalles, false)) return;

    bool integridadCorrecta = true;
    ArchivoHeader headerVehiculos{};
    ArchivoHeader headerMecanicos{};
    ArchivoHeader headerRepuestos{};
    ArchivoHeader headerOrdenes{};
    ArchivoHeader headerDetalles{};
    const bool encabezadosValidos =
        GestorArchivos::leerHeader<Vehiculo>(RUTA_VEHICULOS, headerVehiculos) ==
            ResultadoPersistencia::Correcto &&
        GestorArchivos::leerHeader<Mecanico>(RUTA_MECANICOS, headerMecanicos) ==
            ResultadoPersistencia::Correcto &&
        GestorArchivos::leerHeader<Repuesto>(RUTA_REPUESTOS, headerRepuestos) ==
            ResultadoPersistencia::Correcto &&
        OperacionesOrdenes::leerHeaderOrdenes(headerOrdenes) ==
            ResultadoArchivoDetalles::Correcto &&
        OperacionesOrdenes::leerHeaderDetalles(headerDetalles) ==
            ResultadoArchivoDetalles::Correcto;
    if (!encabezadosValidos) {
        cout << "[!] Uno o mas encabezados no se pudieron verificar." << endl;
        integridadCorrecta = false;
    } else {
        int vehiculosActivos = 0;
        int mecanicosActivos = 0;
        int repuestosActivos = 0;
        int ordenesActivas = 0;
        int detallesActivos = 0;
        for (size_t i = 0; i < vehiculos.size(); ++i) {
            if (!vehiculos[i].isEliminado()) ++vehiculosActivos;
        }
        for (size_t i = 0; i < mecanicos.size(); ++i) {
            if (!mecanicos[i].isEliminado()) ++mecanicosActivos;
        }
        for (size_t i = 0; i < repuestos.size(); ++i) {
            if (!repuestos[i].isEliminado()) ++repuestosActivos;
        }
        for (size_t i = 0; i < ordenes.size(); ++i) {
            if (!ordenes[i].eliminado) ++ordenesActivas;
        }
        for (size_t i = 0; i < detalles.size(); ++i) {
            if (!detalles[i].eliminado) ++detallesActivos;
        }
        if (headerVehiculos.registrosActivos != vehiculosActivos ||
            headerMecanicos.registrosActivos != mecanicosActivos ||
            headerRepuestos.registrosActivos != repuestosActivos ||
            headerOrdenes.registrosActivos != ordenesActivas ||
            headerDetalles.registrosActivos != detallesActivos) {
            cout << "[!] La cantidad de registros activos no coincide con los encabezados."
                 << endl;
            integridadCorrecta = false;
        }
    }

    for (size_t i = 0; i < ordenes.size(); ++i) {
        if (ordenes[i].eliminado) continue;
        if (!contieneId(vehiculos, ordenes[i].idVehiculo)) {
            cout << "[!] La orden " << ordenes[i].id
                 << " referencia un vehiculo inexistente." << endl;
            integridadCorrecta = false;
        }
        if (!contieneId(mecanicos, ordenes[i].idMecanico)) {
            cout << "[!] La orden " << ordenes[i].id
                 << " referencia un mecanico inexistente." << endl;
            integridadCorrecta = false;
        }
    }
    for (size_t i = 0; i < detalles.size(); ++i) {
        bool existeOrden = false;
        for (size_t j = 0; j < ordenes.size(); ++j) {
            if (ordenes[j].id == detalles[i].idOrden) {
                existeOrden = true;
                break;
            }
        }
        if (!existeOrden || !contieneId(repuestos, detalles[i].idRepuesto) ||
            detalles[i].cantidad <= 0 || detalles[i].precioUnitario < 0.0f) {
            cout << "[!] Detalle " << detalles[i].idDetalle
                 << " tiene referencias o valores inconsistentes." << endl;
            integridadCorrecta = false;
        }
    }

    if (integridadCorrecta) {
        cout << "[OK] Integridad verificada: archivos y referencias consistentes." << endl;
    } else {
        cout << "[!] Se encontraron inconsistencias." << endl;
    }
}

void Interfaz::crearBackup() {
    time_t ahora = time(nullptr);
    tm* local = localtime(&ahora);
    if (local == nullptr) {
        cout << "[!] No se pudo obtener la fecha para crear el respaldo." << endl;
        return;
    }

    char carpeta[64] = {};
    if (strftime(carpeta, sizeof(carpeta), "backup_%Y-%m-%d_%H-%M-%S", local) == 0) {
        cout << "[!] No se pudo generar el nombre del respaldo." << endl;
        return;
    }
#ifdef _WIN32
    const int creado = _mkdir(carpeta);
#else
    const int creado = mkdir(carpeta, 0755);
#endif
    if (creado != 0) {
        cout << "[!] No se pudo crear la carpeta de respaldo " << carpeta << "." << endl;
        return;
    }

    const char* rutas[] = {
        "datos/taller.bin",
        RUTA_VEHICULOS,
        RUTA_MECANICOS,
        "datos/ordenes.bin",
        RUTA_REPUESTOS,
        "datos/detalles.bin"
    };
    const char* nombres[] = {
        "taller.bin", "vehiculos.bin", "mecanicos.bin",
        "ordenes.bin", "repuestos.bin", "detalles.bin"
    };
    bool completo = true;
    for (size_t i = 0; i < sizeof(rutas) / sizeof(rutas[0]); ++i) {
        ifstream origen(rutas[i], ios::in | ios::binary);
        if (!origen.is_open()) {
            cout << "[!] No se pudo abrir " << rutas[i] << " para respaldarlo." << endl;
            completo = false;
            continue;
        }
        const string destinoRuta = string(carpeta) + "/" + nombres[i];
        ofstream destino(destinoRuta.c_str(), ios::out | ios::binary);
        if (!destino.is_open()) {
            cout << "[!] No se pudo crear " << destinoRuta << "." << endl;
            completo = false;
            continue;
        }
        destino << origen.rdbuf();
        destino.flush();
        if (!destino || origen.bad()) {
            cout << "[!] Fallo al copiar " << rutas[i] << " a " << destinoRuta << "." << endl;
            completo = false;
        }
    }
    if (completo) {
        cout << "[OK] Respaldo creado en " << carpeta << "." << endl;
    } else {
        cout << "[!] El respaldo " << carpeta << " quedo incompleto." << endl;
    }
}
