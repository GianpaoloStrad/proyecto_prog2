#ifndef OPERACIONES_PROVEEDORES_HPP
#define OPERACIONES_PROVEEDORES_HPP

void registrarProveedor();
void buscarProveedor();
void actualizarProveedor();
void listarProveedores();
void eliminarProveedor();

// Helpers usados por otros módulos
bool existeProveedor(int id);
bool rifProveedorDuplicado(const char* rif);
bool obtenerNombreProveedor(int id, char* buffer, int maxLen);

#endif
