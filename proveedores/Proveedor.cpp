#include "Proveedor.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <cstring>

using namespace std;

Proveedor::Proveedor() {
    id = 0;
    memset(nombre, 0, sizeof(nombre));
    memset(rif, 0, sizeof(rif));
    memset(telefono, 0, sizeof(telefono));
    memset(email, 0, sizeof(email));
    memset(direccion, 0, sizeof(direccion));
    memset(productosIDs, 0, sizeof(productosIDs));
    cantidadProductos = 0;
    eliminado = false;
    fechaCreacion = 0;
    fechaUltimaModificacion = 0;
}

Proveedor::Proveedor(const char* nombre_, const char* rif_) : Proveedor() {
    strncpy(nombre, nombre_, 99);
    strncpy(rif, rif_, 19);
    fechaCreacion = time(nullptr);
}

Proveedor::Proveedor(const Proveedor& otro) {
    id = otro.id;
    strncpy(nombre, otro.nombre, 99);
    strncpy(rif, otro.rif, 19);
    strncpy(telefono, otro.telefono, 19);
    strncpy(email, otro.email, 99);
    strncpy(direccion, otro.direccion, 199);
    memcpy(productosIDs, otro.productosIDs, sizeof(productosIDs));
    cantidadProductos = otro.cantidadProductos;
    eliminado = otro.eliminado;
    fechaCreacion = otro.fechaCreacion;
    fechaUltimaModificacion = otro.fechaUltimaModificacion;
}

Proveedor::~Proveedor() {}

bool Proveedor::setRif(const char* v) {
    if (!Validaciones::validarRIF(v)) return false;
    strncpy(rif, v, 19); rif[19] = '\0';
    return true;
}

bool Proveedor::setEmail(const char* v) {
    if (!Validaciones::validarEmail(v)) return false;
    strncpy(email, v, 99); email[99] = '\0';
    return true;
}

bool Proveedor::agregarProductoID(int idProducto) {
    if (cantidadProductos >= MAX_PRODUCTOS_PROVEEDOR) return false;
    if (tieneProductoID(idProducto)) return false;
    productosIDs[cantidadProductos++] = idProducto;
    fechaUltimaModificacion = time(nullptr);
    return true;
}

bool Proveedor::eliminarProductoID(int idProducto) {
    for (int i = 0; i < cantidadProductos; i++) {
        if (productosIDs[i] == idProducto) {
            for (int j = i; j < cantidadProductos - 1; j++)
                productosIDs[j] = productosIDs[j + 1];
            cantidadProductos--;
            fechaUltimaModificacion = time(nullptr);
            return true;
        }
    }
    return false;
}

bool Proveedor::tieneProductoID(int idProducto) const {
    for (int i = 0; i < cantidadProductos; i++)
        if (productosIDs[i] == idProducto) return true;
    return false;
}

void Proveedor::mostrarInformacionBasica() const {
    char fecha[20];
    Formatos::formatearFecha(fechaCreacion, fecha, 20);
    printf("  %-4d %-25s %-15s %-22s %-5d\n",
           id, nombre, rif, email, cantidadProductos);
}

void Proveedor::mostrarInformacionCompleta() const {
    char fecha[20];
    Formatos::formatearFecha(fechaCreacion, fecha, 20);
    cout << CYAN << "  ┌─────────────────────────────────────────────┐" << RESET << endl;
    printf("  │ " BOLD "%-44s" RESET CYAN "│\n" RESET, nombre);
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    printf("  │ ID          : %-30d│\n", id);
    printf("  │ RIF         : %-30s│\n", rif);
    printf("  │ Telefono    : %-30s│\n", telefono);
    printf("  │ Email       : %-30s│\n", email);
    printf("  │ Direccion   : %-30s│\n", direccion);
    printf("  │ Productos   : %-30d│\n", cantidadProductos);
    printf("  │ Registrado  : %-30s│\n", fecha);
    cout << CYAN << "  └─────────────────────────────────────────────┘" << RESET << endl;
}
