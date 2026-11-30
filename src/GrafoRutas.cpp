#include "../include/GrafoRutas.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>

GrafoRutas::GrafoRutas(int capacidadInicial) : numCiudades(0), capacidad(capacidadInicial > 0 ? capacidadInicial : 10) {
    ciudades = new NodoCiudad[capacidad];
    for (int i = 0; i < capacidad; ++i) {
        ciudades [i].nombre = "";
        ciudades [i].cabeza = nullptr;
    } 
}

GrafoRutas::~GrafoRutas() {
    for (int i = 0; i < numCiudades; ++i) {
        Arista* actual = ciudades[i].cabeza;
        while (actual != nullptr) {
            Arista* temp = actual;
            actual = actual->siguiente;
            delete temp;
        }
    }
    delete[] ciudades;
}

void GrafoRutas::redimencionar() {
    int nuevaCapacidad = capacidad * 2;
    NodoCiudad* nuevoArreglo = new NodoCiudad[nuevaCapacidad];
    for (int i =0; i < nuevaCapacidad; ++i) {
        if (i < numCiudades) {
            nuevoArreglo[i] = ciudades[i];
        }else {
            nuevoArreglo[i].nombre = "";
            nuevoArreglo[i].cabeza = nullptr;
        }
    }
    delete[] ciudades;
    ciudades = nuevoArreglo;
    capacidad = nuevaCapacidad;
}

int GrafoRutas:: buscarIndiceCiudad(const std::string& nombre) const {
    for (int i = 0; i < numCiudades; ++i) {
        if (ciudades[i].nombre == nombre) {
            return i; 
        }
    }
    return -1;
}

int GrafoRutas::agregarCiudad(const std::string& nombre) {
    int idx = buscarIndiceCiudad(nombre);
    if (idx != -1) {
        return idx;
    }
    if (numCiudades == capacidad) {
        redimencionar();
    }
    ciudades[numCiudades].nombre = nombre;
    ciudades[numCiudades].cabeza = nullptr;
    return numCiudades++;
}

void GrafoRutas::agregarRuta(const std::string& origen, const std::string& destino, double peso, bool bidireccional) {
    
}



// Implementar aqui las funciones de GrafoRutas
//hola