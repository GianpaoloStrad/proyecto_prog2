#ifndef OPERACIONES_CLIENTES_HPP
#define OPERACIONES_CLIENTES_HPP

void registrarCliente();
void buscarCliente();
void actualizarCliente();
void listarClientes();
void eliminarCliente();
void historialCliente();

// Helpers usados por otros módulos
bool existeCliente(int id);
bool cedulaClienteDuplicada(const char* cedula);
bool obtenerNombreCliente(int id, char* buffer, int maxLen);

#endif
