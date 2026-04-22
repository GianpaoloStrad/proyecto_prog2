# Sistema de Gestión de Inventario — Versión 3
## POO, Modularización y Persistencia Binaria

---

## Compilación

```bash
make          # Compila todo y crea carpeta datos/
make clean    # Elimina ejecutable, objetos y archivos .bin
make cleanobj # Elimina solo archivos .o
```

## Ejecución

```bash
./inventario_v3
```

Al ejecutarse por primera vez genera automáticamente los `.bin` con datos de prueba: 5 proveedores, 15 productos, 8 clientes y 25 transacciones.

---

## Estructura del Proyecto

```
ProyectoTienda_v3/
├── main.cpp                              # Solo inicializa y llama Interfaz::ejecutar()
├── Makefile
│
├── tienda/
│   ├── Tienda.hpp / Tienda.cpp
│
├── proveedores/
│   ├── Proveedor.hpp / Proveedor.cpp
│   └── operacionesProveedores.hpp / .cpp
│
├── productos/
│   ├── Producto.hpp / Producto.cpp
│   └── operacionesProductos.hpp / .cpp
│
├── clientes/
│   ├── Cliente.hpp / Cliente.cpp
│   └── operacionesClientes.hpp / .cpp
│
├── transacciones/
│   ├── Transaccion.hpp / Transaccion.cpp
│   └── operacionesTransacciones.hpp / .cpp
│
├── interfaz/
│   ├── Interfaz.hpp / Interfaz.cpp
│
├── persistencia/
│   ├── GestorArchivos.hpp / GestorArchivos.cpp
│   └── Constantes.hpp
│
├── utilidades/
│   ├── Validaciones.hpp / Validaciones.cpp
│   └── Formatos.hpp / Formatos.cpp
│
└── datos/
    ├── tienda.bin
    ├── proveedores.bin
    ├── productos.bin
    ├── clientes.bin
    └── transacciones.bin
```

---

## Responsabilidades por Módulo

| Clase / Módulo              | Responsabilidad                                              |
|-----------------------------|--------------------------------------------------------------|
| `Tienda`                    | Datos de la empresa                                          |
| `Proveedor/Producto/Cliente/Transaccion` | Encapsulan datos + validaciones propias + gestión de relaciones |
| `operacionesXXX`            | Lógica de negocio: flujos de registro, búsqueda, CRUD        |
| `GestorArchivos`            | Toda operación de archivos binarios (templates genéricos)    |
| `Interfaz`                  | Menús y navegación; delega a `operacionesXXX`                |
| `Validaciones`              | Validación de formato (email, RIF, teléfono, rangos)         |
| `Formatos`                  | Formateo de fecha, moneda, texto; utilidades de consola      |
| `main.cpp`                  | Inicialización + llamada a `Interfaz::ejecutar()`            |

---

## Templates en GestorArchivos

Las operaciones CRUD de archivos son idénticas para todas las entidades. Se usa un template para escribir la lógica una sola vez:

```cpp
template <typename T>
static bool guardarRegistro(const char* ruta, T& registro);

template <typename T>
static bool leerRegistroPorIndice(const char* ruta, int indice, T& registro);

template <typename T>
static bool actualizarRegistro(const char* ruta, int indice, T& registro);

template <typename T>
static int buscarIndicePorId(const char* ruta, int id);

template <typename T>
static bool eliminarRegistro(const char* ruta, int indice);
```

**Fórmula de offset:**
```
offset(i) = sizeof(ArchivoHeader) + i * sizeof(T)
           = 16 + i * sizeof(T)
```

---

## Tamaños de Estructuras

| Clase         | Campos clave                                  | sizeof aprox. |
|---------------|-----------------------------------------------|---------------|
| ArchivoHeader | 4 × int                                       | 16 bytes      |
| Tienda        | strings fijos + times                         | ~574 bytes    |
| Proveedor     | strings + int[100] productosIDs               | ~840 bytes    |
| Producto      | strings + float + int[200] transaccionesIDs   | ~1.6 KB       |
| Cliente       | strings + float + int[200] comprasIDs         | ~1.7 KB       |
| Transaccion   | strings + LineaTransaccion[20] + float        | ~440 bytes    |

---

## Principios de POO Aplicados

- **Encapsulamiento:** todos los atributos son `private`, acceso solo por getters/setters con validación.
- **Abstracción:** `producto.decrementarStock(5)` maneja internamente la validación y la estadística.
- **Responsabilidad única:** cada clase tiene un único dominio; `GestorArchivos` no conoce la UI, `Interfaz` no escribe bytes.
- **Templates:** eliminan código duplicado en operaciones de persistencia.

---

## Manual de Usuario

1. **Flujo mínimo:** Crear proveedor → Crear producto → Crear cliente → Registrar venta.
2. **Cancelar:** escribe `CANCELAR` o `0` en cualquier campo durante el registro.
3. **Stock en rojo** en el listado = en o bajo el mínimo configurado.
4. **Backup:** Menú 5 → Crear backup → genera `datos/backup_YYYYMMDD_HHMMSS/`.
5. **Integridad:** Menú 5 → Verificar integridad referencial → detecta referencias rotas.
