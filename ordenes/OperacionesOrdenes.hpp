#ifndef OPERACIONES_ORDENES_HPP
#define OPERACIONES_ORDENES_HPP

#include <cstddef>
#include <vector>
#include "../persistencia/Persistencia.hpp"
#include "../persistencia/ResultadoArchivoDetalles.hpp"
#include "OrdenesModelos.hpp"

struct SistemaTaller;

class OperacionesOrdenes {
public:
    OperacionesOrdenes() = delete;

    static ResultadoArchivoDetalles leerHeaderOrdenes(ArchivoHeader& header);
    static ResultadoArchivoDetalles listarOrdenes(
        std::vector<OrdenServicio>& resultados, bool soloActivas = true);
    static ResultadoArchivoDetalles buscarOrdenPorID(
        int id, OrdenServicio& orden, bool incluirEliminado = false);
    static ResultadoArchivoDetalles guardarOrden(const OrdenServicio& orden);
    static ResultadoArchivoDetalles agregarOrden(OrdenServicio& orden);
    static ResultadoArchivoDetalles existeOrdenPorVehiculo(
        int idVehiculo, bool soloAbiertas, bool& existe);
    static ResultadoArchivoDetalles contarOrdenesAbiertasMecanico(
        int idMecanico, int& cantidad);

    static ResultadoArchivoDetalles leerHeaderDetalles(ArchivoHeader& header);
    static ResultadoArchivoDetalles listarDetalles(
        std::vector<DetalleArchivo>& resultados, bool soloActivos = true);
    static ResultadoArchivoDetalles actualizarHeaderDetalles(const ArchivoHeader& header);
    static ResultadoArchivoDetalles crearDetalleArchivo(DetalleArchivo& detalle);
    static ResultadoArchivoDetalles leerDetallePorID(int id, DetalleArchivo& detalle);
    static ResultadoArchivoDetalles buscarDetallesDeOrden(
        int idOrden,
        DetalleArchivo* resultados,
        std::size_t capacidad,
        std::size_t& cantidad,
        bool& hayMas);
    static ResultadoArchivoDetalles listarDetallesDeOrden(
        int idOrden, std::vector<DetalleArchivo>& resultados);
    static ResultadoArchivoDetalles buscarDetalleOrdenRepuesto(
        int idOrden, int idRepuesto, DetalleArchivo& encontrado);
    static ResultadoArchivoDetalles contarDetallesDeOrden(int idOrden, std::size_t& cantidad);
    static ResultadoArchivoDetalles calcularCostoRepuestosOrden(int idOrden, float& total);
    static ResultadoArchivoDetalles existeDetalleDeRepuesto(int idRepuesto, bool& existe);
    static ResultadoArchivoDetalles actualizarDetallePorID(int id, const DetalleArchivo& detalle);

    static ResultadoArchivoDetalles validarRestitucionStockOrden(SistemaTaller* s, int idOrden);
    static ResultadoArchivoDetalles restituirStockOrden(SistemaTaller* s, int idOrden);

    static ResultadoArchivoDetalles abrirOrden(
        SistemaTaller* s,
        int idVehiculo,
        int idMecanico,
        const char* descripcionFalla,
        int kilometrajeIngreso,
        const char* fechaActual,
        int& idOrdenCreada);

    static bool agregarRepuestoAOrden(
        SistemaTaller* s, int idOrden, int idRepuesto, int cantidad);
    static bool quitarRepuestoDeOrden(
        SistemaTaller* s, int idOrden, int idRepuesto);
    static bool cerrarOrden(
        SistemaTaller* s, int idOrden, float manoObra, const char* fechaActual);
    static bool anularOrden(SistemaTaller* s, int idOrden);
    static ResultadoArchivoDetalles calcularTotalOrden(
        const OrdenServicio* orden, float& total);
};

#endif