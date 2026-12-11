#ifndef ESTRUCTURA_H
#define ESTRUCTURA_H

#include <ctime>
#include "vehiculos/Vehiculos.hpp" 
#include "mecanicos/Mecanico.hpp"
#include "repuestos/Repuesto.hpp"
#include "ordenes/OrdenServicio.hpp"

struct ArchivoHeader
{
    int cantidadRegistros;
    int proximoID;
    int registrosActivos;
    int version;
};

struct Taller
{
    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

#endif