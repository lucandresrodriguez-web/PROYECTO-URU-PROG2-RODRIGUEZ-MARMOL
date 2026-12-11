#ifndef INTERFAZ_HPP
#define INTERFAZ_HPP

#include <cstddef>

struct SistemaTaller;

class Interfaz {
public:

    static bool capturarDatosTaller(
        char* nombre,
        std::size_t capacidadNombre,
        char* rif,
        std::size_t capacidadRif,
        char* direccion,
        std::size_t capacidadDireccion,
        char* telefono,
        std::size_t capacidadTelefono);

    static void iniciar(SistemaTaller* sistema, const char* nombreTaller);

    static void menuVehiculos(SistemaTaller* sistema);
    static void menuMecanicos(SistemaTaller* sistema);
    static void menuRepuestos(SistemaTaller* sistema);
    static void menuOrdenes(SistemaTaller* sistema);
    static void menuReportes(SistemaTaller* sistema);
    static void menuMantenimiento(SistemaTaller* sistema);

private:
    static void menuRegistrarVehiculo(SistemaTaller* sistema);
    static void menuBuscarVehiculo(SistemaTaller* sistema);
    static void menuActualizarVehiculo(SistemaTaller* sistema);
    static void menuEliminarVehiculo(SistemaTaller* sistema);
    static void menuListarVehiculos(SistemaTaller* sistema);

    static void menuRegistrarMecanico(SistemaTaller* sistema);
    static void menuListarMecanico(SistemaTaller* sistema);
    static void menuEliminarMecanico(SistemaTaller* sistema);

    static void menuRegistrarRepuesto(SistemaTaller* sistema);
    static void menuBuscarRepuesto(SistemaTaller* sistema);
    static void menuEntradaMercancia(SistemaTaller* sistema);
    static void menuCambiarPrecio(SistemaTaller* sistema);
    static void menuEliminarRepuesto(SistemaTaller* sistema);
    static void menuListarRepuestos(SistemaTaller* sistema);

    static void menuAbrirOrden(SistemaTaller* sistema);
    static void menuAgregarRepuestoAOrden(SistemaTaller* sistema);
    static void menuQuitarRepuestoDeOrden(SistemaTaller* sistema);
    static void menuCerrarOrden(SistemaTaller* sistema);
    static void menuAnularOrden(SistemaTaller* sistema);
    static void menuVerDetalleOrden(SistemaTaller* sistema);
    static void menuListarOrdenes(SistemaTaller* sistema);
    static void mostrarListaOrdenes(int tipoFiltro, const char* estado, int idVehiculo);

    static void reporteHistorialVehiculo();
    static void reporteRepuestosMasUtilizados();
    static void reporteFacturacionMecanicos();
    static void mostrarListaGeneral();
    static void verificarIntegridad();
    static void crearBackup();
};

#endif
 