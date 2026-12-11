#include "interfaz/Interfaz.hpp"

int main() {
    Interfaz app;
    if (!app.inicializar()) return 1;
    app.ejecutar();
    return 0;
}