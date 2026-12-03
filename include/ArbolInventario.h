#ifndef ARBOLINVENTARIO_H
#define ARBOLINVENTARIO_H

// Modulo 1: Gestion de Inventario (Arboles)
#include <iostream>
#include "Paquete.h"

// Cada nodo del arbol guarda un Paquete y dos punteros: izquierda y derecha
struct Nodo {
    Paquete paquete;
    Nodo* izq;
    Nodo* der;
};

class ArbolInventario {
private:
    Nodo* raiz;

    // Funciones auxiliares para trabajar el arbol de forma recursiva
    Nodo* insertarRec(Nodo* actual, Paquete p);
    Nodo* buscarRec(Nodo* actual, int id);
    Nodo* buscarMenor(Nodo* actual);
    Nodo* eliminarRec(Nodo* actual, int id, bool& borrado);

    void inOrdenRec(Nodo* actual);
    void preOrdenRec(Nodo* actual);
    void postOrdenRec(Nodo* actual);
    void liberarRec(Nodo* actual);

    void mostrarPaquete(Paquete p);

public:
    ArbolInventario();
    ~ArbolInventario();

    // Operaciones principales del modulo
    bool insertar(Paquete p);
    Paquete* buscar(int id);
    bool eliminar(int id);

    // Recorridos del arbol
    void recorridoInOrden();
    void recorridoPreOrden();
    void recorridoPostOrden();
};

#endif