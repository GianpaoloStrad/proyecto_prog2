#ifndef FORMATOS_HPP
#define FORMATOS_HPP

#include <ctime>

class Formatos {
public:
    static void formatearFecha(time_t t, char* buffer, int maxLen);
    static void formatearFechaHora(char* buffer, int maxLen);
    static void convertirAMayusculas(char* cadena);
    static void convertirAMinusculas(char* cadena);
    static void limpiarBuffer();
    static void pausar();
    static void imprimirSeparador(int ancho = 70, char c = '=');
    static void imprimirCentrado(const char* texto, int ancho = 70);
};

#endif
