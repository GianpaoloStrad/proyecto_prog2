#include "Cliente.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <cstring>

using namespace std;

Cliente::Cliente() {
    id = 0;
    memset(nombre, 0, sizeof(nombre));
    memset(cedula, 0, sizeof(cedula));
    memset(telefono, 0, sizeof(telefono));
    memset(email, 0, sizeof(email));
    memset(direccion, 0, sizeof(direccion));
    totalGastado = 0.0f;
    memset(comprasIDs, 0, sizeof(comprasIDs));
    cantidadCompras = 0;
    eliminado = false;
    fechaCreacion = 0;
    fechaUltimaModificacion = 0;
}

Cliente::Cliente(const char* nombre_, const char* cedula_) : Cliente() {
    strncpy(nombre, nombre_, 99);
    strncpy(cedula, cedula_, 19);
    fechaCreacion = time(nullptr);
}

Cliente::Cliente(const Cliente& otro) {
    id = otro.id;
    strncpy(nombre, otro.nombre, 99);
    strncpy(cedula, otro.cedula, 19);
    strncpy(telefono, otro.telefono, 19);
    strncpy(email, otro.email, 99);
    strncpy(direccion, otro.direccion, 199);
    totalGastado = otro.totalGastado;
    memcpy(comprasIDs, otro.comprasIDs, sizeof(comprasIDs));
    cantidadCompras = otro.cantidadCompras;
    eliminado = otro.eliminado;
    fechaCreacion = otro.fechaCreacion;
    fechaUltimaModificacion = otro.fechaUltimaModificacion;
}

Cliente::~Cliente() {}

bool Cliente::setCedula(const char* v) {
    if (!v || strlen(v) == 0) return false;
    strncpy(cedula, v, 19); cedula[19] = '\0';
    return true;
}

bool Cliente::setEmail(const char* v) {
    if (!Validaciones::validarEmail(v)) return false;
    strncpy(email, v, 99); email[99] = '\0';
    return true;
}

bool Cliente::agregarCompraID(int idTransaccion) {
    if (cantidadCompras >= MAX_TRANSACCIONES_ENTIDAD) return false;
    comprasIDs[cantidadCompras++] = idTransaccion;
    fechaUltimaModificacion = time(nullptr);
    return true;
}

void Cliente::sumarGasto(float monto) {
    if (monto > 0) { totalGastado += monto; fechaUltimaModificacion = time(nullptr); }
}

void Cliente::revertirGasto(float monto) {
    totalGastado -= monto;
    if (totalGastado < 0) totalGastado = 0;
    fechaUltimaModificacion = time(nullptr);
}

void Cliente::mostrarInformacionBasica() const {
    char nom[26], em[23];
    strncpy(nom, nombre, 25); nom[25] = '\0';
    strncpy(em, email, 22);   em[22]  = '\0';
    printf("  %-4d %-25s %-15s %-22s %10.2f\n", id, nom, cedula, em, totalGastado);
}

void Cliente::mostrarInformacionCompleta() const {
    char fecha[20];
    Formatos::formatearFecha(fechaCreacion, fecha, 20);
    cout << CYAN << "  ┌─────────────────────────────────────────────┐" << RESET << endl;
    printf("  │ " BOLD "%-44s" RESET CYAN "│\n" RESET, nombre);
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    printf("  │ ID          : %-30d│\n", id);
    printf("  │ Cedula/RIF  : %-30s│\n", cedula);
    printf("  │ Telefono    : %-30s│\n", telefono);
    printf("  │ Email       : %-30s│\n", email);
    printf("  │ Direccion   : %-30s│\n", direccion);
    printf("  │ Total Gastado: $%-28.2f│\n", totalGastado);
    printf("  │ Transacciones: %-29d│\n", cantidadCompras);
    printf("  │ Registrado  : %-30s│\n", fecha);
    cout << CYAN << "  └─────────────────────────────────────────────┘" << RESET << endl;
}
