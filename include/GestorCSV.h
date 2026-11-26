#ifndef GESTOR_CSV_H
#define GESTOR_CSV_H

// Se incluye "Paquete.h" para que este archivo reconozca qué es un 'Paquete'.
#include "Paquete.h"
// Se incluye <vector> para manejar listas dinámicas de paquetes sin tener que adivinar cuántos vienen en el archivo.
#include <vector>
// Se incluye <string> para recibir la ruta del archivo como texto.
#include <string>

// Clase encargada exclusivamente de leer y cargar datos desde el disco duro hacia la memoria RAM.
class GestorCSV 
{
public:
    // Función 'static': permite llamarla directamente como GestorCSV::cargarPaquetes(...)
    // sin tener que crear un objeto de tipo GestorCSV antes.
    // Recibe 'const std::string& rutaArchivo' por referencia constante para no gastar memoria copiando el texto.
    static std::vector<Paquete> cargarPaquetes(const std::string& rutaArchivo);
};

#endif // GESTOR_CSV_H