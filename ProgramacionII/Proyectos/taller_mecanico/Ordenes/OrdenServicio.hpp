#ifndef ORDENSERVICIO_HPP
#define ORDENSERVICIO_HPP

#include <ctime>
#include <cstddef>
#include <type_traits>
#include <cstring>

struct DetalleLineaOrden {
    int idRepuesto;
    char codigoRepuesto[20];
    char nombreRepuesto[100];
    int cantidad;
    float precioHistorico;
    bool activo;
};

class OrdenServicio {
private:
    int id;
    int idVehiculo;
    int idMecanico;
    char fechaApertura[11];
    char fechaCierre[11];
    char estado[12];
    char descripcionFalla[200];
    int kilometrajeIngreso;
    float manoObra;
    DetalleLineaOrden lineasDetalle[15];
    int totalLineas;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    OrdenServicio();
    OrdenServicio(int idVeh, int idMec, const char* fecha, const char* falla, int km);

    // Getters
    int getID() const { return id; }
    int getIdVehiculo() const { return idVehiculo; }
    int getIdMecanico() const { return idMecanico; }
    const char* getFechaApertura() const { return fechaApertura; }
    const char* getFechaCierre() const { return fechaCierre; }
    const char* getEstado() const { return estado; }
    const char* getDescripcionFalla() const { return descripcionFalla; }
    int getKilometrajeIngreso() const { return kilometrajeIngreso; }
    float getManoObra() const { return manoObra; }
    int getTotalLineas() const { return totalLineas; }
    bool getEliminado() const { return eliminado; }
    time_t getFechaCreacion() const { return fechaCreacion; }
    time_t getFechaUltimaModificacion() const { return fechaUltimaModificacion; }
    
    DetalleLineaOrden getLinea(int i) const { return lineasDetalle[i]; }

    bool setEstado(const char* v);
    bool setManoObra(float v);
    bool setKilometrajeIngreso(int v);

    void setID(int v) { id = v; }
    void setEliminado(bool v) { eliminado = v; }
    void setFechaCreacion(time_t v) { fechaCreacion = v; }
    void setFechaUltimaModificacion(time_t v) { fechaUltimaModificacion = v; }

    bool agregarLinea(int idRep, const char* cod, const char* nom, int cant, float precio);
    bool quitarLinea(int idRep);
    float calcularTotalRepuestos() const;
    void limpiarLineas();

    bool estaCompleto() const;
    static std::size_t tamanio() { return sizeof(OrdenServicio); }

        bool setFechaCierre(const char* v) {
        if (!v) return false;
        std::memset(fechaCierre, 0, sizeof(fechaCierre));
        std::strncpy(fechaCierre, v, sizeof(fechaCierre) - 1);
        return true;
    }
};

static_assert(sizeof(OrdenServicio) == 2320, "sizeof(OrdenServicio) cambio");
static_assert(std::is_trivially_copyable<OrdenServicio>::value, "Debe ser trivialmente copiable");

#endif