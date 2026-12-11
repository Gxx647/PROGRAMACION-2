#ifndef OPERACIONES_ORDENES_HPP
#define OPERACIONES_ORDENES_HPP
#include "../estructura.h"

int crearOrdenServicioLogica(const char *fecha, const char *falla, int km, int idVehiculo, int idMecanico);
int agregarRepuestoAOrdenLogica(int idOrden, int idRepuesto, int cantidad);
int cerrarOrdenServicioLogica(int idOrden, float manoObra, double &costoRepuestosOut, double &totalPagarOut, OrdenServicio &ordenOut);
int quitarRepuestoDeOrdenLogica(int idOrden, int idRepuesto);
int anularOrdenLogica(int idOrden, OrdenServicio &ordenOut);
int obtenerOrdenPorIDLogica(int idOrden, OrdenServicio &ordenOut);
int listarOrdenesPorEstadoLogica(const char *estado, OrdenServicio resultados[], int &cantidadOut, bool &hayMasOut);

#endif