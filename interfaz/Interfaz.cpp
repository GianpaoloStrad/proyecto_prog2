#include "Interfaz.hpp"
#include "../proveedores/operacionesProveedores.hpp"
#include "../productos/operacionesProductos.hpp"
#include "../clientes/operacionesClientes.hpp"
#include "../transacciones/operacionesTransacciones.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Constantes.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <cstring>

using namespace std;

void Interfaz::mostrarEncabezado(const char* titulo) {
    cout << "\n" << BOLD << CYAN;
    Formatos::imprimirSeparador(70);
    Formatos::imprimirCentrado(titulo, 70);
    Formatos::imprimirSeparador(70);
    cout << RESET;
}

void Interfaz::mostrarMenuPrincipal(const char* nombreTienda) {
    cout << "\n" << BOLD << BGBLUE << WHITE;
    printf("  %-66s  \n", "");
    printf("  %-66s  \n", "  SISTEMA DE GESTIÓN DE INVENTARIO v3.0  |  POO");
    char linea[80]; snprintf(linea, 80, "  Tienda: %s", nombreTienda);
    printf("  %-66s  \n", linea);
    printf("  %-66s  \n", "");
    cout << RESET << CYAN;
    Formatos::imprimirSeparador(70);
    cout << RESET;
    cout << "  1. Gestión de Proveedores\n";
    cout << "  2. Gestión de Productos\n";
    cout << "  3. Gestión de Clientes\n";
    cout << "  4. Gestión de Transacciones\n";
    cout << "  5. Reportes y Mantenimiento\n";
    cout << "  0. Salir\n";
    cout << CYAN; Formatos::imprimirSeparador(70); cout << RESET;
    cout << "Opcion: ";
}

void Interfaz::menuProveedores() {
    char op[10];
    bool salir = false;
    while (!salir) {
        mostrarEncabezado("GESTIÓN DE PROVEEDORES");
        cout << "  1. Registrar proveedor\n";
        cout << "  2. Buscar proveedor\n";
        cout << "  3. Actualizar proveedor\n";
        cout << "  4. Listar proveedores\n";
        cout << "  5. Eliminar proveedor\n";
        cout << "  0. Volver\n";
        cout << "Opcion: ";
        cin.getline(op, 10);

        if      (strcmp(op, "1") == 0) { registrarProveedor(); Formatos::pausar(); }
        else if (strcmp(op, "2") == 0) { buscarProveedor();    Formatos::pausar(); }
        else if (strcmp(op, "3") == 0) { actualizarProveedor();Formatos::pausar(); }
        else if (strcmp(op, "4") == 0) { listarProveedores();  Formatos::pausar(); }
        else if (strcmp(op, "5") == 0) { eliminarProveedor();  Formatos::pausar(); }
        else if (strcmp(op, "0") == 0) salir = true;
        else cout << RED << "Opción inválida.\n" << RESET;
    }
}

void Interfaz::menuProductos() {
    char op[10];
    bool salir = false;
    while (!salir) {
        mostrarEncabezado("GESTIÓN DE PRODUCTOS");
        cout << "  1. Registrar producto\n";
        cout << "  2. Buscar producto\n";
        cout << "  3. Actualizar producto\n";
        cout << "  4. Ajustar stock manualmente\n";
        cout << "  5. Listar productos\n";
        cout << "  6. Eliminar producto\n";
        cout << "  0. Volver\n";
        cout << "Opcion: ";
        cin.getline(op, 10);

        if      (strcmp(op, "1") == 0) { registrarProducto();   Formatos::pausar(); }
        else if (strcmp(op, "2") == 0) { buscarProducto();      Formatos::pausar(); }
        else if (strcmp(op, "3") == 0) { actualizarProducto();  Formatos::pausar(); }
        else if (strcmp(op, "4") == 0) { ajustarStockManual();  Formatos::pausar(); }
        else if (strcmp(op, "5") == 0) { listarProductos();     Formatos::pausar(); }
        else if (strcmp(op, "6") == 0) { eliminarProducto();    Formatos::pausar(); }
        else if (strcmp(op, "0") == 0) salir = true;
        else cout << RED << "Opción inválida.\n" << RESET;
    }
}

void Interfaz::menuClientes() {
    char op[10];
    bool salir = false;
    while (!salir) {
        mostrarEncabezado("GESTIÓN DE CLIENTES");
        cout << "  1. Registrar cliente\n";
        cout << "  2. Buscar cliente\n";
        cout << "  3. Actualizar cliente\n";
        cout << "  4. Listar clientes\n";
        cout << "  5. Eliminar cliente\n";
        cout << "  0. Volver\n";
        cout << "Opcion: ";
        cin.getline(op, 10);

        if      (strcmp(op, "1") == 0) { registrarCliente();   Formatos::pausar(); }
        else if (strcmp(op, "2") == 0) { buscarCliente();      Formatos::pausar(); }
        else if (strcmp(op, "3") == 0) { actualizarCliente();  Formatos::pausar(); }
        else if (strcmp(op, "4") == 0) { listarClientes();     Formatos::pausar(); }
        else if (strcmp(op, "5") == 0) { eliminarCliente();    Formatos::pausar(); }
        else if (strcmp(op, "0") == 0) salir = true;
        else cout << RED << "Opción inválida.\n" << RESET;
    }
}

void Interfaz::menuTransacciones() {
    char op[10];
    bool salir = false;
    while (!salir) {
        mostrarEncabezado("GESTIÓN DE TRANSACCIONES");
        cout << "  1. Registrar compra (a proveedor)\n";
        cout << "  2. Registrar venta (a cliente)\n";
        cout << "  3. Buscar transacción\n";
        cout << "  4. Listar transacciones\n";
        cout << "  5. Cancelar/Anular transacción\n";
        cout << "  0. Volver\n";
        cout << "Opcion: ";
        cin.getline(op, 10);

        if      (strcmp(op, "1") == 0) { registrarCompra();       Formatos::pausar(); }
        else if (strcmp(op, "2") == 0) { registrarVenta();        Formatos::pausar(); }
        else if (strcmp(op, "3") == 0) { buscarTransacciones();   Formatos::pausar(); }
        else if (strcmp(op, "4") == 0) { listarTransacciones();   Formatos::pausar(); }
        else if (strcmp(op, "5") == 0) { cancelarTransaccion();   Formatos::pausar(); }
        else if (strcmp(op, "0") == 0) salir = true;
        else cout << RED << "Opción inválida.\n" << RESET;
    }
}

void Interfaz::menuReportes() {
    char op[10];
    bool salir = false;
    while (!salir) {
        mostrarEncabezado("REPORTES Y MANTENIMIENTO");
        cout << "  1. Productos con stock crítico\n";
        cout << "  2. Historial de cliente\n";
        cout << "  3. Verificar integridad referencial\n";
        cout << "  4. Crear backup\n";
        cout << "  0. Volver\n";
        cout << "Opcion: ";
        cin.getline(op, 10);

        if      (strcmp(op, "1") == 0) { productosStockCritico();            Formatos::pausar(); }
        else if (strcmp(op, "2") == 0) { historialCliente();                  Formatos::pausar(); }
        else if (strcmp(op, "3") == 0) { verificarIntegridadReferencial();    Formatos::pausar(); }
        else if (strcmp(op, "4") == 0) { GestorArchivos::crearBackup();       Formatos::pausar(); }
        else if (strcmp(op, "0") == 0) salir = true;
        else cout << RED << "Opción inválida.\n" << RESET;
    }
}

void Interfaz::ejecutar() {
    char op[10];
    bool salir = false;

    while (!salir) {
        mostrarMenuPrincipal(NOMBRE_TIENDA);
        cin.getline(op, 10);

        if      (strcmp(op, "1") == 0) menuProveedores();
        else if (strcmp(op, "2") == 0) menuProductos();
        else if (strcmp(op, "3") == 0) menuClientes();
        else if (strcmp(op, "4") == 0) menuTransacciones();
        else if (strcmp(op, "5") == 0) menuReportes();
        else if (strcmp(op, "0") == 0) {
            cout << "\n¿Confirmar salida? (S/N): ";
            char resp[10]; cin.getline(resp, 10);
            if (toupper(resp[0]) == 'S') salir = true;
        } else cout << RED << "Opción inválida.\n" << RESET;
    }

    cout << GREEN << "\nSistema cerrado correctamente. ¡Hasta luego!\n" << RESET;
}
