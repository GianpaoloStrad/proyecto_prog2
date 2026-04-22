#ifndef TRANSACCION_HPP
#define TRANSACCION_HPP

#include <ctime>
#include <cstring>
#include "../persistencia/Constantes.hpp"

struct LineaTransaccion {
    int   idProducto;
    int   cantidad;
    float precioUnitario;
    float subtotal;
};

class Transaccion {
public:
    Transaccion();
    Transaccion(const char* tipo, int idRelacionado);
    Transaccion(const Transaccion& otro);
    ~Transaccion();

    // ---- Getters ----
    int                    getId()                    const { return id; }
    const char*            getTipo()                  const { return tipo; }
    int                    getIdRelacionado()         const { return idRelacionado; }
    int                    getCantidadLineas()        const { return cantidadLineas; }
    const LineaTransaccion* getLineas()               const { return lineas; }
    float                  getTotal()                 const { return total; }
    const char*            getDescripcion()           const { return descripcion; }
    bool                   isCancelada()              const { return cancelada; }
    bool                   isEliminado()              const { return eliminado; }
    time_t                 getFechaCreacion()         const { return fechaCreacion; }
    time_t                 getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

    // ---- Setters ----
    void setId(int v)                         { id = v; }
    void setTipo(const char* v)               { strncpy(tipo, v, 9); tipo[9] = '\0'; }
    void setIdRelacionado(int v)              { idRelacionado = v; }
    void setTotal(float v)                    { total = v; }
    void setDescripcion(const char* v)        { strncpy(descripcion, v, 199); descripcion[199] = '\0'; }
    void setCancelada(bool v)                 { cancelada = v; }
    void setEliminado(bool v)                 { eliminado = v; }
    void setFechaCreacion(time_t v)           { fechaCreacion = v; }
    void setFechaUltimaModificacion(time_t v) { fechaUltimaModificacion = v; }

    // ---- Líneas ----
    bool agregarLinea(int idProducto, int cantidad, float precioUnitario);
    void recalcularTotal();

    // ---- Presentación ----
    void mostrarInformacionBasica(const char* nombreRelacionado = "N/A") const;
    void mostrarInformacionCompleta(const char* nombreRelacionado = "N/A") const;

    static int obtenerTamano() { return sizeof(Transaccion); }

private:
    int              id;
    char             tipo[10];
    int              idRelacionado;
    LineaTransaccion lineas[MAX_LINEAS_TRANSACCION];
    int              cantidadLineas;
    float            total;
    char             descripcion[200];
    bool             cancelada;
    bool             eliminado;
    time_t           fechaCreacion;
    time_t           fechaUltimaModificacion;
};

#endif
