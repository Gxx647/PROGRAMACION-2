#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include "estructura.h"
#include <fstream>
#include <string>
#include <ctime>

const std::string RUTA_TALLER = "datos/taller.bin";
const std::string RUTA_VEHICULOS = "datos/vehiculos.bin";
const std::string RUTA_MECANICOS = "datos/mecanicos.bin";
const std::string RUTA_REPUESTOS = "datos/repuestos.bin";
const std::string RUTA_ORDENES = "datos/ordenes.bin";

bool inicializarSistemaArchivos();
bool existeTaller();
bool guardarTaller(const Taller& t);
bool leerTaller(Taller& tOut);

#endif