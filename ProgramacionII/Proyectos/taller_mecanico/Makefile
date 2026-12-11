CXX       := g++
CXXFLAGS  := -std=c++17 -Wall -Wextra -I. -MMD -MP
TARGET    := taller.exe
SRCS := main.cpp interfaz/Interfaz.cpp mantenimiento.cpp reportes.cpp persistencia/persistencia.cpp persistencia/GestorArchivos.cpp utilidades/Validaciones.cpp utilidades/Formatos.cpp vehiculos/Vehiculo.cpp vehiculos/OperacionesVehiculos.cpp mecanicos/Mecanicos.cpp mecanicos/OperacionesMecanicos.cpp repuestos/Repuestos.cpp repuestos/OperacionesRepuestos.cpp ordenes/OrdenServicios.cpp ordenes/OperacionesOrdenes.cpp 
OBJS      := $(SRCS:.cpp=.o)
DEPS      := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	del /Q $(subst /,\,$(OBJS)) $(subst /,\,$(DEPS)) $(TARGET) 2>nul