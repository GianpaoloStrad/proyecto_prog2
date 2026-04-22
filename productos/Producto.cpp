#include "Producto.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <cstring>

using namespace std;

Producto::Producto() {
    id = 0;
    memset(codigo, 0, sizeof(codigo));
    memset(nombre, 0, sizeof(nombre));
    memset(descripcion, 0, sizeof(descripcion));
    precio = 0.0f;
    stock = 0;
    stockMinimo = 0;
    totalVendido = 0;
    idProveedor = 0;
    memset(transaccionesIDs, 0, sizeof(transaccionesIDs));
    cantidadTransacciones = 0;
    eliminado = false;
    fechaCreacion = 0;
    fechaUltimaModificacion = 0;
}

Producto::Producto(const char* codigo_, const char* nombre_, float precio_, int stock_) : Producto() {
    strncpy(codigo, codigo_, 19);
    strncpy(nombre, nombre_, 99);
    precio = (precio_ > 0) ? precio_ : 0.0f;
    stock  = (stock_ >= 0) ? stock_  : 0;
    fechaCreacion = time(nullptr);
}

Producto::Producto(const Producto& otro) {
    id = otro.id;
    strncpy(codigo, otro.codigo, 19);
    strncpy(nombre, otro.nombre, 99);
    strncpy(descripcion, otro.descripcion, 199);
    precio = otro.precio;
    stock = otro.stock;
    stockMinimo = otro.stockMinimo;
    totalVendido = otro.totalVendido;
    idProveedor = otro.idProveedor;
    memcpy(transaccionesIDs, otro.transaccionesIDs, sizeof(transaccionesIDs));
    cantidadTransacciones = otro.cantidadTransacciones;
    eliminado = otro.eliminado;
    fechaCreacion = otro.fechaCreacion;
    fechaUltimaModificacion = otro.fechaUltimaModificacion;
}

Producto::~Producto() {}

bool Producto::setCodigo(const char* v) {
    if (!v || strlen(v) == 0) return false;
    strncpy(codigo, v, 19); codigo[19] = '\0';
    return true;
}

bool Producto::setPrecio(float v) {
    if (v <= 0) return false;
    precio = v;
    return true;
}

bool Producto::setStock(int v) {
    if (v < 0) return false;
    stock = v;
    return true;
}

bool Producto::agregarTransaccionID(int idTransaccion) {
    if (cantidadTransacciones >= MAX_TRANSACCIONES_ENTIDAD) return false;
    transaccionesIDs[cantidadTransacciones++] = idTransaccion;
    fechaUltimaModificacion = time(nullptr);
    return true;
}

bool Producto::incrementarStock(int cantidad) {
    if (cantidad <= 0) return false;
    stock += cantidad;
    fechaUltimaModificacion = time(nullptr);
    return true;
}

bool Producto::decrementarStock(int cantidad) {
    if (cantidad <= 0 || cantidad > stock) return false;
    stock -= cantidad;
    totalVendido += cantidad;
    fechaUltimaModificacion = time(nullptr);
    return true;
}

void Producto::mostrarInformacionBasica() const {
    const char* colorStock = estaEnStockCritico() ? RED : "";
    printf("  %-4d %-10s %-22s %8.2f ", id, codigo, nombre, precio);
    cout << colorStock;
    printf("%-6d", stock);
    cout << RESET;
    printf(" %-6d\n", stockMinimo);
}

void Producto::mostrarInformacionCompleta(const char* nombreProveedor) const {
    char fechaC[20], fechaM[20];
    Formatos::formatearFecha(fechaCreacion, fechaC, 20);
    Formatos::formatearFecha(fechaUltimaModificacion, fechaM, 20);

    cout << CYAN << "  ┌─────────────────────────────────────────────┐" << RESET << endl;
    printf("  │ " BOLD "%-44s" RESET CYAN "│\n" RESET, nombre);
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    printf("  │ ID          : %-30d│\n", id);
    printf("  │ Codigo      : %-30s│\n", codigo);
    printf("  │ Descripcion : %-30s│\n", descripcion);
    printf("  │ Proveedor   : %-30s│\n", nombreProveedor);
    printf("  │ Precio      : $%-29.2f│\n", precio);

    const char* colorStock = estaEnStockCritico() ? RED : GREEN;
    printf("  │ Stock       : ");
    cout << colorStock << stock << RESET;
    printf(" (min: %d)%-20s│\n", stockMinimo, "");

    printf("  │ Total Vendido: %-29d│\n", totalVendido);
    printf("  │ Creado      : %-30s│\n", fechaC);
    printf("  │ Modificado  : %-30s│\n", fechaM);
    cout << CYAN << "  └─────────────────────────────────────────────┘" << RESET << endl;
}
