#include "Transaccion.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <cstring>

using namespace std;

Transaccion::Transaccion() {
    id = 0;
    memset(tipo, 0, sizeof(tipo));
    idRelacionado = 0;
    memset(lineas, 0, sizeof(lineas));
    cantidadLineas = 0;
    total = 0.0f;
    memset(descripcion, 0, sizeof(descripcion));
    cancelada = false;
    eliminado = false;
    fechaCreacion = 0;
    fechaUltimaModificacion = 0;
}

Transaccion::Transaccion(const char* tipo_, int idRelacionado_) : Transaccion() {
    strncpy(tipo, tipo_, 9);
    idRelacionado = idRelacionado_;
    fechaCreacion = time(nullptr);
}

Transaccion::Transaccion(const Transaccion& otro) {
    id = otro.id;
    strncpy(tipo, otro.tipo, 9);
    idRelacionado = otro.idRelacionado;
    memcpy(lineas, otro.lineas, sizeof(lineas));
    cantidadLineas = otro.cantidadLineas;
    total = otro.total;
    strncpy(descripcion, otro.descripcion, 199);
    cancelada = otro.cancelada;
    eliminado = otro.eliminado;
    fechaCreacion = otro.fechaCreacion;
    fechaUltimaModificacion = otro.fechaUltimaModificacion;
}

Transaccion::~Transaccion() {}

bool Transaccion::agregarLinea(int idProducto, int cantidad, float precioUnitario) {
    if (cantidadLineas >= MAX_LINEAS_TRANSACCION) return false;
    if (cantidad <= 0 || precioUnitario <= 0) return false;
    LineaTransaccion& ln = lineas[cantidadLineas++];
    ln.idProducto      = idProducto;
    ln.cantidad        = cantidad;
    ln.precioUnitario  = precioUnitario;
    ln.subtotal        = cantidad * precioUnitario;
    total += ln.subtotal;
    return true;
}

void Transaccion::recalcularTotal() {
    total = 0;
    for (int i = 0; i < cantidadLineas; i++)
        total += lineas[i].subtotal;
}

void Transaccion::mostrarInformacionBasica(const char* nombreRelacionado) const {
    char fecha[20];
    Formatos::formatearFecha(fechaCreacion, fecha, 20);
    const char* colorTipo = (strcmp(tipo, "VENTA") == 0) ? GREEN : YELLOW;
    printf("  %-4d ", id);
    cout << colorTipo;
    printf("%-7s", tipo);
    cout << RESET;
    printf(" %-22s %-12s %10d ", nombreRelacionado, fecha, cantidadLineas);
    if (cancelada) cout << RED;
    printf("%10.2f", total);
    if (cancelada) { cout << RESET; printf(" [CANC]"); }
    printf("\n");
}

void Transaccion::mostrarInformacionCompleta(const char* nombreRelacionado) const {
    char fecha[20];
    Formatos::formatearFecha(fechaCreacion, fecha, 20);
    cout << CYAN << "  ┌─────────────────────────────────────────────┐" << RESET << endl;
    printf("  │ " BOLD "TRANSACCION #%-32d" RESET CYAN "│\n" RESET, id);
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    const char* colorTipo = (strcmp(tipo, "VENTA") == 0) ? GREEN : YELLOW;
    printf("  │ Tipo        : ");
    cout << colorTipo << BOLD << tipo << RESET;
    printf("%-30s│\n", "");
    if (strcmp(tipo, "VENTA") == 0)
        printf("  │ Cliente     : %-30s│\n", nombreRelacionado);
    else
        printf("  │ Proveedor   : %-30s│\n", nombreRelacionado);
    printf("  │ Fecha       : %-30s│\n", fecha);
    printf("  │ Descripcion : %-30s│\n", descripcion);
    if (cancelada) cout << RED << "  │ [CANCELADA]                                  │" << RESET << endl;
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    printf("  │ %-3s %-20s %8s %10s│\n", "Nro", "Producto", "Cant.", "Subtotal");
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    for (int i = 0; i < cantidadLineas; i++) {
        const LineaTransaccion& ln = lineas[i];
        printf("  │ %-3d ID:%-17d %8d %9.2f│\n",
               i + 1, ln.idProducto, ln.cantidad, ln.subtotal);
    }
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    printf("  │ " BOLD "TOTAL        : $%-28.2f" RESET CYAN "│\n" RESET, total);
    cout << CYAN << "  └─────────────────────────────────────────────┘" << RESET << endl;
}
