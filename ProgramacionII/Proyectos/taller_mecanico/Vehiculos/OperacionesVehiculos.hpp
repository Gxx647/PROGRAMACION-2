#ifndef OPERACIONES_VEHICULOS_HPP
#define OPERACIONES_VEHICULOS_HPP
#include "../estructura.h"

int registrarVehiculoLogica(const char *placa, const char *marca, const char *modelo, int anio, int kilometraje, const char *nombrePropietario, const char *cedulaPropietario, const char *telefonoPropietario);
int actualizarVehiculoLogica(int idVehiculo, const char *marca, const char *modelo, int anio, const char *nombrePropietario, const char *cedulaPropietario, const char *telefonoPropietario);
int eliminarVehiculoLogica(int idVehiculo);
int obtenerVehiculoPorIDLogica(int idVehiculo, Vehiculo &vehOut, long long &posicionOut);
int obtenerVehiculoPorPlacaLogica(const char *placa, Vehiculo &vehOut);
int buscarVehiculosPorPropietarioLogica(const char *texto, Vehiculo resultados[], int &cantidadOut, bool &hayMasOut);
int cantidadVehiculosActivosLogica();

#endif