#include "../include/ArbolInventario.h"

// Implementar aqui las funciones de ArbolInventario
using namespace std;

// Constructor: al iniciar, el arbol esta vacio
ArbolInventario::ArbolInventario() { 
    raiz = nullptr; // indica que aun no apunta a ningun lado del arbol
}

// Destructor: limpia la memoria cuando se destruye el arbol
ArbolInventario::~ArbolInventario() { 
    liberarRec(raiz); // borra todos los nodos desde la raiz
}

void ArbolInventario::liberarRec(Nodo* actual) {
    if (actual == nullptr) { //caso base si el nodo es nulo no hace nada y regresa
        return;
    }
    liberarRec(actual->izq); //libera el subarbol izquierdo
    liberarRec(actual->der); // libera el subarbol derecho
    delete actual; //libera la memoria del nodo actual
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
        Nodo* nuevo = new Nodo(); //crea un nuevo nodo
        nuevo->paquete = p; // guarda los datos del paquete 
        nuevo->izq = nullptr; //al ser nuevo aun no tiene hijo izquierdo
        nuevo->der = nullptr; // al ser nuevo aun no tiene hijo derecho 
        return nuevo; // devuelve el nuevo nodo para conectarlo al arbol  
    }

    // si el idseguimiento es menor que el nodo actual baja a la izquierda
    if (p.idSeguimiento < actual->paquete.idSeguimiento) {
        actual->izq = insertarRec(actual->izq, p);
    // si el idseguimiento es mayor que el nodo actual baja a la derecha
    } else if (p.idSeguimiento > actual->paquete.idSeguimiento) {
        actual->der = insertarRec(actual->der, p);
    }

    return actual; //devuelve el nodo actual sin perder los enlaces del arbol
}

//funcion publica pra insertar un paquete evita duplicados verificando si el id existe
bool ArbolInventario::insertar(Paquete p) {
    if (buscar(p.idSeguimiento) != nullptr) {
        return false; // Ya existe un paquete con ese ID
    }
    raiz = insertarRec(raiz, p);//actualiza la raiz 
    return true;
}

// BUSCAR por idSeguimiento
Nodo* ArbolInventario::buscarRec(Nodo* actual, int id) {
    if (actual == nullptr) { // no se encontro el id en esta rama
        return nullptr;
    }
    if (actual->paquete.idSeguimiento == id) { //se encontro el paquete buscaado 
        return actual;
    }
    if (id < actual->paquete.idSeguimiento) { //si id es mennor busca la izquierta
        return buscarRec(actual->izq, id);
    } else {
        return buscarRec(actual->der, id);// si id es mayor busca la derecha
    }
}
// funcion publica para buscar 
Paquete* ArbolInventario::buscar(int id) {
    Nodo* encontrado = buscarRec(raiz, id);
    if (encontrado == nullptr) {
        return nullptr; // no existe ningun paquete con ese id 
    }
    return &(encontrado->paquete); // devuelve la direccion del paquete encontrado 
}

// Busca el nodo con el idSeguimiento mas pequeno (sirve al borrar un nodo con 2 hijos)
Nodo* ArbolInventario::buscarMenor(Nodo* actual) {
    while (actual != nullptr && actual->izq != nullptr) {
        actual = actual->izq; //avanza siempre a la izquierta hasta el nodo mas pequeño 
    }
    return actual;
}

// ELIMINAR un paquete por idSeguimiento
Nodo* ArbolInventario::eliminarRec(Nodo* actual, int id, bool& borrado) {
    if (actual == nullptr) { //si llega a vacio el id no esta en el arbol
        return nullptr;
    }

    if (id < actual->paquete.idSeguimiento) { // busca el nodo a borrar por la izquierda 
        actual->izq = eliminarRec(actual->izq, id, borrado);
    } else if (id > actual->paquete.idSeguimiento) { // busca el nodo a borrar por la derecha
        actual->der = eliminarRec(actual->der, id, borrado);
    } else {
        borrado = true;

        // Caso 1: no tiene hijo izquierdo
        if (actual->izq == nullptr) {
            Nodo* temp = actual->der; //guarda el hijo derecho 
            delete actual; //libera la memoria del nodo eliminado 
            return temp; //conecta lo que quedo en lugar del nodo eliminado 
        }

        // Caso 2: no tiene hijo derecho
        if (actual->der == nullptr) { 
            Nodo* temp = actual->izq; //guarda el hijo izquierdo 
            delete actual; // libera la memoria del nodo eliminado 
            return temp; //conecta el hijo izquierdo en su lugar 
        }

        // Caso 3: tiene dos hijos -> se cambia por el menor del lado derecho
        Nodo* sucesor = buscarMenor(actual->der);
        actual->paquete = sucesor->paquete; //copia los datos del sucesor al nodo actual
        //elimina el nodo sucesor 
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