#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

class Validaciones {
private:
    Validaciones() = delete; // Prohibido instanciar

public:
    static bool esPlacaValida(const char* placa); // 6 o 7 alfanuméricos
    static bool esAnioValido(int anio);           // Entre 1950 y 2027
};

#endif