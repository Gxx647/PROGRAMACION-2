#include "OrdenServicio.hpp"

OrdenServicio::OrdenServicio() : id(0), idVehiculo(0), idMecanico(0), kilometrajeIngreso(0), manoObra(0), totalLineas(0), eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {
    std::memset(fechaApertura, 0, sizeof(fechaApertura));
    std::memset(fechaCierre, 0, sizeof(fechaCierre));
    std::memset(estado, 0, sizeof(estado));
    std::memset(descripcionFalla, 0, sizeof(descripcionFalla));
    std::memset(lineasDetalle, 0, sizeof(lineasDetalle));
}

OrdenServicio::OrdenServicio(int idVeh, int idMec, const char* fecha, const char* falla, int km) : OrdenServicio() {
    idVehiculo = idVeh;
    idMecanico = idMec;
    std::strncpy(fechaApertura, fecha, sizeof(fechaApertura) - 1);
    std::strncpy(descripcionFalla, falla, sizeof(descripcionFalla) - 1);
    kilometrajeIngreso = km;
    setEstado("ABIERTA");
}

bool OrdenServicio::setEstado(const char* v) {
    if (!v) return false;
    if (std::strcmp(v, "ABIERTA") != 0 && std::strcmp(v, "CERRADA") != 0 && std::strcmp(v, "ANULADA") != 0) return false;
    std::memset(estado, 0, sizeof(estado));
    std::strncpy(estado, v, sizeof(estado) - 1);
    return true;
}

bool OrdenServicio::setManoObra(float v) {
    if (v < 0) return false;
    manoObra = v;
    return true;
}

bool OrdenServicio::setKilometrajeIngreso(int v) {
    if (v < 0) return false;
    kilometrajeIngreso = v;
    return true;
}

// 👇 Lógica de las líneas (Sección 3.3) 👇
bool OrdenServicio::agregarLinea(int idRep, const char* cod, const char* nom, int cant, float precio) {
    if (cant <= 0) return false;
    
    // Si ya existe, acumular
    for (int i = 0; i < totalLineas; i++) {
        if (lineasDetalle[i].idRepuesto == idRep && lineasDetalle[i].activo) {
            lineasDetalle[i].cantidad += cant;
            return true;
        }
    }
    
    // Si no existe, crear nueva
    if (totalLineas >= 15) return false;
    
    lineasDetalle[totalLineas].idRepuesto = idRep;
    std::strncpy(lineasDetalle[totalLineas].codigoRepuesto, cod, 19);
    std::strncpy(lineasDetalle[totalLineas].nombreRepuesto, nom, 99);
    lineasDetalle[totalLineas].cantidad = cant;
    lineasDetalle[totalLineas].precioHistorico = precio;
    lineasDetalle[totalLineas].activo = true;
    totalLineas++;
    return true;
}

bool OrdenServicio::quitarLinea(int idRep) {
    int pos = -1;
    for (int i = 0; i < totalLineas; i++) {
        if (lineasDetalle[i].idRepuesto == idRep && lineasDetalle[i].activo) {
            pos = i; break;
        }
    }
    if (pos == -1) return false;

    for (int i = pos; i < totalLineas - 1; i++) {
        lineasDetalle[i] = lineasDetalle[i + 1];
    }
    totalLineas--;
    std::memset(&lineasDetalle[totalLineas], 0, sizeof(DetalleLineaOrden));
    return true;
}

float OrdenServicio::calcularTotalRepuestos() const {
    float total = 0;
    for (int i = 0; i < totalLineas; i++) {
        if (lineasDetalle[i].activo) {
            total += lineasDetalle[i].cantidad * lineasDetalle[i].precioHistorico;
        }
    }
    return total;
}

void OrdenServicio::limpiarLineas() {
    totalLineas = 0;
    std::memset(lineasDetalle, 0, sizeof(lineasDetalle));
}

bool OrdenServicio::estaCompleto() const {
    return idVehiculo > 0 && idMecanico > 0 && fechaApertura[0] != '\0' && estado[0] != '\0';
}