CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wno-format-truncation -Wno-unused-result

TARGET = inventario_v3

SRCS = main.cpp \
       tienda/Tienda.cpp \
       proveedores/Proveedor.cpp \
       proveedores/operacionesProveedores.cpp \
       productos/Producto.cpp \
       productos/operacionesProductos.cpp \
       clientes/Cliente.cpp \
       clientes/operacionesClientes.cpp \
       transacciones/Transaccion.cpp \
       transacciones/operacionesTransacciones.cpp \
       interfaz/Interfaz.cpp \
       persistencia/GestorArchivos.cpp \
       utilidades/Validaciones.cpp \
       utilidades/Formatos.cpp

OBJS = $(SRCS:.cpp=.o)

all: datos $(TARGET)

datos:
	mkdir -p datos

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
	rm -f datos/*.bin

cleanobj:
	rm -f $(OBJS)

.PHONY: all clean cleanobj datos
