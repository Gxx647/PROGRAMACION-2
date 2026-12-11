#include "OperacionesVehiculos.hpp"
#include "../persistencia/persistencia.h"
#include "../persistencia/GestorArchivo.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formato.hpp"
#include "../logica.h" 
#include <cstring>

using namespace std;

int registrarVehiculoLogica(const char *placa, const char *marca, const char *modelo, int anio, int kilometraje, const char *nombrePropietario, const char *cedulaPropietario, const char *telefonoPropietario)
{
    if (!Validaciones::esPlacaValida(placa)) return -9;
    if (anio < 1950 || anio > 2027) return -3;
    if (kilometraje < 0) return -4;

    ArchivoHeader header;
    if (!GestorArchivos::leerHeader(RUTA_VEHICULOS, header)) return -1;

    Vehiculo existente;
    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        if (GestorArchivos::leerPorID(RUTA_VEHICULOS, i, existente))
        {
            if (!existente.getEliminado() && strcmp(existente.getPlaca(), placa) == 0)
            {
                return -2;
            }
        }
    }

    Vehiculo nuevo;
    nuevo.setMarca(marca);
    nuevo.setModelo(modelo);
    nuevo.setAnio(anio);
    nuevo.setKilometraje(kilometraje);
    nuevo.setNombrePropietario(nombrePropietario);
    nuevo.setCedulaPropietario(cedulaPropietario);
    nuevo.setTelefonoPropietario(telefonoPropietario);

    return GestorArchivos::guardar(RUTA_VEHICULOS, nuevo);
}

int actualizarVehiculoLogica(int idVehiculo, const char *marca, const char *modelo, int anio, const char *nombrePropietario, const char *cedulaPropietario, const char *telefonoPropietario)
{
    if (anio < 1950 || anio > 2027) return -4;

    Vehiculo veh;
    if (idVehiculo <= 0 || !GestorArchivos::leerPorID(RUTA_VEHICULOS, idVehiculo, veh)) return -2;
    if (veh.getEliminado()) return -3;

    veh.setMarca(marca);
    veh.setModelo(modelo);
    veh.setAnio(anio);
    veh.setNombrePropietario(nombrePropietario);
    veh.setCedulaPropietario(cedulaPropietario);
    veh.setTelefonoPropietario(telefonoPropietario);

    if (!GestorArchivos::sobreescribir(RUTA_VEHICULOS, idVehiculo, veh)) return -1;
    return 1;
}

int eliminarVehiculoLogica(int idVehiculo)
{
    Vehiculo veh;
    if (idVehiculo <= 0 || !GestorArchivos::leerPorID(RUTA_VEHICULOS, idVehiculo, veh)) return -2;
    if (veh.getEliminado()) return -3;

    ArchivoHeader headerOrdenes;
    if (!GestorArchivos::leerHeader(RUTA_ORDENES, headerOrdenes)) return -1;

    OrdenServicio orden;
    for (int i = 1; i <= headerOrdenes.cantidadRegistros; i++)
    {
        if (GestorArchivos::leerPorID(RUTA_ORDENES, i, orden))
        {
            if (orden.getIdVehiculo() == idVehiculo) return -4;
        }
    }

    if (!GestorArchivos::marcarComoEliminado<Vehiculo>(RUTA_VEHICULOS, idVehiculo)) return -1;
    return 1;
}

int obtenerVehiculoPorIDLogica(int idVehiculo, Vehiculo &vehOut, long long &posicionOut)
{
    if (idVehiculo <= 0 || !GestorArchivos::leerPorID(RUTA_VEHICULOS, idVehiculo, vehOut, &posicionOut)) return -2;
    if (vehOut.getEliminado()) return -3;
    return 1;
}

int obtenerVehiculoPorPlacaLogica(const char *placa, Vehiculo &vehOut)
{
    ArchivoHeader header;
    if (!GestorArchivos::leerHeader(RUTA_VEHICULOS, header)) return -1;

    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        Vehiculo actual;
        if (GestorArchivos::leerPorID(RUTA_VEHICULOS, i, actual) && !actual.getEliminado() && strcmp(actual.getPlaca(), placa) == 0)
        {
            vehOut = actual;
            return 1;
        }
    }
    return -2;
}

int buscarVehiculosPorPropietarioLogica(const char *texto, Vehiculo resultados[], int &cantidadOut, bool &hayMasOut)
{
    cantidadOut = 0;
    hayMasOut = false;
    if (texto[0] == '\0') return -2;

    ArchivoHeader header;
    if (!GestorArchivos::leerHeader(RUTA_VEHICULOS, header)) return -1;

    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        Vehiculo actual;
        if (!GestorArchivos::leerPorID(RUTA_VEHICULOS, i, actual) || actual.getEliminado() || !Formatos::contieneIgnorandoMayusculas(actual.getNombrePropietario(), texto))
        {
            continue;
        }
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

int cantidadVehiculosActivosLogica()
{
    return GestorArchivos::contarActivos<Vehiculo>(RUTA_VEHICULOS);
}