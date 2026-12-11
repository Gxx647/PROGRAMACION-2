#include "OperacionesMecanicos.hpp"
#include "../persistencia/persistencia.h"
#include "../persistencia/GestorArchivo.hpp"
#include "../logica.h"
#include <cstring>

using namespace std;

int registrarMecanico(Mecanico datos)
{
    if (!Mecanico::especialidadValida(datos.getEspecialidad())) return -3;

    ArchivoHeader header;
    if (!GestorArchivos::leerHeader(RUTA_MECANICOS, header)) return -1;

    Mecanico existente;
    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        if (GestorArchivos::leerPorID(RUTA_MECANICOS, i, existente))
        {
            if (!existente.getEliminado() && strcmp(existente.getCedula(), datos.getCedula()) == 0)
                return -2;
        }
    }
    return GestorArchivos::guardar(RUTA_MECANICOS, datos);
}

int darDeBajaMecanicoLogica(int idMecanico)
{
    Mecanico mec;
    if (idMecanico <= 0 || !GestorArchivos::leerPorID(RUTA_MECANICOS, idMecanico, mec)) return -2;
    if (mec.getEliminado()) return -3;

    ArchivoHeader headerOrdenes;
    if (!GestorArchivos::leerHeader(RUTA_ORDENES, headerOrdenes)) return -1;

    OrdenServicio orden;
    for (int i = 1; i <= headerOrdenes.cantidadRegistros; i++)
    {
        if (GestorArchivos::leerPorID(RUTA_ORDENES, i, orden))
        {
            if (orden.getIdMecanico() == idMecanico && strcmp(orden.getEstado(), "ABIERTA") == 0)
                return -4;
        }
    }
    if (!GestorArchivos::marcarComoEliminado<Mecanico>(RUTA_MECANICOS, idMecanico)) return -1;
    return 1;
}

int obtenerMecanicoPorIDLogica(int idMecanico, Mecanico &mecOut)
{
    if (idMecanico <= 0 || !GestorArchivos::leerPorID(RUTA_MECANICOS, idMecanico, mecOut)) return -2;
    if (mecOut.getEliminado()) return -3;
    return 1;
}

int contarOrdenesAbiertasMecanicoLogica(int idMecanico)
{
    if (idMecanico <= 0) return 0;
    ArchivoHeader header;
    if (!GestorArchivos::leerHeader(RUTA_ORDENES, header)) return -1;
    int abiertas = 0;
    OrdenServicio orden;
    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        if (GestorArchivos::leerPorID(RUTA_ORDENES, i, orden) && !orden.getEliminado())
        {
            if (orden.getIdMecanico() == idMecanico && strcmp(orden.getEstado(), "ABIERTA") == 0)
                abiertas++;
        }
    }
    return abiertas;
}