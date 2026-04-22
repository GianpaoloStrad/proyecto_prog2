#include "operacionesTransacciones.hpp"
#include "Transaccion.hpp"
#include "../productos/Producto.hpp"
#include "../proveedores/Proveedor.hpp"
#include "../clientes/Cliente.hpp"
#include "../productos/operacionesProductos.hpp"
#include "../proveedores/operacionesProveedores.hpp"
#include "../clientes/operacionesClientes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Constantes.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <cstring>
#include <fstream>

using namespace std;

// --------------------------------------------------------
// Muestra detalle completo de una transacción resolviendo
// los nombres de productos y del cliente/proveedor.
// --------------------------------------------------------
static void mostrarTransaccionDetallada(const Transaccion& t) {
    char nomRel[100] = "N/A";
    if (strcmp(t.getTipo(), "VENTA") == 0)
        obtenerNombreCliente(t.getIdRelacionado(), nomRel, 100);
    else
        obtenerNombreProveedor(t.getIdRelacionado(), nomRel, 100);

    char fecha[20];
    Formatos::formatearFecha(t.getFechaCreacion(), fecha, 20);

    cout << CYAN << "  ┌─────────────────────────────────────────────┐" << RESET << endl;
    printf("  │ " BOLD "TRANSACCION #%-32d" RESET CYAN "│\n" RESET, t.getId());
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    const char* colorTipo = (strcmp(t.getTipo(), "VENTA") == 0) ? GREEN : YELLOW;
    printf("  │ Tipo        : "); cout << colorTipo << BOLD << t.getTipo() << RESET; printf("%-30s│\n", "");
    if (strcmp(t.getTipo(), "VENTA") == 0)
        printf("  │ Cliente     : %-30s│\n", nomRel);
    else
        printf("  │ Proveedor   : %-30s│\n", nomRel);
    printf("  │ Fecha       : %-30s│\n", fecha);
    printf("  │ Descripcion : %-30s│\n", t.getDescripcion());
    if (t.isCancelada()) cout << RED << "  │ [CANCELADA]                                  │" << RESET << endl;
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    printf("  │ %-3s %-20s %8s %10s│\n", "Nro", "Producto", "Cant.", "Subtotal");
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;

    const LineaTransaccion* lineas = t.getLineas();
    for (int i = 0; i < t.getCantidadLineas(); i++) {
        char nomProd[21] = "N/A";
        obtenerNombreProducto(lineas[i].idProducto, nomProd, 21);
        printf("  │ %-3d %-20s %8d %9.2f│\n", i + 1, nomProd, lineas[i].cantidad, lineas[i].subtotal);
    }
    cout << CYAN << "  ├─────────────────────────────────────────────┤" << RESET << endl;
    printf("  │ " BOLD "TOTAL        : $%-28.2f" RESET CYAN "│\n" RESET, t.getTotal());
    cout << CYAN << "  └─────────────────────────────────────────────┘" << RESET << endl;
}

// --------------------------------------------------------
void registrarCompra() {
    char buf[300], resp[10];
    cout << "\n" << BOLD << "=== REGISTRAR COMPRA ===" << RESET << "\n";

    cout << "ID del proveedor: "; cin.getline(buf, 300);
    int idProv = atoi(buf);
    if (!existeProveedor(idProv)) { cout << RED << "ERROR: Proveedor no existe.\n" << RESET; return; }
    char nomProv[100]; obtenerNombreProveedor(idProv, nomProv, 100);
    cout << GREEN << "  Proveedor: " << nomProv << "\n" << RESET;

    Transaccion tr("COMPRA", idProv);

    cout << "\nAgregue productos (Enter sin ID para terminar):\n";
    while (tr.getCantidadLineas() < MAX_LINEAS_TRANSACCION) {
        cout << "  ID producto (Enter=terminar): "; cin.getline(buf, 300);
        if (strlen(buf) == 0 || strcmp(buf, "0") == 0) break;
        int idProd = atoi(buf);
        int idxProd = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, idProd);
        if (idxProd == -1) { cout << RED << "  ERROR: Producto no existe.\n" << RESET; continue; }
        Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idxProd, p);
        cout << "  Producto: " << p.getNombre() << "\n";

        cout << "  Cantidad: "; cin.getline(buf, 300);
        int cant = atoi(buf);
        if (cant <= 0) { cout << RED << "  ERROR: Cantidad > 0.\n" << RESET; continue; }

        cout << "  Precio unitario de compra: "; cin.getline(buf, 300);
        float precio = atof(buf);
        if (precio <= 0) { cout << RED << "  ERROR: Precio > 0.\n" << RESET; continue; }

        tr.agregarLinea(idProd, cant, precio);
        cout << GREEN << "  + Subtotal: $" << (cant * precio) << "\n" << RESET;
    }

    if (tr.getCantidadLineas() == 0) { cout << YELLOW << "Sin productos. Cancelado.\n" << RESET; return; }

    cout << "Descripción (opcional): "; cin.getline(buf, 300);
    tr.setDescripcion(buf);

    cout << "\n" << BOLD << "Total de compra: $" << tr.getTotal() << "\n" << RESET;
    cout << "¿Confirmar? (S/N): "; cin.getline(resp, 10);
    if (toupper(resp[0]) != 'S') { cout << YELLOW << "Cancelado.\n" << RESET; return; }

    if (!GestorArchivos::guardarRegistro<Transaccion>(RUTA_TRANSACCIONES, tr)) {
        cout << RED << "ERROR al guardar transacción.\n" << RESET; return;
    }

    // Actualizar stock y estadísticas de cada producto
    const LineaTransaccion* lineas = tr.getLineas();
    for (int i = 0; i < tr.getCantidadLineas(); i++) {
        int idxProd = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, lineas[i].idProducto);
        if (idxProd == -1) continue;
        Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idxProd, p);
        p.incrementarStock(lineas[i].cantidad);
        p.agregarTransaccionID(tr.getId());
        GestorArchivos::actualizarRegistro<Producto>(RUTA_PRODUCTOS, idxProd, p);
    }

    cout << GREEN << "✓ Compra registrada con ID: " << tr.getId() << ". Stock actualizado.\n" << RESET;
}

void registrarVenta() {
    char buf[300], resp[10];
    cout << "\n" << BOLD << "=== REGISTRAR VENTA ===" << RESET << "\n";

    cout << "ID del cliente: "; cin.getline(buf, 300);
    int idCli = atoi(buf);
    if (!existeCliente(idCli)) { cout << RED << "ERROR: Cliente no existe.\n" << RESET; return; }
    char nomCli[100]; obtenerNombreCliente(idCli, nomCli, 100);
    cout << GREEN << "  Cliente: " << nomCli << "\n" << RESET;

    Transaccion tr("VENTA", idCli);

    cout << "\nAgregue productos (Enter sin ID para terminar):\n";
    while (tr.getCantidadLineas() < MAX_LINEAS_TRANSACCION) {
        cout << "  ID producto (Enter=terminar): "; cin.getline(buf, 300);
        if (strlen(buf) == 0 || strcmp(buf, "0") == 0) break;
        int idProd = atoi(buf);
        int idxProd = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, idProd);
        if (idxProd == -1) { cout << RED << "  ERROR: Producto no existe.\n" << RESET; continue; }
        Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idxProd, p);
        cout << "  Producto: " << p.getNombre() << " | Stock: ";
        cout << (p.getStock() > 0 ? GREEN : RED) << p.getStock() << RESET << "\n";

        cout << "  Cantidad: "; cin.getline(buf, 300);
        int cant = atoi(buf);
        if (cant <= 0) { cout << RED << "  ERROR: Cantidad > 0.\n" << RESET; continue; }
        if (cant > p.getStock()) {
            cout << RED << "  ERROR: Stock insuficiente. Disponible: " << p.getStock()
                 << ", Solicitado: " << cant << "\n" << RESET;
            continue;
        }

        float precio = p.getPrecio();
        cout << "  Precio unitario [" << precio << "] (Enter=usar precio del producto): ";
        cin.getline(buf, 300);
        if (strlen(buf) > 0 && atof(buf) > 0) precio = atof(buf);

        tr.agregarLinea(idProd, cant, precio);
        cout << GREEN << "  + Subtotal: $" << (cant * precio) << "\n" << RESET;
    }

    if (tr.getCantidadLineas() == 0) { cout << YELLOW << "Sin productos. Cancelado.\n" << RESET; return; }

    cout << "Descripción (opcional): "; cin.getline(buf, 300);
    tr.setDescripcion(buf);

    cout << "\n" << BOLD << "Total de venta: $" << tr.getTotal() << "\n" << RESET;
    cout << "¿Confirmar? (S/N): "; cin.getline(resp, 10);
    if (toupper(resp[0]) != 'S') { cout << YELLOW << "Cancelado.\n" << RESET; return; }

    if (!GestorArchivos::guardarRegistro<Transaccion>(RUTA_TRANSACCIONES, tr)) {
        cout << RED << "ERROR al guardar transacción.\n" << RESET; return;
    }

    // Actualizar stock y estadísticas
    const LineaTransaccion* lineas = tr.getLineas();
    for (int i = 0; i < tr.getCantidadLineas(); i++) {
        int idxProd = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, lineas[i].idProducto);
        if (idxProd == -1) continue;
        Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idxProd, p);
        p.decrementarStock(lineas[i].cantidad);
        p.agregarTransaccionID(tr.getId());
        GestorArchivos::actualizarRegistro<Producto>(RUTA_PRODUCTOS, idxProd, p);
    }

    // Actualizar cliente
    int idxCli = GestorArchivos::buscarIndicePorId<Cliente>(RUTA_CLIENTES, idCli);
    if (idxCli != -1) {
        Cliente cli; GestorArchivos::leerRegistroPorIndice<Cliente>(RUTA_CLIENTES, idxCli, cli);
        cli.sumarGasto(tr.getTotal());
        cli.agregarCompraID(tr.getId());
        GestorArchivos::actualizarRegistro<Cliente>(RUTA_CLIENTES, idxCli, cli);
    }

    cout << GREEN << "✓ Venta registrada con ID: " << tr.getId() << ".\n" << RESET;
}

void buscarTransacciones() {
    cout << "\n1.Por ID  2.Por producto  3.Por cliente  4.Por proveedor  5.Por tipo  0.Cancelar\nOpcion: ";
    char op[10]; cin.getline(op, 10);
    if (strcmp(op, "0") == 0) return;

    char buf[300];
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_TRANSACCIONES);
    bool found = false;
    ifstream f(RUTA_TRANSACCIONES, ios::binary);
    Transaccion t;

    if (strcmp(op, "1") == 0) {
        cout << "ID: "; cin.getline(buf, 300);
        int id = atoi(buf);
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Transaccion)));
            f.read(reinterpret_cast<char*>(&t), sizeof(Transaccion));
            if (!t.isEliminado() && t.getId() == id) { mostrarTransaccionDetallada(t); found = true; break; }
        }
    } else if (strcmp(op, "2") == 0) {
        cout << "ID producto: "; cin.getline(buf, 300);
        int id = atoi(buf);
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Transaccion)));
            f.read(reinterpret_cast<char*>(&t), sizeof(Transaccion));
            if (t.isEliminado()) continue;
            const LineaTransaccion* lineas = t.getLineas();
            for (int j = 0; j < t.getCantidadLineas(); j++) {
                if (lineas[j].idProducto == id) { mostrarTransaccionDetallada(t); found = true; break; }
            }
        }
    } else if (strcmp(op, "3") == 0) {
        cout << "ID cliente: "; cin.getline(buf, 300);
        int id = atoi(buf);
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Transaccion)));
            f.read(reinterpret_cast<char*>(&t), sizeof(Transaccion));
            if (!t.isEliminado() && strcmp(t.getTipo(), "VENTA") == 0 && t.getIdRelacionado() == id) {
                mostrarTransaccionDetallada(t); found = true;
            }
        }
    } else if (strcmp(op, "4") == 0) {
        cout << "ID proveedor: "; cin.getline(buf, 300);
        int id = atoi(buf);
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Transaccion)));
            f.read(reinterpret_cast<char*>(&t), sizeof(Transaccion));
            if (!t.isEliminado() && strcmp(t.getTipo(), "COMPRA") == 0 && t.getIdRelacionado() == id) {
                mostrarTransaccionDetallada(t); found = true;
            }
        }
    } else if (strcmp(op, "5") == 0) {
        cout << "Tipo (COMPRA/VENTA): "; cin.getline(buf, 300);
        char tipo[10]; strncpy(tipo, buf, 9); tipo[9] = '\0';
        for (int i = 0; tipo[i]; i++) tipo[i] = toupper((unsigned char)tipo[i]);
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Transaccion)));
            f.read(reinterpret_cast<char*>(&t), sizeof(Transaccion));
            if (!t.isEliminado() && strcmp(t.getTipo(), tipo) == 0) {
                mostrarTransaccionDetallada(t); found = true;
            }
        }
    }

    f.close();
    if (!found) cout << YELLOW << "Sin resultados.\n" << RESET;
}

void listarTransacciones() {
    ArchivoHeader h = GestorArchivos::leerHeader(RUTA_TRANSACCIONES);
    cout << "\n" << BOLD << CYAN;
    Formatos::imprimirSeparador(80);
    Formatos::imprimirCentrado("LISTADO DE TRANSACCIONES", 80);
    Formatos::imprimirSeparador(80);
    cout << RESET;
    printf(BOLD "  %-4s %-7s %-22s %-12s %6s %10s\n" RESET,
           "ID", "Tipo", "Relacionado", "Fecha", "Items", "Total $");
    Formatos::imprimirSeparador(80, '-');

    ifstream f(RUTA_TRANSACCIONES, ios::binary);
    Transaccion t;
    int count = 0;
    for (int i = 0; i < h.cantidadRegistros; i++) {
        f.seekg(GestorArchivos::calcularOffset(i, sizeof(Transaccion)));
        f.read(reinterpret_cast<char*>(&t), sizeof(Transaccion));
        if (t.isEliminado()) continue;

        char nomRel[23] = "N/A";
        if (strcmp(t.getTipo(), "VENTA") == 0)
            obtenerNombreCliente(t.getIdRelacionado(), nomRel, 23);
        else
            obtenerNombreProveedor(t.getIdRelacionado(), nomRel, 23);

        char fecha[20]; Formatos::formatearFecha(t.getFechaCreacion(), fecha, 20);
        const char* colorTipo = (strcmp(t.getTipo(), "VENTA") == 0) ? GREEN : YELLOW;
        printf("  %-4d ", t.getId());
        cout << colorTipo; printf("%-7s", t.getTipo()); cout << RESET;
        printf(" %-22s %-12s %6d ", nomRel, fecha, t.getCantidadLineas());
        if (t.isCancelada()) cout << RED;
        printf("%10.2f", t.getTotal());
        if (t.isCancelada()) { cout << RESET; printf(" [CANC]"); }
        printf("\n");
        count++;
    }
    f.close();
    Formatos::imprimirSeparador(80, '-');
    cout << GREEN << "  Total: " << count << RESET << "\n";
}

void cancelarTransaccion() {
    cout << "\nID de la transacción: ";
    char buf[300]; cin.getline(buf, 300);
    int id = atoi(buf);
    int idx = GestorArchivos::buscarIndicePorId<Transaccion>(RUTA_TRANSACCIONES, id);
    if (idx == -1) { cout << RED << "ERROR: No encontrada.\n" << RESET; return; }

    Transaccion t; GestorArchivos::leerRegistroPorIndice<Transaccion>(RUTA_TRANSACCIONES, idx, t);
    if (t.isCancelada()) { cout << RED << "ERROR: Ya está cancelada.\n" << RESET; return; }

    mostrarTransaccionDetallada(t);
    cout << "\n" << YELLOW;
    if (strcmp(t.getTipo(), "COMPRA") == 0)
        cout << "ADVERTENCIA: Se restarán unidades del stock.\n";
    else
        cout << "ADVERTENCIA: Se devolverán unidades al stock.\n";
    cout << RESET;

    cout << "¿Confirmar cancelación? (S/N): ";
    char resp[10]; cin.getline(resp, 10);
    if (toupper(resp[0]) != 'S') { cout << YELLOW << "Abortado.\n" << RESET; return; }

    // Revertir stock en cada producto
    const LineaTransaccion* lineas = t.getLineas();
    for (int i = 0; i < t.getCantidadLineas(); i++) {
        int idxProd = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, lineas[i].idProducto);
        if (idxProd == -1) continue;
        Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idxProd, p);
        if (strcmp(t.getTipo(), "COMPRA") == 0) {
            int nuevo = p.getStock() - lineas[i].cantidad;
            p.setStock(nuevo < 0 ? 0 : nuevo);
            p.setFechaUltimaModificacion(time(nullptr));
        } else {
            p.incrementarStock(lineas[i].cantidad);
            int tv = p.getTotalVendido() - lineas[i].cantidad;
            p.setTotalVendido(tv < 0 ? 0 : tv);
        }
        GestorArchivos::actualizarRegistro<Producto>(RUTA_PRODUCTOS, idxProd, p);
    }

    // Revertir gasto en cliente si es venta
    if (strcmp(t.getTipo(), "VENTA") == 0) {
        int idxCli = GestorArchivos::buscarIndicePorId<Cliente>(RUTA_CLIENTES, t.getIdRelacionado());
        if (idxCli != -1) {
            Cliente c; GestorArchivos::leerRegistroPorIndice<Cliente>(RUTA_CLIENTES, idxCli, c);
            c.revertirGasto(t.getTotal());
            GestorArchivos::actualizarRegistro<Cliente>(RUTA_CLIENTES, idxCli, c);
        }
    }

    t.setCancelada(true);
    GestorArchivos::actualizarRegistro<Transaccion>(RUTA_TRANSACCIONES, idx, t);
    cout << GREEN << "✓ Transacción cancelada. Stock revertido.\n" << RESET;
}

void verificarIntegridadReferencial() {
    cout << "\n" << BOLD << CYAN;
    Formatos::imprimirSeparador(70);
    Formatos::imprimirCentrado("VERIFICACION DE INTEGRIDAD REFERENCIAL", 70);
    Formatos::imprimirSeparador(70);
    cout << RESET;
    int errores = 0;

    // Productos → Proveedor
    {
        ArchivoHeader h = GestorArchivos::leerHeader(RUTA_PRODUCTOS);
        ifstream f(RUTA_PRODUCTOS, ios::binary);
        Producto p;
        int errP = 0;
        cout << BOLD << "\n[1] Productos → Proveedor:\n" << RESET;
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Producto)));
            f.read(reinterpret_cast<char*>(&p), sizeof(Producto));
            if (p.isEliminado()) continue;
            if (GestorArchivos::buscarIndicePorId<Proveedor>(RUTA_PROVEEDORES, p.getIdProveedor()) == -1) {
                cout << RED << "  ERROR: Producto ID=" << p.getId() << " (" << p.getNombre()
                     << ") -> proveedor ID=" << p.getIdProveedor() << " no existe.\n" << RESET;
                errores++; errP++;
            }
        }
        f.close();
        if (errP == 0) cout << GREEN << "  OK\n" << RESET;
    }

    // Transacciones → Productos/Clientes/Proveedores
    {
        ArchivoHeader h = GestorArchivos::leerHeader(RUTA_TRANSACCIONES);
        ifstream f(RUTA_TRANSACCIONES, ios::binary);
        Transaccion t;
        int errT = 0;
        cout << BOLD << "\n[2] Transacciones → Entidades:\n" << RESET;
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(GestorArchivos::calcularOffset(i, sizeof(Transaccion)));
            f.read(reinterpret_cast<char*>(&t), sizeof(Transaccion));
            if (t.isEliminado()) continue;
            const LineaTransaccion* lineas = t.getLineas();
            for (int j = 0; j < t.getCantidadLineas(); j++) {
                if (GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, lineas[j].idProducto) == -1) {
                    cout << RED << "  ERROR: Transaccion ID=" << t.getId()
                         << " -> producto ID=" << lineas[j].idProducto << " no existe.\n" << RESET;
                    errores++; errT++;
                }
            }
            if (strcmp(t.getTipo(), "VENTA") == 0 &&
                GestorArchivos::buscarIndicePorId<Cliente>(RUTA_CLIENTES, t.getIdRelacionado()) == -1) {
                cout << RED << "  ERROR: Transaccion ID=" << t.getId()
                     << " -> cliente ID=" << t.getIdRelacionado() << " no existe.\n" << RESET;
                errores++; errT++;
            }
            if (strcmp(t.getTipo(), "COMPRA") == 0 &&
                GestorArchivos::buscarIndicePorId<Proveedor>(RUTA_PROVEEDORES, t.getIdRelacionado()) == -1) {
                cout << RED << "  ERROR: Transaccion ID=" << t.getId()
                     << " -> proveedor ID=" << t.getIdRelacionado() << " no existe.\n" << RESET;
                errores++; errT++;
            }
        }
        f.close();
        if (errT == 0) cout << GREEN << "  OK\n" << RESET;
    }

    cout << "\n";
    Formatos::imprimirSeparador(70, '-');
    if (errores == 0)
        cout << GREEN << BOLD << "  Estado: SALUDABLE (0 errores)\n" << RESET;
    else
        cout << RED << BOLD << "  Estado: " << errores << " ERROR(ES) DETECTADO(S)\n" << RESET;
}
