#ifndef VEHICULO_HPP
#define VEHICULO_HPP

#include <ctime>
#include <cstddef>
#include <type_traits>
#include <cstring>

class Vehiculo {
private:
    int id;
    char placa[10];
    char marca[50];
    char modelo[50];
    int anio;
    int kilometraje;
    char nombrePropietario[100];
    char cedulaPropietario[20];
    char telefonoPropietario[20];
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Vehiculo();
    Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje, const char* nombrePropietario, const char* cedulaPropietario, const char* telefonoPropietario);

    //Getters
    int getID() const {
        return id;
    }

    const char* getPlaca() const {
        return placa;
    }

    const char* getMarca() const {
        return marca;
    }

    const char* getModelo() const {
        return modelo;
    }

    int getAnio() const {
        return anio;
    }

    int getKilometraje() const {
        return kilometraje;
    }

    const char* getNombrePropietario() const {
        return nombrePropietario;
    }

    const char* getCedulaPropietario() const {
        return cedulaPropietario;
    }

    const char* getTelefonoPropietario() const {
        return telefonoPropietario;
    }

    bool getEliminado() const {
        return eliminado;
    }

    time_t getFechaCreacion() const {
        return fechaCreacion;
    }

    time_t getFechaUltimaModificacion() const {
        return fechaUltimaModificacion;
    }

    //setter validacion
    bool setMarca(const char* v);
    bool setModelo(const char* v);
    bool setAnio(int v);
    bool setKilometraje(int v);
    bool setNombrePropietario(const char* v);
    bool setCedulaPropietario(const char* v);
    bool setTelefonoPropietario(const char* v);

    //setter infraestrutura
    void setID(int v){
        id = v;
    }

    void setEliminado(bool v){
        eliminado = v;
    }

    void setFechaCreacion(time_t v){
        fechaCreacion = v;
    }

    void setFechaUltimaModificacion(time_t v){
        fechaUltimaModificacion = v;
    }

    bool estaCompleto() const;
    static std::size_t tamanio(){
        return sizeof(Vehiculo);  
    }
};

// Tu número es 288
static_assert(sizeof(Vehiculo) == 288, "sizeof(Vehiculo) cambio respecto al Proyecto 2");
static_assert(std::is_trivially_copyable<Vehiculo>::value, "Debe ser trivialmente copiable");

#endif