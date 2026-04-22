#ifndef TIENDA_HPP
#define TIENDA_HPP

#include <ctime>
#include <cstring>

class Tienda {
public:
    Tienda();
    Tienda(const char* nombre, const char* rif);
    Tienda(const Tienda& otro);
    ~Tienda();

    // ---- Getters ----
    int         getId()                    const { return id; }
    const char* getNombre()                const { return nombre; }
    const char* getRif()                   const { return rif; }
    const char* getDireccion()             const { return direccion; }
    const char* getTelefono()              const { return telefono; }
    const char* getEmail()                 const { return email; }
    bool        isEliminado()              const { return eliminado; }
    time_t      getFechaCreacion()         const { return fechaCreacion; }
    time_t      getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

    // ---- Setters ----
    void setId(int v)                            { id = v; }
    void setNombre(const char* v)                { strncpy(nombre, v, 99); nombre[99] = '\0'; }
    void setRif(const char* v)                   { strncpy(rif, v, 19); rif[19] = '\0'; }
    void setDireccion(const char* v)             { strncpy(direccion, v, 199); direccion[199] = '\0'; }
    void setTelefono(const char* v)              { strncpy(telefono, v, 19); telefono[19] = '\0'; }
    void setEmail(const char* v)                 { strncpy(email, v, 99); email[99] = '\0'; }
    void setEliminado(bool v)                    { eliminado = v; }
    void setFechaCreacion(time_t v)              { fechaCreacion = v; }
    void setFechaUltimaModificacion(time_t v)    { fechaUltimaModificacion = v; }

    static int obtenerTamano() { return sizeof(Tienda); }

    void mostrarInformacionCompleta() const;

private:
    int   id;
    char  nombre[100];
    char  rif[20];
    char  direccion[200];
    char  telefono[20];
    char  email[100];
    bool  eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

#endif
