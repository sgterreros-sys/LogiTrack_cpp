#include "../include/ArbolInventario.h"

// Implementar aqui las funciones de ArbolInventario
using namespace std;

// Constructor: al iniciar, el arbol esta vacio
ArbolInventario::ArbolInventario() {
    raiz = nullptr;
}

// Destructor: limpia la memoria cuando se destruye el arbol
ArbolInventario::~ArbolInventario() {
    liberarRec(raiz);
}

void ArbolInventario::liberarRec(Nodo* actual) {
    if (actual == nullptr) {
        return;
    }
    liberarRec(actual->izq);
    liberarRec(actual->der);
    delete actual;
}

// Imprime los datos principales de un paquete
void ArbolInventario::mostrarPaquete(Paquete p) {
    cout << "ID: " << p.idSeguimiento
         << " | Remitente: " << p.remitente
         << " | Destinatario: " << p.destinatario
         << " | Origen: " << p.ciudadOrigen
         << " | Destino: " << p.ciudadDestino
         << " | Estado: " << p.estado << endl;
}

// INSERTAR: menores a la izquierda, mayores a la derecha
Nodo* ArbolInventario::insertarRec(Nodo* actual, Paquete p) {
    if (actual == nullptr) {
        Nodo* nuevo = new Nodo();
        nuevo->paquete = p;
        nuevo->izq = nullptr;
        nuevo->der = nullptr;
        return nuevo;
    }

    if (p.idSeguimiento < actual->paquete.idSeguimiento) {
        actual->izq = insertarRec(actual->izq, p);
    } else if (p.idSeguimiento > actual->paquete.idSeguimiento) {
        actual->der = insertarRec(actual->der, p);
    }

    return actual;
}

bool ArbolInventario::insertar(Paquete p) {
    if (buscar(p.idSeguimiento) != nullptr) {
        return false; // Ya existe un paquete con ese ID
    }
    raiz = insertarRec(raiz, p);
    return true;
}

// BUSCAR por idSeguimiento
Nodo* ArbolInventario::buscarRec(Nodo* actual, int id) {
    if (actual == nullptr) {
        return nullptr;
    }
    if (actual->paquete.idSeguimiento == id) {
        return actual;
    }
    if (id < actual->paquete.idSeguimiento) {
        return buscarRec(actual->izq, id);
    } else {
        return buscarRec(actual->der, id);
    }
}

Paquete* ArbolInventario::buscar(int id) {
    Nodo* encontrado = buscarRec(raiz, id);
    if (encontrado == nullptr) {
        return nullptr;
    }
    return &(encontrado->paquete);
}

// Busca el nodo con el idSeguimiento mas pequeno (sirve al borrar un nodo con 2 hijos)
Nodo* ArbolInventario::buscarMenor(Nodo* actual) {
    while (actual != nullptr && actual->izq != nullptr) {
        actual = actual->izq;
    }
    return actual;
}

// ELIMINAR un paquete por idSeguimiento
Nodo* ArbolInventario::eliminarRec(Nodo* actual, int id, bool& borrado) {
    if (actual == nullptr) {
        return nullptr;
    }

    if (id < actual->paquete.idSeguimiento) {
        actual->izq = eliminarRec(actual->izq, id, borrado);
    } else if (id > actual->paquete.idSeguimiento) {
        actual->der = eliminarRec(actual->der, id, borrado);
    } else {
        borrado = true;

        // Caso 1: no tiene hijo izquierdo
        if (actual->izq == nullptr) {
            Nodo* temp = actual->der;
            delete actual;
            return temp;
        }

        // Caso 2: no tiene hijo derecho
        if (actual->der == nullptr) {
            Nodo* temp = actual->izq;
            delete actual;
            return temp;
        }

        // Caso 3: tiene dos hijos -> se cambia por el menor del lado derecho
        Nodo* sucesor = buscarMenor(actual->der);
        actual->paquete = sucesor->paquete;
        actual->der = eliminarRec(actual->der, sucesor->paquete.idSeguimiento, borrado);
    }

    return actual;
}

bool ArbolInventario::eliminar(int id) {
    bool borrado = false;
    raiz = eliminarRec(raiz, id, borrado);
    return borrado;
}

// IN-ORDEN: izquierda -> raiz -> derecha (muestra ordenado por ID)
void ArbolInventario::inOrdenRec(Nodo* actual) {
    if (actual == nullptr) {
        return;
    }
    inOrdenRec(actual->izq);
    mostrarPaquete(actual->paquete);
    inOrdenRec(actual->der);
}

void ArbolInventario::recorridoInOrden() {
    if (raiz == nullptr) {
        cout << "El arbol esta vacio." << endl;
        return;
    }
    inOrdenRec(raiz);
}

// PRE-ORDEN: raiz -> izquierda -> derecha
void ArbolInventario::preOrdenRec(Nodo* actual) {
    if (actual == nullptr) {
        return;
    }
    mostrarPaquete(actual->paquete);
    preOrdenRec(actual->izq);
    preOrdenRec(actual->der);
}

void ArbolInventario::recorridoPreOrden() {
    if (raiz == nullptr) {
        cout << "El arbol esta vacio." << endl;
        return;
    }
    preOrdenRec(raiz);
}

// POST-ORDEN: izquierda -> derecha -> raiz
void ArbolInventario::postOrdenRec(Nodo* actual) {
    if (actual == nullptr) {
        return;
    }
    postOrdenRec(actual->izq);
    postOrdenRec(actual->der);
    mostrarPaquete(actual->paquete);
}

void ArbolInventario::recorridoPostOrden() {
    if (raiz == nullptr) {
        cout << "El arbol esta vacio." << endl;
        return;
    }
    postOrdenRec(raiz);
}