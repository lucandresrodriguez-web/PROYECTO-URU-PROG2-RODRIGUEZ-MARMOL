#ifndef REPUESTOS_HPP
#define REPUESTOS_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Repuesto {
    private:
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

    public:
    Repuesto();
    Repuesto(const char* codigo,
             const char* nombre,
             const char* marca,
             float precio,
             int stock,
             int stockMinimo,
             const char* fechaRegistro);

    Repuesto(int id,
             const char* codigo,
                const char* nombre,
                const char* marca,
                float precio,
                int stock,
                int stockMinimo,
                const char* fechaRegistro,
                bool eliminado,
                time_t fechaCreacion,
                time_t fechaUltimaModificacion);

    int getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float getPrecio() const;
    int getStock() const;
    int getStockMinimo() const;
    const char* getFechaRegistro() const;
    bool isEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    bool setCodigo(const char* valor);
    bool setNombre(const char* valor);
    bool setMarca(const char* valor);
    bool setPrecio(float valor);
    bool setStock(int valor);
    bool setStockMinimo(int valor);
    bool setFechaRegistro(const char* valor);

    bool agregarStock(int cantidad);
    bool quitarStock(int cantidad);
    bool bajoStock() const;
    bool estaCompleto() const;

    void marcarEliminado();
    void actualizarFechaUltimaModificacion(time_t fecha);

    static constexpr size_t tamanioBytes() {
        return sizeof(Repuesto);
    }

};

static_assert(sizeof(Repuesto) == 216,
              "Repuesto debe conservar el tamaño binario del Proyecto 2");
static_assert(std::is_standard_layout<Repuesto>::value,
              "Repuesto debe conservar un layout estandar");
static_assert(std::is_trivially_copyable<Repuesto>::value,
              "Repuesto debe poder escribirse byte a byte");

#endif