#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

class Validaciones {
public:
    static bool validarEmail(const char* email);
    static bool validarRIF(const char* rif);
    static bool validarTelefono(const char* telefono);
    static bool validarRango(int valor, int min, int max);
    static bool esCancelar(const char* str);
    static bool contieneSubstring(const char* texto, const char* busqueda);
};

#endif
