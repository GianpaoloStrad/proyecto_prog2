#ifndef PRODUCTO_HPP
#define PRODUCTO_HPP

#include <ctime>
#include <cstring>
#include "../persistencia/Constantes.hpp"

class Producto {
public:
    Producto();
    Producto(const char* codigo, const char* nombre, float precio, int stock);
    Producto(const Producto& otro);
    ~Producto();

    // ---- Getters ----
    int         getId()                    const { return id; }
    const char* getCodigo()                const { return codigo; }
    const char* getNombre()                const { return nombre; }
    const char* getDescripcion()           const { return descripcion; }
    float       getPrecio()                const { return precio; }
    int         getStock()                 const { return stock; }
    int         getStockMinimo()           const { return stockMinimo; }
    int         getTotalVendido()          const { return totalVendido; }
    int         getIdProveedor()           const { return idProveedor; }
    int         getCantidadTransacciones() const { return cantidadTransacciones; }
    const int*  getTransaccionesIDs()      const { return transaccionesIDs; }
    bool        isEliminado()              const { return eliminado; }
    time_t      getFechaCreacion()         const { return fechaCreacion; }
    time_t      getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

    // ---- Setters ----
    void setId(int v)                         { id = v; }
    bool setCodigo(const char* v);
    void setNombre(const char* v)             { strncpy(nombre, v, 99); nombre[99] = '\0'; }
    void setDescripcion(const char* v)        { strncpy(descripcion, v, 199); descripcion[199] = '\0'; }
    bool setPrecio(float v);
    bool setStock(int v);
    void setStockMinimo(int v)                { stockMinimo = (v >= 0) ? v : 0; }
    void setTotalVendido(int v)               { totalVendido = (v >= 0) ? v : 0; }
    void setIdProveedor(int v)                { idProveedor = v; }
    void setEliminado(bool v)                 { eliminado = v; }
    void setFechaCreacion(time_t v)           { fechaCreacion = v; }
    void setFechaUltimaModificacion(time_t v) { fechaUltimaModificacion = v; }

    // ---- Relaciones ----
    bool agregarTransaccionID(int idTransaccion);
    bool estaEnStockCritico()  const { return stock <= stockMinimo; }

    // ---- Stock ----
    bool incrementarStock(int cantidad);
    bool decrementarStock(int cantidad);

    // ---- Presentación ----
    void mostrarInformacionBasica()   const;
    void mostrarInformacionCompleta(const char* nombreProveedor = "N/A") const;

    static int obtenerTamano() { return sizeof(Producto); }

private:
    int    id;
    char   codigo[20];
    char   nombre[100];
    char   descripcion[200];
    float  precio;
    int    stock;
    int    stockMinimo;
    int    totalVendido;
    int    idProveedor;
    int    transaccionesIDs[MAX_TRANSACCIONES_ENTIDAD];
    int    cantidadTransacciones;
    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

#endif
