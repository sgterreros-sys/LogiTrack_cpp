#ifndef ORDENAMIENTO_H
#define ORDENAMIENTO_H

// Modulo 3: Ordenacion Masiva y Rendimiento

#ifndef ORDENAMIENTO_H
#define ORDENAMIENTO_H

// Se incluye la estructura principal del proyecto.
#include "Paquete.h"

// Librerías necesarias para trabajar con vectores y cadenas.
#include <vector>
#include <string>
#include <cstddef>

// Enumeración que permite seleccionar el criterio de ordenamiento.
enum class CriterioOrdenamiento
{
    PESO,
    PRIORIDAD,
    FECHA
};

// ======================================================
// FUNCIONES DE ORDENAMIENTO INTERNO
// ======================================================

// Ordenamiento rápido QuickSort.
void quickSort(
    std::vector<Paquete>& paquetes,
    CriterioOrdenamiento criterio
);

// Ordenamiento MergeSort.
void mergeSort(
    std::vector<Paquete>& paquetes,
    CriterioOrdenamiento criterio
);

// Ordenamiento Burbuja.
void burbuja(
    std::vector<Paquete>& paquetes,
    CriterioOrdenamiento criterio
);

// Ordenamiento por Inserción.
void insercion(
    std::vector<Paquete>& paquetes,
    CriterioOrdenamiento criterio
);

// ======================================================
// FUNCIONES AUXILIARES
// ======================================================

// Compara dos paquetes según el criterio seleccionado.
bool compararPaquetes(
    const Paquete& a,
    const Paquete& b,
    CriterioOrdenamiento criterio
);

// Muestra los paquetes almacenados en pantalla.
void mostrarPaquetes(
    const std::vector<Paquete>& paquetes
);

// Carga paquetes desde un archivo de texto.
bool cargarPaquetes(
    const std::string& nombreArchivo,
    std::vector<Paquete>& paquetes
);

// Guarda los paquetes en un archivo de texto.
bool guardarPaquetes(
    const std::string& nombreArchivo,
    const std::vector<Paquete>& paquetes
);

// ======================================================
// COMPARACIÓN DE RENDIMIENTO
// ======================================================

// Mide el tiempo de ejecución de los cuatro algoritmos.
void compararTiempos(
    const std::vector<Paquete>& paquetes,
    CriterioOrdenamiento criterio
);

// ======================================================
// ORDENAMIENTO EXTERNO
// ======================================================

// Implementa Mezcla Directa mediante bloques y archivos
// temporales hasta generar un archivo maestro ordenado.
bool ordenarArchivoExterno(
    const std::string& archivoEntrada,
    const std::string& archivoSalida,
    CriterioOrdenamiento criterio,
    std::size_t tamanoBloque = 1000
);

#endif // ORDENAMIENTO_H

