#ifndef FORMATOS_HPP
#define FORMATOS_HPP
#include <string>
#include <ctime>

class Formatos {
private:
    Formatos() = delete; 

public:
    static bool contieneIgnorandoMayusculas(const char* texto, const char* patron);
    
    static std::string fechaATexto(time_t fecha);
};

#endif