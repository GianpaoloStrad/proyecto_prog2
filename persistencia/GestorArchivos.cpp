#include "GestorArchivos.hpp"
#include "Constantes.hpp"
#include <iostream>
#include <ctime>
#include <cstdio>
#include <cstring>

#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(p) _mkdir(p)
#else
    #include <sys/stat.h>
    #define MKDIR(p) mkdir(p, 0755)
#endif

using namespace std;

// --------------------------------------------------------
// Crea el archivo si no existe y escribe un header vacío.
// --------------------------------------------------------
bool GestorArchivos::inicializarArchivo(const char* ruta) {
    {
        ifstream test(ruta, ios::binary);
        if (test.good()) return false; // ya existe
    }
    ofstream f(ruta, ios::binary | ios::trunc);
    if (!f) return false;
    ArchivoHeader h = {0, 1, 0, 1};
    f.write(reinterpret_cast<char*>(&h), sizeof(ArchivoHeader));
    f.close();
    return true;
}

bool GestorArchivos::inicializarSistemaArchivos() {
    MKDIR("datos");
    inicializarArchivo(RUTA_TIENDA);
    inicializarArchivo(RUTA_PRODUCTOS);
    inicializarArchivo(RUTA_PROVEEDORES);
    inicializarArchivo(RUTA_CLIENTES);
    inicializarArchivo(RUTA_TRANSACCIONES);
    return true;
}

// --------------------------------------------------------
// Lee el header (primeros 16 bytes) del archivo.
// --------------------------------------------------------
ArchivoHeader GestorArchivos::leerHeader(const char* ruta) {
    ArchivoHeader h = {0, 1, 0, 1};
    ifstream f(ruta, ios::binary);
    if (!f) return h;
    f.seekg(0);
    f.read(reinterpret_cast<char*>(&h), sizeof(ArchivoHeader));
    f.close();
    return h;
}

// --------------------------------------------------------
// Sobrescribe el header en los primeros 16 bytes.
// --------------------------------------------------------
bool GestorArchivos::actualizarHeader(const char* ruta, const ArchivoHeader& h) {
    fstream f(ruta, ios::binary | ios::in | ios::out);
    if (!f) return false;
    f.seekp(0);
    f.write(reinterpret_cast<const char*>(&h), sizeof(ArchivoHeader));
    f.close();
    return true;
}

// --------------------------------------------------------
// offset = sizeof(ArchivoHeader) + indice * tamRegistro
// --------------------------------------------------------
long long GestorArchivos::calcularOffset(int indice, int tamRegistro) {
    return (long long)sizeof(ArchivoHeader) + (long long)indice * tamRegistro;
}

// --------------------------------------------------------
// Copia byte a byte un archivo binario.
// --------------------------------------------------------
bool GestorArchivos::copiarArchivo(const char* origen, const char* destino) {
    ifstream src(origen, ios::binary);
    if (!src) return false;
    ofstream dst(destino, ios::binary | ios::trunc);
    if (!dst) return false;
    dst << src.rdbuf();
    return true;
}

void GestorArchivos::crearBackup() {
    char ts[30];
    time_t t = time(nullptr);
    struct tm* tm_info = localtime(&t);
    strftime(ts, 30, "datos/backup_%Y%m%d_%H%M%S", tm_info);
    MKDIR(ts);

    const char* archivos[] = {RUTA_TIENDA, RUTA_PRODUCTOS, RUTA_PROVEEDORES,
                               RUTA_CLIENTES, RUTA_TRANSACCIONES};
    const int N = 5;
    int ok = 0;

    cout << YELLOW << "Creando backup en: " << ts << "\n" << RESET;
    for (int i = 0; i < N; i++) {
        // Extraer solo el nombre del archivo de la ruta
        const char* slash = strrchr(archivos[i], '/');
        const char* nombre = slash ? slash + 1 : archivos[i];
        char destino[300];
        snprintf(destino, 300, "%s/%s", ts, nombre);
        if (copiarArchivo(archivos[i], destino)) {
            cout << GREEN << "  ✓ " << archivos[i] << "\n" << RESET;
            ok++;
        } else {
            cout << YELLOW << "  ! " << archivos[i] << " (no encontrado)\n" << RESET;
        }
    }
    cout << GREEN << "Backup: " << ok << "/" << N << " archivos.\n" << RESET;
}
