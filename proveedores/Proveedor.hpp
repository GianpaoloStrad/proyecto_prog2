#ifndef PROVEEDOR_HPP
#define PROVEEDOR_HPP

#include <ctime>
#include <cstring>
#include "../persistencia/Constantes.hpp"

class Proveedor {
public:
    Proveedor();
    Proveedor(const char* nombre, const char* rif);
    Proveedor(const Proveedor& otro);
    ~Proveedor();

    // ---- Getters ----
    int         getId()                    const { return id; }
    const char* getNombre()                const { return nombre; }
    const char* getRif()                   const { return rif; }
    const char* getTelefono()              const { return telefono; }
    const char* getEmail()                 const { return email; }
    const char* getDireccion()             const { return direccion; }
    int         getCantidadProductos()     const { return cantidadProductos; }
    const int*  getProductosIDs()          const { return productosIDs; }
    bool        isEliminado()              const { return eliminado; }
    time_t      getFechaCreacion()         const { return fechaCreacion; }
    time_t      getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

    // ---- Setters ----
    void setId(int v)                         { id = v; }
    void setNombre(const char* v)             { strncpy(nombre, v, 99); nombre[99] = '\0'; }
    bool setRif(const char* v);
    void setTelefono(const char* v)           { strncpy(telefono, v, 19); telefono[19] = '\0'; }
    bool setEmail(const char* v);
    void setDireccion(const char* v)          { strncpy(direccion, v, 199); direccion[199] = '\0'; }
    void setEliminado(bool v)                 { eliminado = v; }
    void setFechaCreacion(time_t v)           { fechaCreacion = v; }
    void setFechaUltimaModificacion(time_t v) { fechaUltimaModificacion = v; }

    // ---- Relaciones ----
    bool agregarProductoID(int idProducto);
    bool eliminarProductoID(int idProducto);
    bool tieneProductoID(int idProducto) const;

    // ---- Presentación ----
    void mostrarInformacionBasica()   const;
    void mostrarInformacionCompleta() const;

    static int obtenerTamano() { return sizeof(Proveedor); }

private:
    int    id;
    char   nombre[100];
    char   rif[20];
    char   telefono[20];
    char   email[100];
    char   direccion[200];
    int    productosIDs[MAX_PRODUCTOS_PROVEEDOR];
    int    cantidadProductos;
    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

#endif
