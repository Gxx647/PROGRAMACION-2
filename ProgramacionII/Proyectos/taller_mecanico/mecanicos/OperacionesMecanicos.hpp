#ifndef OPERACIONES_MECANICOS_HPP
#define OPERACIONES_MECANICOS_HPP
#include "../estructura.h"

int registrarMecanico(Mecanico datos);
int darDeBajaMecanicoLogica(int idMecanico);
int obtenerMecanicoPorIDLogica(int idMecanico, Mecanico &mecOut);
int contarOrdenesAbiertasMecanicoLogica(int idMecanico);

#endif