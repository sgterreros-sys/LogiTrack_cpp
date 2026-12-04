#ifndef ARBOLINVENTARIO_H
#define ARBOLINVENTARIO_H

// Modulo 1: Gestion de Inventario (Arboles)
#include <iostream>
#include "Paquete.h"

// Cada nodo del arbol guarda un Paquete y dos punteros: izquierda y derecha
struct Nodo {
    Paquete paquete; //datos del paquete 
    Nodo* izq; //puntero al hijo izquierdo
    Nodo* der; //puntero al hijo derecho
};
// inventario usando un ABB
class ArbolInventario {
private:
    Nodo* raiz; //puntero al nodo principal

    // Funciones auxiliares para trabajar el arbol de forma recursiva
    Nodo* insertarRec(Nodo* actual, Paquete p); //insertar un paquete en el arbol
    Nodo* buscarRec(Nodo* actual, int id); //recorre de izquierda a derecha buscando un paquete por idseguimiento
    Nodo* buscarMenor(Nodo* actual);// encuentra el id mas pequeño
    Nodo* eliminarRec(Nodo* actual, int id, bool& borrado);// busca y elimina el nodo manteniendo el orden del arbol 

    void inOrdenRec(Nodo* actual);//recorre del arbol de izquierda a derecha mostrando los paquetes en orden 
    void preOrdenRec(Nodo* actual);// recorre el arbol mostrando primero la raiz y luego los hijos 
    void postOrdenRec(Nodo* actual);// recorre el arbol mostrando primero los hijos y luego la raiz 
    void liberarRec(Nodo* actual);// libera la memoria de los nodos del arbol

    void mostrarPaquete(Paquete p); //imprime la infromacion de un paquete 

public:
    ArbolInventario();// costructor
    ~ArbolInventario();// destructor

    // Operaciones principales del modulo
    bool insertar(Paquete p); // inserta un paquete nuevo por idseguimineto
    Paquete* buscar(int id); // busca un paquete por idseguimiento
    bool eliminar(int id); // elimina un paquete por idseguimiento

    // Recorridos del arbol
    void recorridoInOrden(); // muestra paquetes en orden ascendente por idseguimiento
    void recorridoPreOrden(); // muestra paquetes en pre-orden
    void recorridoPostOrden(); // muestra paquetes en post-orden
};

#endif