#include "../include/GrafoRutas.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <cstdlib>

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

// ============================================================================
// [Angel Bonilla - Modulo 2 Parte A] Construccion del mapa, carga CSV, BFS y DFS
// ============================================================================

// ---- Funciones auxiliares (solo se usan dentro de este archivo) ----
namespace {

// Quita espacios, tabuladores y el '\r' que dejan los .csv hechos en Windows.
std::string recortar(const std::string& texto) {
    size_t inicio = 0;
    size_t fin = texto.size();
    while (inicio < fin && (texto[inicio] == ' ' || texto[inicio] == '\t' ||
                            texto[inicio] == '\r' || texto[inicio] == '\n')) inicio++;
    while (fin > inicio && (texto[fin - 1] == ' ' || texto[fin - 1] == '\t' ||
                            texto[fin - 1] == '\r' || texto[fin - 1] == '\n')) fin--;
    return texto.substr(inicio, fin - inicio);
}

// Convierte texto a numero. Devuelve false si no es un numero completo ("12abc" falla).
bool aNumero(const std::string& texto, double& resultado) {
    if (texto.empty()) return false;
    char* fin = nullptr;
    resultado = std::strtod(texto.c_str(), &fin);
    return *fin == '\0';
}

// Agrega una arista AL FINAL de la lista de 'cabeza' (asi se respeta el orden del CSV).
// Devuelve false si ya existia una carretera hacia 'destino' (no se duplica).
bool agregarAristaAlFinal(Arista*& cabeza, int destino, double peso) {
    Arista* actual = cabeza;
    Arista* ultimo = nullptr;
    while (actual != nullptr) {
        if (actual->destino == destino) {
            return false;
        }
        ultimo = actual;
        actual = actual->siguiente;
    }
    Arista* nueva = new Arista;
    nueva->destino = destino;
    nueva->peso = peso;
    nueva->siguiente = nullptr;
    if (ultimo == nullptr) {
        cabeza = nueva;          // la lista estaba vacia
    } else {
        ultimo->siguiente = nueva;
    }
    return true;
}

}  // namespace

// Conecta dos ciudades. Si alguna no existe todavia, la crea.
// No acepta: peso negativo (Dijkstra lo necesita no negativo), ni una carretera
// de una ciudad hacia ella misma, ni nombres vacios. Una carretera repetida se ignora.
void GrafoRutas::agregarRuta(const std::string& origen, const std::string& destino, double peso, bool bidireccional) {
    std::string nombreOrigen = recortar(origen);
    std::string nombreDestino = recortar(destino);

    if (nombreOrigen.empty() || nombreDestino.empty()) {
        std::cerr << "[Grafo] Ruta ignorada: falta el nombre de una ciudad." << std::endl;
        return;
    }
    if (nombreOrigen == nombreDestino) {
        std::cerr << "[Grafo] Ruta ignorada: " << nombreOrigen << " no puede unirse consigo misma." << std::endl;
        return;
    }
    if (peso < 0) {
        std::cerr << "[Grafo] Ruta ignorada " << nombreOrigen << " -> " << nombreDestino
                  << ": la distancia no puede ser negativa." << std::endl;
        return;
    }

    // Primero se crean/buscan las dos ciudades y se guardan SOLO los indices:
    // agregarCiudad puede redimensionar el arreglo y los punteros viejos dejarian de servir.
    int idxOrigen = agregarCiudad(nombreOrigen);
    int idxDestino = agregarCiudad(nombreDestino);

    agregarAristaAlFinal(ciudades[idxOrigen].cabeza, idxDestino, peso);
    if (bidireccional) {
        agregarAristaAlFinal(ciudades[idxDestino].cabeza, idxOrigen, peso);
    }
}

// Lee un .csv con una carretera por linea:  origen,destino,distancia
// - El encabezado (primera linea) es opcional.
// - Acepta coma o punto y coma como separador (Excel en espanol usa ";").
// - Ignora lineas vacias; las lineas con error se avisan y se omiten.
// Devuelve true si se pudo abrir el archivo y se cargo al menos una carretera.
bool GrafoRutas::cargarDesdeCSV(const std::string& rutaArchivo, bool bidireccional) {
    std::ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) {
        std::cerr << "[Grafo] No se pudo abrir el archivo: " << rutaArchivo << std::endl;
        return false;
    }

    std::string linea;
    int numLinea = 0;
    int cargadas = 0;

    while (std::getline(archivo, linea)) {
        numLinea++;

        // Excel con "CSV UTF-8" agrega 3 bytes invisibles (BOM) al inicio del archivo
        if (numLinea == 1 && linea.size() >= 3 &&
            (unsigned char)linea[0] == 0xEF && (unsigned char)linea[1] == 0xBB &&
            (unsigned char)linea[2] == 0xBF) {
            linea = linea.substr(3);
        }

        linea = recortar(linea);
        if (linea.empty()) continue;

        char separador = (linea.find(',') == std::string::npos && linea.find(';') != std::string::npos) ? ';' : ',';

        std::string campos[3];
        int cantidadCampos = 0;
        std::stringstream ss(linea);
        std::string campo;
        while (std::getline(ss, campo, separador)) {
            if (cantidadCampos < 3) campos[cantidadCampos] = recortar(campo);
            cantidadCampos++;
        }

        double distancia = 0;
        if (cantidadCampos != 3 || !aNumero(campos[2], distancia)) {
            if (numLinea == 1) continue;     // lo mas probable es que sea el encabezado
            std::cerr << "[Grafo] Linea " << numLinea << " invalida (se omite): \"" << linea << "\"" << std::endl;
            continue;
        }
        if (campos[0].empty() || campos[1].empty() || campos[0] == campos[1] || distancia < 0) {
            std::cerr << "[Grafo] Linea " << numLinea << " con datos no validos (se omite): \"" << linea << "\"" << std::endl;
            continue;
        }

        agregarRuta(campos[0], campos[1], distancia, bidireccional);
        cargadas++;
    }

    if (cargadas == 0) {
        std::cerr << "[Grafo] El archivo no tenia ninguna carretera valida: " << rutaArchivo << std::endl;
        return false;
    }
    return true;
}

// ---- Recorrido en anchura (BFS) ----
// Visita primero las ciudades mas cercanas al inicio, por niveles.
// Se usa una COLA (FIFO): la primera ciudad descubierta es la primera en procesarse.
void GrafoRutas::recorridoBFS(const std::string& inicio) const {
    int origen = buscarIndiceCiudad(recortar(inicio));
    if (origen == -1) {
        std::cout << "La ciudad \"" << inicio << "\" no existe en el mapa." << std::endl;
        return;
    }

    bool* visitado = new bool[numCiudades];
    int* cola = new int[numCiudades];     // cada ciudad entra a la cola una sola vez
    for (int i = 0; i < numCiudades; ++i) visitado[i] = false;

    int frente = 0;                       // de donde se saca
    int fondo = 0;                        // donde se mete
    visitado[origen] = true;              // se marca al ENCOLAR para no encolarla dos veces
    cola[fondo++] = origen;

    std::cout << "BFS desde " << ciudades[origen].nombre << ": ";
    bool primero = true;
    while (frente < fondo) {
        int actual = cola[frente++];
        std::cout << (primero ? "" : " -> ") << ciudades[actual].nombre;
        primero = false;

        for (Arista* a = ciudades[actual].cabeza; a != nullptr; a = a->siguiente) {
            if (!visitado[a->destino]) {
                visitado[a->destino] = true;
                cola[fondo++] = a->destino;
            }
        }
    }
    std::cout << std::endl;

    delete[] cola;
    delete[] visitado;
}

// ---- Recorrido en profundidad (DFS) ----
// Se va lo mas profundo posible por un camino y retrocede cuando ya no hay mas.
// Es recursivo: la pila de llamadas hace el trabajo de la pila (LIFO).
void GrafoRutas::recorridoDFS(const std::string& inicio) const {
    int origen = buscarIndiceCiudad(recortar(inicio));
    if (origen == -1) {
        std::cout << "La ciudad \"" << inicio << "\" no existe en el mapa." << std::endl;
        return;
    }

    bool* visitado = new bool[numCiudades];
    for (int i = 0; i < numCiudades; ++i) visitado[i] = false;

    std::cout << "DFS desde " << ciudades[origen].nombre << ": ";
    bool primero = true;
    dfsRec(origen, visitado, primero);
    std::cout << std::endl;

    delete[] visitado;
}

void GrafoRutas::dfsRec(int v, bool* visitado, bool& primero) const {
    visitado[v] = true;
    std::cout << (primero ? "" : " -> ") << ciudades[v].nombre;
    primero = false;

    for (Arista* a = ciudades[v].cabeza; a != nullptr; a = a->siguiente) {
        if (!visitado[a->destino]) {      // si todas ya fueron visitadas, la funcion termina y retrocede
            dfsRec(a->destino, visitado, primero);
        }
    }
}

// ---- Vista del mapa ----
void GrafoRutas::mostrarMapa() const {
    std::cout << "Ciudades registradas: " << numCiudades << std::endl;
    for (int i = 0; i < numCiudades; ++i) {
        std::cout << "  " << ciudades[i].nombre << " ->";
        if (ciudades[i].cabeza == nullptr) {
            std::cout << " (sin carreteras)";
        }
        bool primera = true;
        for (Arista* a = ciudades[i].cabeza; a != nullptr; a = a->siguiente) {
            std::cout << (primera ? " " : ", ") << ciudades[a->destino].nombre << " (" << a->peso << " km)";
            primera = false;
        }
        std::cout << std::endl;
    }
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
