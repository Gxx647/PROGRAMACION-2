#include "Repuesto.hpp"

Repuesto::Repuesto() : id(0), precio(0), stock(0), stockMinimo(0), eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {
    std::memset(codigo, 0, sizeof(codigo));
    std::memset(nombre, 0, sizeof(nombre));
    std::memset(marca, 0, sizeof(marca));
}

Repuesto::Repuesto(const char* cod, const char* nom, const char* mar, float pre, int st, int stMin) : Repuesto() {
    setCodigo(cod); setNombre(nom); setMarca(mar); setPrecio(pre); setStock(st); setStockMinimo(stMin);
}

bool Repuesto::setCodigo(const char* v) {
    if (!v || v[0] == '\0') return false;
    std::memset(codigo, 0, sizeof(codigo)); std::strncpy(codigo, v, sizeof(codigo)-1); return true;
}
bool Repuesto::setNombre(const char* v) {
    if (!v || v[0] == '\0') return false;
    std::memset(nombre, 0, sizeof(nombre)); std::strncpy(nombre, v, sizeof(nombre)-1); return true;
}
bool Repuesto::setMarca(const char* v) {
    if (!v || v[0] == '\0') return false;
    std::memset(marca, 0, sizeof(marca)); std::strncpy(marca, v, sizeof(marca)-1); return true;
}
bool Repuesto::setPrecio(float v) { if (v <= 0) return false; precio = v; return true; }
bool Repuesto::setStock(int v) { if (v < 0) return false; stock = v; return true; }
bool Repuesto::setStockMinimo(int v) { if (v < 0) return false; stockMinimo = v; return true; }

bool Repuesto::estaCompleto() const {
    return codigo[0] != '\0' && nombre[0] != '\0' && precio > 0 && stock >= 0 && stockMinimo >= 0;
}