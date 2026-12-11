#ifndef INTERFAZ_HPP
#define INTERFAZ_HPP

#include "estructura.h"
#include <string>

class Interfaz {
public:
    bool inicializar();
    void ejecutar();

private:
    void menuPrincipal();
    void submenuVehiculos();
    void submenuMecanicos();
    void submenuRepuestos();
    void submenuOrdenes();
    
    void menuRegistrarVehiculo();
    void menuMostrarVehiculos();
    void menuActualizarVehiculo();
    void menuEliminarVehiculo();
    void menuBuscarVehiculoPorID();
    void menuBuscarVehiculoPorPlaca();
    void menuBuscarVehiculosPorPropietario();

    void menuRegistrarMecanico();
    void menuMostrarMecanicos();
    void menuDarDeBajaMecanico();
    void menuBuscarMecanicoPorID();

    void menuRegistrarRepuesto();
    void menuMostrarRepuestos();
    void menuEntradaMercancia();
    void menuCambiarPrecioRepuesto();
    void menuEliminarRepuesto();
    void menuBuscarRepuestoPorID();
    void menuBuscarRepuestos();

    void menuCrearOrden();
    void menuAgregarRepuesto();
    void menuQuitarRepuesto();
    void menuCerrarOrden();
    void menuAnularOrden();
    void menuMostrarOrdenes();
    void menuBuscarOrdenPorID();
    void menuListarOrdenesPorEstado();
    
    void menuReportes();
    void menuMantenimiento();

    // Funciones de impresión
    void mostrarVehiculo(const Vehiculo &v);
    void mostrarMecanico(const Mecanico &m);
    void mostrarRepuesto(const Repuesto &r);
    void mostrarOrden(const OrdenServicio &o);
    void mostrarDetalleOrden(const OrdenServicio &o);

    bool confirmarDatos();
    int contarOrdenesAbiertasMecanico(int idMecanico, bool& okArchivo);
};

#endif