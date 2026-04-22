#include "operacionesClientes.hpp"
#include "Cliente.hpp"
#include "../transacciones/Transaccion.hpp"
#include "../productos/operacionesProductos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Constantes.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <cstring>
#include <fstream>

using namespace std;

bool existeCliente(int id) {
    return GestorArchivos::buscarIndicePorId<Cliente>(RUTA_CLIENTES, id) != -1;
}

bool cedulaClienteDuplicada(const char* cedula) {
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_CLIENTES);
    ifstream f(RUTA_CLIENTES, ios::binary);
    if (!f) return false;
    Cliente c;
    for (int i = 0; i < h.cantidadRegistros; i++) {
        f.seekg(GestorArchivos::calcularOffset(i, sizeof(Cliente)));
        f.read(reinterpret_cast<char*>(&c), sizeof(Cliente));
        if (!c.isEliminado() && strcmp(c.getCedula(), cedula) == 0) { f.close(); return true; }
    }
    f.close();
    return false;
}

bool obtenerNombreCliente(int id, char* buffer, int maxLen) {
    int idx = GestorArchivos::buscarIndicePorId<Cliente>(RUTA_CLIENTES, id);
    if (idx == -1) { strncpy(buffer, "N/A", maxLen); return false; }
    Cliente c;
    GestorArchivos::leerRegistroPorIndice<Cliente>(RUTA_CLIENTES, idx, c);
    strncpy(buffer, c.getNombre(), maxLen - 1);
    buffer[maxLen - 1] = '\0';
    return true;
}

void registrarCliente() {
    char resp[10], buf[300];
    cout << "\n¿Registrar nuevo cliente? (S/N): ";
    cin.getline(resp, 10);
    if (toupper(resp[0]) != 'S') return;

    Cliente c;

    cout << "Nombre (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    c.setNombre(buf);

    cout << "Cédula/RIF (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    if (cedulaClienteDuplicada(buf)) { cout << RED << "ERROR: Cédula/RIF duplicada.\n" << RESET; return; }
    if (!c.setCedula(buf)) { cout << RED << "ERROR: Cédula inválida.\n" << RESET; return; }

    cout << "Teléfono (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    c.setTelefono(buf);

    cout << "Email (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    if (!c.setEmail(buf)) { cout << RED << "ERROR: Email inválido.\n" << RESET; return; }

    cout << "Dirección (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    c.setDireccion(buf);

    cout << "\n" << BOLD << "--- Resumen ---\n" << RESET;
    c.mostrarInformacionCompleta();

    cout << "¿Guardar? (S/N): "; cin.getline(resp, 10);
    if (toupper(resp[0]) != 'S') { cout << YELLOW << "No guardado.\n" << RESET; return; }

    if (GestorArchivos::guardarRegistro<Cliente>(RUTA_CLIENTES, c))
        cout << GREEN << "✓ Cliente guardado con ID: " << c.getId() << "\n" << RESET;
    else
        cout << RED << "ERROR al guardar.\n" << RESET;
}

void buscarCliente() {
    cout << "\n1.Por ID  2.Por nombre  3.Por cédula/RIF  0.Cancelar\nOpcion: ";
    char op[10]; cin.getline(op, 10);
    if (strcmp(op, "0") == 0) return;

    char buf[300];
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_CLIENTES);

    if (strcmp(op, "1") == 0) {
        cout << "ID: "; cin.getline(buf, 300);
        int idx = GestorArchivos::buscarIndicePorId<Cliente>(RUTA_CLIENTES, atoi(buf));
        if (idx == -1) { cout << RED << "No encontrado.\n" << RESET; return; }
        Cliente c; GestorArchivos::leerRegistroPorIndice<Cliente>(RUTA_CLIENTES, idx, c);
        c.mostrarInformacionCompleta();
    } else if (strcmp(op, "2") == 0) {
        cout << "Nombre (parcial): "; cin.getline(buf, 300);
        bool found = false;
        ifstream f(RUTA_CLIENTES, ios::binary); Cliente c;
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Cliente)));
            f.read(reinterpret_cast<char*>(&c), sizeof(Cliente));
            if (!c.isEliminado() && Validaciones::contieneSubstring(c.getNombre(), buf)) {
                c.mostrarInformacionCompleta(); found = true;
            }
        }
        f.close();
        if (!found) cout << YELLOW << "Sin resultados.\n" << RESET;
    } else if (strcmp(op, "3") == 0) {
        cout << "Cédula/RIF: "; cin.getline(buf, 300);
        bool found = false;
        ifstream f(RUTA_CLIENTES, ios::binary); Cliente c;
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Cliente)));
            f.read(reinterpret_cast<char*>(&c), sizeof(Cliente));
            if (!c.isEliminado() && strcmp(c.getCedula(), buf) == 0) {
                c.mostrarInformacionCompleta(); found = true;
            }
        }
        f.close();
        if (!found) cout << YELLOW << "Sin resultados.\n" << RESET;
    }
}

void actualizarCliente() {
    cout << "\nID del cliente: ";
    char buf[300]; cin.getline(buf, 300);
    int idx = GestorArchivos::buscarIndicePorId<Cliente>(RUTA_CLIENTES, atoi(buf));
    if (idx == -1) { cout << RED << "ERROR: No existe.\n" << RESET; return; }

    Cliente c; GestorArchivos::leerRegistroPorIndice<Cliente>(RUTA_CLIENTES, idx, c);
    cout << BOLD << "\nDatos actuales:\n" << RESET;
    c.mostrarInformacionCompleta();

    bool editando = true;
    while (editando) {
        cout << "\n1.Nombre  2.Cédula  3.Teléfono  4.Email  5.Dirección  6.Guardar  0.Cancelar\nOpcion: ";
        char op[10]; cin.getline(op, 10);
        if (strcmp(op, "0") == 0) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
        if (strcmp(op, "6") == 0) { editando = false; break; }

        if (strcmp(op, "1") == 0) {
            cout << "Nuevo nombre: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) c.setNombre(buf);
        } else if (strcmp(op, "2") == 0) {
            cout << "Nueva cédula: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) {
                if (cedulaClienteDuplicada(buf) && strcmp(buf, c.getCedula()) != 0)
                    cout << RED << "ERROR: Cédula duplicada.\n" << RESET;
                else if (!c.setCedula(buf))
                    cout << RED << "ERROR: Cédula inválida.\n" << RESET;
            }
        } else if (strcmp(op, "3") == 0) {
            cout << "Nuevo teléfono: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) c.setTelefono(buf);
        } else if (strcmp(op, "4") == 0) {
            cout << "Nuevo email: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf) && !c.setEmail(buf))
                cout << RED << "ERROR: Email inválido.\n" << RESET;
        } else if (strcmp(op, "5") == 0) {
            cout << "Nueva dirección: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) c.setDireccion(buf);
        }
    }

    char resp[10];
    cout << "¿Guardar cambios? (S/N): "; cin.getline(resp, 10);
    if (toupper(resp[0]) == 'S') {
        GestorArchivos::actualizarRegistro<Cliente>(RUTA_CLIENTES, idx, c);
        cout << GREEN << "✓ Actualizado.\n" << RESET;
    } else cout << YELLOW << "Descartado.\n" << RESET;
}

void listarClientes() {
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_CLIENTES);
    cout << "\n" << BOLD << CYAN;
    Formatos::imprimirSeparador(80);
    Formatos::imprimirCentrado("LISTADO DE CLIENTES", 80);
    Formatos::imprimirSeparador(80);
    cout << RESET;
    printf(BOLD "  %-4s %-25s %-15s %-22s %10s\n" RESET,
           "ID", "Nombre", "Cédula/RIF", "Email", "Total $");
    Formatos::imprimirSeparador(80, '-');

    ifstream f(RUTA_CLIENTES, ios::binary);
    Cliente c;
    int count = 0;
    for (int i = 0; i < h.cantidadRegistros; i++) {
        f.seekg(GestorArchivos::calcularOffset(i, sizeof(Cliente)));
        f.read(reinterpret_cast<char*>(&c), sizeof(Cliente));
        if (!c.isEliminado()) { c.mostrarInformacionBasica(); count++; }
    }
    f.close();
    Formatos::imprimirSeparador(80, '-');
    cout << GREEN << "  Total activos: " << count << RESET << "\n";
}

void eliminarCliente() {
    cout << "\nID del cliente: ";
    char buf[300]; cin.getline(buf, 300);
    int idx = GestorArchivos::buscarIndicePorId<Cliente>(RUTA_CLIENTES, atoi(buf));
    if (idx == -1) { cout << RED << "ERROR: No existe.\n" << RESET; return; }

    Cliente c; GestorArchivos::leerRegistroPorIndice<Cliente>(RUTA_CLIENTES, idx, c);
    c.mostrarInformacionCompleta();
    cout << "\n¿Confirmar eliminación? (S/N): ";
    char resp[10]; cin.getline(resp, 10);
    if (toupper(resp[0]) == 'S') {
        GestorArchivos::eliminarRegistro<Cliente>(RUTA_CLIENTES, idx);
        cout << GREEN << "✓ Eliminado.\n" << RESET;
    } else cout << YELLOW << "Cancelado.\n" << RESET;
}

void historialCliente() {
    cout << "\nID del cliente: ";
    char buf[300]; cin.getline(buf, 300);
    int idx = GestorArchivos::buscarIndicePorId<Cliente>(RUTA_CLIENTES, atoi(buf));
    if (idx == -1) { cout << RED << "ERROR: No existe.\n" << RESET; return; }

    Cliente c; GestorArchivos::leerRegistroPorIndice<Cliente>(RUTA_CLIENTES, idx, c);
    c.mostrarInformacionCompleta();

    cout << "\n" << BOLD << "--- Historial de Transacciones ---\n" << RESET;
    if (c.getCantidadCompras() == 0) { cout << YELLOW << "  Sin transacciones.\n" << RESET; return; }

    const int* ids = c.getComprasIDs();
    for (int i = 0; i < c.getCantidadCompras(); i++) {
        int idxTr = GestorArchivos::buscarIndicePorId<Transaccion>(RUTA_TRANSACCIONES, ids[i]);
        if (idxTr == -1) continue;
        Transaccion t; GestorArchivos::leerRegistroPorIndice<Transaccion>(RUTA_TRANSACCIONES, idxTr, t);
        // Enriquecer líneas con nombres de productos
        t.mostrarInformacionCompleta(c.getNombre());
    }
}
