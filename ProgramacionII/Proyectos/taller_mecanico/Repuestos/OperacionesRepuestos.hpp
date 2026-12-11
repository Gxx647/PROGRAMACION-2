#ifndef OPERACIONES_REPUESTOS_HPP
#define OPERACIONES_REPUESTOS_HPP
#include "../estructura.h"

int registrarRepuestoLogica(const char *codigo, const char *nombre, const char *marca, float precio, int stock, int stockMinimo);
int entradaMercanciaLogica(int idRepuesto, int cantidad);
int cambiarPrecioRepuestoLogica(int idRepuesto, float nuevoPrecio);
int eliminarRepuestoLogica(int idRepuesto);
int obtenerRepuestoPorIDLogica(int idRepuesto, Repuesto &repOut);
int buscarRepuestosLogica(const char *texto, Repuesto resultados[], int &cantidadOut, bool &hayMasOut);
int cantidadRepuestosActivosLogica();

#endif