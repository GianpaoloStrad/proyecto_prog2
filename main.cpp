/*
 * ============================================================
 *  SISTEMA DE GESTIÓN DE INVENTARIO v3 — main.cpp
 *  
 *  Responsabilidades de main:
 *    1. Inicializar el sistema de archivos binarios.
 *    2. Poblar datos de prueba si los archivos están vacíos.
 *    3. Delegar todo el flujo a Interfaz::ejecutar().
 *
 *  main.cpp NO contiene lógica de negocio, menús ni switches.
 * ============================================================
 */

#include "persistencia/GestorArchivos.hpp"
#include "persistencia/Constantes.hpp"
#include "interfaz/Interfaz.hpp"
#include "tienda/Tienda.hpp"
#include "proveedores/Proveedor.hpp"
#include "productos/Producto.hpp"
#include "clientes/Cliente.hpp"
#include "transacciones/Transaccion.hpp"
#include <iostream>

using namespace std;

// ============================================================
// Genera datos de prueba en los archivos binarios.
// Se llama únicamente la primera vez (archivos vacíos).
// ============================================================
static void generarDatosPrueba() {
    cout << YELLOW << "Generando datos de prueba...\n" << RESET;

    // ---- 5 Proveedores ----
    const char* nomProv[]  = {"Distribuidora XYZ","TechStore CA","Importadora Global","Suministros Plus","Mayorista Central"};
    const char* rifProv[]  = {"J-10000001-1","J-10000002-2","J-10000003-3","J-10000004-4","J-10000005-5"};
    const char* telProv[]  = {"0212-1111111","0212-2222222","0212-3333333","0212-4444444","0212-5555555"};
    const char* emaProv[]  = {"xyz@mail.com","tech@mail.com","global@mail.com","plus@mail.com","central@mail.com"};
    const char* dirProv[]  = {"Av. Principal 1","Calle 2 Loc 5","Zona Industrial 3","Urb. Norte 4","CC Centro L8"};

    for (int i = 0; i < 5; i++) {
        Proveedor p(nomProv[i], rifProv[i]);
        p.setTelefono(telProv[i]);
        p.setEmail(emaProv[i]);
        p.setDireccion(dirProv[i]);
        GestorArchivos::guardarRegistro<Proveedor>(RUTA_PROVEEDORES, p);
    }

    // ---- 15 Productos ----
    struct ProdData {
        const char* cod; const char* nom; const char* desc;
        float precio; int stock; int min; int idProv;
    };
    ProdData prods[] = {
        {"PROD-001","Laptop HP 15","Laptop 15\" Intel i5",750.0f,30,5,1},
        {"PROD-002","Mouse Logitech M100","Mouse USB optico",12.0f,150,20,2},
        {"PROD-003","Teclado Genius KB","Teclado multimedia USB",18.0f,100,15,2},
        {"PROD-004","Monitor Samsung 24","Monitor Full HD 24\"",220.0f,20,3,1},
        {"PROD-005","USB Flash 32GB","Memoria USB 32GB Kingston",8.0f,200,30,3},
        {"PROD-006","Disco SSD 480GB","Disco solido Kingston 480GB",55.0f,40,8,3},
        {"PROD-007","Impresora Epson L3150","Impresora multifuncion",180.0f,15,2,1},
        {"PROD-008","Camara Logitech C920","Webcam Full HD",65.0f,25,5,2},
        {"PROD-009","Auriculares Sony","Auriculares inalambricos",45.0f,50,10,4},
        {"PROD-010","Tablet Samsung A7","Tablet 10\" Android",200.0f,18,3,4},
        {"PROD-011","Router TP-Link","Router WiFi 300Mbps",30.0f,60,10,5},
        {"PROD-012","Cable HDMI 2m","Cable HDMI 2 metros",5.0f,300,50,5},
        {"PROD-013","Mochila Tech 15","Mochila para laptop",25.0f,80,10,5},
        {"PROD-014","Pad Mouse XL","Alfombrilla gaming XL",10.0f,120,20,2},
        {"PROD-015","Disco Externo 1TB","Disco duro externo 1TB",70.0f,22,4,3}
    };

    for (int i = 0; i < 15; i++) {
        Producto p(prods[i].cod, prods[i].nom, prods[i].precio, prods[i].stock);
        p.setDescripcion(prods[i].desc);
        p.setStockMinimo(prods[i].min);
        p.setIdProveedor(prods[i].idProv);
        GestorArchivos::guardarRegistro<Producto>(RUTA_PRODUCTOS, p);

        // Asociar al proveedor
        int idxProv = GestorArchivos::buscarIndicePorId<Proveedor>(RUTA_PROVEEDORES, prods[i].idProv);
        if (idxProv != -1) {
            Proveedor prov;
            GestorArchivos::leerRegistroPorIndice<Proveedor>(RUTA_PROVEEDORES, idxProv, prov);
            prov.agregarProductoID(p.getId());
            GestorArchivos::actualizarRegistro<Proveedor>(RUTA_PROVEEDORES, idxProv, prov);
        }
    }

    // ---- 8 Clientes ----
    struct CliData { const char* nom; const char* ced; const char* tel; const char* ema; const char* dir; };
    CliData clis[] = {
        {"Juan Perez","V-12345678","0414-1111111","juan@mail.com","Urb. La Paz Res. 5"},
        {"Maria Lopez","V-23456789","0424-2222222","maria@mail.com","Calle Real 12"},
        {"Carlos Gomez","J-34567890-1","0412-3333333","carlos@biz.com","CC Norte L3"},
        {"Ana Rodriguez","V-45678901","0416-4444444","ana@mail.com","Av. Libertad 78"},
        {"Pedro Martinez","V-56789012","0426-5555555","pedro@mail.com","Res. El Parque 2"},
        {"Luisa Herrera","V-67890123","0414-6666666","luisa@mail.com","Barrio Los Pinos"},
        {"Roberto Silva","J-78901234-5","0424-7777777","roberto@biz.com","Zona Ind. Este 9"},
        {"Carmen Diaz","V-89012345","0412-8888888","carmen@mail.com","Urb. Los Robles 4"}
    };

    for (int i = 0; i < 8; i++) {
        Cliente c(clis[i].nom, clis[i].ced);
        c.setTelefono(clis[i].tel);
        c.setEmail(clis[i].ema);
        c.setDireccion(clis[i].dir);
        GestorArchivos::guardarRegistro<Cliente>(RUTA_CLIENTES, c);
    }

    // ---- 5 Compras ----
    struct CompraData { int idProv; int prods[3]; int cnts[3]; float precios[3]; int n; };
    CompraData compras[] = {
        {1,{1,4,7},{20,10,5},{600.f,180.f,150.f},3},
        {2,{2,3,8},{100,80,15},{9.f,14.f,50.f},3},
        {3,{5,6,15},{150,30,15},{6.f,45.f,58.f},3},
        {4,{9,10,0},{40,12,0},{38.f,165.f,0.f},2},
        {5,{11,12,13},{50,200,60},{24.f,3.5f,20.f},3}
    };

    for (int i = 0; i < 5; i++) {
        Transaccion tr("COMPRA", compras[i].idProv);
        tr.setDescripcion("Reposicion de inventario");
        for (int j = 0; j < compras[i].n; j++)
            tr.agregarLinea(compras[i].prods[j], compras[i].cnts[j], compras[i].precios[j]);
        GestorArchivos::guardarRegistro<Transaccion>(RUTA_TRANSACCIONES, tr);
        for (int j = 0; j < tr.getCantidadLineas(); j++) {
            int idxP = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, compras[i].prods[j]);
            if (idxP == -1) continue;
            Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idxP, p);
            p.incrementarStock(compras[i].cnts[j]);
            p.agregarTransaccionID(tr.getId());
            GestorArchivos::actualizarRegistro<Producto>(RUTA_PRODUCTOS, idxP, p);
        }
    }

    // ---- 20 Ventas ----
    struct VentaData { int idCli; int prods[3]; int cnts[3]; int n; };
    VentaData ventas[] = {
        {1,{1,2,3},{2,5,3},3},{2,{4,5,0},{1,10,0},2},{3,{1,6,9},{1,2,1},3},
        {4,{2,12,14},{10,20,5},3},{5,{7,8,0},{1,1,0},2},{6,{10,13,0},{1,3,0},2},
        {7,{1,4,0},{3,2,0},2},{8,{5,6,11},{20,5,2},3},{1,{2,3,0},{8,6,0},2},
        {2,{9,12,0},{2,15,0},2},{3,{14,15,0},{4,1,0},2},{4,{1,0,0},{1,0,0},1},
        {5,{2,5,0},{15,30,0},2},{6,{4,6,0},{1,3,0},2},{7,{8,9,0},{2,3,0},2},
        {8,{11,13,0},{3,2,0},2},{1,{1,2,3},{1,5,4},3},{2,{6,7,0},{2,1,0},2},
        {3,{10,12,0},{1,10,0},2},{4,{14,15,0},{6,2,0},2}
    };

    for (int i = 0; i < 20; i++) {
        Transaccion tr("VENTA", ventas[i].idCli);
        tr.setDescripcion("Venta al cliente");
        bool valido = true;
        for (int j = 0; j < ventas[i].n; j++) {
            int idxP = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, ventas[i].prods[j]);
            if (idxP == -1) { valido = false; break; }
            Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idxP, p);
            int cant = ventas[i].cnts[j];
            if (cant > p.getStock()) cant = p.getStock();
            if (cant == 0) { valido = false; break; }
            tr.agregarLinea(ventas[i].prods[j], cant, p.getPrecio());
        }
        if (!valido || tr.getCantidadLineas() == 0) continue;
        GestorArchivos::guardarRegistro<Transaccion>(RUTA_TRANSACCIONES, tr);

        const LineaTransaccion* lineas = tr.getLineas();
        for (int j = 0; j < tr.getCantidadLineas(); j++) {
            int idxP = GestorArchivos::buscarIndicePorId<Producto>(RUTA_PRODUCTOS, lineas[j].idProducto);
            if (idxP == -1) continue;
            Producto p; GestorArchivos::leerRegistroPorIndice<Producto>(RUTA_PRODUCTOS, idxP, p);
            p.decrementarStock(lineas[j].cantidad);
            p.agregarTransaccionID(tr.getId());
            GestorArchivos::actualizarRegistro<Producto>(RUTA_PRODUCTOS, idxP, p);
        }

        int idxC = GestorArchivos::buscarIndicePorId<Cliente>(RUTA_CLIENTES, ventas[i].idCli);
        if (idxC != -1) {
            Cliente c; GestorArchivos::leerRegistroPorIndice<Cliente>(RUTA_CLIENTES, idxC, c);
            c.sumarGasto(tr.getTotal());
            c.agregarCompraID(tr.getId());
            GestorArchivos::actualizarRegistro<Cliente>(RUTA_CLIENTES, idxC, c);
        }
    }

    cout << GREEN << "✓ Datos de prueba generados.\n" << RESET;
}

// ============================================================
int main() {
    if (!GestorArchivos::inicializarSistemaArchivos()) {
        cerr << "Error al inicializar archivos de datos.\n";
        return 1;
    }

    // Poblar datos solo si los archivos están vacíos
    if (GestorArchivos::leerHeader(RUTA_PROVEEDORES).cantidadRegistros == 0)
        generarDatosPrueba();

    Interfaz::ejecutar();
    return 0;
}
