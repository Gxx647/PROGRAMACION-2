#ifndef REPUESTO_HPP
#define REPUESTO_HPP
#include <ctime>
#include <cstddef>
#include <type_traits>
#include <cstring>

class Repuesto {
private:
    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Repuesto();
    Repuesto(const char* cod, const char* nom, const char* mar, float pre, int st, int stMin);

    int getID() const { return id; }
    const char* getCodigo() const { return codigo; }
    const char* getNombre() const { return nombre; }
    const char* getMarca() const { return marca; }
    float getPrecio() const { return precio; }
    int getStock() const { return stock; }
    int getStockMinimo() const { return stockMinimo; }
    bool getEliminado() const { return eliminado; }
    time_t getFechaCreacion() const { return fechaCreacion; }
    time_t getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

    // Setters con validacion
    bool setCodigo(const char* v);
    bool setNombre(const char* v);
    bool setMarca(const char* v);
    bool setPrecio(float v);
    bool setStock(int v);
    bool setStockMinimo(int v);

    // Setters de infraestructura
    void setID(int v) { id = v; }
    void setEliminado(bool v) { eliminado = v; }
    void setFechaCreacion(time_t v) { fechaCreacion = v; }
    void setFechaUltimaModificacion(time_t v) { fechaUltimaModificacion = v; }

    bool estaCompleto() const;
    static std::size_t tamanio() { return sizeof(Repuesto); }
};

static_assert(sizeof(Repuesto) == 208, "sizeof(Repuesto) cambio respecto al Proyecto 2");
static_assert(std::is_trivially_copyable<Repuesto>::value, "Debe ser trivialmente copiable");
#endif