#include "GestorArchivo.hpp"
#include <filesystem>

bool GestorArchivos::existeArchivo(const std::string& ruta) {
    return std::filesystem::exists(ruta);
}

bool GestorArchivos::inicializarArchivo(const std::string& ruta) {
    if (existeArchivo(ruta)) return true;
    std::ofstream f(ruta, std::ios::binary);
    if (!f.is_open()) return false;
    ArchivoHeader h{0, 1, 0, 1};
    f.write(reinterpret_cast<const char*>(&h), sizeof(ArchivoHeader));
    return true;
}

bool GestorArchivos::leerHeader(const std::string& ruta, ArchivoHeader& headerOut) {
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo.is_open()) return false;
    archivo.read(reinterpret_cast<char*>(&headerOut), sizeof(ArchivoHeader));
    return !archivo.fail();
}

bool GestorArchivos::actualizarHeader(const std::string& ruta, const ArchivoHeader& header) {
    std::fstream archivo(ruta, std::ios::binary | std::ios::in | std::ios::out);
    if (!archivo.is_open()) return false;
    archivo.seekp(0, std::ios::beg);
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    return true;
}