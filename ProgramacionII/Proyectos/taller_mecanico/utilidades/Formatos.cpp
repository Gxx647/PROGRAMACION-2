#include "Formato.hpp"
#include <cstring>
#include <cctype>

bool Formatos::contieneIgnorandoMayusculas(const char *texto, const char *patron) {
    int lenTexto = static_cast<int>(strlen(texto));
    int lenPatron = static_cast<int>(strlen(patron));
    if (lenPatron == 0) return false;
    
    for (int i = 0; i + lenPatron <= lenTexto; i++) {
        int j = 0;
        while (j < lenPatron &&
               tolower(static_cast<unsigned char>(texto[i + j])) == tolower(static_cast<unsigned char>(patron[j]))) {
            j++;
        }
        if (j == lenPatron) return true;
    }
    return false;
}

std::string Formatos::fechaATexto(time_t fecha) {
    if (fecha == 0) return "N/A";
    char buffer[20];
    struct tm* tm_info = localtime(&fecha);
    strftime(buffer, 20, "%Y-%m-%d %H:%M", tm_info);
    return std::string(buffer);
}