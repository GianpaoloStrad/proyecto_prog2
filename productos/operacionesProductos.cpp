#include "operacionesProductos.hpp"
#include "Producto.hpp"
#include "../proveedores/Proveedor.hpp"
#include "../proveedores/operacionesProveedores.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Constantes.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <cstring>
#include <fstream>

using namespace std;

// --------------------------------------------------------
// Helpers
// --------------------------------------------------------
bool existeProducto(int id) {
    return GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, id) != -1;
}

bool codigoProductoDuplicado(const char* codigo) {
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_PRODUCTOS);
    ifstream f(RUTA_PRODUCTOS, ios::binary);
    if (!f) return false;
    Producto p;
    for (int i = 0; i < h.cantidadRegistros; i++) {
        f.seekg(GestorArchivos::calcularOffset(i, sizeof(Producto)));
        f.read(reinterpret_cast<char*>(&p), sizeof(Producto));
        if (!p.isEliminado() && strcmp(p.getCodigo(), codigo) == 0) { f.close(); return true; }
    }
    f.close();
    return false;
}

bool obtenerNombreProducto(int id, char* buffer, int maxLen) {
    int idx = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, id);
    if (idx == -1) { strncpy(buffer, "N/A", maxLen); return false; }
    Producto p;
    GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idx, p);
    strncpy(buffer, p.getNombre(), maxLen - 1);
    buffer[maxLen - 1] = '\0';
    return true;
}

// --------------------------------------------------------
void registrarProducto() {
    char resp[10], buf[300];
    cout << "\n¿Registrar nuevo producto? (S/N): ";
    cin.getline(resp, 10);
    if (toupper(resp[0]) != 'S') return;

    Producto p;

    cout << "Código (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    if (codigoProductoDuplicado(buf)) { cout << RED << "ERROR: Código duplicado.\n" << RESET; return; }
    if (!p.setCodigo(buf)) { cout << RED << "ERROR: Código inválido.\n" << RESET; return; }

    cout << "Nombre (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    p.setNombre(buf);

    cout << "Descripción (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    p.setDescripcion(buf);

    cout << "ID del proveedor (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    int idProv = atoi(buf);
    if (!existeProveedor(idProv)) { cout << RED << "ERROR: Proveedor no existe.\n" << RESET; return; }
    p.setIdProveedor(idProv);

    cout << "Precio (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    if (!p.setPrecio(atof(buf))) { cout << RED << "ERROR: Precio debe ser > 0.\n" << RESET; return; }

    cout << "Stock inicial (o CANCELAR): "; cin.getline(buf, 300);
    if (Validaciones::esCancelar(buf)) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
    if (!p.setStock(atoi(buf))) { cout << RED << "ERROR: Stock no puede ser negativo.\n" << RESET; return; }

    cout << "Stock mínimo de alerta: "; cin.getline(buf, 300);
    p.setStockMinimo(atoi(buf));

    char nomProv[100];
    obtenerNombreProveedor(idProv, nomProv, 100);

    cout << "\n" << BOLD << "--- Resumen ---\n" << RESET;
    p.mostrarInformacionCompleta(nomProv);

    cout << "¿Guardar? (S/N): "; cin.getline(resp, 10);
    if (toupper(resp[0]) != 'S') { cout << YELLOW << "No guardado.\n" << RESET; return; }

    if (GestorArchivos::guardarRegistro<Producto>(RUTA_PRODUCTOS, p)) {
        // Asociar producto al proveedor
        int idxProv = GestorArchivos::buscarIndicePorId<Proveedor>(RUTA_PROVEEDORES, idProv);
        if (idxProv != -1) {
            Proveedor prov;
            GestorArchivos::leerRegistroPorIndice<Proveedor>(RUTA_PROVEEDORES, idxProv, prov);
            prov.agregarProductoID(p.getId());
            GestorArchivos::actualizarRegistro<Proveedor>(RUTA_PROVEEDORES, idxProv, prov);
        }
        cout << GREEN << "✓ Producto guardado con ID: " << p.getId() << "\n" << RESET;
    } else cout << RED << "ERROR al guardar.\n" << RESET;
}

void buscarProducto() {
    cout << "\n1.Por ID  2.Por nombre  3.Por código  4.Por proveedor  0.Cancelar\nOpcion: ";
    char op[10]; cin.getline(op, 10);
    if (strcmp(op, "0") == 0) return;

    char buf[300];
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_PRODUCTOS);

    auto mostrarConProv = [](Producto& p) {
        char nomProv[100]; obtenerNombreProveedor(p.getIdProveedor(), nomProv, 100);
        p.mostrarInformacionCompleta(nomProv);
    };

    if (strcmp(op, "1") == 0) {
        cout << "ID: "; cin.getline(buf, 300);
        int idx = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, atoi(buf));
        if (idx == -1) { cout << RED << "No encontrado.\n" << RESET; return; }
        Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idx, p);
        mostrarConProv(p);
    } else if (strcmp(op, "2") == 0) {
        cout << "Nombre (parcial): "; cin.getline(buf, 300);
        bool found = false;
        ifstream f(RUTA_PRODUCTOS, ios::binary); Producto p;
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Producto)));
            f.read(reinterpret_cast<char*>(&p), sizeof(Producto));
            if (!p.isEliminado() && Validaciones::contieneSubstring(p.getNombre(), buf)) {
                mostrarConProv(p); found = true;
            }
        }
        f.close();
        if (!found) cout << YELLOW << "Sin resultados.\n" << RESET;
    } else if (strcmp(op, "3") == 0) {
        cout << "Código (parcial): "; cin.getline(buf, 300);
        bool found = false;
        ifstream f(RUTA_PRODUCTOS, ios::binary); Producto p;
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Producto)));
            f.read(reinterpret_cast<char*>(&p), sizeof(Producto));
            if (!p.isEliminado() && Validaciones::contieneSubstring(p.getCodigo(), buf)) {
                mostrarConProv(p); found = true;
            }
        }
        f.close();
        if (!found) cout << YELLOW << "Sin resultados.\n" << RESET;
    } else if (strcmp(op, "4") == 0) {
        cout << "ID proveedor: "; cin.getline(buf, 300);
        int idProv = atoi(buf);
        if (!existeProveedor(idProv)) { cout << RED << "Proveedor no existe.\n" << RESET; return; }
        bool found = false;
        ifstream f(RUTA_PRODUCTOS, ios::binary); Producto p;
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Producto)));
            f.read(reinterpret_cast<char*>(&p), sizeof(Producto));
            if (!p.isEliminado() && p.getIdProveedor() == idProv) {
                mostrarConProv(p); found = true;
            }
        }
        f.close();
        if (!found) cout << YELLOW << "Sin resultados.\n" << RESET;
    }
}

void actualizarProducto() {
    cout << "\nID del producto: ";
    char buf[300]; cin.getline(buf, 300);
    int idx = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, atoi(buf));
    if (idx == -1) { cout << RED << "ERROR: No existe.\n" << RESET; return; }

    Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idx, p);
    char nomProv[100]; obtenerNombreProveedor(p.getIdProveedor(), nomProv, 100);
    cout << BOLD << "\nDatos actuales:\n" << RESET;
    p.mostrarInformacionCompleta(nomProv);

    bool editando = true;
    while (editando) {
        cout << "\n1.Código  2.Nombre  3.Descripción  4.Proveedor  5.Precio  6.Stock mínimo  7.Guardar  0.Cancelar\nOpcion: ";
        char op[10]; cin.getline(op, 10);
        if (strcmp(op, "0") == 0) { cout << YELLOW << "Cancelado.\n" << RESET; return; }
        if (strcmp(op, "7") == 0) { editando = false; break; }

        if (strcmp(op, "1") == 0) {
            cout << "Nuevo código: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) {
                if (codigoProductoDuplicado(buf) && strcmp(buf, p.getCodigo()) != 0)
                    cout << RED << "ERROR: Código duplicado.\n" << RESET;
                else if (!p.setCodigo(buf))
                    cout << RED << "ERROR: Código inválido.\n" << RESET;
            }
        } else if (strcmp(op, "2") == 0) {
            cout << "Nuevo nombre: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) p.setNombre(buf);
        } else if (strcmp(op, "3") == 0) {
            cout << "Nueva descripción: "; cin.getline(buf, 300);
            if (!Validaciones::esCancelar(buf)) p.setDescripcion(buf);
        } else if (strcmp(op, "4") == 0) {
            cout << "Nuevo ID proveedor: "; cin.getline(buf, 300);
            int idProv = atoi(buf);
            if (existeProveedor(idProv)) p.setIdProveedor(idProv);
            else cout << RED << "ERROR: Proveedor no existe.\n" << RESET;
        } else if (strcmp(op, "5") == 0) {
            cout << "Nuevo precio: "; cin.getline(buf, 300);
            if (!p.setPrecio(atof(buf))) cout << RED << "ERROR: Precio > 0.\n" << RESET;
        } else if (strcmp(op, "6") == 0) {
            cout << "Nuevo stock mínimo: "; cin.getline(buf, 300);
            p.setStockMinimo(atoi(buf));
        }
    }

    char resp[10];
    cout << "¿Guardar cambios? (S/N): "; cin.getline(resp, 10);
    if (toupper(resp[0]) == 'S') {
        GestorArchivos::actualizarRegistro<Producto>(RUTA_PRODUCTOS, idx, p);
        cout << GREEN << "✓ Actualizado.\n" << RESET;
    } else cout << YELLOW << "Descartado.\n" << RESET;
}

void ajustarStockManual() {
    cout << "\nID del producto: ";
    char buf[300]; cin.getline(buf, 300);
    int idx = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, atoi(buf));
    if (idx == -1) { cout << RED << "ERROR: No existe.\n" << RESET; return; }

    Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idx, p);
    cout << "Stock actual: " << p.getStock() << "\n";
    cout << "Ajuste (+/-): "; cin.getline(buf, 300);
    int ajuste = atoi(buf);
    int nuevoStock = p.getStock() + ajuste;
    if (nuevoStock < 0) { cout << RED << "ERROR: Stock quedaría negativo.\n" << RESET; return; }

    cout << "Stock nuevo: " << nuevoStock << " ¿Confirmar? (S/N): ";
    char resp[10]; cin.getline(resp, 10);
    if (toupper(resp[0]) == 'S') {
        p.setStock(nuevoStock);
        GestorArchivos::actualizarRegistro<Producto>(RUTA_PRODUCTOS, idx, p);
        cout << GREEN << "✓ Stock actualizado.\n" << RESET;
    } else cout << YELLOW << "Cancelado.\n" << RESET;
}

void listarProductos() {
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_PRODUCTOS);
    cout << "\n" << BOLD << CYAN;
    Formatos::imprimirSeparador(80);
    Formatos::imprimirCentrado("LISTADO DE PRODUCTOS", 80);
    Formatos::imprimirSeparador(80);
    cout << RESET;
    printf(BOLD "  %-4s %-10s %-22s %-20s %8s %6s %5s\n" RESET,
           "ID", "Código", "Nombre", "Proveedor", "Precio", "Stock", "Min.");
    Formatos::imprimirSeparador(80, '-');

    ifstream f(RUTA_PRODUCTOS, ios::binary);
    Producto p;
    int count = 0;
    for (int i = 0; i < h.cantidadRegistros; i++) {
        f.seekg(GestorArchivos::calcularOffset(i, sizeof(Producto)));
        f.read(reinterpret_cast<char*>(&p), sizeof(Producto));
        if (p.isEliminado()) continue;
        char nomProv[21] = "N/A";
        obtenerNombreProveedor(p.getIdProveedor(), nomProv, 21);
        char cod[11], nom[23], prov[21];
        strncpy(cod, p.getCodigo(), 10); cod[10] = '\0';
        strncpy(nom, p.getNombre(), 22); nom[22] = '\0';
        strncpy(prov, nomProv, 20); prov[20] = '\0';
        printf("  %-4d %-10s %-22s %-20s %8.2f ", p.getId(), cod, nom, prov, p.getPrecio());
        cout << (p.estaEnStockCritico() ? RED : "");
        printf("%-6d", p.getStock());
        cout << RESET;
        printf(" %-6d\n", p.getStockMinimo());
        count++;
    }
    f.close();
    Formatos::imprimirSeparador(80, '-');
    cout << GREEN << "  Total activos: " << count << RESET << "\n";
}

void eliminarProducto() {
    cout << "\nID del producto: ";
    char buf[300]; cin.getline(buf, 300);
    int idx = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, atoi(buf));
    if (idx == -1) { cout << RED << "ERROR: No existe.\n" << RESET; return; }

    Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idx, p);
    char nomProv[100]; obtenerNombreProveedor(p.getIdProveedor(), nomProv, 100);
    p.mostrarInformacionCompleta(nomProv);

    if (p.getCantidadTransacciones() > 0)
        cout << YELLOW << "ADVERTENCIA: Tiene " << p.getCantidadTransacciones() << " transacciones asociadas.\n" << RESET;

    cout << "\n¿Confirmar eliminación? (S/N): ";
    char resp[10]; cin.getline(resp, 10);
    if (toupper(resp[0]) == 'S') {
        // Quitar del proveedor
        int idxProv = GestorArchivos::buscarIndicePorId<Proveedor>(RUTA_PROVEEDORES, p.getIdProveedor());
        if (idxProv != -1) {
            Proveedor prov; GestorArchivos::leerRegistroPorIndice<Proveedor>(RUTA_PROVEEDORES, idxProv, prov);
            prov.eliminarProductoID(p.getId());
            GestorArchivos::actualizarRegistro<Proveedor>(RUTA_PROVEEDORES, idxProv, prov);
        }
        GestorArchivos::eliminarRegistro<Producto>(RUTA_PRODUCTOS, idx);
        cout << GREEN << "✓ Eliminado.\n" << RESET;
    } else cout << YELLOW << "Cancelado.\n" << RESET;
}

void productosStockCritico() {
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_PRODUCTOS);
    cout << "\n" << BOLD << CYAN;
    Formatos::imprimirSeparador(60);
    Formatos::imprimirCentrado("PRODUCTOS CON STOCK CRÍTICO", 60);
    Formatos::imprimirSeparador(60);
    cout << RESET;
    printf(BOLD "  %-4s %-22s %-10s %-6s %-6s\n" RESET, "ID", "Nombre", "Código", "Stock", "Mínimo");
    Formatos::imprimirSeparador(60, '-');

    ifstream f(RUTA_PRODUCTOS, ios::binary);
    Producto p;
    int count = 0;
    for (int i = 0; i < h.cantidadRegistros; i++) {
        f.seekg(GestorArchivos::calcularOffset(i, sizeof(Producto)));
        f.read(reinterpret_cast<char*>(&p), sizeof(Producto));
        if (p.isEliminado() || !p.estaEnStockCritico()) continue;
        const char* color = (p.getStock() == 0) ? RED : YELLOW;
        printf("  %-4d %-22s %-10s ", p.getId(), p.getNombre(), p.getCodigo());
        cout << color; printf("%-6d", p.getStock()); cout << RESET;
        printf(" %-6d\n", p.getStockMinimo());
        count++;
    }
    f.close();
    Formatos::imprimirSeparador(60, '-');
    if (count == 0) cout << GREEN << "  Sin productos en stock crítico.\n" << RESET;
    else cout << RED << "  " << count << " producto(s) en estado crítico.\n" << RESET;
}
