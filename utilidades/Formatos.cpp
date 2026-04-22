#include "Formatos.hpp"
#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

void Formatos::formatearFecha(time_t t, char* buffer, int maxLen) {
    if (t == 0) { strncpy(buffer, "N/A", maxLen); return; }
    struct tm* tm_info = localtime(&t);
    strftime(buffer, maxLen, "%Y-%m-%d", tm_info);
}

void Formatos::formatearFechaHora(char* buffer, int maxLen) {
    time_t t = time(nullptr);
    struct tm* tm_info = localtime(&t);
    strftime(buffer, maxLen, "%Y-%m-%d %H:%M:%S", tm_info);
}

void Formatos::convertirAMayusculas(char* cadena) {
    for (int i = 0; cadena[i]; i++)
        cadena[i] = toupper((unsigned char)cadena[i]);
}

void Formatos::convertirAMinusculas(char* cadena) {
    for (int i = 0; cadena[i]; i++)
        cadena[i] = tolower((unsigned char)cadena[i]);
}

void Formatos::limpiarBuffer() {
    cin.ignore(10000, '\n');
}

void Formatos::pausar() {
    cout << "\nPresione Enter para continuar...";
    cin.ignore(10000, '\n');
}

void Formatos::imprimirSeparador(int ancho, char c) {
    for (int i = 0; i < ancho; i++) cout << c;
    cout << endl;
}

void Formatos::imprimirCentrado(const char* texto, int ancho) {
    int len = (int)strlen(texto);
    int pad = (ancho - len) / 2;
    for (int i = 0; i < pad; i++) cout << ' ';
    cout << texto << endl;
}
