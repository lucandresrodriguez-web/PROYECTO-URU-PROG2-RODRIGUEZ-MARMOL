#ifndef MECANICOS_HPP
#define MECANICOS_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Mecanico {
private:
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;
    time_t fechadeCreacion;
    time_t fechadeModificacion;

public:
    Mecanico();
    Mecanico(const char* nombre,
             const char* cedula,
             const char* especialidad,
             const char* fechaIngreso);
    Mecanico(int id,
             const char* nombre,
             const char* cedula,
             const char* especialidad,
             const char* fechaIngreso,
             bool eliminado,
             time_t fechaCreacion,
             time_t fechaModificacion);

    int getId() const;
    const char* getNombre() const;
    const char* getCedula() const;
    const char* getEspecialidad() const;
    const char* getFechaIngreso() const;
    bool isEliminado() const;
    time_t getFechadeCreacion() const;
    time_t getFechadeModificacion() const;

    bool setNombre(const char* valor);
    bool setCedula(const char* valor);
    bool setEspecialidad(const char* valor);
    bool setFechaIngreso(const char* valor);
    void marcarEliminado();
    void actualizarFechaModificacion(time_t fecha);

    bool estaCompleto() const;
    static constexpr size_t tamanioBytes() {
        return sizeof(Mecanico);
    }
};

static_assert(sizeof(Mecanico) == 176,
              "Mecanico debe conservar el tamaño binario del Proyecto 2");
static_assert(std::is_standard_layout<Mecanico>::value,
              "Mecanico debe conservar un layout estandar");
static_assert(std::is_trivially_copyable<Mecanico>::value,
              "Mecanico debe poder escribirse byte a byte");

#endif