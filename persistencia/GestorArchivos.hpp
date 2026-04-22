#ifndef GESTOR_ARCHIVOS_HPP
#define GESTOR_ARCHIVOS_HPP

#include <fstream>
#include <cstring>

// ============================================================
// Header de 16 bytes al inicio de cada archivo binario.
// Formato del archivo:
//   [ArchivoHeader: 16 bytes]
//   [Registro 0]
//   [Registro 1]
//   ...
// Offset del registro i = sizeof(ArchivoHeader) + i * sizeof(T)
// ============================================================
struct ArchivoHeader {
    int cantidadRegistros;  // Total histórico de registros escritos
    int proximoID;          // Siguiente ID a asignar (autoincremental)
    int registrosActivos;   // Registros con eliminado == false
    int version;            // Versión del formato del archivo
};

class GestorArchivos {
public:
    // --------------------------------------------------------
    // Inicialización del sistema
    // --------------------------------------------------------
    static bool inicializarSistemaArchivos();
    static bool inicializarArchivo(const char* ruta);

    // --------------------------------------------------------
    // Operaciones de header
    // --------------------------------------------------------
    static ArchivoHeader leerHeader(const char* ruta);
    static bool actualizarHeader(const char* ruta, const ArchivoHeader& h);

    // --------------------------------------------------------
    // Cálculo de offset:
    //   sizeof(ArchivoHeader) + indice * sizeof(T)
    // --------------------------------------------------------
    static long long calcularOffset(int indice, int tamRegistro);

    // --------------------------------------------------------
    // Templates de operaciones CRUD (implementación en .hpp
    // porque el compilador necesita ver la definición completa
    // al instanciar la plantilla).
    // --------------------------------------------------------

    // Agrega un registro al final del archivo y actualiza el header.
    // Asigna el ID desde header.proximoID antes de escribir.
    template <typename T>
    static bool guardarRegistro(const char* ruta, T& registro) {
        ArchivoHeader h = leerHeader(ruta);
        registro.setId(h.proximoID);
        registro.setEliminado(false);
        registro.setFechaCreacion(time(nullptr));
        registro.setFechaUltimaModificacion(registro.getFechaCreacion());

        std::ofstream f(ruta, std::ios::binary | std::ios::app);
        if (!f) return false;
        f.write(reinterpret_cast<char*>(&registro), sizeof(T));
        f.close();

        h.cantidadRegistros++;
        h.proximoID++;
        h.registrosActivos++;
        return actualizarHeader(ruta, h);
    }

    // Lee el registro en el índice físico indicado.
    template <typename T>
    static bool leerRegistroPorIndice(const char* ruta, int indice, T& registro) {
        std::ifstream f(ruta, std::ios::binary);
        if (!f) return false;
        f.seekg(calcularOffset(indice, sizeof(T)));
        f.read(reinterpret_cast<char*>(&registro), sizeof(T));
        bool ok = f.good();
        f.close();
        return ok;
    }

    // Sobrescribe el registro en el índice físico indicado.
    template <typename T>
    static bool actualizarRegistro(const char* ruta, int indice, T& registro) {
        registro.setFechaUltimaModificacion(time(nullptr));
        std::fstream f(ruta, std::ios::binary | std::ios::in | std::ios::out);
        if (!f) return false;
        f.seekp(calcularOffset(indice, sizeof(T)));
        f.write(reinterpret_cast<char*>(&registro), sizeof(T));
        bool ok = f.good();
        f.close();
        return ok;
    }

    // Busca secuencialmente el registro cuyo getId() coincida con id.
    // Retorna el índice físico o -1 si no se encuentra.
    template <typename T>
    static int buscarIndicePorId(const char* ruta, int id) {
        ArchivoHeader h = leerHeader(ruta);
        std::ifstream f(ruta, std::ios::binary);
        if (!f) return -1;
        T reg;
        for (int i = 0; i < h.cantidadRegistros; i++) {
            f.seekg(calcularOffset(i, sizeof(T)));
            f.read(reinterpret_cast<char*>(&reg), sizeof(T));
            if (reg.getId() == id && !reg.isEliminado()) {
                f.close();
                return i;
            }
        }
        f.close();
        return -1;
    }

    // Marca un registro como eliminado (borrado lógico).
    template <typename T>
    static bool eliminarRegistro(const char* ruta, int indice) {
        T reg;
        if (!leerRegistroPorIndice(ruta, indice, reg)) return false;
        reg.setEliminado(true);
        if (!actualizarRegistro(ruta, indice, reg)) return false;

        ArchivoHeader h = leerHeader(ruta);
        if (h.registrosActivos > 0) h.registrosActivos--;
        return actualizarHeader(ruta, h);
    }

    // Backup: copia byte a byte todos los archivos de datos.
    static void crearBackup();

private:
    static bool copiarArchivo(const char* origen, const char* destino);
};

#endif
