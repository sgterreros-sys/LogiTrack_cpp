
#ifndef TABLAHASH_H
#define TABLAHASH_H

// Incluye la definición de la clase/estructura Paquete.
#include "Paquete.h"
// Permite usar std::string para claves como idCliente o telefono.
#include <string>
// Permite usar std::vector como arreglo dinámico de buckets y para la búsqueda binaria.
#include <vector>
// Define std::size_t, el tipo entero sin signo estándar para tamaños e índices.
#include <cstddef>

// Módulo 4: Consulta Rápida de Clientes (Tabla Hash) y Búsqueda Binaria.
// Implementa una tabla hash con encadenamiento separado (listas enlazadas por bucket)
// para almacenar y consultar objetos Cliente de forma rápida.
class TablaHash {
private:
    // Nodo de la lista enlazada utilizada en cada cubeta (bucket) para resolver colisiones.
    struct NodoCliente {
        Cliente datos;          // Información completa del cliente almacenado.
        NodoCliente* siguiente; // Puntero al siguiente nodo en la misma cadena (o nullptr si es el último).

        // Constructor que inicializa el nodo con un Cliente y un puntero opcional al siguiente nodo.
        // explicit evita conversiones implícitas no deseadas desde Cliente.
        explicit NodoCliente(const Cliente& c, NodoCliente* sig = nullptr)
            : datos(c), siguiente(sig) {}
    };

    // Arreglo principal de cubetas; cada posición apunta al primer nodo de una lista enlazada.
    std::vector<NodoCliente*> tabla;
    // Cantidad total de clientes actualmente guardados en la tabla.
    std::size_t numElementos;
    // Contador acumulado de colisiones ocurridas al insertar elementos.
    std::size_t totalColisionesInsercion;

    // Convierte una clave textual (como el idCliente) en un índice válido dentro de 'tabla'.
    // 'const' indica que no modifica el estado de TablaHash.
    std::size_t funcionHash(const std::string& clave) const;

public:
    // Constructor: crea la tabla con 'capacidad' cubetas (101 por defecto; número primo ayuda a distribuir).
    // 'explicit' evita que un entero se convierta implícitamente en una TablaHash.
    explicit TablaHash(std::size_t capacidad = 101);

    // Destructor: libera toda la memoria dinámica de los nodos al destruirse el objeto.
    ~TablaHash();

    // Deshabilita el constructor de copia para evitar copias superficiales (shallow copy)
    // de punteros crudos que provocarían doble liberación de memoria.
    TablaHash(const TablaHash&) = delete;
    // Deshabilita el operador de asignación por copia por la misma razón de seguridad de memoria.
    TablaHash& operator=(const TablaHash&) = delete;

    // Inserta un nuevo cliente o actualiza sus datos si 'idCliente' ya existe.
    // Retorna true si hubo colisión en el bucket correspondiente, o false en caso contrario.
    bool insertar(const Cliente& cliente);

    // Busca un cliente por su 'idCliente' en tiempo promedio O(1) usando la función hash.
    // Retorna un puntero constante al Cliente si lo encuentra, o nullptr si no existe.
    const Cliente* buscarPorId(const std::string& idCliente) const;

    // Busca un cliente por su número de teléfono recorriendo las cubetas y cadenas
    // (búsqueda secundaria, ya que el hash principal se basa en el ID).
    // Retorna un puntero constante al Cliente si lo encuentra, o nullptr si no existe.
    const Cliente* buscarPorTelefono(const std::string& telefono) const;

    // Elimina de la tabla el cliente identificado por 'idCliente' y libera su nodo.
    // Retorna true si se encontró y eliminó, o false si no existía.
    bool eliminar(const std::string& idCliente);

    // Elimina todos los nodos dinámicos y reinicia los contadores de la tabla.
    void limpiar();

    // Devuelve el número actual de clientes almacenados.
    std::size_t tamano() const { return numElementos; }

    // Devuelve la cantidad total de cubetas (buckets) disponibles en la tabla.
    std::size_t capacidadBuckets() const { return tabla.size(); }

    // Devuelve el total acumulado de colisiones registradas durante las inserciones.
    std::size_t colisionesInsercion() const { return totalColisionesInsercion; }

    // Calcula y retorna el factor de carga de la tabla (usualmente numElementos / capacidadBuckets).
    double factorCarga() const;

    // Imprime métricas y estadísticas de control de calidad (QA) y colisiones de la tabla.
    void imprimirResumenQA() const;
};

// Realiza una búsqueda binaria iterativa (O(log n)) sobre un vector de Paquete
// ordenado de menor a mayor según su 'idSeguimiento'.
// Retorna el índice del elemento si encuentra 'idBuscado', o -1 si no está presente.
int busquedaBinariaPaquete(const std::vector<Paquete>& paquetesOrdenados, int idBuscado);

// Cierra la guarda de inclusión iniciada con #ifndef TABLAHASH_H.
#endif // TABLAHASH_H