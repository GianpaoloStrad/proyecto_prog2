#ifndef CLIENTE_HPP
#define CLIENTE_HPP

#include <ctime>
#include <cstring>
#include "../persistencia/Constantes.hpp"

class Cliente {
public:
    Cliente();
    Cliente(const char* nombre, const char* cedula);
    Cliente(const Cliente& otro);
    ~Cliente();

    // ---- Getters ----
    int         getId()                    const { return id; }
    const char* getNombre()                const { return nombre; }
    const char* getCedula()                const { return cedula; }
    const char* getTelefono()              const { return telefono; }
    const char* getEmail()                 const { return email; }
    const char* getDireccion()             const { return direccion; }
    float       getTotalGastado()          const { return totalGastado; }
    int         getCantidadCompras()       const { return cantidadCompras; }
    const int*  getComprasIDs()            const { return comprasIDs; }
    bool        isEliminado()              const { return eliminado; }
    time_t      getFechaCreacion()         const { return fechaCreacion; }
    time_t      getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

    // ---- Setters ----
    void setId(int v)                         { id = v; }
    void setNombre(const char* v)             { strncpy(nombre, v, 99); nombre[99] = '\0'; }
    bool setCedula(const char* v);
    void setTelefono(const char* v)           { strncpy(telefono, v, 19); telefono[19] = '\0'; }
    bool setEmail(const char* v);
    void setDireccion(const char* v)          { strncpy(direccion, v, 199); direccion[199] = '\0'; }
    void setTotalGastado(float v)             { totalGastado = (v >= 0) ? v : 0; }
    void setEliminado(bool v)                 { eliminado = v; }
    void setFechaCreacion(time_t v)           { fechaCreacion = v; }
    void setFechaUltimaModificacion(time_t v) { fechaUltimaModificacion = v; }

    // ---- Relaciones ----
    bool agregarCompraID(int idTransaccion);
    void sumarGasto(float monto);
    void revertirGasto(float monto);

    // ---- Presentación ----
    void mostrarInformacionBasica()   const;
    void mostrarInformacionCompleta() const;

    static int obtenerTamano() { return sizeof(Cliente); }

private:
    int    id;
    char   nombre[100];
    char   cedula[20];
    char   telefono[20];
    char   email[100];
    char   direccion[200];
    float  totalGastado;
    int    comprasIDs[MAX_TRANSACCIONES_ENTIDAD];
    int    cantidadCompras;
    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

#endif
