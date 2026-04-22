#include "Validaciones.hpp"
#include <cstring>
#include <cctype>

bool Validaciones::validarEmail(const char* email) {
    const char* arroba = strchr(email, '@');
    if (!arroba) return false;
    return strchr(arroba, '.') != nullptr;
}

bool Validaciones::validarRIF(const char* rif) {
    return strlen(rif) >= 5;
}

bool Validaciones::validarTelefono(const char* tel) {
    return strlen(tel) >= 7;
}

bool Validaciones::validarRango(int valor, int min, int max) {
    return valor >= min && valor <= max;
}

bool Validaciones::esCancelar(const char* str) {
    char t[300]; strncpy(t, str, 299); t[299] = '\0';
    for (int i = 0; t[i]; i++) t[i] = tolower((unsigned char)t[i]);
    return strcmp(t, "cancelar") == 0 || strcmp(t, "0") == 0;
}

bool Validaciones::contieneSubstring(const char* texto, const char* busqueda) {
    char t[500], b[500];
    strncpy(t, texto, 499); t[499] = '\0';
    strncpy(b, busqueda, 499); b[499] = '\0';
    for (int i = 0; t[i]; i++) t[i] = tolower((unsigned char)t[i]);
    for (int i = 0; b[i]; i++) b[i] = tolower((unsigned char)b[i]);
    return strstr(t, b) != nullptr;
}
