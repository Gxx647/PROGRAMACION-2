CXX       := g++
CXXFLAGS  := -std=c++17 -Wall -Wextra -I. -MMD -MP
TARGET    := taller.exe
SRCS      := main.cpp logica.cpp persistencia.cpp presentacion.cpp mantenimiento.cpp reportes.cpp Vehiculos/Vehiculo.cpp mecanicos/Mecanicos.cpp Repuestos/Repuestos.cpp Ordenes/OrdenServicios.cpp
OBJS      := $(SRCS:.cpp=.o)
DEPS      := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

clean:
	$(OBJS) $(DEPS) $(TARGET)