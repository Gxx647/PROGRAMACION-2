#include "validaciones.hpp"
#include <cstring>
#include <cctype>

bool Validaciones::esPlacaValida(const char* placa) {
    if (!placa) return false;
    int len = strlen(placa);
    if (len < 6 || len > 7) return false; // Regla de longitud
    
    for (int i = 0; i < len; i++) {
        if (!isalnum(placa[i])) return false; // Solo letras y números
    }
    return true;
}

bool Validaciones::esAnioValido(int anio) {
    return anio >= 1950 && anio <= 2027;
}