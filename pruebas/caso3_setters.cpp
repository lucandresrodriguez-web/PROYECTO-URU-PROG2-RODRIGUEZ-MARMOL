#include "../repuestos/OperacionesRepuestos.hpp"
#include "../vehiculos/vehiculos.hpp"

#include <cstdio>
#include <fstream>
#include <iostream>

namespace {

bool obtenerTamano(const char* ruta, std::streamoff& tamano) {
    std::ifstream archivo(ruta, std::ios::binary | std::ios::ate);
    if (!archivo) {
        return false;
    }
    tamano = archivo.tellg();
    return tamano >= 0;
}

}

int main() {
    Vehiculo vehiculo(
        "ABC123", "Toyota", "Corolla", 2018, 12000,
        "Juan Perez", "1234567", "04141234567", "2024-01-01");
    const bool anioRechazado =
        !vehiculo.setAnio(1900) && vehiculo.getAnio() == 2018;

    const char* ruta = "caso3_repuestos.bin";
    std::remove(ruta);
    const bool inicializado =
        OperacionesRepuesto::inicializarArchivo(ruta) ==
        ResultadoPersistencia::Correcto;
    std::streamoff tamanoAntes = 0;
    const bool tamanoInicialValido = obtenerTamano(ruta, tamanoAntes);

    Repuesto repuesto(
        "REP-0", "Prueba", "Marca", 0.0f, 1, 0,
        "2026-12-11");
    const ResultadoPersistencia registro =
        OperacionesRepuesto::registrarRepuesto(ruta, repuesto);

    std::streamoff tamanoDespues = 0;
    const bool tamanoFinalValido = obtenerTamano(ruta, tamanoDespues);
    std::remove(ruta);

    const bool precioRechazado =
        registro == ResultadoPersistencia::ParametrosInvalidos &&
        tamanoInicialValido && tamanoFinalValido &&
        tamanoAntes == tamanoDespues;

    std::cout << "anio_1900_rechazado_y_conserva_2018="
              << (anioRechazado ? "PASS" : "FAIL") << '\n';
    std::cout << "precio_cero_rechazado_sin_escritura="
              << (inicializado && precioRechazado ? "PASS" : "FAIL") << '\n';
    return anioRechazado && inicializado && precioRechazado ? 0 : 1;
}
