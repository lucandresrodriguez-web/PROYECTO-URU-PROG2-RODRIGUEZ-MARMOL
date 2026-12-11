#include <cctype>
<<<<<<< HEAD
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
=======
#include <cmath>
#include <fstream>
#include "persistencia/ResultadoArchivoDetalles.hpp"
#include "interfaz/interfaz.hpp"

using namespace std;

//ValidacionesEntrada
enum class ResultadoEntrada {
    Correcto,
    Cancelar,
    Atras,
    Reintentar
};

bool entradaConSaltoPendiente = false;

class ValidacionesEntrada {
public:
    static bool esComando(const char* texto, const char* comando) {
        if (texto == nullptr || comando == nullptr) return false;
        while (*texto != '\0' && *comando != '\0') {
            if (toupper(static_cast<unsigned char>(*texto)) !=
                toupper(static_cast<unsigned char>(*comando))) return false;
            ++texto;
            ++comando;
        }
        return *texto == '\0' && *comando == '\0';
    }

    static ResultadoEntrada leerTexto(const char* mensaje, char* valor, size_t capacidad) {
        char entrada[512];
        while (true) {
            cout << mensaje;
            if (!cin.getline(entrada, sizeof(entrada))) {
                if (cin.eof()) return ResultadoEntrada::Cancelar;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                entradaConSaltoPendiente = false;
                cout << "[!] El texto excede el limite permitido." << endl;
                continue;
            }
            entradaConSaltoPendiente = false;
            if (esComando(entrada, "CANCELAR")) return ResultadoEntrada::Cancelar;
            if (esComando(entrada, "ATRAS")) return ResultadoEntrada::Atras;
            if (strlen(entrada) >= capacidad) {
                cout << "[!] El texto excede el limite permitido." << endl;
                continue;
            }
            if (!textoNoVacio(entrada)) {
                cout << "[!] El campo no puede quedar vacio." << endl;
                continue;
            }
            strcpy(valor, entrada);
            return ResultadoEntrada::Correcto;
        }
    }

    static ResultadoEntrada leerEnteroRango(const char* mensaje, int minimo, int maximo, int& valor) {
        char entrada[64];
        while (true) {
            cout << mensaje;
            if (!cin.getline(entrada, sizeof(entrada))) {
                if (cin.eof()) return ResultadoEntrada::Cancelar;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                entradaConSaltoPendiente = false;
                cout << "[!] El valor excede el limite permitido." << endl;
                continue;
            }
            entradaConSaltoPendiente = false;
            if (esComando(entrada, "CANCELAR")) return ResultadoEntrada::Cancelar;
            if (esComando(entrada, "ATRAS")) return ResultadoEntrada::Atras;
            char* fin = nullptr;
            long numero = strtol(entrada, &fin, 10);
            while (fin != nullptr && isspace(static_cast<unsigned char>(*fin))) ++fin;
            if (fin != entrada && fin != nullptr && *fin == '\0' &&
                numero >= minimo && numero <= maximo) {
                valor = static_cast<int>(numero);
                return ResultadoEntrada::Correcto;
            }
            cout << "[!] Ingrese un numero entero entre " << minimo << " y " << maximo << "." << endl;
        }
    }

    static ResultadoEntrada leerDecimalRango(const char* mensaje, double minimo, double maximo, double& valor) {
        char entrada[64];
        while (true) {
            cout << mensaje;
            if (!cin.getline(entrada, sizeof(entrada))) {
                if (cin.eof()) return ResultadoEntrada::Cancelar;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                entradaConSaltoPendiente = false;
                cout << "[!] El valor excede el limite permitido." << endl;
                continue;
            }
            entradaConSaltoPendiente = false;
            if (esComando(entrada, "CANCELAR")) return ResultadoEntrada::Cancelar;
            if (esComando(entrada, "ATRAS")) return ResultadoEntrada::Atras;
            char* fin = nullptr;
            double numero = strtod(entrada, &fin);
            while (fin != nullptr && isspace(static_cast<unsigned char>(*fin))) ++fin;
            if (fin != entrada && fin != nullptr && *fin == '\0' &&
                isfinite(numero) && numero >= minimo && numero <= maximo) {
                valor = numero;
                return ResultadoEntrada::Correcto;
            }
            cout << "[!] Ingrese un numero entre " << minimo << " y " << maximo << "." << endl;
        }
    }

    static bool procesarResultado(ResultadoEntrada resultado, int& campo) {
        if (resultado == ResultadoEntrada::Cancelar) return false;
        if (resultado == ResultadoEntrada::Atras) {
            if (campo == 0) return false;
            --campo;
        } else if (resultado == ResultadoEntrada::Correcto) {
            ++campo;
        }
        return true;
    }

    static bool textoNoVacio(const char* texto) {
        if (texto == nullptr) return false;
        for (size_t i = 0; texto[i] != '\0'; ++i) {
            if (iscntrl(static_cast<unsigned char>(texto[i]))) return false;
            if (!isspace(static_cast<unsigned char>(texto[i]))) return true;
        }
        return false;
    }

    static bool placaValida(const char* placa) {
        if (placa == nullptr) return false;
        size_t largo = strlen(placa);
        if (largo < 6 || largo > 7) return false;
        for (size_t i = 0; i < largo; ++i) {
            if (!isalnum(static_cast<unsigned char>(placa[i]))) return false;
        }
        return true;
    }

    static bool telefonoValido(const char* telefono) {
        if (telefono == nullptr) return false;
        int digitos = 0;
        for (size_t i = 0; telefono[i] != '\0'; ++i) {
            unsigned char caracter = static_cast<unsigned char>(telefono[i]);
            if (isdigit(caracter)) {
                ++digitos;
            } else if (telefono[i] != '+' && telefono[i] != '-' &&
                       telefono[i] != '(' && telefono[i] != ')' &&
                       !isspace(caracter)) {
                return false;
            }
        }
        return digitos >= 7 && digitos <= 15;
    }

    static bool cedulaValida(const char* cedula) {
        if (cedula == nullptr) return false;
        const char* digitos = cedula;
        char prefijo = static_cast<char>(toupper(static_cast<unsigned char>(cedula[0])));
        if ((prefijo == 'V' || prefijo == 'E') && cedula[1] == '-') digitos += 2;
        if (*digitos == '\0') return false;
        for (const char* p = digitos; *p != '\0'; ++p) {
            if (!isdigit(static_cast<unsigned char>(*p))) return false;
        }
        return true;
    }

    static bool fechaValida(const char* fecha) {
        if (fecha == nullptr || strlen(fecha) != 10 ||
            fecha[4] != '-' || fecha[7] != '-') return false;
        for (int i = 0; i < 10; ++i) {
            if (i != 4 && i != 7 && !isdigit(static_cast<unsigned char>(fecha[i]))) return false;
        }
        int anio = atoi(fecha);
        int mes = atoi(fecha + 5);
        int dia = atoi(fecha + 8);
        if (mes < 1 || mes > 12) return false;
        const int diasMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int maxDia = diasMes[mes - 1];
        bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
        if (mes == 2 && bisiesto) maxDia = 29;
        return dia >= 1 && dia <= maxDia;
    }

    static bool contieneSinMayusculas(const char* texto, const char* fragmento) {
        if (texto == nullptr || fragmento == nullptr) return false;
        size_t largoTexto = strlen(texto);
        size_t largoFragmento = strlen(fragmento);
        if (largoFragmento == 0) return true;
        if (largoFragmento > largoTexto) return false;
        for (size_t inicio = 0; inicio + largoFragmento <= largoTexto; ++inicio) {
            size_t j = 0;
            while (j < largoFragmento &&
                   toupper(static_cast<unsigned char>(texto[inicio + j])) ==
                   toupper(static_cast<unsigned char>(fragmento[j]))) ++j;
            if (j == largoFragmento) return true;
        }
        return false;
    }

    static bool igualSinMayusculas(const char* a, const char* b) {
        return esComando(a, b);
    }

    static void convertirAMayusculas(char* texto) {
        if (texto == nullptr) return;
        for (size_t i = 0; texto[i] != '\0'; ++i) {
            texto[i] = static_cast<char>(toupper(static_cast<unsigned char>(texto[i])));
        }
    }
};

void limpiarTerminal() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausarParaContinuar() {
    cout << "\nPresione Enter para volver al menu...";
    if (entradaConSaltoPendiente) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        entradaConSaltoPendiente = false;
    }
    cin.get();
}

//ESTRUCTURAS DE DATOS
struct ArchivoHeader {
    int cantidadRegistros;
    int proximoID;
    int registrosActivos;
    int version;
};

namespace Legacy {

struct Taller {
    char nombre[100]; 
    char rif[20];
    char direccion[200];
    char telefono[20];
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

struct Vehiculo {
    int id;
    char placa[10] = {};
    char marca [50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    char fechaRegistro[11];

    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

struct Mecanico {
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];

    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

struct Repuesto {
    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    char fechaRegistro[11];

    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

struct DetalleArchivo {
    int idDetalle;
    int idOrden;
    int idRepuesto;
    char codigoRepuesto[20];
    char nombreRepuesto[100];
    int cantidad;
    float precioUnitario;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

struct OrdenServicio {
    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12];
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};
>>>>>>> a69ac67459e107bf57eaedb5dff0a21615efd5fb

}

using namespace Legacy;

struct SistemaTaller {
    Taller taller;
};

<<<<<<< HEAD
=======
// PERSISTENCIA ARCHIVOS BIN 
>>>>>>> a69ac67459e107bf57eaedb5dff0a21615efd5fb
const char* ARCHIVO_VEHICULOS = "datos/vehiculos.bin";
const char* ARCHIVO_MECANICOS = "datos/mecanicos.bin";
const char* ARCHIVO_REPUESTOS = "datos/repuestos.bin";
const char* ARCHIVO_ORDENES   = "datos/ordenes.bin";
const char* ARCHIVO_DETALLES  = "datos/detalles.bin";
const char* ARCHIVO_TALLER    = "datos/taller.bin";
<<<<<<< HEAD

bool entradaConSaltoPendiente = false;

void limpiarTerminal() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}
=======
const int   VERSION_ARCHIVO   = 1;
const size_t MAX_DETALLES_POR_CONSULTA = 100;
const size_t MAX_RESULTADOS_POR_CONSULTA = 100;

template <typename Registro>
class LectorRegistrosArchivo {
public:
    LectorRegistrosArchivo() : cantidad_(0), indice_(0) {}
>>>>>>> a69ac67459e107bf57eaedb5dff0a21615efd5fb

void pausarParaContinuar() {
    std::cout << "\nPresione Enter para volver al menu..." << std::endl;
    if (entradaConSaltoPendiente) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        entradaConSaltoPendiente = false;
    }
<<<<<<< HEAD
    std::cin.get();
=======

    ResultadoArchivoDetalles siguiente(Registro& registro) {
        if (indice_ >= cantidad_) return ResultadoArchivoDetalles::RegistroNoEncontrado;
        archivo_.read(reinterpret_cast<char*>(&registro), sizeof(Registro));
        if (!archivo_) return ResultadoArchivoDetalles::ErrorLectura;

        // Todos los registros persistidos comienzan con un ID secuencial.
        int id = 0;
        memcpy(&id, &registro, sizeof(id));
        if (id != indice_ + 1) return ResultadoArchivoDetalles::RegistroInconsistente;
        ++indice_;
        return ResultadoArchivoDetalles::Correcto;
    }

private:
    std::ifstream archivo_;
    int cantidad_;
    int indice_;
};

ResultadoArchivoDetalles leerHeaderDetalles(ArchivoHeader& header) {
    std::ifstream archivo(ARCHIVO_DETALLES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (header.cantidadRegistros < 0 ||
        header.cantidadRegistros == numeric_limits<int>::max() ||
        header.proximoID != header.cantidadRegistros + 1 ||
        header.registrosActivos < 0 ||
        header.registrosActivos > header.cantidadRegistros ||
        header.version != VERSION_ARCHIVO) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles actualizarHeaderDetalles(const ArchivoHeader& header) {
    if (header.cantidadRegistros < 0 ||
        header.cantidadRegistros == numeric_limits<int>::max() ||
        header.proximoID != header.cantidadRegistros + 1 ||
        header.registrosActivos < 0 ||
        header.registrosActivos > header.cantidadRegistros ||
        header.version != VERSION_ARCHIVO) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    std::fstream archivo(ARCHIVO_DETALLES, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.seekp(0, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    return archivo ? ResultadoArchivoDetalles::Correcto : ResultadoArchivoDetalles::ErrorEscritura;
}

ResultadoArchivoDetalles crearDetalleArchivo(DetalleArchivo& detalle) {
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::fstream archivo(ARCHIVO_DETALLES, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.seekg(0, ios::end);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    const streamoff posicionFinalEsperada =
        static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(header.cantidadRegistros) *
            static_cast<streamoff>(sizeof(DetalleArchivo));
    if (archivo.tellg() != posicionFinalEsperada) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }

    DetalleArchivo nuevo = detalle;
    nuevo.idDetalle = header.proximoID;
    nuevo.eliminado = false;
    nuevo.fechaCreacion = time(nullptr);
    nuevo.fechaUltimaModificacion = nuevo.fechaCreacion;

    archivo.clear();
    archivo.seekp(posicionFinalEsperada, ios::beg);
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

ResultadoArchivoDetalles leerDetallePorID(int id, DetalleArchivo& detalle) {
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (id < 1 || id > header.cantidadRegistros || id >= header.proximoID) {
        return ResultadoArchivoDetalles::IdInvalido;
    }

    const streamoff posicion =
        static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(id - 1) * static_cast<streamoff>(sizeof(DetalleArchivo));
    std::ifstream archivo(ARCHIVO_DETALLES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.seekg(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (detalle.idDetalle != id) return ResultadoArchivoDetalles::RegistroInconsistente;

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles buscarDetallesDeOrden(
    int idOrden,
    DetalleArchivo* resultados,
    size_t capacidad,
    size_t& cantidad,
    bool& hayMas) {
    cantidad = 0;
    hayMas = false;
    if (idOrden < 1 || resultados == nullptr || capacidad == 0) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    const size_t limite = capacidad < MAX_DETALLES_POR_CONSULTA
        ? capacidad
        : MAX_DETALLES_POR_CONSULTA;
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

ResultadoArchivoDetalles buscarDetalleOrdenRepuesto(
    int idOrden,
    int idRepuesto,
    DetalleArchivo& encontrado) {
    if (idOrden < 1 || idRepuesto < 1) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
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

ResultadoArchivoDetalles leerHeaderRepuestos(ArchivoHeader& header);
ResultadoArchivoDetalles buscarRepuestoPorID(
    int id, Repuesto& repuesto, bool incluirEliminado = false);
ResultadoArchivoDetalles guardarRepuesto(const Repuesto& repuesto);

ResultadoArchivoDetalles contarDetallesDeOrden(int idOrden, size_t& cantidad) {
    cantidad = 0;
    if (idOrden < 1) return ResultadoArchivoDetalles::ParametrosInvalidos;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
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

ResultadoArchivoDetalles calcularCostoRepuestosOrden(int idOrden, float& total) {
    total = 0.0f;
    if (idOrden < 1) return ResultadoArchivoDetalles::ParametrosInvalidos;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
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

ResultadoArchivoDetalles existeDetalleDeRepuesto(int idRepuesto, bool& existe) {
    existe = false;
    if (idRepuesto < 1) return ResultadoArchivoDetalles::ParametrosInvalidos;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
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

ResultadoArchivoDetalles validarRestitucionStockOrden(SistemaTaller* s, int idOrden) {
    (void)s;
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        DetalleArchivo detalle;
        archivo.read(reinterpret_cast<char*>(&detalle), sizeof(DetalleArchivo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (detalle.idDetalle != indice + 1) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (detalle.idOrden != idOrden || detalle.eliminado) continue;

        Repuesto repuesto;
        if (detalle.cantidad <= 0) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        resultado = buscarRepuestoPorID(detalle.idRepuesto, repuesto);
        if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
        if (repuesto.stock > numeric_limits<int>::max() - detalle.cantidad) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles restituirStockOrden(SistemaTaller* s, int idOrden) {
    (void)s;
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_DETALLES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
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
            resultado = buscarRepuestoPorID(detalle.idRepuesto, repuesto);
            if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
            if (repuesto.stock > numeric_limits<int>::max() - detalle.cantidad) {
                return ResultadoArchivoDetalles::RegistroInconsistente;
            }
            repuesto.stock += detalle.cantidad;
            repuesto.fechaUltimaModificacion = time(nullptr);
            resultado = guardarRepuesto(repuesto);
            if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
        }
    }

    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles actualizarDetallePorID(int id, const DetalleArchivo& detalle) {
    if (detalle.idDetalle != id) return ResultadoArchivoDetalles::IdInvalido;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderDetalles(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (id < 1 || id > header.cantidadRegistros || id >= header.proximoID) {
        return ResultadoArchivoDetalles::IdInvalido;
    }

    const streamoff posicion =
        static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(id - 1) * static_cast<streamoff>(sizeof(DetalleArchivo));
    std::fstream archivo(ARCHIVO_DETALLES, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    DetalleArchivo existente;
    archivo.seekg(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&existente), sizeof(DetalleArchivo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (existente.idDetalle != id) return ResultadoArchivoDetalles::RegistroInconsistente;
    if (existente.idOrden != detalle.idOrden) return ResultadoArchivoDetalles::RegistroInconsistente;

    DetalleArchivo actualizado = detalle;
    actualizado.idDetalle = id;
    actualizado.fechaCreacion = existente.fechaCreacion;
    actualizado.fechaUltimaModificacion = time(nullptr);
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
    archivo.seekp(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&actualizado), sizeof(DetalleArchivo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.close();

    if (actualizarEncabezado) return actualizarHeaderDetalles(header);
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles cargarDatos() {
    const char* archivosEntidades[] = {
        ARCHIVO_VEHICULOS,
        ARCHIVO_MECANICOS,
        ARCHIVO_REPUESTOS,
        ARCHIVO_ORDENES,
        ARCHIVO_DETALLES,
    };

    for (const char* nombreArch : archivosEntidades) {
        ifstream existente(nombreArch, ios::in | ios::binary);
        if (existente.is_open()) continue;

        ofstream nuevo(nombreArch, ios::out | ios::binary);
        if (!nuevo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
        ArchivoHeader header = {0, 1, 0, VERSION_ARCHIVO};
        nuevo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        if (!nuevo) return ResultadoArchivoDetalles::ErrorEscritura;
        nuevo.close();
        if (nuevo.fail()) return ResultadoArchivoDetalles::ErrorEscritura;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles leerTaller(Taller& taller) {
    std::ifstream archivo(ARCHIVO_TALLER, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.read(reinterpret_cast<char*>(&taller), sizeof(Taller));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.seekg(0, ios::end);
    if (!archivo || archivo.tellg() != static_cast<streamoff>(sizeof(Taller)) ||
        memchr(taller.nombre, '\0', sizeof(taller.nombre)) == nullptr ||
        memchr(taller.rif, '\0', sizeof(taller.rif)) == nullptr ||
        memchr(taller.direccion, '\0', sizeof(taller.direccion)) == nullptr ||
        memchr(taller.telefono, '\0', sizeof(taller.telefono)) == nullptr) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles guardarTaller(const Taller& taller) {
    if (memchr(taller.nombre, '\0', sizeof(taller.nombre)) == nullptr ||
        memchr(taller.rif, '\0', sizeof(taller.rif)) == nullptr ||
        memchr(taller.direccion, '\0', sizeof(taller.direccion)) == nullptr ||
        memchr(taller.telefono, '\0', sizeof(taller.telefono)) == nullptr) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }
    std::ofstream archivo(ARCHIVO_TALLER, ios::out | ios::binary | ios::trunc);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.write(reinterpret_cast<const char*>(&taller), sizeof(Taller));
    archivo.flush();
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.close();
    return archivo ? ResultadoArchivoDetalles::Correcto
                   : ResultadoArchivoDetalles::ErrorEscritura;
}

// Prototipos de funciones
ResultadoArchivoDetalles buscarVehiculoPorID(
    int id, Vehiculo& vehiculo, bool incluirEliminado = false,
    streamoff* posicionLeida = nullptr);
ResultadoArchivoDetalles buscarVehiculoPorPlaca(const char* placa, Vehiculo& vehiculo, bool incluirEliminado = false);
void mostrarMecanicoUnico(const Mecanico& mecanico);
void mostrarListaMecanico(SistemaTaller* s);
void mostrarRepuesto(const Repuesto& repuesto);
ResultadoArchivoDetalles contarOrdenesAbiertasMecanico(int idMecanico, int& cantidad);
ResultadoArchivoDetalles leerHeaderOrdenes(ArchivoHeader& header);
ResultadoArchivoDetalles buscarOrdenPorID(int id, OrdenServicio& orden, bool incluirEliminado = false);
ResultadoArchivoDetalles guardarOrden(const OrdenServicio& orden);
ResultadoArchivoDetalles agregarOrden(OrdenServicio& orden);
ResultadoArchivoDetalles existeOrdenPorVehiculo(
    int idVehiculo, bool soloAbiertas, bool& existe);
ResultadoArchivoDetalles calcularTotalOrden(const OrdenServicio* orden, float& total);
void mostrarDetalleOrden(SistemaTaller* s, OrdenServicio* orden);
void mostrarListaOrdenes(SistemaTaller* s, int tipoFiltro, const char* estado, int idVehiculo);

bool fechaValida(const char* fecha);
void obtenerFechaActual(char* fecha, size_t capacidad);
bool cedulaValida(const char* cedula);
bool confirmarAccion(const char* mensaje);
bool esCancelar(const char* texto);
bool contieneSinMayusculas(const char* texto, const char* fragmento);
bool igualSinMayusculas(const char* a, const char* b);

bool leerTexto(const char* mensaje, char* valor, size_t capacidad) {
    return ValidacionesEntrada::leerTexto(mensaje, valor, capacidad) == ResultadoEntrada::Correcto;
}

bool leerEnteroRango(const char* mensaje, int minimo, int maximo, int& valor) {
    return ValidacionesEntrada::leerEnteroRango(mensaje, minimo, maximo, valor) == ResultadoEntrada::Correcto;
}

bool leerDecimalRango(const char* mensaje, double minimo, double maximo, double& valor) {
    return ValidacionesEntrada::leerDecimalRango(mensaje, minimo, maximo, valor) == ResultadoEntrada::Correcto;
}

void mostrarOpcionVolver() {
    cout << "Escriba CANCELAR para volver al menu o ATRAS para regresar al campo anterior." << endl;
}

//SISTEMA GENERAL 
void inicializarSistema(SistemaTaller &s, Taller infoTaller) {
    s.taller = infoTaller;
}

bool cedulaValida(const char* cedula) {
    return ValidacionesEntrada::cedulaValida(cedula);
}

bool fechaValida(const char* fecha) {
    return ValidacionesEntrada::fechaValida(fecha);
}

void obtenerFechaActual(char* fecha, size_t capacidad) {
    time_t ahora = time(nullptr);
    tm* fechaLocal = localtime(&ahora);
    if (fechaLocal == nullptr || capacidad < 11) {
        if (capacidad > 0) fecha[0] = '\0';
        return;
    }
    strftime(fecha, capacidad, "%Y-%m-%d", fechaLocal);
>>>>>>> a69ac67459e107bf57eaedb5dff0a21615efd5fb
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
<<<<<<< HEAD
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
=======
        respuesta = static_cast<char>(toupper(static_cast<unsigned char>(respuesta)));
        if (respuesta == 'S') return true;
        if (respuesta == 'N') return false;
        cout << "[!] Responda S o N." << endl;
    }
}

bool esCancelar(const char* texto) {
    return ValidacionesEntrada::esComando(texto, "CANCELAR");
}

bool contieneSinMayusculas(const char* texto, const char* fragmento) {
    return ValidacionesEntrada::contieneSinMayusculas(texto, fragmento);
}

bool cadenaTerminada(const char* texto, size_t capacidad) {
    return texto != nullptr && memchr(texto, '\0', capacidad) != nullptr;
}

ResultadoArchivoDetalles leerHeaderOrdenes(ArchivoHeader& header) {
    std::ifstream archivo(ARCHIVO_ORDENES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (header.cantidadRegistros < 0 ||
        header.cantidadRegistros == numeric_limits<int>::max() ||
        header.proximoID != header.cantidadRegistros + 1 ||
        header.registrosActivos < 0 ||
        header.registrosActivos > header.cantidadRegistros ||
        header.version != VERSION_ARCHIVO) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    archivo.seekg(0, ios::end);
    const streamoff tamEsperado =
        static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(header.cantidadRegistros) *
            static_cast<streamoff>(sizeof(OrdenServicio));
    if (!archivo || archivo.tellg() != tamEsperado) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles buscarOrdenPorID(
    int id, OrdenServicio& orden, bool incluirEliminado) {
    if (id < 1) return ResultadoArchivoDetalles::IdInvalido;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (id > header.cantidadRegistros) return ResultadoArchivoDetalles::RegistroNoEncontrado;

    const streamoff posicion =
        static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(id - 1) * static_cast<streamoff>(sizeof(OrdenServicio));
    std::ifstream archivo(ARCHIVO_ORDENES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&orden), sizeof(OrdenServicio));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (orden.id != id ||
        !cadenaTerminada(orden.fechaApertura, sizeof(orden.fechaApertura)) ||
        !cadenaTerminada(orden.fechaCierre, sizeof(orden.fechaCierre)) ||
        !cadenaTerminada(orden.estado, sizeof(orden.estado)) ||
        !cadenaTerminada(orden.descripcionFalla, sizeof(orden.descripcionFalla))) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }
    if (orden.eliminado && !incluirEliminado) {
        return ResultadoArchivoDetalles::RegistroNoEncontrado;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles guardarOrden(const OrdenServicio& orden) {
    if (orden.id < 1 ||
        !cadenaTerminada(orden.fechaApertura, sizeof(orden.fechaApertura)) ||
        !cadenaTerminada(orden.fechaCierre, sizeof(orden.fechaCierre)) ||
        !cadenaTerminada(orden.estado, sizeof(orden.estado)) ||
        !cadenaTerminada(orden.descripcionFalla, sizeof(orden.descripcionFalla))) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (orden.id > header.cantidadRegistros) return ResultadoArchivoDetalles::IdInvalido;

    const streamoff posicion =
        static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(orden.id - 1) * static_cast<streamoff>(sizeof(OrdenServicio));
    std::fstream archivo(ARCHIVO_ORDENES, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    OrdenServicio existente;
    archivo.read(reinterpret_cast<char*>(&existente), sizeof(OrdenServicio));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (existente.id != orden.id) return ResultadoArchivoDetalles::RegistroInconsistente;

    OrdenServicio actualizado = orden;
    actualizado.fechaCreacion = existente.fechaCreacion;
    actualizado.fechaUltimaModificacion = time(nullptr);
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
    archivo.seekp(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&actualizado), sizeof(OrdenServicio));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.flush();
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;

    if (actualizarHeader) {
        archivo.seekp(0, ios::beg);
        if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
        archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles agregarOrden(OrdenServicio& orden) {
    if (!cadenaTerminada(orden.fechaApertura, sizeof(orden.fechaApertura)) ||
        !cadenaTerminada(orden.fechaCierre, sizeof(orden.fechaCierre)) ||
        !cadenaTerminada(orden.estado, sizeof(orden.estado)) ||
        !cadenaTerminada(orden.descripcionFalla, sizeof(orden.descripcionFalla)) ||
        orden.idVehiculo < 1 || orden.idMecanico < 1 ||
        orden.kilometrajeIngreso < 0 || orden.manoObra < 0.0f) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (header.proximoID == numeric_limits<int>::max()) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    const streamoff posicionFinalEsperada =
        static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(header.cantidadRegistros) *
            static_cast<streamoff>(sizeof(OrdenServicio));
    std::fstream archivo(ARCHIVO_ORDENES, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekp(0, ios::end);
    if (!archivo || archivo.tellp() != posicionFinalEsperada) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }

    orden.id = header.proximoID;
    orden.eliminado = false;
    orden.fechaCreacion = time(nullptr);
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
    std::fstream archivoHeader(ARCHIVO_ORDENES, ios::in | ios::out | ios::binary);
    if (!archivoHeader.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivoHeader.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    return archivoHeader ? ResultadoArchivoDetalles::Correcto
                         : ResultadoArchivoDetalles::ErrorEscritura;
}

ResultadoArchivoDetalles existeOrdenPorVehiculo(
    int idVehiculo, bool soloAbiertas, bool& existe) {
    existe = false;
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_ORDENES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        OrdenServicio orden;
        archivo.read(reinterpret_cast<char*>(&orden), sizeof(OrdenServicio));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (orden.id != indice + 1 ||
            !cadenaTerminada(orden.estado, sizeof(orden.estado))) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (!orden.eliminado && orden.idVehiculo == idVehiculo &&
            (!soloAbiertas || igualSinMayusculas(orden.estado, "Abierta"))) {
            existe = true;
            return ResultadoArchivoDetalles::Correcto;
        }
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles contarOrdenesAbiertasMecanico(
    int idMecanico, int& cantidad) {
    cantidad = 0;
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderOrdenes(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_ORDENES, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        OrdenServicio orden;
        archivo.read(reinterpret_cast<char*>(&orden), sizeof(OrdenServicio));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (orden.id != indice + 1 ||
            !cadenaTerminada(orden.estado, sizeof(orden.estado))) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (!orden.eliminado && orden.idMecanico == idMecanico &&
            igualSinMayusculas(orden.estado, "Abierta")) {
            ++cantidad;
        }
    }
    return ResultadoArchivoDetalles::Correcto;
}

bool textoNoVacio(const char* texto) {
    return ValidacionesEntrada::textoNoVacio(texto);
}

bool placaValida(const char* placa) {
    return ValidacionesEntrada::placaValida(placa);
}

bool telefonoValido(const char* telefono) {
    return ValidacionesEntrada::telefonoValido(telefono);
}

bool igualSinMayusculas(const char* a, const char* b) {
    return ValidacionesEntrada::igualSinMayusculas(a, b);
}

//SISTEMA DE VEHICULOS 
ResultadoArchivoDetalles leerHeaderVehiculos(ArchivoHeader& header) {
    std::ifstream archivo(ARCHIVO_VEHICULOS, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (header.cantidadRegistros < 0 ||
        header.cantidadRegistros == numeric_limits<int>::max() ||
        header.proximoID != header.cantidadRegistros + 1 ||
        header.registrosActivos < 0 ||
        header.registrosActivos > header.cantidadRegistros ||
        header.version != VERSION_ARCHIVO) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    archivo.seekg(0, ios::end);
    const streamoff tamEsperado = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(header.cantidadRegistros) * static_cast<streamoff>(sizeof(Vehiculo));
    if (!archivo || archivo.tellg() != tamEsperado) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles buscarVehiculoPorID(
    int id, Vehiculo& vehiculo, bool incluirEliminado, streamoff* posicionLeida) {
    if (id < 1) return ResultadoArchivoDetalles::IdInvalido;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderVehiculos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (id > header.cantidadRegistros) return ResultadoArchivoDetalles::RegistroNoEncontrado;

    const streamoff posicion = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(id - 1) * static_cast<streamoff>(sizeof(Vehiculo));
    if (posicionLeida != nullptr) *posicionLeida = posicion;
    std::ifstream archivo(ARCHIVO_VEHICULOS, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&vehiculo), sizeof(Vehiculo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (vehiculo.id != id) return ResultadoArchivoDetalles::RegistroInconsistente;
    if (vehiculo.eliminado && !incluirEliminado) {
        return ResultadoArchivoDetalles::RegistroNoEncontrado;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles buscarVehiculoPorPlaca(
    const char* placa, Vehiculo& vehiculo, bool incluirEliminado) {
    if (placa == nullptr || placa[0] == '\0') {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderVehiculos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_VEHICULOS, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        Vehiculo actual;
        archivo.read(reinterpret_cast<char*>(&actual), sizeof(Vehiculo));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (actual.id != indice + 1) return ResultadoArchivoDetalles::RegistroInconsistente;
        if (igualSinMayusculas(actual.placa, placa) &&
            (incluirEliminado || !actual.eliminado)) {
            vehiculo = actual;
            return ResultadoArchivoDetalles::Correcto;
        }
    }
    return ResultadoArchivoDetalles::RegistroNoEncontrado;
}

ResultadoArchivoDetalles guardarVehiculo(const Vehiculo& vehiculo) {
    if (vehiculo.id < 1) return ResultadoArchivoDetalles::IdInvalido;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderVehiculos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (vehiculo.id > header.cantidadRegistros) return ResultadoArchivoDetalles::IdInvalido;

    const streamoff posicion = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(vehiculo.id - 1) * static_cast<streamoff>(sizeof(Vehiculo));
    std::fstream archivo(ARCHIVO_VEHICULOS, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    Vehiculo existente;
    archivo.seekg(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&existente), sizeof(Vehiculo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (existente.id != vehiculo.id) return ResultadoArchivoDetalles::RegistroInconsistente;

    Vehiculo actualizado = vehiculo;
    actualizado.fechaCreacion = existente.fechaCreacion;
    actualizado.fechaUltimaModificacion = time(nullptr);
    if (!existente.eliminado && actualizado.eliminado) {
        if (header.registrosActivos == 0) return ResultadoArchivoDetalles::EncabezadoInvalido;
        --header.registrosActivos;
    } else if (existente.eliminado && !actualizado.eliminado) {
        if (header.registrosActivos >= header.cantidadRegistros) {
            return ResultadoArchivoDetalles::EncabezadoInvalido;
        }
        ++header.registrosActivos;
    }

    archivo.clear();
    archivo.seekp(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&actualizado), sizeof(Vehiculo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.flush();
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;

    if (existente.eliminado != actualizado.eliminado) {
        archivo.seekp(0, ios::beg);
        if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
        archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles agregarVehiculoArchivo(Vehiculo& vehiculo) {
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderVehiculos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (header.proximoID == numeric_limits<int>::max()) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    const streamoff posicion = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(header.cantidadRegistros) * static_cast<streamoff>(sizeof(Vehiculo));
    std::fstream archivo(ARCHIVO_VEHICULOS, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekp(0, ios::end);
    if (!archivo || archivo.tellp() != posicion) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }

    vehiculo.id = header.proximoID;
    vehiculo.eliminado = false;
    vehiculo.fechaCreacion = time(nullptr);
    vehiculo.fechaUltimaModificacion = vehiculo.fechaCreacion;
    archivo.seekp(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&vehiculo), sizeof(Vehiculo));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.flush();
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;

    ++header.cantidadRegistros;
    ++header.registrosActivos;
    ++header.proximoID;
    archivo.seekp(0, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    return archivo ? ResultadoArchivoDetalles::Correcto : ResultadoArchivoDetalles::ErrorEscritura;
}

bool datosVehiculoValidos(const Vehiculo& datos, int idIgnorado) {
    if (!cadenaTerminada(datos.placa, sizeof(datos.placa)) ||
        !cadenaTerminada(datos.marca, sizeof(datos.marca)) ||
        !cadenaTerminada(datos.modelo, sizeof(datos.modelo)) ||
        !cadenaTerminada(datos.nombrePropietario, sizeof(datos.nombrePropietario)) ||
        !cadenaTerminada(datos.cedulaPropietario, sizeof(datos.cedulaPropietario)) ||
        !cadenaTerminada(datos.telefonoPropietario, sizeof(datos.telefonoPropietario)) ||
        !placaValida(datos.placa) || !textoNoVacio(datos.marca) ||
        !textoNoVacio(datos.modelo) || datos.anio < 1950 || datos.anio > 2027 ||
        datos.kilometraje < 0 || !textoNoVacio(datos.nombrePropietario) ||
        !cedulaValida(datos.cedulaPropietario) ||
        !telefonoValido(datos.telefonoPropietario)) return false;

    Vehiculo existente;
    ResultadoArchivoDetalles busqueda = buscarVehiculoPorPlaca(datos.placa, existente);
    if (busqueda == ResultadoArchivoDetalles::RegistroNoEncontrado) return true;
    return busqueda == ResultadoArchivoDetalles::Correcto &&
        existente.id == idIgnorado;
}

bool capturarDatosVehiculo(Vehiculo& datos, int idIgnorado, int kilometrajeMinimo) {
    int campo = 0;
    while (campo < 8) {
        ResultadoEntrada resultado;
        switch (campo) {
            case 0:
                resultado = ValidacionesEntrada::leerTexto(
                    "Placa (6-7 caracteres alfanumericos): ", datos.placa, sizeof(datos.placa));
                if (resultado == ResultadoEntrada::Correcto) {
                    if (!placaValida(datos.placa)) {
                        cout << "[!] La placa debe tener 6 o 7 caracteres alfanumericos." << endl;
                        resultado = ResultadoEntrada::Reintentar;
                    } else {
                        Vehiculo existente;
                        ResultadoArchivoDetalles busqueda =
                            buscarVehiculoPorPlaca(datos.placa, existente);
                        if (busqueda == ResultadoArchivoDetalles::Correcto &&
                            existente.id != idIgnorado) {
                            cout << "[!] Esa placa ya esta registrada." << endl;
                            resultado = ResultadoEntrada::Reintentar;
                        } else if (busqueda != ResultadoArchivoDetalles::Correcto &&
                                   busqueda != ResultadoArchivoDetalles::RegistroNoEncontrado) {
                            cout << "[!] No se pudo consultar vehiculos.bin." << endl;
                            resultado = ResultadoEntrada::Reintentar;
                        } else {
                            ValidacionesEntrada::convertirAMayusculas(datos.placa);
                        }
                    }
                }
                break;
            case 1:
                resultado = ValidacionesEntrada::leerTexto("Marca: ", datos.marca, sizeof(datos.marca));
                break;
            case 2:
                resultado = ValidacionesEntrada::leerTexto("Modelo: ", datos.modelo, sizeof(datos.modelo));
                break;
            case 3:
                resultado = ValidacionesEntrada::leerEnteroRango("Anio (1950-2027): ", 1950, 2027, datos.anio);
                break;
            case 4:
                resultado = ValidacionesEntrada::leerEnteroRango(
                    "Kilometraje (no menor al actual): ", kilometrajeMinimo,
                    numeric_limits<int>::max(), datos.kilometraje);
                break;
            case 5:
                resultado = ValidacionesEntrada::leerTexto(
                    "Nombre del propietario: ", datos.nombrePropietario, sizeof(datos.nombrePropietario));
                break;
            case 6:
                resultado = ValidacionesEntrada::leerTexto(
                    "Cedula del propietario (digitos, V- o E- opcional): ",
                    datos.cedulaPropietario, sizeof(datos.cedulaPropietario));
                if (resultado == ResultadoEntrada::Correcto && !cedulaValida(datos.cedulaPropietario)) {
                    cout << "[!] Use solo digitos, opcionalmente precedidos por V- o E-." << endl;
                    resultado = ResultadoEntrada::Reintentar;
                }
                if (resultado == ResultadoEntrada::Correcto &&
                    (datos.cedulaPropietario[0] == 'v' || datos.cedulaPropietario[0] == 'e')) {
                    datos.cedulaPropietario[0] =
                        static_cast<char>(toupper(static_cast<unsigned char>(datos.cedulaPropietario[0])));
                }
                break;
            default:
                resultado = ValidacionesEntrada::leerTexto(
                    "Telefono del propietario (7-15 digitos): ",
                    datos.telefonoPropietario, sizeof(datos.telefonoPropietario));
                if (resultado == ResultadoEntrada::Correcto && !telefonoValido(datos.telefonoPropietario)) {
                    cout << "[!] Ingrese un telefono con 7-15 digitos; puede usar +, espacios, guiones o parentesis." << endl;
                    resultado = ResultadoEntrada::Reintentar;
                }
                break;
        }
        if (!ValidacionesEntrada::procesarResultado(resultado, campo)) return false;
    }
    return true;
}

ResultadoArchivoDetalles agregarVehiculo(Vehiculo& datos) {
    if (!datosVehiculoValidos(datos, -1)) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }
    for (size_t i = 0; datos.placa[i] != '\0'; ++i)
        datos.placa[i] = static_cast<char>(toupper(static_cast<unsigned char>(datos.placa[i])));
    if (datos.cedulaPropietario[0] == 'v' || datos.cedulaPropietario[0] == 'e')
        datos.cedulaPropietario[0] = static_cast<char>(toupper(static_cast<unsigned char>(datos.cedulaPropietario[0])));
    if (datos.fechaRegistro[0] == '\0') obtenerFechaActual(datos.fechaRegistro, sizeof(datos.fechaRegistro));
    return agregarVehiculoArchivo(datos);
}

bool actualizarVehiculo(SistemaTaller* s, int id, Vehiculo datos) {
    (void)s;
    Vehiculo existente;
    if (buscarVehiculoPorID(id, existente) != ResultadoArchivoDetalles::Correcto ||
        !datosVehiculoValidos(datos, id) ||
        datos.kilometraje < existente.kilometraje) return false;

    for (size_t i = 0; datos.placa[i] != '\0'; ++i)
        datos.placa[i] = static_cast<char>(toupper(static_cast<unsigned char>(datos.placa[i])));
    if (datos.cedulaPropietario[0] == 'v' || datos.cedulaPropietario[0] == 'e')
        datos.cedulaPropietario[0] = static_cast<char>(toupper(static_cast<unsigned char>(datos.cedulaPropietario[0])));
    datos.id = existente.id;
    datos.eliminado = existente.eliminado;
    memcpy(datos.fechaRegistro, existente.fechaRegistro, sizeof(datos.fechaRegistro));
    datos.fechaCreacion = existente.fechaCreacion;
    return guardarVehiculo(datos) == ResultadoArchivoDetalles::Correcto;
}

bool eliminarVehiculo(SistemaTaller* s, int id) {
    (void)s;
    Vehiculo vehiculo;
    if (buscarVehiculoPorID(id, vehiculo) != ResultadoArchivoDetalles::Correcto) return false;

    bool existeOrden = false;
    if (existeOrdenPorVehiculo(id, false, existeOrden) !=
            ResultadoArchivoDetalles::Correcto ||
        existeOrden) return false;

    vehiculo.eliminado = true;
    return guardarVehiculo(vehiculo) == ResultadoArchivoDetalles::Correcto;
}

void mostrarVehiculo(const Vehiculo& vehiculo) {
    cout << "\n--- DETALLE DEL VEHICULO ---" << endl;
    cout << "ID: " << vehiculo.id << endl;
    cout << "Placa: " << vehiculo.placa << endl;
    cout << "Marca: " << vehiculo.marca << endl;
    cout << "Modelo: " << vehiculo.modelo << endl;
    cout << "Anio: " << vehiculo.anio << endl;
    cout << "Kilometraje: " << vehiculo.kilometraje << endl;
    cout << "Fecha de registro: " << vehiculo.fechaRegistro << endl;
    cout << "Propietario: " << vehiculo.nombrePropietario << endl;
    cout << "Cedula del propietario: " << vehiculo.cedulaPropietario << endl;
    cout << "Telefono del propietario: " << vehiculo.telefonoPropietario << endl;
}






// SISTEMA DE MECANICOS
ResultadoArchivoDetalles leerHeaderMecanicos(ArchivoHeader& header) {
    std::ifstream archivo(ARCHIVO_MECANICOS, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (header.cantidadRegistros < 0 ||
        header.cantidadRegistros == numeric_limits<int>::max() ||
        header.proximoID != header.cantidadRegistros + 1 ||
        header.registrosActivos < 0 ||
        header.registrosActivos > header.cantidadRegistros ||
        header.version != VERSION_ARCHIVO) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    archivo.seekg(0, ios::end);
    const streamoff tamEsperado = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(header.cantidadRegistros) * static_cast<streamoff>(sizeof(Mecanico));
    if (!archivo || archivo.tellg() != tamEsperado) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles buscarMecanicoPorID(
    int id, Mecanico& mecanico, bool incluirEliminado = false) {
    if (id < 1) return ResultadoArchivoDetalles::IdInvalido;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderMecanicos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (id > header.cantidadRegistros) return ResultadoArchivoDetalles::RegistroNoEncontrado;

    const streamoff posicion = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(id - 1) * static_cast<streamoff>(sizeof(Mecanico));
    std::ifstream archivo(ARCHIVO_MECANICOS, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&mecanico), sizeof(Mecanico));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (mecanico.id != id) return ResultadoArchivoDetalles::RegistroInconsistente;
    if (mecanico.eliminado && !incluirEliminado) {
        return ResultadoArchivoDetalles::RegistroNoEncontrado;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles buscarMecanicoPorCedula(
    const char* cedula, Mecanico& mecanico, bool incluirEliminado = true) {
    if (cedula == nullptr || cedula[0] == '\0') {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderMecanicos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_MECANICOS, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        Mecanico actual;
        archivo.read(reinterpret_cast<char*>(&actual), sizeof(Mecanico));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (actual.id != indice + 1) return ResultadoArchivoDetalles::RegistroInconsistente;
        if (igualSinMayusculas(actual.cedula, cedula) &&
            (incluirEliminado || !actual.eliminado)) {
            mecanico = actual;
            return ResultadoArchivoDetalles::Correcto;
        }
    }
    return ResultadoArchivoDetalles::RegistroNoEncontrado;
}

ResultadoArchivoDetalles guardarMecanico(const Mecanico& mecanico) {
    if (mecanico.id < 1) return ResultadoArchivoDetalles::IdInvalido;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderMecanicos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (mecanico.id > header.cantidadRegistros) return ResultadoArchivoDetalles::IdInvalido;

    const streamoff posicion = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(mecanico.id - 1) * static_cast<streamoff>(sizeof(Mecanico));
    std::fstream archivo(ARCHIVO_MECANICOS, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    Mecanico existente;
    archivo.seekg(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&existente), sizeof(Mecanico));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (existente.id != mecanico.id) return ResultadoArchivoDetalles::RegistroInconsistente;

    Mecanico actualizado = mecanico;
    actualizado.fechaCreacion = existente.fechaCreacion;
    actualizado.fechaUltimaModificacion = time(nullptr);
    if (!existente.eliminado && actualizado.eliminado) {
        if (header.registrosActivos == 0) return ResultadoArchivoDetalles::EncabezadoInvalido;
        --header.registrosActivos;
    } else if (existente.eliminado && !actualizado.eliminado) {
        if (header.registrosActivos >= header.cantidadRegistros) {
            return ResultadoArchivoDetalles::EncabezadoInvalido;
        }
        ++header.registrosActivos;
    }

    archivo.clear();
    archivo.seekp(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&actualizado), sizeof(Mecanico));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.flush();
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;

    if (existente.eliminado != actualizado.eliminado) {
        archivo.seekp(0, ios::beg);
        if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
        archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles agregarMecanico(Mecanico& mecanico) {
    if (!cadenaTerminada(mecanico.nombre, sizeof(mecanico.nombre)) ||
        !cadenaTerminada(mecanico.cedula, sizeof(mecanico.cedula)) ||
        !cadenaTerminada(mecanico.especialidad, sizeof(mecanico.especialidad)) ||
        !textoNoVacio(mecanico.nombre) || !cedulaValida(mecanico.cedula)) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ValidacionesEntrada::convertirAMayusculas(mecanico.cedula);
    ValidacionesEntrada::convertirAMayusculas(mecanico.especialidad);
    const char* especialidades[] = {"MOTOR", "FRENOS", "ELECTRICIDAD", "SUSPENSION", "GENERAL"};
    bool especialidadValida = false;
    for (size_t i = 0; i < sizeof(especialidades) / sizeof(especialidades[0]); ++i) {
        if (strcmp(mecanico.especialidad, especialidades[i]) == 0) {
            especialidadValida = true;
            break;
        }
    }
    if (!especialidadValida) return ResultadoArchivoDetalles::ParametrosInvalidos;

    Mecanico existente;
    ResultadoArchivoDetalles resultado = buscarMecanicoPorCedula(mecanico.cedula, existente);
    if (resultado == ResultadoArchivoDetalles::Correcto) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }
    if (resultado != ResultadoArchivoDetalles::RegistroNoEncontrado) return resultado;

    ArchivoHeader header;
    resultado = leerHeaderMecanicos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (header.proximoID == numeric_limits<int>::max()) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    const streamoff posicion = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(header.cantidadRegistros) * static_cast<streamoff>(sizeof(Mecanico));
    std::fstream archivo(ARCHIVO_MECANICOS, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekp(0, ios::end);
    if (!archivo || archivo.tellp() != posicion) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }

    mecanico.id = header.proximoID;
    mecanico.eliminado = false;
    if (mecanico.fechaIngreso[0] == '\0') {
        obtenerFechaActual(mecanico.fechaIngreso, sizeof(mecanico.fechaIngreso));
    }
    mecanico.fechaCreacion = time(nullptr);
    mecanico.fechaUltimaModificacion = mecanico.fechaCreacion;
    archivo.seekp(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&mecanico), sizeof(Mecanico));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.flush();
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;

    ++header.cantidadRegistros;
    ++header.registrosActivos;
    ++header.proximoID;
    archivo.seekp(0, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    return archivo ? ResultadoArchivoDetalles::Correcto : ResultadoArchivoDetalles::ErrorEscritura;
}

bool capturarDatosMecanico(Mecanico& datos) {
    const char* especialidades[] = {"MOTOR", "FRENOS", "ELECTRICIDAD", "SUSPENSION", "GENERAL"};
    int campo = 0;
    while (campo < 3) {
        ResultadoEntrada resultado;
        if (campo == 0) {
            resultado = ValidacionesEntrada::leerTexto("Nombre completo: ", datos.nombre, sizeof(datos.nombre));
        } else if (campo == 1) {
            resultado = ValidacionesEntrada::leerTexto("Cedula: ", datos.cedula, sizeof(datos.cedula));
            if (resultado == ResultadoEntrada::Correcto && !cedulaValida(datos.cedula)) {
                cout << "[!] Cedula invalida; use digitos, opcionalmente precedidos por V- o E-." << endl;
                resultado = ResultadoEntrada::Reintentar;
            }
            if (resultado == ResultadoEntrada::Correcto) {
                Mecanico existente;
                ResultadoArchivoDetalles busqueda =
                    buscarMecanicoPorCedula(datos.cedula, existente);
                if (busqueda == ResultadoArchivoDetalles::Correcto) {
                    cout << "[!] Esa cedula ya esta registrada." << endl;
                    resultado = ResultadoEntrada::Reintentar;
                } else if (busqueda != ResultadoArchivoDetalles::RegistroNoEncontrado) {
                    cout << "[!] No se pudo consultar mecanicos.bin." << endl;
                    resultado = ResultadoEntrada::Reintentar;
                }
            }
            if (resultado == ResultadoEntrada::Correcto) {
                ValidacionesEntrada::convertirAMayusculas(datos.cedula);
            }
        } else {
            resultado = ValidacionesEntrada::leerTexto(
                "Especialidad (MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION, GENERAL): ",
                datos.especialidad, sizeof(datos.especialidad));
            if (resultado == ResultadoEntrada::Correcto) {
                ValidacionesEntrada::convertirAMayusculas(datos.especialidad);
                bool valida = false;
                for (const char* especialidad : especialidades) {
                    if (strcmp(datos.especialidad, especialidad) == 0) valida = true;
                }
                if (!valida) {
                    cout << "[!] Seleccione una de las especialidades indicadas." << endl;
                    resultado = ResultadoEntrada::Reintentar;
                }
            }
        }
        if (!ValidacionesEntrada::procesarResultado(resultado, campo)) return false;
    }
    return true;
}

ResultadoArchivoDetalles eliminarMecanico(SistemaTaller* s, int id) {
    (void)s;
    Mecanico mecanico;
    ResultadoArchivoDetalles resultado = buscarMecanicoPorID(id, mecanico);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    int ordenesAbiertas = 0;
    resultado = contarOrdenesAbiertasMecanico(id, ordenesAbiertas);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (ordenesAbiertas > 0) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    mecanico.eliminado = true;
    return guardarMecanico(mecanico);
}



void mostrarMecanicoUnico(const Mecanico& mecanico) {
    cout << "-------------------------------------------" << endl;
    cout << "ID: " << mecanico.id << endl;
    cout << "Nombre: " << mecanico.nombre << endl;
    cout << "Cedula: " << mecanico.cedula << endl;
    cout << "Especialidad: " << mecanico.especialidad << endl;
    cout << "Fecha Ingreso: " << mecanico.fechaIngreso << endl;
    cout << "--------------------------------------------" << endl;
}

void mostrarMecanico(SistemaTaller* s) {
    (void)s;
    int id = 0;
    if (!leerEnteroRango("Ingrese el ID del mecanico a mostrar: ",
                         numeric_limits<int>::min(), numeric_limits<int>::max(), id)) return;
    Mecanico mecanico;
    if (buscarMecanicoPorID(id, mecanico) == ResultadoArchivoDetalles::Correcto) {
        mostrarMecanicoUnico(mecanico);
    } else {
        cout << "[!] Mecanico no encontrado o no se pudo leer mecanicos.bin." << endl;
    }
}


void mostrarListaMecanico(SistemaTaller* s) {
    (void)s;
    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderMecanicos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) {
        cout << "[!] No se pudo consultar mecanicos.bin." << endl;
        return;
    }
    if (header.cantidadRegistros == 0) {
        cout << "\n[!] No hay mecanicos registrados para mostrar." << endl;
        return;
    }

    LectorRegistrosArchivo<Mecanico> lector;
    resultado = lector.abrir(ARCHIVO_MECANICOS, header);
    if (resultado != ResultadoArchivoDetalles::Correcto) {
        cout << "[!] No se pudo leer mecanicos.bin." << endl;
        return;
    }

    cout << "\n==== LISTA DE MECANICOS (" << header.cantidadRegistros << ") =====" << endl;
    for (int i = 0; i < header.cantidadRegistros; ++i) {
        Mecanico mecanico;
        resultado = lector.siguiente(mecanico);
        if (resultado != ResultadoArchivoDetalles::Correcto) {
            cout << "[!] Error al leer un registro de mecanicos.bin." << endl;
            break;
        }
        mostrarMecanicoUnico(mecanico);
        cout << "Estado: " << (mecanico.eliminado ? "DADO DE BAJA" : "ACTIVO") << endl;
        int ordenesAbiertas = 0;
        ResultadoArchivoDetalles lecturaOrdenes =
            contarOrdenesAbiertasMecanico(mecanico.id, ordenesAbiertas);
        cout << "Ordenes abiertas: ";
        if (lecturaOrdenes == ResultadoArchivoDetalles::Correcto) {
            cout << ordenesAbiertas << endl;
        } else {
            cout << "[!] No se pudieron consultar ordenes.bin." << endl;
        }
    }
}

// SISTEMA DE REPUESTOS
ResultadoArchivoDetalles leerHeaderRepuestos(ArchivoHeader& header) {
    std::ifstream archivo(ARCHIVO_REPUESTOS, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    archivo.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (header.cantidadRegistros < 0 ||
        header.cantidadRegistros == numeric_limits<int>::max() ||
        header.proximoID != header.cantidadRegistros + 1 ||
        header.registrosActivos < 0 ||
        header.registrosActivos > header.cantidadRegistros ||
        header.version != VERSION_ARCHIVO) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    archivo.seekg(0, ios::end);
    const streamoff tamEsperado = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(header.cantidadRegistros) * static_cast<streamoff>(sizeof(Repuesto));
    if (!archivo || archivo.tellg() != tamEsperado) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles buscarRepuestoPorID(
    int id, Repuesto& repuesto, bool incluirEliminado) {
    if (id < 1) return ResultadoArchivoDetalles::IdInvalido;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderRepuestos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (id > header.cantidadRegistros) return ResultadoArchivoDetalles::RegistroNoEncontrado;

    const streamoff posicion = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(id - 1) * static_cast<streamoff>(sizeof(Repuesto));
    std::ifstream archivo(ARCHIVO_REPUESTOS, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&repuesto), sizeof(Repuesto));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (repuesto.id != id) return ResultadoArchivoDetalles::RegistroInconsistente;
    if (repuesto.eliminado && !incluirEliminado) {
        return ResultadoArchivoDetalles::RegistroNoEncontrado;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles buscarRepuestoPorCodigo(
    const char* codigo, Repuesto& repuesto, bool incluirEliminado = false) {
    if (codigo == nullptr || codigo[0] == '\0') {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderRepuestos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_REPUESTOS, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        Repuesto actual;
        archivo.read(reinterpret_cast<char*>(&actual), sizeof(Repuesto));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (actual.id != indice + 1 ||
            !cadenaTerminada(actual.codigo, sizeof(actual.codigo))) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (igualSinMayusculas(actual.codigo, codigo) &&
            (incluirEliminado || !actual.eliminado)) {
            repuesto = actual;
            return ResultadoArchivoDetalles::Correcto;
        }
    }
    return ResultadoArchivoDetalles::RegistroNoEncontrado;
}

ResultadoArchivoDetalles buscarRepuestoPorNombreParcial(
    const char* subcadena, Repuesto& repuesto) {
    if (subcadena == nullptr || subcadena[0] == '\0') {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderRepuestos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    std::ifstream archivo(ARCHIVO_REPUESTOS, ios::in | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekg(sizeof(ArchivoHeader), ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;

    for (int indice = 0; indice < header.cantidadRegistros; ++indice) {
        Repuesto actual;
        archivo.read(reinterpret_cast<char*>(&actual), sizeof(Repuesto));
        if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
        if (actual.id != indice + 1 ||
            !cadenaTerminada(actual.nombre, sizeof(actual.nombre))) {
            return ResultadoArchivoDetalles::RegistroInconsistente;
        }
        if (!actual.eliminado && contieneSinMayusculas(actual.nombre, subcadena)) {
            repuesto = actual;
            return ResultadoArchivoDetalles::Correcto;
        }
    }
    return ResultadoArchivoDetalles::RegistroNoEncontrado;
}

ResultadoArchivoDetalles guardarRepuesto(const Repuesto& repuesto) {
    if (repuesto.id < 1) return ResultadoArchivoDetalles::IdInvalido;

    ArchivoHeader header;
    ResultadoArchivoDetalles resultado = leerHeaderRepuestos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (repuesto.id > header.cantidadRegistros) return ResultadoArchivoDetalles::IdInvalido;

    const streamoff posicion = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(repuesto.id - 1) * static_cast<streamoff>(sizeof(Repuesto));
    std::fstream archivo(ARCHIVO_REPUESTOS, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;

    Repuesto existente;
    archivo.seekg(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    archivo.read(reinterpret_cast<char*>(&existente), sizeof(Repuesto));
    if (!archivo) return ResultadoArchivoDetalles::ErrorLectura;
    if (existente.id != repuesto.id) return ResultadoArchivoDetalles::RegistroInconsistente;

    Repuesto actualizado = repuesto;
    actualizado.fechaCreacion = existente.fechaCreacion;
    actualizado.fechaUltimaModificacion = time(nullptr);
    if (!existente.eliminado && actualizado.eliminado) {
        if (header.registrosActivos == 0) return ResultadoArchivoDetalles::EncabezadoInvalido;
        --header.registrosActivos;
    } else if (existente.eliminado && !actualizado.eliminado) {
        if (header.registrosActivos >= header.cantidadRegistros) {
            return ResultadoArchivoDetalles::EncabezadoInvalido;
        }
        ++header.registrosActivos;
    }

    archivo.clear();
    archivo.seekp(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&actualizado), sizeof(Repuesto));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.flush();
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;

    if (existente.eliminado != actualizado.eliminado) {
        archivo.seekp(0, ios::beg);
        if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
        archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    }
    return ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles agregarRepuesto(Repuesto& repuesto) {
    if (!cadenaTerminada(repuesto.codigo, sizeof(repuesto.codigo)) ||
        !cadenaTerminada(repuesto.nombre, sizeof(repuesto.nombre)) ||
        !cadenaTerminada(repuesto.marca, sizeof(repuesto.marca)) ||
        !textoNoVacio(repuesto.codigo) || !textoNoVacio(repuesto.nombre) ||
        !textoNoVacio(repuesto.marca) || repuesto.precio <= 0.0f ||
        repuesto.stock < 0 || repuesto.stockMinimo < 0) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }

    ValidacionesEntrada::convertirAMayusculas(repuesto.codigo);
    Repuesto existente;
    ResultadoArchivoDetalles resultado =
        buscarRepuestoPorCodigo(repuesto.codigo, existente);
    if (resultado == ResultadoArchivoDetalles::Correcto) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }
    if (resultado != ResultadoArchivoDetalles::RegistroNoEncontrado) return resultado;

    ArchivoHeader header;
    resultado = leerHeaderRepuestos(header);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (header.proximoID == numeric_limits<int>::max()) {
        return ResultadoArchivoDetalles::EncabezadoInvalido;
    }

    const streamoff posicion = static_cast<streamoff>(sizeof(ArchivoHeader)) +
        static_cast<streamoff>(header.cantidadRegistros) * static_cast<streamoff>(sizeof(Repuesto));
    std::fstream archivo(ARCHIVO_REPUESTOS, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) return ResultadoArchivoDetalles::ArchivoNoDisponible;
    archivo.seekp(0, ios::end);
    if (!archivo || archivo.tellp() != posicion) {
        return ResultadoArchivoDetalles::RegistroInconsistente;
    }

    repuesto.id = header.proximoID;
    repuesto.eliminado = false;
    if (repuesto.fechaRegistro[0] == '\0') {
        obtenerFechaActual(repuesto.fechaRegistro, sizeof(repuesto.fechaRegistro));
    }
    repuesto.fechaCreacion = time(nullptr);
    repuesto.fechaUltimaModificacion = repuesto.fechaCreacion;
    archivo.seekp(posicion, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&repuesto), sizeof(Repuesto));
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.flush();
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;

    ++header.cantidadRegistros;
    ++header.registrosActivos;
    ++header.proximoID;
    archivo.seekp(0, ios::beg);
    if (!archivo) return ResultadoArchivoDetalles::ErrorEscritura;
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    return archivo ? ResultadoArchivoDetalles::Correcto : ResultadoArchivoDetalles::ErrorEscritura;
}

ResultadoArchivoDetalles registrarEntradaMercancia(int idRepuesto, int cantidadAdicional) {
    if (cantidadAdicional <= 0) return ResultadoArchivoDetalles::ParametrosInvalidos;
    Repuesto repuesto;
    ResultadoArchivoDetalles resultado = buscarRepuestoPorID(idRepuesto, repuesto);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (repuesto.stock > numeric_limits<int>::max() - cantidadAdicional) {
        return ResultadoArchivoDetalles::ParametrosInvalidos;
    }
    repuesto.stock += cantidadAdicional;
    return guardarRepuesto(repuesto);
}

ResultadoArchivoDetalles cambiarPrecioRepuesto(int idRepuesto, float nuevoPrecio) {
    if (nuevoPrecio <= 0.0f) return ResultadoArchivoDetalles::ParametrosInvalidos;
    Repuesto repuesto;
    ResultadoArchivoDetalles resultado = buscarRepuestoPorID(idRepuesto, repuesto);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    repuesto.precio = nuevoPrecio;
    return guardarRepuesto(repuesto);
}

ResultadoArchivoDetalles eliminarRepuesto(int id) {
    Repuesto repuesto;
    ResultadoArchivoDetalles resultado = buscarRepuestoPorID(id, repuesto);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;

    bool existe = false;
    resultado = existeDetalleDeRepuesto(id, existe);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (existe) return ResultadoArchivoDetalles::ParametrosInvalidos;

    repuesto.eliminado = true;
    return guardarRepuesto(repuesto);
}

bool capturarDatosRepuesto(Repuesto& datos) {
    int campo = 0;
    double precio = 0.0;
    while (campo < 6) {
        ResultadoEntrada resultado;
        switch (campo) {
            case 0:
                resultado = ValidacionesEntrada::leerTexto("Codigo: ", datos.codigo, sizeof(datos.codigo));
                if (resultado == ResultadoEntrada::Correcto) {
                    Repuesto existente;
                    ResultadoArchivoDetalles busqueda =
                        buscarRepuestoPorCodigo(datos.codigo, existente);
                    if (busqueda == ResultadoArchivoDetalles::Correcto) {
                        cout << "[!] Ese codigo ya esta registrado." << endl;
                        resultado = ResultadoEntrada::Reintentar;
                    } else if (busqueda != ResultadoArchivoDetalles::RegistroNoEncontrado) {
                        cout << "[!] No se pudo consultar repuestos.bin." << endl;
                        resultado = ResultadoEntrada::Reintentar;
                    } else {
                        ValidacionesEntrada::convertirAMayusculas(datos.codigo);
                    }
                }
                break;
            case 1:
                resultado = ValidacionesEntrada::leerTexto("Nombre: ", datos.nombre, sizeof(datos.nombre));
                break;
            case 2:
                resultado = ValidacionesEntrada::leerTexto("Marca: ", datos.marca, sizeof(datos.marca));
                break;
            case 3:
                resultado = ValidacionesEntrada::leerDecimalRango(
                    "Precio unitario (> 0): ", numeric_limits<double>::min(),
                    numeric_limits<float>::max(), precio);
                if (resultado == ResultadoEntrada::Correcto) datos.precio = static_cast<float>(precio);
                break;
            case 4:
                resultado = ValidacionesEntrada::leerEnteroRango(
                    "Stock inicial (0 o mayor): ", 0, numeric_limits<int>::max(), datos.stock);
                break;
            default:
                resultado = ValidacionesEntrada::leerEnteroRango(
                    "Stock minimo (0 o mayor): ", 0, numeric_limits<int>::max(), datos.stockMinimo);
                break;
        }
        if (!ValidacionesEntrada::procesarResultado(resultado, campo)) return false;
    }
    return true;
}

void mostrarRepuesto(const Repuesto& repuesto) {
    cout << "-------------------------------------------" << endl;
    cout << "ID: " << repuesto.id << endl;
    cout << "Nombre: " << repuesto.nombre << endl;
    cout << "Codigo: " << repuesto.codigo << endl;
    cout << "Marca: " << repuesto.marca << endl;
    cout << "Precio $: " << repuesto.precio << endl;
    cout << "Stock disponible: " << repuesto.stock;
    if (repuesto.stock <= repuesto.stockMinimo) cout << " [BAJO STOCK]";
    cout << endl;
    cout << "Stock minimo: " << repuesto.stockMinimo << endl;
    cout << "--------------------------------------------" << endl;
}

void mostrarResultadoBusquedaRepuesto(
    ResultadoArchivoDetalles resultado, const Repuesto& repuesto) {
    if (resultado == ResultadoArchivoDetalles::Correcto) {
        mostrarRepuesto(repuesto);
    } else if (resultado == ResultadoArchivoDetalles::RegistroNoEncontrado) {
        cout << "[!] Repuesto no encontrado." << endl;
    } else {
        cout << "[!] No se pudo consultar repuestos.bin ("
             << static_cast<int>(resultado) << ")." << endl;
    }
}







//SISTEMA DE ORDEN DE SERVICIO
ResultadoArchivoDetalles abrirOrden(
    SistemaTaller* s, int idVehiculo, int idMecanico,
    const char* descripcionFalla, int KilometrajeIngreso,
    const char* fechaActual, int& idOrdenCreada) {
    (void)s;
    idOrdenCreada = 0;
    OrdenServicio nuevaO = {};
    Vehiculo vehiculo;
    Mecanico mecanico;
    ResultadoArchivoDetalles resultado = buscarVehiculoPorID(idVehiculo, vehiculo);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    resultado = buscarMecanicoPorID(idMecanico, mecanico);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    if (descripcionFalla == nullptr ||
        memchr(descripcionFalla, '\0', sizeof(nuevaO.descripcionFalla)) == nullptr ||
        descripcionFalla[0] == '\0' || fechaActual == nullptr ||
        !fechaValida(fechaActual) || KilometrajeIngreso < vehiculo.kilometraje) {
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
    strcpy(nuevaO.descripcionFalla, descripcionFalla);
    nuevaO.kilometrajeIngreso = KilometrajeIngreso;
    strcpy(nuevaO.fechaApertura, fechaActual);
    strcpy(nuevaO.fechaCierre, "Pendiente");
    strcpy(nuevaO.estado, "Abierta");
    nuevaO.manoObra = 0.0f;

    Vehiculo vehiculoAnterior = vehiculo;
    vehiculo.kilometraje = KilometrajeIngreso;
    resultado = guardarVehiculo(vehiculo);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    resultado = agregarOrden(nuevaO);
    if (resultado != ResultadoArchivoDetalles::Correcto) {
        ResultadoArchivoDetalles resultadoRestauracion = guardarVehiculo(vehiculoAnterior);
        if (resultadoRestauracion != ResultadoArchivoDetalles::Correcto) {
            return resultadoRestauracion;
        }
        return resultado;
    }
    idOrdenCreada = nuevaO.id;
    return ResultadoArchivoDetalles::Correcto;
}

bool agregarRepuestoAOrden(SistemaTaller* s, int idOrden, int idRepuesto, int cantidad) {
    (void)s;
    OrdenServicio orden;
    if (buscarOrdenPorID(idOrden, orden) != ResultadoArchivoDetalles::Correcto ||
        strcmp(orden.estado, "Abierta") != 0 || cantidad <= 0) return false;

    Repuesto repuesto;
    if (buscarRepuestoPorID(idRepuesto, repuesto) !=
            ResultadoArchivoDetalles::Correcto ||
        repuesto.stock < cantidad) return false;

    DetalleArchivo detalle;
    ResultadoArchivoDetalles resultado =
        buscarDetalleOrdenRepuesto(idOrden, idRepuesto, detalle);
    if (resultado == ResultadoArchivoDetalles::Correcto) {
        if (detalle.cantidad > numeric_limits<int>::max() - cantidad) return false;
        detalle.cantidad += cantidad;
        resultado = actualizarDetallePorID(detalle.idDetalle, detalle);
    } else if (resultado == ResultadoArchivoDetalles::RegistroNoEncontrado) {
        DetalleArchivo nuevo = {};
        nuevo.idOrden = idOrden;
        nuevo.idRepuesto = repuesto.id;
        strcpy(nuevo.codigoRepuesto, repuesto.codigo);
        strcpy(nuevo.nombreRepuesto, repuesto.nombre);
        nuevo.precioUnitario = repuesto.precio;
        nuevo.cantidad = cantidad;
        resultado = crearDetalleArchivo(nuevo);
    }

    if (resultado != ResultadoArchivoDetalles::Correcto) return false;
    repuesto.stock -= cantidad;
    return guardarRepuesto(repuesto) == ResultadoArchivoDetalles::Correcto;
}

bool quitarRepuestoDeOrden(SistemaTaller* s, int idOrden, int idRepuesto) {
    (void)s;
    OrdenServicio orden;
    if (buscarOrdenPorID(idOrden, orden) != ResultadoArchivoDetalles::Correcto ||
        strcmp(orden.estado, "Abierta") != 0) return false;

    DetalleArchivo detalle;
    if (buscarDetalleOrdenRepuesto(idOrden, idRepuesto, detalle) !=
        ResultadoArchivoDetalles::Correcto) return false;
    Repuesto repuesto;
    if (buscarRepuestoPorID(idRepuesto, repuesto) !=
            ResultadoArchivoDetalles::Correcto ||
        detalle.cantidad <= 0 ||
        repuesto.stock > numeric_limits<int>::max() - detalle.cantidad) return false;

    detalle.eliminado = true;
    if (actualizarDetallePorID(detalle.idDetalle, detalle) !=
        ResultadoArchivoDetalles::Correcto) return false;
    repuesto.stock += detalle.cantidad;
    return guardarRepuesto(repuesto) == ResultadoArchivoDetalles::Correcto;
}

bool cerrarOrden(SistemaTaller* s, int idOrden, float manoObra, const char* fechaActual) {
    (void)s;
    OrdenServicio orden;
    if (buscarOrdenPorID(idOrden, orden) != ResultadoArchivoDetalles::Correcto ||
        strcmp(orden.estado, "Abierta") != 0 || manoObra < 0.0f ||
        fechaActual == nullptr || !fechaValida(fechaActual)) return false;

    size_t cantidadDetalles = 0;
    if (contarDetallesDeOrden(idOrden, cantidadDetalles) !=
            ResultadoArchivoDetalles::Correcto ||
        (manoObra == 0.0f && cantidadDetalles == 0)) return false;

    orden.manoObra = manoObra;
    strcpy(orden.fechaCierre, fechaActual);
    strcpy(orden.estado, "Cerrada");
    return guardarOrden(orden) == ResultadoArchivoDetalles::Correcto;
}

bool anularOrden(SistemaTaller* s, int idOrden) {
    OrdenServicio orden;
    if (buscarOrdenPorID(idOrden, orden) != ResultadoArchivoDetalles::Correcto ||
        (strcmp(orden.estado, "Abierta") != 0 && strcmp(orden.estado, "Cerrada") != 0)) {
        return false;
    }
    if (validarRestitucionStockOrden(s, idOrden) != ResultadoArchivoDetalles::Correcto ||
        restituirStockOrden(s, idOrden) != ResultadoArchivoDetalles::Correcto) return false;
    strcpy(orden.estado, "Anulada");
    return guardarOrden(orden) == ResultadoArchivoDetalles::Correcto;
}

ResultadoArchivoDetalles calcularTotalOrden(const OrdenServicio* orden, float& total) {
    total = 0.0f;
    if (orden == nullptr) return ResultadoArchivoDetalles::ParametrosInvalidos;

    float costoRepuestos = 0.0f;
    ResultadoArchivoDetalles resultado =
        calcularCostoRepuestosOrden(orden->id, costoRepuestos);
    if (resultado != ResultadoArchivoDetalles::Correcto) return resultado;
    total = orden->manoObra + costoRepuestos;
    return ResultadoArchivoDetalles::Correcto;
}

//SISTEMA MAIN
int main() {
    Taller taller = {};
    ResultadoArchivoDetalles lecturaTaller = leerTaller(taller);
    if (lecturaTaller == ResultadoArchivoDetalles::Correcto) {
        cout << "[OK] Datos del taller cargados desde disco (" << taller.nombre << ")." << endl;
    } else if (lecturaTaller == ResultadoArchivoDetalles::ArchivoNoDisponible) {
        if (!Interfaz::capturarDatosTaller(
                taller.nombre, sizeof(taller.nombre),
                taller.rif, sizeof(taller.rif),
                taller.direccion, sizeof(taller.direccion),
                taller.telefono, sizeof(taller.telefono))) {
            cout << "[!] No se pudieron leer los datos del taller." << endl;
            return 1;
        }
        taller.fechaCreacion = time(nullptr);
        taller.fechaUltimaModificacion = taller.fechaCreacion;
        ResultadoArchivoDetalles guardadoTaller = guardarTaller(taller);
        if (guardadoTaller == ResultadoArchivoDetalles::Correcto) {
            cout << "[OK] Archivo taller.bin creado exitosamente." << endl;
>>>>>>> a69ac67459e107bf57eaedb5dff0a21615efd5fb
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

<<<<<<< HEAD
    Interfaz::iniciar(&sistema, sistema.taller.getNombre());
=======
    Interfaz::iniciar(&sistema, sistema.taller.nombre);
>>>>>>> a69ac67459e107bf57eaedb5dff0a21615efd5fb
    return 0;
}