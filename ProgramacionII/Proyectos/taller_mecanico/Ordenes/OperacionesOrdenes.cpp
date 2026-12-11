#include "OperacionesOrdenes.hpp"
#include "../persistencia/persistencia.h"
#include "../persistencia/GestorArchivo.hpp"
#include "../logica.h"
#include <cstring>
#include <ctime>

using namespace std;

int crearOrdenServicioLogica(const char *fecha, const char *falla, int km, int idVehiculo, int idMecanico)
{
    Vehiculo veh;
    if (idVehiculo <= 0 || !GestorArchivos::leerPorID(RUTA_VEHICULOS, idVehiculo, veh)) return -2;
    if (veh.getEliminado()) return -3;

    Mecanico mec;
    if (idMecanico <= 0 || !GestorArchivos::leerPorID(RUTA_MECANICOS, idMecanico, mec)) return -4;
    if (mec.getEliminado()) return -5;

    ArchivoHeader header;
    if (!GestorArchivos::leerHeader(RUTA_ORDENES, header)) return -1;
    int abiertasMecanico = 0;
    OrdenServicio existente;
    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        if (GestorArchivos::leerPorID(RUTA_ORDENES, i, existente))
        {
            if (strcmp(existente.getEstado(), "ABIERTA") == 0)
            {
                if (existente.getIdVehiculo() == idVehiculo) return -6;
                if (existente.getIdMecanico() == idMecanico) abiertasMecanico++;
            }
        }
    }
    if (abiertasMecanico >= MAX_ORDENES_ABIERTAS_MECANICO) return -7;
    if (km < veh.getKilometraje()) return -8;

    OrdenServicio nueva(idVehiculo, idMecanico, fecha, falla, km);
    int idOrden = GestorArchivos::guardar(RUTA_ORDENES, nueva);
    if (idOrden < 0) return -1;

    veh.setKilometraje(km);
    if (!GestorArchivos::sobreescribir(RUTA_VEHICULOS, idVehiculo, veh)) return -1;
    return idOrden;
}

int agregarRepuestoAOrdenLogica(int idOrden, int idRepuesto, int cantidad)
{
    if (cantidad <= 0) return -6;
    OrdenServicio orden;
    if (idOrden <= 0 || !GestorArchivos::leerPorID(RUTA_ORDENES, idOrden, orden)) return -3;
    if (strcmp(orden.getEstado(), "ABIERTA") != 0) return -4;

    Repuesto rep;
    if (idRepuesto <= 0 || !GestorArchivos::leerPorID(RUTA_REPUESTOS, idRepuesto, rep)) return -5;
    if (rep.getEliminado()) return -5;
    if (rep.getStock() < cantidad) return -7;

    if (!orden.agregarLinea(rep.getID(), rep.getCodigo(), rep.getNombre(), cantidad, rep.getPrecio())) return -8;
    if (!GestorArchivos::sobreescribir(RUTA_ORDENES, idOrden, orden)) return -1;

    rep.setStock(rep.getStock() - cantidad);
    if (!GestorArchivos::sobreescribir(RUTA_REPUESTOS, idRepuesto, rep)) return -1;
    return 1;
}

int cerrarOrdenServicioLogica(int idOrden, float manoObra, double &costoRepuestosOut, double &totalPagarOut, OrdenServicio &ordenOut)
{
    if (idOrden <= 0 || !GestorArchivos::leerPorID(RUTA_ORDENES, idOrden, ordenOut)) return -2;
    if (strcmp(ordenOut.getEstado(), "ABIERTA") != 0) return -3;
    if (manoObra < 0) return -4;
    if (ordenOut.getTotalLineas() == 0 && manoObra <= 0) return -5;

    double costoRepuestos = ordenOut.calcularTotalRepuestos();
    ordenOut.setManoObra(manoObra);
    ordenOut.setEstado("CERRADA");

    time_t ahora = time(nullptr);
    char bufferFecha[11];
    strftime(bufferFecha, 11, "%Y-%m-%d", localtime(&ahora));
    ordenOut.setFechaCierre(bufferFecha);

    if (!GestorArchivos::sobreescribir(RUTA_ORDENES, idOrden, ordenOut)) return -1;
    costoRepuestosOut = costoRepuestos;
    totalPagarOut = manoObra + costoRepuestos;
    return 1;
}

int quitarRepuestoDeOrdenLogica(int idOrden, int idRepuesto)
{
    OrdenServicio orden;
    if (idOrden <= 0 || !GestorArchivos::leerPorID(RUTA_ORDENES, idOrden, orden)) return -2;
    if (strcmp(orden.getEstado(), "ABIERTA") != 0) return -3;

    int indiceLinea = -1;
    for (int i = 0; i < orden.getTotalLineas(); i++)
    {
        if (orden.getLinea(i).activo && orden.getLinea(i).idRepuesto == idRepuesto) { indiceLinea = i; break; }
    }
    if (indiceLinea == -1) return -4;

    int cantidadDevolver = orden.getLinea(indiceLinea).cantidad;
    orden.quitarLinea(idRepuesto);

    Repuesto rep;
    bool tieneRepuesto = (idRepuesto > 0 && GestorArchivos::leerPorID(RUTA_REPUESTOS, idRepuesto, rep));

    if (!GestorArchivos::sobreescribir(RUTA_ORDENES, idOrden, orden)) return -1;
    if (tieneRepuesto)
    {
        rep.setStock(rep.getStock() + cantidadDevolver);
        if (!GestorArchivos::sobreescribir(RUTA_REPUESTOS, idRepuesto, rep)) return -1;
    }
    return 1;
}

int anularOrdenLogica(int idOrden, OrdenServicio &ordenOut)
{
    if (idOrden <= 0 || !GestorArchivos::leerPorID(RUTA_ORDENES, idOrden, ordenOut)) return -2;
    if (strcmp(ordenOut.getEstado(), "ABIERTA") != 0 && strcmp(ordenOut.getEstado(), "CERRADA") != 0) return -3;

    ordenOut.setEstado("ANULADA");
    if (!GestorArchivos::sobreescribir(RUTA_ORDENES, idOrden, ordenOut)) return -1;

    for (int i = 0; i < ordenOut.getTotalLineas(); i++)
    {
        if (ordenOut.getLinea(i).activo)
        {
            Repuesto rep;
            int idRep = ordenOut.getLinea(i).idRepuesto;
            if (idRep > 0 && GestorArchivos::leerPorID(RUTA_REPUESTOS, idRep, rep))
            {
                rep.setStock(rep.getStock() + ordenOut.getLinea(i).cantidad);
                if (!GestorArchivos::sobreescribir(RUTA_REPUESTOS, idRep, rep)) return -1;
            }
        }
    }
    return 1;
}

int obtenerOrdenPorIDLogica(int idOrden, OrdenServicio &ordenOut)
{
    if (idOrden <= 0 || !GestorArchivos::leerPorID(RUTA_ORDENES, idOrden, ordenOut)) return -2;
    return 1;
}

int listarOrdenesPorEstadoLogica(const char *estado, OrdenServicio resultados[], int &cantidadOut, bool &hayMasOut)
{
    cantidadOut = 0;
    hayMasOut = false;
    if (strcmp(estado, "ABIERTA") != 0 && strcmp(estado, "CERRADA") != 0 && strcmp(estado, "ANULADA") != 0) return -2;

    ArchivoHeader header;
    if (!GestorArchivos::leerHeader(RUTA_ORDENES, header)) return -1;

    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        OrdenServicio actual;
        if (!GestorArchivos::leerPorID(RUTA_ORDENES, i, actual) || actual.getEliminado() || strcmp(actual.getEstado(), estado) != 0) continue;
        
        if (cantidadOut == MAX_RESULTADOS_BUSQUEDA)
        {
            hayMasOut = true;
            break;
        }
        resultados[cantidadOut] = actual;
        cantidadOut++;
    }
    return 1;
}