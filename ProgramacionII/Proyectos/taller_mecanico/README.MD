# Sistema de Gestión de Taller Mecánico (Proyecto 3)

Aplicación modular desarrollada en **C++17** utilizando **Programación Orientada a Objetos (POO)** para la administración integral de un taller mecánico. El sistema evolucionó de estructuras de datos planas a una arquitectura de clases encapsuladas, con una capa de persistencia genérica, separación de responsabilidades por dominio y compilación multiarchivo mediante `Makefile`.

## Autores
* Ricardo Sobalvarro
* Guillermo Arias

## Características Principales
* **Arquitectura POO y Encapsulamiento:** Las entidades (`Vehiculo`, `Mecanico`, `Repuesto`, `OrdenServicio`) son ahora clases con atributos privados, getters de lectura y setters con validación de estado. Se utilizan `static_assert` para garantizar que el tamaño en bytes (`sizeof`) y la propiedad `std::is_trivially_copyable` se mantengan intactos respecto al Proyecto 2.
* **Persistencia Genérica con Templates:** Se implementó la clase `GestorArchivos`, que centraliza las operaciones de archivo (`guardar`, `leerPorID`, `sobreescribir`, `marcarComoEliminado`) usando templates, eliminando la duplicación de código en cada entidad.
* **Modularización por Dominio:** El código fuente está separado en carpetas (`vehiculos/`, `mecanicos/`, `repuestos/`, `ordenes/`), donde cada una contiene su clase de entidad y su módulo de operaciones de negocio.
* **Separación de la Interfaz (main reducido):** Toda la interacción con el usuario (`cin`/`cout`), menús y submenús se encapsuló en la clase `Interfaz`. El archivo `main.cpp` se redujo a 5 líneas, encargándose únicamente de inicializar el sistema y ceder el control.
* **Utilidades Estáticas:** Se crearon las clases `Validaciones` y `Formatos` (con constructores eliminados para evitar su instanciación) para verificar formatos y estandarizar la presentación de datos.
* **Compatibilidad Binaria Intacta:** Los archivos `.bin` del Proyecto 2 se abren y procesan sin conversión alguna, manteniendo el uso de `ArchivoHeader` y posicionamiento absoluto (`seekg`/`seekp`).

## Estructura del Proyecto
*   `main.cpp`: Inicialización mínima y punto de entrada.
*   `Makefile`: Script de compilación incremental (`.o`) y enlazado.
*   `estructura.h`: Definición del `ArchivoHeader` y el `Taller`.
*   `logica.h`: Archivo "hub" que agrupa las constantes globales e incluye los módulos de operaciones.
*   **Carpetas de Dominio:**
    *   `vehiculos/`, `mecanicos/`, `repuestos/`, `ordenes/`: Contienen las clases (`.hpp`/`.cpp`) y las operaciones lógicas de cada entidad (ej. `OperacionesVehiculos.cpp`).
    *   `persistencia/`: Contiene la clase genérica `GestorArchivos.hpp/.cpp` y la inicialización del sistema.
    *   `interfaz/`: Contiene la clase `Interfaz.hpp/.cpp` con todos los menús del sistema.
    *   `utilidades/`: Contiene `Validaciones.hpp/.cpp` y `Formatos.hpp/.cpp`.

## Requisitos de Compilación y Ejecución
Se requiere un compilador de C++ compatible con **C++17** (GCC/MinGW) y la herramienta `make`.

Para compilar desde la carpeta raíz:
```bash
mingw32-make