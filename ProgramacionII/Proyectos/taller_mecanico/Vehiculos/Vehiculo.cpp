#include "vehiculos.hpp"

Vehiculo::Vehiculo() : id(0), anio(0), kilometraje(0), eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {
    std::memset(placa, 0, sizeof(placa));
    std::memset(marca, 0, sizeof(marca));
    std::memset(modelo, 0, sizeof(modelo));
    std::memset(nombrePropietario, 0, sizeof(nombrePropietario));
    std::memset(cedulaPropietario, 0, sizeof(cedulaPropietario));
    std::memset(telefonoPropietario, 0, sizeof(telefonoPropietario));
}

Vehiculo::Vehiculo(const char* p, const char* m, const char* mo, int a, int k, const char* n, const char* c, const char* t) : Vehiculo() {
    std::strncpy(placa, p, sizeof(placa) - 1);
    std::strncpy(marca, m, sizeof(marca) - 1);
    std::strncpy(modelo, mo, sizeof(modelo) - 1);
    std::strncpy(nombrePropietario, n, sizeof(nombrePropietario) - 1);
    std::strncpy(cedulaPropietario, c, sizeof(cedulaPropietario) - 1);
    std::strncpy(telefonoPropietario, t, sizeof(telefonoPropietario) - 1);
    anio = a;
    kilometraje = k;
}

bool Vehiculo::setMarca(const char* v) {
    if (!v || v[0] == '\0') return false;
    std::memset(marca, 0, sizeof(marca));
    std::strncpy(marca, v, sizeof(marca) - 1);
    return true;
}

bool Vehiculo::setModelo(const char* v) {
    if (!v || v[0] == '\0'){
        return false;
    }
    
    std::memset(modelo, 0, sizeof(modelo));
    std::strncpy(modelo, v, sizeof(modelo) - 1);
    return true;
}

bool Vehiculo::setAnio(int v) {
    if (v < 1950 || v > 2027) return false;
    anio = v;
    return true;
}

bool Vehiculo::setKilometraje(int v) {
    if (v < 0) return false;
    kilometraje = v;
    return true;
}

bool Vehiculo::setNombrePropietario(const char* v) {
    if (!v || v[0] == '\0') return false;
    std::memset(nombrePropietario, 0, sizeof(nombrePropietario));
    std::strncpy(nombrePropietario, v, sizeof(nombrePropietario) - 1);
    return true;
}

bool Vehiculo::setCedulaPropietario(const char* v) {
    if (!v || v[0] == '\0') return false;
    std::memset(cedulaPropietario, 0, sizeof(cedulaPropietario));
    std::strncpy(cedulaPropietario, v, sizeof(cedulaPropietario) - 1);
    return true;
}

bool Vehiculo::setTelefonoPropietario(const char* v) {
    if (!v || v[0] == '\0') return false;
    std::memset(telefonoPropietario, 0, sizeof(telefonoPropietario));
    std::strncpy(telefonoPropietario, v, sizeof(telefonoPropietario) - 1);
    return true;
}

bool Vehiculo::estaCompleto() const {
    return placa[0] != '\0' && marca[0] != '\0' && modelo[0] != '\0' && nombrePropietario[0] != '\0';
}