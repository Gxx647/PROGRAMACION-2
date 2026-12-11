#ifndef GESTOR_ARCHIVOS_HPP
#define GESTOR_ARCHIVOS_HPP

#include "../estructura.h"
#include <fstream>
#include <string>
#include <ctime>

class GestorArchivos {
public:
    // --- Operaciones de Header ---
    static bool inicializarArchivo(const std::string& ruta);
    static bool leerHeader(const std::string& ruta, ArchivoHeader& headerOut);
    static bool actualizarHeader(const std::string& ruta, const ArchivoHeader& header);
    static bool existeArchivo(const std::string& ruta);

    // --- Las 5 operaciones genéricas (Templates en el .hpp) ---
    template <typename T>
    static int guardar(const std::string& rutaEntidad, T& registro) {
        ArchivoHeader header;
        if (!leerHeader(rutaEntidad, header)) return -1;

        registro.setID(header.proximoID);
        registro.setEliminado(false);
        registro.setFechaCreacion(std::time(nullptr));
        registro.setFechaUltimaModificacion(std::time(nullptr));

        std::ofstream archivo(rutaEntidad, std::ios::binary | std::ios::app);
        if (!archivo.is_open()) return -1;

        archivo.write(reinterpret_cast<const char*>(&registro), sizeof(T));
        archivo.close();

        header.cantidadRegistros++;
        header.registrosActivos++;
        header.proximoID++;
        actualizarHeader(rutaEntidad, header);

        return registro.getID();
    }

    template <typename T>
    static bool leerPorID(const std::string& rutaEntidad, int id, T& registroOut, long long* posicionOut = nullptr) {
        if (id <= 0) return false;

        std::ifstream archivo(rutaEntidad, std::ios::binary);
        if (!archivo.is_open()) return false;

        long long posicion = sizeof(ArchivoHeader) + (long long)(id - 1) * sizeof(T);
        archivo.seekg(posicion, std::ios::beg);
        if (!archivo) return false;

        archivo.read(reinterpret_cast<char*>(&registroOut), sizeof(T));
        if (!archivo) return false;

        if (posicionOut != nullptr) *posicionOut = posicion;

        archivo.close();
        return true;
    }

    template <typename T>
    static bool sobreescribir(const std::string& rutaEntidad, int id, const T& registroModificado) {
        std::fstream archivo(rutaEntidad, std::ios::binary | std::ios::in | std::ios::out);
        if (!archivo.is_open()) return false;

        long long posicion = sizeof(ArchivoHeader) + (long long)(id - 1) * sizeof(T);
        archivo.seekp(posicion, std::ios::beg);
        
        T regCopia = registroModificado;
        regCopia.setFechaUltimaModificacion(std::time(nullptr));

        archivo.write(reinterpret_cast<const char*>(&regCopia), sizeof(T));
        archivo.close();
        return true;
    }

    template <typename T>
    static bool marcarComoEliminado(const std::string& rutaEntidad, int id) {
        T registro;
        if (!leerPorID(rutaEntidad, id, registro)) return false;
        
        if (registro.getEliminado()) return true;
        registro.setEliminado(true);

        if (!sobreescribir(rutaEntidad, id, registro)) return false;

        ArchivoHeader header;
        if (!leerHeader(rutaEntidad, header)) return false;
        
        header.registrosActivos--;
        actualizarHeader(rutaEntidad, header);
        return true;
    }

    template <typename T>
    static int contarActivos(const std::string& rutaEntidad) {
        (void)sizeof(T);
        ArchivoHeader header;
        if (!leerHeader(rutaEntidad, header)) return -1;
        return header.registrosActivos;
    }
};

#endif