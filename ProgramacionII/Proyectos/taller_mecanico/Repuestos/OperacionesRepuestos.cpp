#include "OperacionesRepuestos.hpp"
#include "../persistencia/persistencia.h"
#include "../persistencia/GestorArchivo.hpp"
#include "../utilidades/Formato.hpp"
#include "../logica.h"
#include <cstring>

using namespace std;

int registrarRepuestoLogica(const char *codigo, const char *nombre, const char *marca, float precio, int stock, int stockMinimo)
{
    if (precio <= 0) return -3;
    if (stock < 0) return -4;
    if (stockMinimo < 0) return -5;

    ArchivoHeader header;
    if (!GestorArchivos::leerHeader(RUTA_REPUESTOS, header)) return -1;

    Repuesto existente;
    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        if (GestorArchivos::leerPorID(RUTA_REPUESTOS, i, existente))
        {
            if (!existente.getEliminado() && strcmp(existente.getCodigo(), codigo) == 0) return -2;
        }
    }

    Repuesto nuevo;
    nuevo.setCodigo(codigo);
    nuevo.setNombre(nombre);
    nuevo.setMarca(marca);
    nuevo.setPrecio(precio);
    nuevo.setStock(stock);
    nuevo.setStockMinimo(stockMinimo);

    return GestorArchivos::guardar(RUTA_REPUESTOS, nuevo);
}

int entradaMercanciaLogica(int idRepuesto, int cantidad)
{
    if (cantidad <= 0) return -4;
    Repuesto rep;
    if (idRepuesto <= 0 || !GestorArchivos::leerPorID(RUTA_REPUESTOS, idRepuesto, rep)) return -2;
    if (rep.getEliminado()) return -3;
    rep.setStock(rep.getStock() + cantidad);
    if (!GestorArchivos::sobreescribir(RUTA_REPUESTOS, idRepuesto, rep)) return -1;
    return 1;
}

int cambiarPrecioRepuestoLogica(int idRepuesto, float nuevoPrecio)
{
    if (nuevoPrecio <= 0) return -4;
    Repuesto rep;
    if (idRepuesto <= 0 || !GestorArchivos::leerPorID(RUTA_REPUESTOS, idRepuesto, rep)) return -2;
    if (rep.getEliminado()) return -3;
    rep.setPrecio(nuevoPrecio);
    if (!GestorArchivos::sobreescribir(RUTA_REPUESTOS, idRepuesto, rep)) return -1;
    return 1;
}

int eliminarRepuestoLogica(int idRepuesto)
{
    Repuesto rep;
    if (idRepuesto <= 0 || !GestorArchivos::leerPorID(RUTA_REPUESTOS, idRepuesto, rep)) return -2;
    if (rep.getEliminado()) return -3;

    ArchivoHeader headerOrdenes;
    if (!GestorArchivos::leerHeader(RUTA_ORDENES, headerOrdenes)) return -1;

    OrdenServicio orden;
    for (int i = 1; i <= headerOrdenes.cantidadRegistros; i++)
    {
        if (GestorArchivos::leerPorID(RUTA_ORDENES, i, orden))
        {
            for (int j = 0; j < orden.getTotalLineas(); j++)
            {
                if (orden.getLinea(j).activo && orden.getLinea(j).idRepuesto == idRepuesto) return -4;
            }
        }
    }
    if (!GestorArchivos::marcarComoEliminado<Repuesto>(RUTA_REPUESTOS, idRepuesto)) return -1;
    return 1;
}

int obtenerRepuestoPorIDLogica(int idRepuesto, Repuesto &repOut)
{
    if (idRepuesto <= 0 || !GestorArchivos::leerPorID(RUTA_REPUESTOS, idRepuesto, repOut)) return -2;
    if (repOut.getEliminado()) return -2;
    return 1;
}

int buscarRepuestosLogica(const char *texto, Repuesto resultados[], int &cantidadOut, bool &hayMasOut)
{
    cantidadOut = 0;
    hayMasOut = false;
    if (texto[0] == '\0') return -2;

    ArchivoHeader header;
    if (!GestorArchivos::leerHeader(RUTA_REPUESTOS, header)) return -1;

    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        Repuesto actual;
        if (!GestorArchivos::leerPorID(RUTA_REPUESTOS, i, actual) || actual.getEliminado()) continue;
        if (!Formatos::contieneIgnorandoMayusculas(actual.getCodigo(), texto) && !Formatos::contieneIgnorandoMayusculas(actual.getNombre(), texto)) continue;
        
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

int cantidadRepuestosActivosLogica()
{
    return GestorArchivos::contarActivos<Repuesto>(RUTA_REPUESTOS);
}