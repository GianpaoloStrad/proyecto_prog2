#ifndef CONSTANTES_HPP
#define CONSTANTES_HPP

// ============================================================
// Rutas de archivos de datos
// ============================================================
#define RUTA_TIENDA        "datos/tienda.bin"
#define RUTA_PRODUCTOS     "datos/productos.bin"
#define RUTA_PROVEEDORES   "datos/proveedores.bin"
#define RUTA_CLIENTES      "datos/clientes.bin"
#define RUTA_TRANSACCIONES "datos/transacciones.bin"

// ============================================================
// Nombre de la tienda
// ============================================================
#define NOMBRE_TIENDA "Gianpi's Shop"
#define RIF_TIENDA    "J-12345678-9"

// ============================================================
// Límites de arrays internos
// ============================================================
static const int MAX_PRODUCTOS_PROVEEDOR   = 100;
static const int MAX_TRANSACCIONES_ENTIDAD = 200;
static const int MAX_LINEAS_TRANSACCION    = 20;

// ============================================================
// Colores ANSI (macros para poder usar en literales printf)
// ============================================================
#define RESET  "\033[0m"
#define BOLD   "\033[1m"
#define RED    "\033[31m"
#define GREEN  "\033[32m"
#define YELLOW "\033[33m"
#define CYAN   "\033[36m"
#define WHITE  "\033[37m"
#define BGBLUE "\033[44m"

#endif
