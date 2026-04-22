#ifndef OPERACIONES_PRODUCTOS_HPP
#define OPERACIONES_PRODUCTOS_HPP

void registrarProducto();
void buscarProducto();
void actualizarProducto();
void ajustarStockManual();
void listarProductos();
void eliminarProducto();
void productosStockCritico();

// Helpers usados por otros módulos
bool existeProducto(int id);
bool codigoProductoDuplicado(const char* codigo);
bool obtenerNombreProducto(int id, char* buffer, int maxLen);

#endif
