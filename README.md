# Proyecto 3: POO Y MODULARIZACIÓN DEL TALLER MECÁNICO

## Integrantes y desarrolladores:

- Lucas Rodriguez
- Isidro Marmol

## Descripcion general en la tercera fase del proyecto:
"Ante esto la ultima fase del sistema de mecanicos original, en este caso una evolucion del mismo codigo hacia una arquitectura orientada a objetos y organizada en varios modulos y coordinada desde un unico archivo (main.cpp) como punto de entrada, lo que hace mas claro seguir el flujo general del programa y mantener cada responsabilidad separada".

1. Estructura de carpetas de cada modulo:

```text
SistemaTaller/
├── Datos/                 # Archivos binarios persistentes (.bin)
│   ├── taller.bin
│   ├── vehiculos.bin
│   ├── mecanicos.bin
│   ├── repuestos.bin
│   ├── ordenes.bin
│   └── detalles.bin
├── interfaz/              # Menús de consola, captura de entradas y vistas formateadas
├── mecanicos/             # Entidad Mecanico, especialidades y control de carga
│   ├── mecanicos.hpp
│   ├── mecanicos.cpp
│   ├── OperacionesMecanicos.hpp
│   └── OperacionesMecanicos.cpp
├── ordenes/               # Órdenes de servicio, detalles de repuestos y facturación
│   ├── OrdenesModelos.hpp
│   ├── OperacionesOrdenes.hpp
│   └── OperacionesOrdenes.cpp
├── persistencia/          # Motor genérico de lectura/escritura binaria y encabezados
│   └── Persistenica.hpp
├── pruebas/               # Pruebas de módulos, validaciones y compatibilidad binaria
├── repuestos/             # Entidad Repuesto, inventario, precios y stock mínimo
│   ├── repuestos.hpp
│   ├── repuestos.cpp
│   ├── OperacionesRepuestos.hpp
│   └── OperacionesRepuestos.cpp
├── taller/                # Configuración y datos generales del taller (registro único)
│   ├── taller.hpp
│   ├── taller.cpp
│   ├── OperacionesTaller.hpp
│   └── OperacionesTaller.cpp
├── utilidades/            # Funciones auxiliares (fechas, cadenas y validaciones comunes)
│   ├── formato.hpp
│   ├── formato.cpp
│   ├── validaciones.hpp
│   └── validaciones.cpp
├── vehiculos/             # Entidad Vehiculo, validaciones y operaciones CRUD
│   ├── vehiculos.hpp
│   ├── vehiculos.cpp
│   ├── OperacionesVehiculos.hpp
│   └── OperacionesVehiculos.cpp
├── main.cpp               # Punto de entrada, inicialización y coordinación del flujo
└── Makefile               # Reglas de compilación y enlazado modular
```

2. Responsabilidad de cada Modulo:

* **`Datos/`**: Almacena los archivos binarios persistentes del sistema (`taller.bin`, `vehiculos.bin`, `mecanicos.bin`, `repuestos.bin`, `ordenes.bin` y `detalles.bin`) con su encabezado y registros de espacio fijo.
* **`interfaz/`**: Concentra la interaccion por consola (`cin/cout`), la navegacion entre menus, la lectura/validacion de entradas del usuario y la presentacion de listado y detalles.
* **`mecanicos/`**: Modela la entidad de mecanicos y gestiona su registro, consulta, edicion y baja logica, validando datos unicos, especialidades y limite de carga de trabajo.
* **`ordenes/`**: Define las estructuras `OrdenServicio` y `DetalleArchivo` (`OrdenesModelos.hpp`) e implementa la logica de negocio (`OperacionesOrdenes`) con la apertura de ordenes, asignacion y retiro de repuestos con ajuste de inventario, cierre con calculo total y anulacion con restitucion de stock.
* **`persistencia/`**: Encapsula el acceso binario de bajo nivel, la lectura/escritura de encabezados (`ArchivoHeader`) y la manipulacion segura de registros `trivially_copyable`.
* **`pruebas/`**: Reune los programas o rutinas de prueba para verificar operaciones de modulos, reglas de negocio y compatibilidad con los archivos binarios.
* **`repuestos/`**: Administra el catalogo de repuestos, movimientos de inventario, precios, control de stock minimo y restricciones de borrado si existen ordenes vinculadas.
* **`taller/*`**: Gestiona el registro unico del taller (`taller.bin`), su informacion general/fiscal y las marcas de tiempo de creacion y ultima modificacio.
* **`utilidades/`**: Provee funciones auxiliares reutilizables (`formato.hpp`/`.cpp` y `validaciones.hpp`/`.cpp`) para manejo de fechas, formato de datos, cadenas y validaciones comunes en todo el sistema.
* **`vehiculos/`**: Modela los vehiculos y gestiona su alta, consulta, actualizacion y baja logica, garantizando identificadores/placas unicas y consistencia en el kilometraje.
* **`main.cpp`**: Funciona como punto de entrada único del programa; inicializa los archivos base, carga los datos del taller y coordina el flujo general del sistema.
* **`Makefile`**: Define las reglas de compilación y enlazado de los archivos objeto de cada módulo para construir el ejecutable.

## Instrucciones de compilacion (make, make clean) y ejecucion:

## Firmas publicas de cada clase y modulo de operaciones:

### 1. Vehiculos

#### Clase `vehiculo.hpp y cpp`:
```cpp
Vehiculo();
Vehiculo(const char* placa, const char* marca, const char* modelo, int anio,
         int kilometraje, const char* nombrePropietario, const char* cedulaPropietario,
         const char* telefonoPropietario, const char* fechaRegistro = "");

int getID() const; 
const char* getPlaca() const;
const char* getMarca() const;
const char* getModelo() const;
int getAnio() const;
int getKilometraje() const;
const char* getNombrePropietario() const;
const char* getCedulaPropietario() const;
const char* getTelefonoPropietario() const;
const char* getFechaRegistro() const;
bool isEliminado() const;
time_t getFechaCreacion() const;
time_t getFechaUltimaModificacion() const;

bool estaCompleto() const;
static constexpr size_t tamanoBytes();

void setId(int nuevoId);
void setEliminado(bool estado);
void setFechaCreacion(time_t fecha);
void setFechaUltimaModificacion(time_t fecha);
```

#### Clase `OperacionesVehiculo.hpp y cpp`
```cpp
static ResultadoPersistencia inicializarArchivo(const char* rutaArchivo);

static ResultadoPersistencia registrarVehiculo(
    const char* rutaArchivo, Vehiculo& vehiculo, int* idAsignado = nullptr);

static ResultadoPersistencia buscarPorId(
    const char* rutaArchivo, int idVehiculo, Vehiculo& vehiculoSalida, int* indiceSalida = nullptr);

static ResultadoPersistencia buscarPorPlaca(
    const char* rutaArchivo, const char* placa, Vehiculo& vehiculoSalida, int* indiceSalida = nullptr);

static ResultadoPersistencia listarVehiculos(
    const char* rutaArchivo, std::vector<Vehiculo>& vehiculosSalida, bool soloActivos = true);

static ResultadoPersistencia actualizarVehiculo(
    const char* rutaArchivo, int idVehiculo, const Vehiculo& datosActualizados);

static ResultadoPersistencia eliminarLogicoPorId(
    const char* rutaArchivo, int idVehiculo);
```

### 2. Mecanicos

#### Clase `mecanicos.hpp y cpp`
```cpp
Mecanico();
Mecanico(const char* nombre, const char* cedula, const char* especialidad,
         const char* fechaIngreso);
Mecanico(int id, const char* nombre, const char* cedula, const char* especialidad,
         const char* fechaIngreso, bool eliminado, time_t fechaCreacion,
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
static constexpr size_t tamanioBytes();
```

#### Clase `OperacionesMecanicos.hpp y cpp`
```cpp
static ResultadoPersistencia inicializarArchivo(const char* rutaArchivo);

static ResultadoPersistencia registrarMecanico(
    const char* rutaArchivo, Mecanico& mecanico, int* idAsignado = nullptr,
    std::time_t ahora = std::time(nullptr));

static ResultadoPersistencia buscarPorId(
    const char* rutaArchivo, int idMecanico, Mecanico& mecanicoSalida,
    int* indiceSalida = nullptr);

static ResultadoPersistencia buscarPorCedula(
    const char* rutaArchivo, const char* cedula, Mecanico& mecanicoSalida,
    int* indiceSalida = nullptr);

static ResultadoPersistencia listarMecanicos(
    const char* rutaArchivo, std::vector<Mecanico>& mecanicoSalida,
    bool soloActivos = true);

static ResultadoPersistencia actualizarMecanico(
    const char* rutaArchivo, int idMecanico, const Mecanico& datosActualizados,
    std::time_t ahora = std::time(nullptr));

static ResultadoPersistencia eliminarLogicoPorId(
    const char* rutaArchivo, int idMecanico,
    std::time_t ahora = std::time(nullptr));
```

### 3. Repuestos

#### Clase `repuestos.hpp y cpp`
```cpp
Repuesto();
Repuesto(const char* codigo, const char* nombre, const char* marca,
         float precio, int stock, int stockMinimo, const char* fechaRegistro);
Repuesto(int id, const char* codigo, const char* nombre, const char* marca,
         float precio, int stock, int stockMinimo, const char* fechaRegistro,
         bool eliminado, time_t fechaCreacion, time_t fechaUltimaModificacion);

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
void actualizarFechaModificacion(time_t fecha);

static constexpr size_t tamanioBytes();
``` 

#### Clase `OperacionesRepuestos.hpp y cpp`
```cpp
static ResultadoPersistencia inicializarArchivo(const char* rutaArchivo);

static ResultadoPersistencia registrarRepuesto(
    const char* rutaArchivo, Repuesto& repuesto, int* idAsignado = nullptr,
    std::time_t ahora = std::time(nullptr));

static ResultadoPersistencia buscarPorId(
    const char* rutaArchivo, int idRepuesto, Repuesto& repuestoSalida,
    int* indiceSalida = nullptr);

static ResultadoPersistencia buscarPorCodigo(
    const char* rutaArchivo, const char* codigo, Repuesto& repuestoSalida,
    int* indiceSalida = nullptr);

static ResultadoPersistencia listarRepuestos(
    const char* rutaArchivo, std::vector<Repuesto>& repuestosSalida,
    bool soloActivos = true);

static ResultadoPersistencia actualizarRepuesto(
    const char* rutaArchivo, int idRepuesto, const Repuesto& datosActualizados,
    std::time_t ahora = std::time(nullptr));

static ResultadoPersistencia ajustarStockPorId(
    const char* rutaArchivo, int idRepuesto, int deltaStock,
    std::time_t ahora = std::time(nullptr));

static ResultadoPersistencia eliminarLogicoPorId(
    const char* rutaArchivo, int idRepuesto,
    std::time_t ahora = std::time(nullptr));
```

### 4. Ordenes

#### Clase `OrdenesModelos.hpp`
```cpp
struct DetalleArchivo {
    int idDetalle;
    int idOrden;
    int idRepuesto;
    char codigoRepuesto[20];
    char nombreRepuesto[100];
    int cantidad;
    float precioUnitario;
    bool eliminado;
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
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
    std::time_t fechaCreacion;
    std::time_t fechaUltimaModificacion;
};

inline bool ordenCadenasTerminadas(const OrdenServicio& orden);
inline bool detalleCadenasTerminadas(const DetalleArchivo& detalle);
```
### Clase `OperacionesOrdenes.hpp y cpp`
```cpp
static ResultadoArchivoDetalles leerHeaderOrdenes(ArchivoHeader& header);
static ResultadoArchivoDetalles buscarOrdenPorID(
    int id, OrdenServicio& orden, bool incluirEliminado = false);
static ResultadoArchivoDetalles guardarOrden(const OrdenServicio& orden);
static ResultadoArchivoDetalles agregarOrden(OrdenServicio& orden);
static ResultadoArchivoDetalles existeOrdenPorVehiculo(
    int idVehiculo, bool soloAbiertas, bool& existe);
static ResultadoArchivoDetalles contarOrdenesAbiertasMecanico(
    int idMecanico, int& cantidad);

static ResultadoArchivoDetalles leerHeaderDetalles(ArchivoHeader& header);
static ResultadoArchivoDetalles actualizarHeaderDetalles(const ArchivoHeader& header);
static ResultadoArchivoDetalles crearDetalleArchivo(DetalleArchivo& detalle);
static ResultadoArchivoDetalles leerDetallePorID(int id, DetalleArchivo& detalle);
static ResultadoArchivoDetalles buscarDetallesDeOrden(
    int idOrden, DetalleArchivo* resultados, std::size_t capacidad,
    std::size_t& cantidad, bool& hayMas);
static ResultadoArchivoDetalles buscarDetalleOrdenRepuesto(
    int idOrden, int idRepuesto, DetalleArchivo& encontrado);
static ResultadoArchivoDetalles contarDetallesDeOrden(int idOrden, std::size_t& cantidad);
static ResultadoArchivoDetalles calcularCostoRepuestosOrden(int idOrden, float& total);
static ResultadoArchivoDetalles existeDetalleDeRepuesto(int idRepuesto, bool& existe);
static ResultadoArchivoDetalles actualizarDetallePorID(int id, const DetalleArchivo& detalle);

static ResultadoArchivoDetalles validarRestitucionStockOrden(SistemaTaller* s, int idOrden);
static ResultadoArchivoDetalles restituirStockOrden(SistemaTaller* s, int idOrden);

static ResultadoArchivoDetalles abrirOrden(
    SistemaTaller* s, int idVehiculo, int idMecanico, const char* descripcionFalla,
    int kilometrajeIngreso, const char* fechaActual, int& idOrdenCreada);

static bool agregarRepuestoAOrden(
    SistemaTaller* s, int idOrden, int idRepuesto, int cantidad);
static bool quitarRepuestoDeOrden(
    SistemaTaller* s, int idOrden, int idRepuesto);
static bool cerrarOrden(
    SistemaTaller* s, int idOrden, float manoObra, const char* fechaActual);
static bool anularOrden(SistemaTaller* s, int idOrden);
static ResultadoArchivoDetalles calcularTotalOrden(
    const OrdenServicio* orden, float& total);
```

### 5. Interfaz

### 6. Utilidades

### 7. Persistencia

### 8. Taller
