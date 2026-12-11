#include "persistencia.h"
#include <fstream>
#include <filesystem>
#include "GestorArchivo.hpp"

namespace fs = std::filesystem;


bool inicializarSistemaArchivos() {
    if (!fs::exists("datos")) {
        fs::create_directory("datos");
    }

    bool ok = true;

    ok &= GestorArchivos::inicializarArchivo(RUTA_VEHICULOS);
    ok &= GestorArchivos::inicializarArchivo(RUTA_MECANICOS);
    ok &= GestorArchivos::inicializarArchivo(RUTA_REPUESTOS);
    ok &= GestorArchivos::inicializarArchivo(RUTA_ORDENES);
    
    return ok;
}

bool existeTaller() {
    std::ifstream f(RUTA_TALLER, std::ios::binary);
    return f.is_open();
}

bool guardarTaller(const Taller& t) {
    std::ofstream f(RUTA_TALLER, std::ios::binary);
    if (!f.is_open()) return false;
    f.write(reinterpret_cast<const char*>(&t), sizeof(Taller));
    return true;
}

bool leerTaller(Taller& tOut) {
    std::ifstream f(RUTA_TALLER, std::ios::binary);
    if (!f.is_open()) return false;
    f.read(reinterpret_cast<char*>(&tOut), sizeof(Taller));
    return true;
}