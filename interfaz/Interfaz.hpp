#ifndef INTERFAZ_HPP
#define INTERFAZ_HPP

class Interfaz {
public:
    // Punto de entrada del sistema. Muestra el menú principal
    // y delega a los submenús de cada módulo.
    static void ejecutar();

private:
    static void menuProveedores();
    static void menuProductos();
    static void menuClientes();
    static void menuTransacciones();
    static void menuReportes();

    static void mostrarEncabezado(const char* titulo);
    static void mostrarMenuPrincipal(const char* nombreTienda);
};

#endif
