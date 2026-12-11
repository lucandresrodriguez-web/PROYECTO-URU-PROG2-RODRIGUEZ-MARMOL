# Proyecto 3: POO Y MODULARIZACIÓN DEL TALLER MECÁNICO

## Integrantes y desarrolladores:

- Lucas Rodriguez
- Isidro Marmol

## Descripcion general en la tercera fase del proyecto:
"Ante esto la ultima fase del sistema de mecanicos original, en este caso una evolucion del mismo codigo hacia una arquitectura orientada a objetos y organizada en varios modulos y coordinada desde un unico archivo (main.cpp) como punto de entrada, lo que hace mas claro seguir el flujo general del programa y mantener cada responsabilidad separada".

1. Estructura de carpetas de cada modulo:

```text
SistemaTaller/
├── datos/                 # Archivos binarios persistentes (.bin)
│   ├── taller.bin
│   ├── vehiculos.bin
│   ├── mecanicos.bin
│   ├── repuestos.bin
│   ├── ordenes.bin
│   └── detalles.bin
├── interfaz/              # Menús de consola, captura de entradas y vistas formateadas
│   ├── interfaz.cpp
│   └── interfaz.hpp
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
│   ├── ResultadoArchivoDetalles.hpp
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
├── README.md              # Arquitectura, pruebas y preguntas de analisis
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

### ¿Qué es el `Makefile`?
El `Makefile` es el archivo de automatización de compilación del proyecto. Define las reglas que utiliza `mingw32-make` (o `make`) para:

* Compilar cada archivo fuente `.cpp` con el estándar C++17 (`g++ -std=c++17`) y las rutas de cabecera del proyecto (`-I.`).
* Guardar los archivos objeto intermedios (`.o`) y dependencias (`.d`) dentro de la carpeta `build/`, evitando recompilar archivos que no han cambiado.
* Enlazar todos los objetos en un único ejecutable (`sistema_taller.exe` en Windows).
* Automatizar tareas frecuentes como limpiar archivos generados (`clean`), recompilar desde cero (`rebuild`) o ejecutar el programa (`run`).

---

### Requisitos previos
* Tener **MinGW-w64** (con `g++` y `mingw32-make`) instalado y agregado al `PATH` de Windows.
* Abrir una terminal (como PowerShell en Visual Studio Code) ubicada en la carpeta raíz del proyecto (`FASE 3`), donde se encuentran `main.cpp`, el `Makefile` y la carpeta `datos/`.

---

### Pasos para compilar y ejecutar

1. **Verificar las herramientas disponibles**
   ```powershell
   g++ --version
   mingw32-make --version

2. **Compilacion desde powershell**
   mingw32-make

3. **Ejecucion del sistema**
    .\sistema_taller.exe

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
bool setMarca(const char* nuevaMarca);
bool setModelo(const char* nuevoModelo);
bool setAnio(int nuevoAnio);
bool setKilometraje(int nuevoKilometraje);
bool setNombrePropietario(const char* nuevoNombre);
bool setCedulaPropietario(const char* nuevaCedula);
bool setTelefonoPropietario(const char* nuevoTelefono);
bool setFechaRegistro(const char* fecha);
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
static ResultadoArchivoDetalles listarDetallesDeOrden(
    int idOrden, std::vector<DetalleArchivo>& resultados);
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
```

### 5. Interfaz

La clase `Interfaz` concentra la captura inicial del taller y la navegacion de los
menus de vehiculos, mecanicos, repuestos, ordenes, reportes y mantenimiento.
Sus pantallas llaman a las clases `Operaciones*` para leer o modificar datos; no
implementan persistencia binaria directamente. `main.cpp` carga el taller y
delega el ciclo principal a `Interfaz::iniciar`.

La API publica de navegacion es:

```cpp
static bool capturarDatosTaller(
    char* nombre, std::size_t capacidadNombre,
    char* rif, std::size_t capacidadRif,
    char* direccion, std::size_t capacidadDireccion,
    char* telefono, std::size_t capacidadTelefono);
static void iniciar(SistemaTaller* sistema, const char* nombreTaller);
```

### 6. Utilidades

#### Clase `formato.hpp y cpp`

```cpp
 static bool contieneSinMayusculas(const char* texto, const char* fragmento);
    static bool igualSinMayusculas(const char* a, const char* b);
    static void convertirAMayusculas(char* texto);

    static void formatearFechaHora(std::time_t tiempo, char* destino, std::size_t capacidad);
    static void formatearFechaCorta(std::time_t tiempo, char* destino, std::size_t capacidad);

    static void imprimirColumna(std::ostream& out, const char* texto, int ancho);
    static void imprimirColumnaEntera(std::ostream& out, int valor, int ancho);
    static void imprimirColumnaDecimal(std::ostream& out, double valor, int ancho, int decimales = 2);
    static void imprimirSeparador(std::ostream& out, int anchoTotal, char caracter = '-');
```

#### Clase `validaciones.hpp y cpp`
```cpp
static bool textoNoVacio(const char* texto);
     static bool placaValida(const char* placa);
     static bool telefonoValido(const char* telefono);
     static bool cedulaValida(const char* cedula);
     static bool fechaValida(const char* fecha);

    static bool enteroEnRango(int valor, int minimo, int maximo);
    static bool decimalEnRango(double valor, double minimo, double maximo);
```

### 7. Persistencia

#### Constantes, estructuras y enumeracion (`Persistenica.hpp`)
```cpp
onstexpr int VERSION_ARCHIVO_BINARIO = 1;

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
```

#### Clase `GestorArchivos` (`Persistencia.hpp`)
```cpp
static bool headerValido(const ArchivoHeader& header);

template <typename Registro>
static ResultadoPersistencia leerHeader(const char* ruta, ArchivoHeader& header);

static ResultadoPersistencia escribirHeader(const char* ruta, const ArchivoHeader& header);

static ResultadoPersistencia asegurarArchivoConHeader(const char* ruta);

template <typename Registro>
static ResultadoPersistencia leerRegistroPorIndice(
    const char* ruta, int indiceBaseCero, Registro& registro);

template <typename Registro>
static ResultadoPersistencia anexarRegistro(
    const char* ruta, Registro& registro, bool activoInicial = true);

template <typename Registro>
static ResultadoPersistencia sobrescribirRegistroPorIndice(
    const char* ruta, int indiceBaseCero, const Registro& registro, int deltaActivos = 0);

template <typename Registro>
static ResultadoPersistencia leerRegistroUnico(const char* ruta, Registro& registro);

template <typename Registro>
static ResultadoPersistencia escribirRegistroUnico(const char* ruta, const Registro& registro);
```
#### Clase `ResultadoArchivoDetalles.hpp`
```cpp
enum class ResultadoArchivoDetalles {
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
```

### 8. Taller

#### Clase `taller.hpp y cpp`
```cpp
Taller();
    Taller(const char* nombreArg,
           const char* rifArg,
           const char* direccionArg,
           const char* telefonoArg);

    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    std::time_t getFechaCreacion() const;
    std::time_t getFechaUltimaModificacion() const;

    bool setNombre(const char* valor);
    bool setRif(const char* valor);
    bool setDireccion(const char* valor);
    bool setTelefono(const char* valor);

    void establecerFechasCreacionModificacion(std::time_t creacion, std::time_t modificacion);
    void actualizarFechaModificacion(std::time_t fecha);

    bool estaCompleto() const;

    static constexpr std::size_t tamanioBytes() 
```

#### Clase `OperacionesTaller.hpp y cpp`
```cpp
    static ResultadoPersistencia cargarTaller(
        const char* rutaArchivo,
        Taller& tallerSalida);

    static ResultadoPersistencia guardarTaller(
        const char* rutaArchivo,
        const Taller& datosTaller,
        std::time_t ahora = std::time(nullptr));
    
    static ResultadoPersistencia inicializarSiNoExiste (
        const char* rutaArchivo,
        const Taller& tallerInicial,
        std::time_t ahora = std::time(nullptr));
```

## La interfaz minima que exige `GestorArchivos` a todo T, y porque cada metodo es necesario

`GestorArchivos` no exige métodos miembro específicos a un tipo `T` (`Registro`), sino propiedades de memoria y diseño binario: que cumpla `std::is_trivially_copyable<T>::value` para realizar E/S directa byte a byte sin riesgo de corromper estructuras no triviales, que tenga tamaño fijo (`sizeof(T)`) para calcular desplazamientos y validar la longitud del archivo tras el `ArchivoHeader`, y que coloque su campo `int` de ID al inicio del layout (`offset 0`), ya que `leerRegistroPorIndice`, `anexarRegistro` y `sobrescribirRegistroPorIndice` leen o escriben ese identificador mediante `std::memcpy` sobre los primeros `sizeof(int)` bytes.


## Donde viven las reglas de las lineas de la orden y porque?

Las reglas de las líneas de una orden (acumular unidades al repetir un repuesto, quitar una línea, respetar límites de consulta y capacidad, calcular el total con el `precioUnitario` histórico guardado en el detalle y restituir el stock al quitar o anular) viven en un único lugar: la clase **`OperacionesOrdenes`** (`ordenes/OperacionesOrdenes.hpp` y `ordenes/OperacionesOrdenes.cpp`), mientras `OrdenesModelos.hpp` define las estructuras `OrdenServicio` y `DetalleArchivo`.
Esto se debe a que los detalles no estan integrados dentro del registro de la orden, sino almacenados en un archivo binario aparte (`detalles.bin`) vinculados por `idOrden`, y cada regla exige coordinar en conjunto el estado de la orden, los registros de detalle y el inventario/precios del catálogo de repuestos Centralizarlo en `OperacionesOrdenes` evita duplicar lógica, mantiene un solo punto de verdad y conserva `OrdenServicio` y `DetalleArchivo` como estructuras `trivially_copyable` de tamaño fijo para su persistencia binaria.

## Resultados de los casos de uso

### Caso 1: compatibilidad con los archivos binarios

Se ejecuto el programa en una copia temporal de `datos/`, sin modificar los
archivos versionados. El sistema los abrio sin conversion y mostro 8 vehiculos,
3 mecanicos activos (4 registros, uno eliminado), 12 repuestos y 10 ordenes.
El detalle de la orden #1 conserva sus cinco lineas, precios historicos y total
de $144.

### Caso 2: regresion contra el Proyecto 2

Se tomo la secuencia de `Proyecto/pruebas/entrada.txt` y se repitieron en P3 las
mismas operaciones: registrar y buscar el vehiculo, registrar mecanico y
repuesto, abrir/cerrar la orden, agregar el repuesto, consultar el detalle y
mostrar la lista general. En ambos resultados coinciden los datos del vehiculo,
del mecanico, del repuesto, la cantidad utilizada (2), el stock restante (8) y
el total de la orden ($81).

La entrada original no se puede reproducir literalmente en P3 porque cambiaron
los menus y P3 pausa tras cada operacion; por eso se preparo una entrada
equivalente con la misma secuencia funcional y las pausas requeridas. Las
diferencias visibles justificadas son:

1. Los nombres, opciones y orden de los menus cambiaron al reorganizar la
   interfaz; por lo tanto, la transcripcion completa de consola no es identica.
2. P3 confirma cada escritura y requiere Enter para continuar; la entrada P2 no
   incluye esas respuestas/pausas.
3. La presentacion del detalle cambio de `TOTAL A PAGAR: $81` a `Total: $81`.
   Los importes, lineas, cantidades y stock final coinciden.
4. Las fechas generadas durante el registro son las de cada ejecucion, por lo
   que pueden diferir entre P2 y P3.
5. P3 exige al menos tres digitos para el RIF y el telefono del taller; se
   ajusto esta validacion para aceptar los datos historicos de la prueba
   (`V-123` y `555`), que el Proyecto 2 aceptaba.

La salida completa de ambas versiones, la entrada equivalente de P3 y el
resultado comparativo estan en `pruebas/caso2_*` y `pruebas/diff_caso2.txt`.

### Caso 3: setters que protegen el objeto

Al intentar establecer el anio del vehiculo en 1900, el setter rechazo el
cambio y el objeto conservo el anio anterior (2018). Al intentar registrar un
repuesto con precio cero, la operacion fue rechazada y no se anexo ningun
registro al archivo. La prueba reproducible esta en
`pruebas/caso3_setters.cpp`; sus resultados estan en
`pruebas/caso3_salida.txt`.

### Caso 4: proteccion de la compatibilidad binaria

Al agregar temporalmente un atributo `std::string` a una entidad, la
compilacion fallo en el `static_assert` de `std::is_trivially_copyable`.
Tambien fallo la comprobacion de `sizeof`, porque el atributo cambia el tamano
de `Vehiculo`. El cambio se revirtio despues de la prueba. El diagnostico esta en
`pruebas/caso4_static_assert.txt`.

### Caso 5: compilacion incremental

`mingw32-make clean` seguido de `mingw32-make` compilo el proyecto. Al cambiar
unicamente `repuestos/repuestos.cpp`, `make` recompilo ese modulo y volvio a
enlazar el ejecutable, sin recompilar los demas fuentes.
La salida de la compilacion incremental esta en
`pruebas/caso5_incremental.txt`.

### Caso 6: utilidades no instanciables

La declaracion temporal `Validaciones v;` produjo un error de compilacion
porque el constructor de la clase esta eliminado. El caso de compilacion y el
diagnostico estan en `pruebas/caso6_validaciones.cpp` y
`pruebas/caso6_error.txt`.

## Preguntas de analisis

### 1) Por que los metodos template deben implementarse en el `.hpp`?

El compilador genera una especializacion de una plantilla cuando encuentra una
instanciacion concreta. Para hacerlo necesita ver tanto la declaracion como la
definicion. Si la definicion queda en un `.cpp` separado, otro archivo puede
compilar la llamada sin generar esa especializacion y el enlazador termina con
una referencia indefinida (`undefined reference`). Por eso las definiciones de
`GestorArchivos` estan disponibles desde `Persistencia.hpp`. La prueba temporal
de mover una plantilla a un `.cpp` produjo ese error de enlazado; los
experimentos estan registrados en
`pruebas/analisis_templates_y_static_assert.txt`.

### 2) Que otros cambios hacen fallar el `static_assert` de trivialmente copiable?

Dos cambios probados en una entidad son agregarle un destructor definido por el
usuario (aunque este vacio) y agregarle un miembro `std::vector<int>`. Ambos
hacen que el tipo deje de ser trivialmente copiable y activan el `static_assert`.
Si se permitiera escribir esos objetos byte a byte, `write` guardaria estados
internos como punteros y metadatos de memoria dinamica, no los elementos de forma
portable. `read` no reconstruiria correctamente esos recursos: podria generar
memoria invalida, doble liberacion o corrupcion. El destructor definido tambien
rompe la garantia requerida por la persistencia directa. Los dos experimentos
de compilacion estan registrados en
`pruebas/analisis_templates_y_static_assert.txt`.

### 3) Por que la unicidad de placa no se valida en el setter de `Vehiculo`?

La regla de **placa única entre los vehículos activos** no se encuentra en el setter de `Vehiculo` porque validar unicidad exige consultar todo el conjunto de registros almacenados (el archivo binario de vehículos y su `ArchivoHeader`) para verificar si ya existe otro vehículo activo con esa placa y conocer su estado de actividad, mientras que un setter solo opera sobre los datos locales de una única instancia `Vehiculo` y la cadena que recibe como argumento; además, mantener `Vehiculo` como un modelo de datos `trivially_copyable` sin acoplarlo a E/S de archivos respeta la separación de responsabilidades del sistema. 
Por ello, la regla se ubicó en **`OperacionesVehiculo`** (`vehiculos/OperacionesVehiculos.cpp`), tanto en `registrarVehiculo` como en `actualizarVehiculo` (excluyendo el propio índice del vehículo editado), leyendo los registros a través de `GestorArchivos` para comparar placas sin distinguir mayúsculas o minúsculas antes de persistir.

## Observaciones finales:

Este proyecto demuestra el uso y aplicacion de:
- Convertir estructuras en clases con encapsulamiento real.
- Asignar cada responsabilidad del sistema a la clase o módulo correcto.
- Eliminar la duplicación de la persistencia con templates.
- Separar declaraciones ( .hpp ) de implementaciones ( .cpp ) y organizar el proyecto por dominio.
- Compilar un proyecto multiarchivo con Makefile.
- Preservar la compatibilidad binaria con los datos del Proyecto 2 y comprender qué la pone en riesgo.

## Licencia:

Este proyecto fue desarrollado con fines académicos.

UNIVERSIDAD RAFAEL URDANETA

LABORATORIO DE PROGAMACION II 

SECCION A

PROFESOR: VICTOR KNEIDER

FECHA DE ENTREGA:
11-12-2026
