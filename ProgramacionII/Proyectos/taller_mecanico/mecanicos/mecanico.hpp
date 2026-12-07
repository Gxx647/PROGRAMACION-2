#ifndef MECANICO_HPP
#define MECANICO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Mecanico
{
private:
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Mecanico();
    Mecanico(const char *nombre, const char *cedula, const char *especialidad, const char *fechaIngreso);

    // Getters
    int getID() const { return id; }
    const char *getNombre() const { return nombre; }
    const char *getCedula() const { return cedula; }
    const char *getEspecialidad() const { return especialidad; }
    const char *getFechaIngreso() const { return fechaIngreso; }
    bool getEliminado() const { return eliminado; }
    time_t getFechaCreacion() const { return fechaCreacion; }
    time_t getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

    bool setNombre(const char *v);
    bool setEspecialidad(const char *v);

    void setID(int v) { id = v; }
    void setEliminado(bool v) { eliminado = v; }
    void setFechaCreacion(time_t v) { fechaCreacion = v; }
    void setFechaUltimaModificacion(time_t v) { fechaUltimaModificacion = v; }

    static bool especialidadValida(const char *v);

    bool estaCompleto() const;

    static std::size_t tamanio() { return sizeof(Mecanico); }
};

static_assert(sizeof(Mecanico) == 176, "sizeof(Mecanico) cambio respecto al Proyecto 2");
static_assert(std::is_trivially_copyable<Mecanico>::value, "Mecanico debe poder escribirse byte a byte");

#endif