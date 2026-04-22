#include "Tienda.hpp"
#include "../persistencia/Constantes.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <cstring>

using namespace std;

Tienda::Tienda() {
    id = 0;
    memset(nombre, 0, sizeof(nombre));
    memset(rif, 0, sizeof(rif));
    memset(direccion, 0, sizeof(direccion));
    memset(telefono, 0, sizeof(telefono));
    memset(email, 0, sizeof(email));
    eliminado = false;
    fechaCreacion = 0;
    fechaUltimaModificacion = 0;
}

Tienda::Tienda(const char* nombre_, const char* rif_) : Tienda() {
    strncpy(nombre, nombre_, 99);
    strncpy(rif, rif_, 19);
    fechaCreacion = time(nullptr);
}

Tienda::Tienda(const Tienda& otro) {
    id = otro.id;
    strncpy(nombre, otro.nombre, 99);
    strncpy(rif, otro.rif, 19);
    strncpy(direccion, otro.direccion, 199);
    strncpy(telefono, otro.telefono, 19);
    strncpy(email, otro.email, 99);
    eliminado = otro.eliminado;
    fechaCreacion = otro.fechaCreacion;
    fechaUltimaModificacion = otro.fechaUltimaModificacion;
}

Tienda::~Tienda() {}

void Tienda::mostrarInformacionCompleta() const {
    char fecha[20];
    Formatos::formatearFecha(fechaCreacion, fecha, 20);
    cout << CYAN << "  ┌─────────────────────────────────────────────┐" << RESET << endl;
    printf("  │ " BOLD "%-44s" RESET CYAN "│\n" RESET, nombre);
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    printf("  │ RIF       : %-32s│\n", rif);
    printf("  │ Telefono  : %-32s│\n", telefono);
    printf("  │ Email     : %-32s│\n", email);
    printf("  │ Direccion : %-32s│\n", direccion);
    printf("  │ Desde     : %-32s│\n", fecha);
    cout << CYAN << "  └─────────────────────────────────────────────┘" << RESET << endl;
}
