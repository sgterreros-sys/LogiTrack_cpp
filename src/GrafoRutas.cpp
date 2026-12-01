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
    if (peso < 0.0) {
        std::cerr << "Advertencia" << "Peso negativo no permitido para Dijkstra. Ruta ignorada.  \n";
        return;
    }
    int u = agregarCiudad(origen);
    int v = agregarCiudad(destino);

    Arista* nuevaA = new Arista{v, peso, ciudades[u].cabeza};
    ciudades[u].cabeza = nuevaA;

    if (bidireccional) {
        Arista* nuevaB = new Arista{u, peso, ciudades[v].cabeza};
        ciudades[v].cabeza = nuevaB;
    }
}

bool GrafoRutas::cargarDesdeCSV(const std::string& rutaArchivo, bool bidireccional) {
    std::ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        std::cerr << "Error al abrir el archivo de mapa: " << rutaArchivo << "\n";
        return false;
    }

    auto trim = [](std::string s) {
        while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\r')) {
            s.erase(s.begin());
        }
        while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) {
            s.pop_back();
        }
        return s;
    };

    std::string linea;
    bool primeraLinea = true;
    while (std::getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (trim(linea).empty()) {
            continue;
        }
        if (primeraLinea) {
            primeraLinea = false;
            if (linea.find("origen") != std::string::npos) {
                continue;
            }
        }

        std::stringstream ss(linea);
        std::string origen, destino, pesoStr;
        if (std::getline(ss, origen, ',') &&
            std::getline(ss, destino, ',') &&
            std::getline(ss, pesoStr)) {
            origen = trim(origen);
            destino = trim(destino);
            pesoStr = trim(pesoStr);
            try {
                double peso = std::stod(pesoStr);
                agregarRuta(origen, destino, peso, bidireccional);
            } catch (const std::exception&) {
                std::cerr << "Peso invalido en linea CSV: " << linea << "\n";
            }
        }
    }

    return true;
}

ResultadoDijkstra GrafoRutas::calcularRutaOptima(const std::string& origen, const std::string& destino) const {
    ResultadoDijkstra resultado{false, std::numeric_limits<double>::infinity(), nullptr, 0};

    int inicio = buscarIndiceCiudad(origen);
    int fin = buscarIndiceCiudad(destino);
    if (inicio == -1 || fin == -1 || numCiudades <= 0) {
        return resultado;
    }

    const double INF = std::numeric_limits<double>::infinity();
    double* dist = new double[numCiudades];
    int* previo = new int[numCiudades];
    bool* visitado = new bool[numCiudades];

    for (int i = 0; i < numCiudades; ++i) {
        dist[i] = INF;
        previo[i] = -1;
        visitado[i] = false;
    }
    dist[inicio] = 0.0;

    for (int count = 0; count < numCiudades; ++count) {
        int u = -1;
        double menorDist = INF;

        for (int i = 0; i < numCiudades; ++i) {
            if (!visitado[i] && dist[i] < menorDist) {
                menorDist = dist[i];
                u = i;
            }
        }

        if (u == -1 || dist[u] == INF || u == fin) {
            break;
        }

        visitado[u] = true;

        Arista* arista = ciudades[u].cabeza;
        while (arista != nullptr) {
            int v = arista->destino;
            if (!visitado[v] && dist[u] + arista->peso < dist[v]) {
                dist[v] = dist[u] + arista->peso;
                previo[v] = u;
            }
            arista = arista->siguiente;
        }
    }

    if (dist[fin] != INF) {
        int pasos = 0;
        for (int actual = fin; actual != -1; actual = previo[actual]) {
            pasos++;
        }

        resultado.existeRuta = true;
        resultado.distanciaTotal = dist[fin];
        resultado.cantidadNodos = pasos;
        resultado.ruta = new std::string[pasos];

        int idx = pasos - 1;
        for (int actual = fin; actual != -1; actual = previo[actual]) {
            resultado.ruta[idx--] = ciudades[actual].nombre;
        }
    }

    delete[] dist;
    delete[] previo;
    delete[] visitado;

    return resultado;
}

void GrafoRutas::mostrarRutaOptima(const std::string& origen, const std::string& destino) const {
    ResultadoDijkstra res = calcularRutaOptima(origen, destino);
    if (!res.existeRuta) {
        std::cout << "No existe ruta disponible entre '" << origen << "' y '" << destino << "'.\n";
        return;
    }

    std::cout << "Ruta optima (" << res.distanciaTotal << "): ";
    for (int i = 0; i < res.cantidadNodos; ++i) {
        std::cout << res.ruta[i];
        if (i < res.cantidadNodos - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << "\n";

    liberarResultado(res);
}

void GrafoRutas::liberarResultado(ResultadoDijkstra& resultado) const {
    delete[] resultado.ruta;
    resultado.ruta = nullptr;
    resultado.cantidadNodos = 0;
}