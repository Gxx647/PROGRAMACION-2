#include "Mecanico.hpp"
#include <cstring>

Mecanico::Mecanico()
    : id(0), eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0)
{
    std::memset(nombre, 0, sizeof(nombre));
    std::memset(cedula, 0, sizeof(cedula));
    std::memset(especialidad, 0, sizeof(especialidad));
    std::memset(fechaIngreso, 0, sizeof(fechaIngreso));
}

Mecanico::Mecanico(const char *n, const char *c, const char *e, const char *f) : Mecanico()
{
    std::strncpy(nombre, n, sizeof(nombre) - 1);
    std::strncpy(cedula, c, sizeof(cedula) - 1);
    std::strncpy(especialidad, e, sizeof(especialidad) - 1);
    std::strncpy(fechaIngreso, f, sizeof(fechaIngreso) - 1);
}

bool Mecanico::especialidadValida(const char *v)
{
    if (!v)
        return false;
    const char *permitidas[5] = {"Motor", "Frenos", "Electricidad", "Suspension", "General"};
    for (int i = 0; i < 5; i++)
    {
        if (std::strcmp(v, permitidas[i]) == 0)
            return true;
    }
    return false;
}

bool Mecanico::setNombre(const char *v)
{
    if (!v || v[0] == '\0')
        return false;
    std::memset(nombre, 0, sizeof(nombre));
    std::strncpy(nombre, v, sizeof(nombre) - 1);
    return true;
}

bool Mecanico::setEspecialidad(const char *v)
{
    if (!especialidadValida(v))
        return false;
    std::memset(especialidad, 0, sizeof(especialidad));
    std::strncpy(especialidad, v, sizeof(especialidad) - 1);
    return true;
}

bool Mecanico::estaCompleto() const
{
    return nombre[0] != '\0' && cedula[0] != '\0' && fechaIngreso[0] != '\0' && especialidadValida(especialidad);
}