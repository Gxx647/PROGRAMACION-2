#include "logica.h"
#include "persistencia.h"
#include <cstring>
#include <ctime>
#include <cctype>

using namespace std;

namespace
{

    bool contieneIgnorandoMayusculas(const char *texto, const char *patron)
    {
        int lenTexto = static_cast<int>(strlen(texto));
        int lenPatron = static_cast<int>(strlen(patron));
        if (lenPatron == 0)
        {
            return false;
        }
        for (int i = 0; i + lenPatron <= lenTexto; i++)
        {
            int j = 0;
            while (j < lenPatron &&
                tolower(static_cast<unsigned char>(texto[i + j])) == tolower(static_cast<unsigned char>(patron[j])))
            {
                j++;
            }
            if (j == lenPatron)
            {
                return true;
            }
        }
        return false;
    }
}

int registrarVehiculoLogica(const char *placa, const char *marca, const char *modelo, int anio, int kilometraje, const char *nombrePropietario, const char *cedulaPropietario, const char *telefonoPropietario)
{
    if (anio < 1950 || anio > 2027)
    {
        return -3;
    }
    if (kilometraje < 0)
    {
        return -4;
    }

    ArchivoHeader header;
    if (!leerHeader(RUTA_VEHICULOS, header))
    {
        return -1;
    }
    Vehiculo existente;
    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        if (leerRegistroPorID(RUTA_VEHICULOS, i, existente))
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

    return guardarRegistro(RUTA_VEHICULOS, nuevo);
}

int registrarMecanico(Mecanico datos)
{


    if (!Mecanico::especialidadValida(datos.getEspecialidad()))
    {
        return -3;
    }

    ArchivoHeader header;
    if (!leerHeader(RUTA_MECANICOS, header))
    {
        return -1;
    }

    Mecanico existente;
    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        if (leerRegistroPorID(RUTA_MECANICOS, i, existente))
        {
            if (!existente.getEliminado() && strcmp(existente.getCedula(), datos.getCedula()) == 0)
            {
                return -2;
            }
        }
    }

    return guardarRegistro(RUTA_MECANICOS, datos);
}

int registrarRepuestoLogica(const char *codigo, const char *nombre, const char *marca, float precio, int stock, int stockMinimo)
{
    if (precio <= 0)
    {
        return -3;
    }
    if (stock < 0)
    {
        return -4;
    }
    if (stockMinimo < 0)
    {
        return -5;
    }

    ArchivoHeader header;
    if (!leerHeader(RUTA_REPUESTOS, header))
    {
        return -1;
    }

    Repuesto existente;
    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        if (leerRegistroPorID(RUTA_REPUESTOS, i, existente))
        {
            if (!existente.getEliminado() && strcmp(existente.getCodigo(), codigo) == 0)
            {
                return -2;
            }
        }
    }

    Repuesto nuevo;
    nuevo.setCodigo(codigo);
    nuevo.setNombre(nombre);
    nuevo.setMarca(marca);
    nuevo.setPrecio(precio);
    nuevo.setStock(stock);
    nuevo.setStockMinimo(stockMinimo);

    return guardarRegistro(RUTA_REPUESTOS, nuevo);
}

int crearOrdenServicioLogica(const char *fecha, const char *falla, int km, int idVehiculo, int idMecanico)
{

    Vehiculo veh;
    if (idVehiculo <= 0 || !leerRegistroPorID(RUTA_VEHICULOS, idVehiculo, veh))
    {
        return -2;
    }
    if (veh.getEliminado())
    {
        return -3;
    }

    Mecanico mec;
    if (idMecanico <= 0 || !leerRegistroPorID(RUTA_MECANICOS, idMecanico, mec))
    {
        return -4;
    }
    if (mec.getEliminado())
    {
        return -5;
    }

    ArchivoHeader header;
    if (!leerHeader(RUTA_ORDENES, header))
    {
        return -1;
    }
    int abiertasMecanico = 0;
    OrdenServicio existente;
    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        if (leerRegistroPorID(RUTA_ORDENES, i, existente))
        {
            if (strcmp(existente.getEstado(), "ABIERTA") == 0)
            {
                if (existente.getIdVehiculo() == idVehiculo)
                {
                    return -6;
                }
                if (existente.getIdMecanico() == idMecanico)
                {
                    abiertasMecanico++;
                }
            }
        }
    }
    if (abiertasMecanico >= MAX_ORDENES_ABIERTAS_MECANICO)
    {
        return -7;
    }
    if (km < veh.getKilometraje())
    {
        return -8;
    }

    OrdenServicio nueva(idVehiculo,idMecanico, fecha, falla, km);

    int idOrden = guardarRegistro(RUTA_ORDENES, nueva);
    if (idOrden < 0)
    {
        return -1;
    }

    veh.setKilometraje(km);
    if (!sobrescribirRegistro(RUTA_VEHICULOS, idVehiculo, veh))
    {
        return -1;
    }
    return idOrden;
}

int agregarRepuestoAOrdenLogica(int idOrden, int idRepuesto, int cantidad)
{
    if (cantidad <= 0)
    {
        return -6;
    }

    OrdenServicio orden;
    if (idOrden <= 0 || !leerRegistroPorID(RUTA_ORDENES, idOrden, orden))
    {
        return -3;
    }
    if (strcmp(orden.getEstado(), "ABIERTA") != 0)
    {
        return -4;
    }

    Repuesto rep;
    if (idRepuesto <= 0 || !leerRegistroPorID(RUTA_REPUESTOS, idRepuesto, rep))
    {
        return -5;
    }
    if (rep.getEliminado())
    {
        return -5;
    }
    if (rep.getStock() < cantidad)
    {
        return -7;
    }

    bool exito = orden.agregarLinea(rep.getID(), rep.getCodigo(), rep.getNombre(), cantidad, rep.getPrecio());
    if (!exito) {
        return -8; 
    }

    if (!sobrescribirRegistro(RUTA_ORDENES, idOrden, orden))
    {
        return -1;
    }

    rep.setStock(rep.getStock() - cantidad);
    if (!sobrescribirRegistro(RUTA_REPUESTOS, idRepuesto, rep))
    {
        return -1;
    }

    return 1;
}

int cerrarOrdenServicioLogica(int idOrden, float manoObra, double &costoRepuestosOut, double &totalPagarOut, OrdenServicio &ordenOut)
{
    if (idOrden <= 0 || !leerRegistroPorID(RUTA_ORDENES, idOrden, ordenOut))
    {
        return -2;
    }
    if (strcmp(ordenOut.getEstado(), "ABIERTA") != 0)
    {
        return -3;
    }
    if (manoObra < 0)
    {
        return -4;
    }
    if (ordenOut.getTotalLineas() == 0 && manoObra <= 0)
    {
        return -5;
    }

    double costoRepuestos = ordenOut.calcularTotalRepuestos();

    ordenOut.setManoObra(manoObra);
    ordenOut.setEstado("CERRADA");

    time_t ahora = time(nullptr);
    char bufferFecha[11];
    strftime(bufferFecha, 11, "%Y-%m-%d", localtime(&ahora));
    ordenOut.setFechaCierre(bufferFecha);

    if (!sobrescribirRegistro(RUTA_ORDENES, idOrden, ordenOut))
    {
        return -1;
    }

    costoRepuestosOut = costoRepuestos;
    totalPagarOut = manoObra + costoRepuestos;
    return 1;
}

int actualizarVehiculoLogica(int idVehiculo, const char *marca, const char *modelo, int anio, const char *nombrePropietario, const char *cedulaPropietario, const char *telefonoPropietario)
{
    if (anio < 1950 || anio > 2027)
    {
        return -4;
    }

    Vehiculo veh;
    if (idVehiculo <= 0 || !leerRegistroPorID(RUTA_VEHICULOS, idVehiculo, veh))
    {
        return -2;
    }
    if (veh.getEliminado())
    {
        return -3;
    }
    veh.setMarca(marca);
    veh.setModelo(modelo);
    veh.setAnio(anio);
    veh.setNombrePropietario(nombrePropietario);
    veh.setCedulaPropietario(cedulaPropietario);
    veh.setTelefonoPropietario(telefonoPropietario);

    if (!sobrescribirRegistro(RUTA_VEHICULOS, idVehiculo, veh))
    {
        return -1;
    }
    return 1;
}

int eliminarVehiculoLogica(int idVehiculo)
{
    Vehiculo veh;
    if (idVehiculo <= 0 || !leerRegistroPorID(RUTA_VEHICULOS, idVehiculo, veh))
    {
        return -2;
    }
    if (veh.getEliminado())
    {
        return -3;
    }

    ArchivoHeader headerOrdenes;
    if (!leerHeader(RUTA_ORDENES, headerOrdenes))
    {
        return -1;
    }

    OrdenServicio orden;
    for (int i = 1; i <= headerOrdenes.cantidadRegistros; i++)
    {
        if (leerRegistroPorID(RUTA_ORDENES, i, orden))
        {
            if (orden.getIdVehiculo() == idVehiculo)
            {
                return -4;
            }
        }
    }

    if (!marcarComoEliminado<Vehiculo>(RUTA_VEHICULOS, idVehiculo))
    {
        return -1;
    }
    return 1;
}

int darDeBajaMecanicoLogica(int idMecanico)
{
    Mecanico mec;
    if (idMecanico <= 0 || !leerRegistroPorID(RUTA_MECANICOS, idMecanico, mec))
    {
        return -2;
    }
    if (mec.getEliminado())
    {
        return -3;
    }

    ArchivoHeader headerOrdenes;
    if (!leerHeader(RUTA_ORDENES, headerOrdenes))
    {
        return -1;
    }

    OrdenServicio orden;
    for (int i = 1; i <= headerOrdenes.cantidadRegistros; i++)
    {
        if (leerRegistroPorID(RUTA_ORDENES, i, orden))
        {
            if (orden.getIdMecanico() == idMecanico && strcmp(orden.getEstado(), "ABIERTA") == 0)
            {
                return -4;
            }
        }
    }

    if (!marcarComoEliminado<Mecanico>(RUTA_MECANICOS, idMecanico))
    {
        return -1;
    }
    return 1;
}

int entradaMercanciaLogica(int idRepuesto, int cantidad)
{
    if (cantidad <= 0)
    {
        return -4;
    }

    Repuesto rep;
    if (idRepuesto <= 0 || !leerRegistroPorID(RUTA_REPUESTOS, idRepuesto, rep))
    {
        return -2;
    }
    if (rep.getEliminado())
    {
        return -3;
    }

    rep.setStock(rep.getStock() + cantidad);
    if (!sobrescribirRegistro(RUTA_REPUESTOS, idRepuesto, rep))
    {
        return -1;
    }
    return 1;
}

int cambiarPrecioRepuestoLogica(int idRepuesto, float nuevoPrecio)
{
    if (nuevoPrecio <= 0)
    {
        return -4;
    }

    Repuesto rep;
    if (idRepuesto <= 0 || !leerRegistroPorID(RUTA_REPUESTOS, idRepuesto, rep))
    {
        return -2;
    }
    if (rep.getEliminado())
    {
        return -3;
    }

    rep.setPrecio(nuevoPrecio);
    if (!sobrescribirRegistro(RUTA_REPUESTOS, idRepuesto, rep))
    {
        return -1;
    }
    return 1;
}

int eliminarRepuestoLogica(int idRepuesto)
{
    Repuesto rep;
    if (idRepuesto <= 0 || !leerRegistroPorID(RUTA_REPUESTOS, idRepuesto, rep))
    {
        return -2;
    }
    if (rep.getEliminado())
    {
        return -3;
    }

    ArchivoHeader headerOrdenes;
    if (!leerHeader(RUTA_ORDENES, headerOrdenes))
    {
        return -1;
    }

    OrdenServicio orden;
    for (int i = 1; i <= headerOrdenes.cantidadRegistros; i++)
    {
        if (leerRegistroPorID(RUTA_ORDENES, i, orden))
        {
            for (int j = 0; j < orden.getTotalLineas(); j++)
            {
                if (orden.getLinea(j).activo && orden.getLinea(j).idRepuesto == idRepuesto)
                {
                    return -4;
                }
            }
        }
    }

    if (!marcarComoEliminado<Repuesto>(RUTA_REPUESTOS, idRepuesto))
    {
        return -1;
    }
    return 1;
}

int quitarRepuestoDeOrdenLogica(int idOrden, int idRepuesto)
{
    OrdenServicio orden;
    if (idOrden <= 0 || !leerRegistroPorID(RUTA_ORDENES, idOrden, orden))
    {
        return -2;
    }
    if (strcmp(orden.getEstado(), "ABIERTA") != 0)
    {
        return -3;
    }

    int indiceLinea = -1;
    for (int i = 0; i < orden.getTotalLineas(); i++)
    {
        if (orden.getLinea(i).activo && orden.getLinea(i).idRepuesto == idRepuesto)
        {
            indiceLinea = i;
            break;
        }
    }
    if (indiceLinea == -1)
    {
        return -4;
    }

    if (indiceLinea == -1)
    {
        return -4;
    }

    int cantidadDevolver = orden.getLinea(indiceLinea).cantidad;
    orden.quitarLinea(idRepuesto); 

    Repuesto rep;
    bool tieneRepuesto = (idRepuesto > 0 && leerRegistroPorID(RUTA_REPUESTOS, idRepuesto, rep));

    if (!sobrescribirRegistro(RUTA_ORDENES, idOrden, orden))
    {
        return -1;
    }
    if (tieneRepuesto)
    {
        rep.setStock(rep.getStock() + cantidadDevolver);
        if (!sobrescribirRegistro(RUTA_REPUESTOS, idRepuesto, rep))
        {
            return -1;
        }
    }
    return 1;

    if (!sobrescribirRegistro(RUTA_ORDENES, idOrden, orden))
    {
        return -1;
    }
    if (tieneRepuesto)
    {
        rep.setStock(rep.getStock() + cantidadDevolver);
        if (!sobrescribirRegistro(RUTA_REPUESTOS, idRepuesto, rep))
        {
            return -1;
        }
    }
    return 1;
}

int anularOrdenLogica(int idOrden, OrdenServicio &ordenOut)
{
    if (idOrden <= 0 || !leerRegistroPorID(RUTA_ORDENES, idOrden, ordenOut))
    {
        return -2;
    }
    if (strcmp(ordenOut.getEstado(), "ABIERTA") != 0 && strcmp(ordenOut.getEstado(), "CERRADA") != 0)
    {
        return -3;
    }

    ordenOut.setEstado("ANULADA");
    if (!sobrescribirRegistro(RUTA_ORDENES, idOrden, ordenOut))
    {
        return -1;
    }

    for (int i = 0; i < ordenOut.getTotalLineas(); i++)
    {
        if (ordenOut.getLinea(i).activo)
        {
            Repuesto rep;
            int idRep = ordenOut.getLinea(i).idRepuesto;
            if (idRep > 0 && leerRegistroPorID(RUTA_REPUESTOS, idRep, rep))
            {
                rep.setStock(rep.getStock() + ordenOut.getLinea(i).cantidad);
                if (!sobrescribirRegistro(RUTA_REPUESTOS, idRep, rep)){
                    return -1;
                }
            }
        }
    }

    return 1;
}

// ======================= CONSULTAS Y BUSQUEDAS =======================

int obtenerVehiculoPorIDLogica(int idVehiculo, Vehiculo &vehOut, long long &posicionOut)
{

    if (idVehiculo <= 0 || !leerRegistroPorID(RUTA_VEHICULOS, idVehiculo, vehOut, &posicionOut))
    {
        return -2;
    }

    if (vehOut.getEliminado())
    {
        return -3;
    }
    return 1;
}

int obtenerVehiculoPorPlacaLogica(const char *placa, Vehiculo &vehOut)
{
    ArchivoHeader header;
    if (!leerHeader(RUTA_VEHICULOS, header))
    {
        return -1;
    }

    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        Vehiculo actual;
        if (leerRegistroPorID(RUTA_VEHICULOS, i, actual) && !actual.getEliminado() &&
            strcmp(actual.getPlaca(), placa) == 0)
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
    if (texto[0] == '\0')
    {
        return -2;
    }

    ArchivoHeader header;
    if (!leerHeader(RUTA_VEHICULOS, header))
    {
        return -1;
    }

    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        Vehiculo actual;
        if (!leerRegistroPorID(RUTA_VEHICULOS, i, actual) || actual.getEliminado() ||
            !contieneIgnorandoMayusculas(actual.getNombrePropietario(), texto))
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
    return contarActivos(RUTA_VEHICULOS);
}

int obtenerMecanicoPorIDLogica(int idMecanico, Mecanico &mecOut)
{
    if (idMecanico <= 0 || !leerRegistroPorID(RUTA_MECANICOS, idMecanico, mecOut))
    {
        return -2;
    }
    if (mecOut.getEliminado())
    {
        return -3;
    }
    return 1;
}

int obtenerRepuestoPorIDLogica(int idRepuesto, Repuesto &repOut)
{
    if (idRepuesto <= 0 || !leerRegistroPorID(RUTA_REPUESTOS, idRepuesto, repOut))
    {
        return -2;
    }

    if (repOut.getEliminado())
    {
        return -2;
    }
    return 1;
}

int buscarRepuestosLogica(const char *texto, Repuesto resultados[], int &cantidadOut, bool &hayMasOut)
{
    cantidadOut = 0;
    hayMasOut = false;
    if (texto[0] == '\0')
    {
        return -2;
    }

    ArchivoHeader header;
    if (!leerHeader(RUTA_REPUESTOS, header))
    {
        return -1;
    }

    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        Repuesto actual;
        if (!leerRegistroPorID(RUTA_REPUESTOS, i, actual) || actual.getEliminado())
        {
            continue;
        }
        if (!contieneIgnorandoMayusculas(actual.getCodigo(), texto) &&
            !contieneIgnorandoMayusculas(actual.getNombre(), texto))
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

int cantidadRepuestosActivosLogica()
{
    return contarActivos(RUTA_REPUESTOS);
}

int obtenerOrdenPorIDLogica(int idOrden, OrdenServicio &ordenOut)
{
    if (idOrden <= 0 || !leerRegistroPorID(RUTA_ORDENES, idOrden, ordenOut))
    {
        return -2;
    }
    return 1;
}

int listarOrdenesPorEstadoLogica(const char *estado, OrdenServicio resultados[], int &cantidadOut, bool &hayMasOut)
{
    cantidadOut = 0;
    hayMasOut = false;
    if (strcmp(estado, "ABIERTA") != 0 && strcmp(estado, "CERRADA") != 0 && strcmp(estado, "ANULADA") != 0)
    {
        return -2;
    }

    ArchivoHeader header;
    if (!leerHeader(RUTA_ORDENES, header))
    {
        return -1;
    }

    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        OrdenServicio actual;
        if (!leerRegistroPorID(RUTA_ORDENES, i, actual) || actual.getEliminado() ||
            strcmp(actual.getEstado(), estado) != 0)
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

int contarOrdenesAbiertasMecanicoLogica(int idMecanico)
{
    if (idMecanico <= 0)
    {
        return 0;
    }
    ArchivoHeader header;
    if (!leerHeader(RUTA_ORDENES, header))
    {
        return -1;
    }
    int abiertas = 0;
    OrdenServicio orden;
    for (int i = 1; i <= header.cantidadRegistros; i++)
    {
        if (leerRegistroPorID(RUTA_ORDENES, i, orden) && !orden.getEliminado())
        {
            if (orden.getIdMecanico() == idMecanico && strcmp(orden.getEstado(), "ABIERTA") == 0)
            {
                abiertas++;
            }
        }
    }
    return abiertas;
}

