#include "operacionesProveedores.hpp"
#include "Proveedor.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Constantes.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <cstring>
#include <fstream>

using namespace std;

// --------------------------------------------------------
// Helper: obtener nombre de proveedor por ID
// --------------------------------------------------------
bool obtenerNombreProveedor(int id, char* buffer, int maxLen) {
    int idx = GestorArchivos::buscarIndicePorId<Proveedor>(RUTA_PROVEEDORES, id);
    if (idx == -1) { strncpy(buffer, "N/A", maxLen); return false; }
    Proveedor p;
    GestorArchivos::leerRegistroPorIndice<Proveedor>(RUTA_PROVEEDORES, idx, p);
    strncpy(buffer, p.getNombre(), maxLen - 1);
    buffer[maxLen - 1] = '\0';
    return true;
}

bool existeProveedor(int id) {
    return GestorArchivos::buscarIndicePorId<Proveedor>(RUTA_PROVEEDORES, id) != -1;
}

bool rifProveedorDuplicado(const char* rif) {
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_PROVEEDORES);
    ifstream f(RUTA_PROVEEDORES, ios::binary);
    if (!f) return false;
    Proveedor p;
    for (int i = 0; i < h.cantidadRegistros; i++) {
        f.seekg(GestorArchivos::calcularOffset(i, sizeof(Proveedor)));
        f.read(reinterpret_cast<char*>(&p), sizeof(Proveedor));
        if (!p.isEliminado() && strcmp(p.getRif(), rif) == 0) { f.close(); return true; }
    }
    f.close();
    return false;
}

// --------------------------------------------------------
void registrarProveedor() {
    char resp[10], buf[300];
    cout << "\n¿Registrar nuevo proveedor? (S/N): ";
    cin.getline(resp, 10);
    if (toupper(resp[0]) != 'S') return;

    Proveedor p;

    cout << "Nombre (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    p.setNombre(buf);

    cout << "RIF (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    if (rifProveedorDuplicado(buf)) { cout << RED << "ERROR: RIF ya registrado.\n" << RESET; return; }
    if (!p.setRif(buf)) { cout << RED << "ERROR: RIF inválido.\n" << RESET; return; }

    cout << "Telefono (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    p.setTelefono(buf);

    cout << "Email (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    if (!p.setEmail(buf)) { cout << RED << "ERROR: Email inválido.\n" << RESET; return; }

    cout << "Dirección (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    p.setDireccion(buf);

    cout << "\n" << BOLD << "--- Resumen ---\n" << RESET;
    p.mostrarInformacionCompleta();

    cout << "¿Guardar? (S/N): "; cin.getline(resp, 10);
    if (toupper(resp[0]) != 'S') { cout << YELLOW << "No guardado.\n" << RESET; return; }

    if (GestorArchivos::guardarRegistro<Proveedor>(RUTA_PROVEEDORES, p))
        cout << GREEN << "✓ Proveedor guardado con ID: " << p.getId() << "\n" << RESET;
    else
        cout << RED << "ERROR al guardar.\n" << RESET;
}

void buscarProveedor() {
    cout << "\n1.Por ID  2.Por nombre  3.Por RIF  0.Cancelar\nOpcion: ";
    char op[10]; cin.getline(op, 10);
    if (strcmp(op, "0") == 0) return;

    char buf[300];
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_PROVEEDORES);

    if (strcmp(op, "1") == 0) {
        cout << "ID: "; cin.getline(buf, 300);
        int idx = GestorArchivos::buscarIndicePorId<Proveedor>(RUTA_PROVEEDORES, atoi(buf));
        if (idx == -1) { cout << RED << "No encontrado.\n" << RESET; return; }
        Proveedor p; GestorArchivos::leerRegistroPorIndice<Proveedor>(RUTA_PROVEEDORES, idx, p);
        p.mostrarInformacionCompleta();
    } else if (strcmp(op, "2") == 0) {
        cout << "Nombre (parcial): "; cin.getline(buf, 300);
        bool found = false;
        ifstream f(RUTA_PROVEEDORES, ios::binary);
        Proveedor p;
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Proveedor)));
            f.read(reinterpret_cast<char*>(&p), sizeof(Proveedor));
            if (!p.isEliminado() && Validaciones::contieneSubstring(p.getNombre(), buf)) {
                p.mostrarInformacionCompleta(); found = true;
            }
        }
        f.close();
        if (!found) cout << YELLOW << "Sin resultados.\n" << RESET;
    } else if (strcmp(op, "3") == 0) {
        cout << "RIF: "; cin.getline(buf, 300);
        bool found = false;
        ifstream f(RUTA_PROVEEDORES, ios::binary);
        Proveedor p;
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Proveedor)));
            f.read(reinterpret_cast<char*>(&p), sizeof(Proveedor));
            if (!p.isEliminado() && strcmp(p.getRif(), buf) == 0) {
                p.mostrarInformacionCompleta(); found = true;
            }
        }
        f.close();
        if (!found) cout << YELLOW << "Sin resultados.\n" << RESET;
    }
}

void actualizarProveedor() {
    cout << "\nID del proveedor: ";
    char buf[300]; cin.getline(buf, 300);
    int idx = GestorArchivos::buscarIndicePorId<Proveedor>(RUTA_PROVEEDORES, atoi(buf));
    if (idx == -1) { cout << RED << "ERROR: No existe.\n" << RESET; return; }

    Proveedor p; GestorArchivos::leerRegistroPorIndice<Proveedor>(RUTA_PROVEEDORES, idx, p);
    cout << BOLD << "\nDatos actuales:\n" << RESET;
    p.mostrarInformacionCompleta();

    bool editando = true;
    while (editando) {
        cout << "\n1.Nombre  2.RIF  3.Telefono  4.Email  5.Dirección  6.Guardar  0.Cancelar\nOpcion: ";
        char op[10]; cin.getline(op, 10);
        if (strcmp(op, "0") == 0) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
        if (strcmp(op, "6") == 0) { editando = false; break; }

        if (strcmp(op, "1") == 0) {
            cout << "Nuevo nombre: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) p.setNombre(buf);
        } else if (strcmp(op, "2") == 0) {
            cout << "Nuevo RIF: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) {
                if (rifProveedorDuplicado(buf) && strcmp(buf, p.getRif()) != 0)
                    cout << RED << "ERROR: RIF duplicado.\n" << RESET;
                else if (!p.setRif(buf))
                    cout << RED << "ERROR: RIF inválido.\n" << RESET;
            }
        } else if (strcmp(op, "3") == 0) {
            cout << "Nuevo telefono: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) p.setTelefono(buf);
        } else if (strcmp(op, "4") == 0) {
            cout << "Nuevo email: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf) && !p.setEmail(buf))
                cout << RED << "ERROR: Email inválido.\n" << RESET;
        } else if (strcmp(op, "5") == 0) {
            cout << "Nueva dirección: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) p.setDireccion(buf);
        }
    }

    char resp[10];
    cout << "¿Guardar cambios? (S/N): "; cin.getline(resp, 10);
    if (toupper(resp[0]) == 'S') {
        GestorArchivos::actualizarRegistro<Proveedor>(RUTA_PROVEEDORES, idx, p);
        cout << GREEN << "✓ Actualizado.\n" << RESET;
    } else cout << YELLOW << "Descartado.\n" << RESET;
}

void listarProveedores() {
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_PROVEEDORES);
    cout << "\n" << BOLD << CYAN;
    Formatos::imprimirSeparador(70);
    Formatos::imprimirCentrado("LISTADO DE PROVEEDORES", 70);
    Formatos::imprimirSeparador(70);
    cout << RESET;
    printf(BOLD "  %-4s %-25s %-15s %-20s %-5s\n" RESET,
           "ID", "Nombre", "RIF", "Email", "Prods");
    Formatos::imprimirSeparador(70, '-');

    ifstream f(RUTA_PROVEEDORES, ios::binary);
    Proveedor p;
    int count = 0;
    for (int i = 0; i < h.cantidadRegistros; i++) {
        f.seekg(GestorArchivos::calcularOffset(i, sizeof(Proveedor)));
        f.read(reinterpret_cast<char*>(&p), sizeof(Proveedor));
        if (!p.isEliminado()) { p.mostrarInformacionBasica(); count++; }
    }
    f.close();
    Formatos::imprimirSeparador(70, '-');
    cout << GREEN << "  Total activos: " << count << RESET << "\n";
}

void eliminarProveedor() {
    cout << "\nID del proveedor: ";
    char buf[300]; cin.getline(buf, 300);
    int idx = GestorArchivos::buscarIndicePorId<Proveedor>(RUTA_PROVEEDORES, atoi(buf));
    if (idx == -1) { cout << RED << "ERROR: No existe.\n" << RESET; return; }

    Proveedor p; GestorArchivos::leerRegistroPorIndice<Proveedor>(RUTA_PROVEEDORES, idx, p);

    if (p.getCantidadProductos() > 0) {
        cout << RED << "ADVERTENCIA: Tiene " << p.getCantidadProductos()
             << " productos asociados. No se puede eliminar.\n" << RESET;
        return;
    }

    p.mostrarInformacionCompleta();
    cout << "\n¿Confirmar eliminación? (S/N): ";
    char resp[10]; cin.getline(resp, 10);
    if (toupper(resp[0]) == 'S') {
        GestorArchivos::eliminarRegistro<Proveedor>(RUTA_PROVEEDORES, idx);
        cout << GREEN << "✓ Eliminado.\n" << RESET;
    } else cout << YELLOW << "Cancelado.\n" << RESET;
}
