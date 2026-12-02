#ifndef ESTRUCTURA_H
#define ESTRUCTURA_H

#include <ctime>
#include "Vehiculos/Vehiculos.hpp"

struct ArchivoHeader {
    int cantidadRegistros;
    int proximoID;
    int registrosActivos;
    int version;
};

struct Taller {
    char nombre[100];
    char rif[20];
    char direccion[200];
    char telefono[20];
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

struct Mecanico {
    int id;
    char nombre[100];
    char cedula[20];
    char especialidad[20];
    char fechaIngreso[11];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

    int getID() const {
        return id;
    }

    void setID(int v) {
        id = v;
    }

    bool getEliminado() const {
        return eliminado;
    }

    void setEliminado(bool v) {
        eliminado = v;
    }

    void setFechaCreacion(time_t v) {
        fechaCreacion = v;
    }

    void setFechaUltimaModificacion(time_t v) {
        fechaUltimaModificacion = v;
    }
};

struct Repuesto {
    int id;
    char codigo[20];
    char nombre[100];
    char marca[50];
    float precio;
    int stock;
    int stockMinimo;
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

     int getID() const {
        return id;
    }

    void setID(int v) {
        id = v;
    }

    bool getEliminado() const {
        return eliminado;
    }

    void setEliminado(bool v) {
        eliminado = v;
    }

    void setFechaCreacion(time_t v) {
        fechaCreacion = v;
    }

    void setFechaUltimaModificacion(time_t v) {
        fechaUltimaModificacion = v;
    }
};

struct DetalleLineaOrden {
    int idRepuesto;
    char codigoRepuesto[20];
    char nombreRepuesto[100];
    int cantidad;
    float precioHistorico;
    bool activo;
};

struct OrdenServicio {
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

     int getID() const {
        return id;
    }

    void setID(int v) {
        id = v;
    }

    bool getEliminado() const {
        return eliminado;
    }

    void setEliminado(bool v) {
        eliminado = v;
    }

    void setFechaCreacion(time_t v) {
        fechaCreacion = v;
    }

    void setFechaUltimaModificacion(time_t v) {
        fechaUltimaModificacion = v;
    }
};

#endif