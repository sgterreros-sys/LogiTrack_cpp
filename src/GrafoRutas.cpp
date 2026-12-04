// ============================================================================
// ARCHIVO: src/GrafoRutas.cpp
// PROYECTO: LogiTrack C++ - Modulo 2 (Red de Rutas y Algoritmo de Dijkstra)
// PROPOSITO: Implementa un Grafo Ponderado mediante Listas de Adyacencia
//            usando memoria dinamica manual (sin STL como vector o map) para
//            modelar ciudades, carreteras, recorridos (BFS/DFS) y rutas optimas.
// ============================================================================

#include "../include/GrafoRutas.h" // Conecta con las declaraciones de la clase GrafoRutas y estructuras NodoCiudad/Arista
#include <iostream>                // Para imprimir mensajes, mapas, recorridos y errores en consola (cout / cerr)
#include <fstream>                 // Para leer archivos externos desde disco (std::ifstream al cargar el CSV)
#include <sstream>                 // Para partir cada linea del CSV por comas o punto y coma (std::stringstream)
#include <limits>                  // Para representar el valor "infinito" en Dijkstra (std::numeric_limits<double>::infinity())
#include <cstdlib>                 // Para convertir cadenas de texto a numeros decimales (std::strtod)


// ============================================================================
// ESTRUCTURA BASE DEL GRAFO
// Gestion de memoria dinamica, arreglo de ciudades y listas de adyacencia
// ============================================================================

// CONSTRUCTOR: Inicializa el grafo vacio reservando un bloque de memoria inicial.
// - Por que se usa memoria dinamica: No sabemos de antemano cuantas ciudades trae el CSV,
//   asi que empezamos con una capacidad inicial (por defecto 10) y crecemos si hace falta.
GrafoRutas::GrafoRutas(int capacidadInicial)
    : numCiudades(0), capacidad(capacidadInicial > 0 ? capacidadInicial : 10) {
    ciudades = new NodoCiudad[capacidad]; // Reserva el arreglo dinamico de vertices (ciudades)
    for (int i = 0; i < capacidad; ++i) {
        ciudades[i].nombre = "";          // Inicializa el nombre vacio para evitar basura en memoria
        ciudades[i].cabeza = nullptr;     // Inicializa la lista de carreteras vacia (puntero nulo)
    }
}

// DESTRUCTOR: Libera toda la memoria dinamica al destruir el objeto GrafoRutas.
// - Por que es obligatorio: Al usar 'new', C++ no limpia solo. Si no hacemos 'delete',
//   tendriamos fugas de memoria (memory leaks). Primero borramos cada lista enlazada de
//   aristas y al final borramos el arreglo principal de ciudades.
GrafoRutas::~GrafoRutas() {
    for (int i = 0; i < numCiudades; ++i) {
        Arista* actual = ciudades[i].cabeza; // Apunta al inicio de la lista de carreteras de la ciudad i
        while (actual != nullptr) {
            Arista* temp = actual;            // Guarda referencia al nodo actual antes de avanzar
            actual = actual->siguiente;       // Avanza al siguiente nodo de la lista
            delete temp;                      // Libera la memoria de la arista anterior
        }
    }
    delete[] ciudades;                        // Libera finalmente el arreglo dinamico de ciudades
}

// REDIMENCIONAR: Duplica la capacidad del arreglo de ciudades cuando se llena.
// - Por que se duplica (* 2): Es la estrategia estandar de arreglos dinamicos (amortizacion O(1)),
//   evitando tener que reservar memoria nueva en cada insercion individual.
void GrafoRutas::redimencionar() {
    int nuevaCapacidad = capacidad * 2;
    NodoCiudad* nuevoArreglo = new NodoCiudad[nuevaCapacidad]; // Crea un arreglo con el doble de espacio

    for (int i = 0; i < nuevaCapacidad; ++i) {
        if (i < numCiudades) {
            nuevoArreglo[i] = ciudades[i]; // Copia el nombre y el puntero 'cabeza' (no hace falta duplicar las aristas)
        } else {
            nuevoArreglo[i].nombre = "";   // Inicializa las casillas nuevas vacias
            nuevoArreglo[i].cabeza = nullptr;
        }
    }

    delete[] ciudades;       // Libera el arreglo viejo que ya quedo pequeno
    ciudades = nuevoArreglo; // Actualiza el puntero principal al nuevo arreglo ampliado
    capacidad = nuevaCapacidad;
}

// BUSCAR INDICE CIUDAD: Devuelve la posicion (0, 1, 2...) de una ciudad en el arreglo.
// - Por que devuelve un entero: Trabajar con indices enteros es mucho mas rapido y seguro
//   que comparar cadenas de texto repetidamente dentro de BFS, DFS y Dijkstra.
// - Devuelve -1 si la ciudad aun no existe en el grafo.
int GrafoRutas::buscarIndiceCiudad(const std::string& nombre) const {
    for (int i = 0; i < numCiudades; ++i) {
        if (ciudades[i].nombre == nombre) {
            return i; // Encontrada: retorna su indice
        }
    }
    return -1;        // No encontrada
}

// AGREGAR CIUDAD: Registra una ciudad nueva si no existe, o devuelve su indice si ya estaba.
// - Por que evita duplicados: Garantiza que cada ciudad sea un unico vertice en el grafo.
int GrafoRutas::agregarCiudad(const std::string& nombre) {
    int idx = buscarIndiceCiudad(nombre);
    if (idx != -1) {
        return idx; // Si ya existe, simplemente devuelve su indice actual
    }
    if (numCiudades == capacidad) {
        redimencionar(); // Si el arreglo llego al tope, lo ampliamos antes de insertar
    }
    ciudades[numCiudades].nombre = nombre;
    ciudades[numCiudades].cabeza = nullptr;
    return numCiudades++; // Guarda en la posicion 'numCiudades' y luego incrementa el contador
}


// ---- Funciones auxiliares internas (encapsuladas en namespace anonimo) ----
// - Por que van en 'namespace { ... }': Hace que estas funciones sean privadas a este archivo .cpp,
//   evitando conflictos de nombres con otros archivos del proyecto.
namespace {

// RECORTAR: Elimina espacios en blanco, tabulaciones y saltos de linea (\r, \n) al inicio y final.
// - Por que es vital: Los archivos CSV creados en Windows terminan cada linea con '\r\n'.
//   Sin esta limpieza, "Tegucigalpa\r" seria distinta de "Tegucigalpa" y fallarian las busquedas.
std::string recortar(const std::string& texto) {
    size_t inicio = 0;
    size_t fin = texto.size();
    while (inicio < fin && (texto[inicio] == ' ' || texto[inicio] == '\t' ||
                            texto[inicio] == '\r' || texto[inicio] == '\n')) {
        inicio++;
    }
    while (fin > inicio && (texto[fin - 1] == ' ' || texto[fin - 1] == '\t' ||
                            texto[fin - 1] == '\r' || texto[fin - 1] == '\n')) {
        fin--;
    }
    return texto.substr(inicio, fin - inicio);
}

// A NUMERO: Convierte un texto a numero decimal (double) de forma estricta.
// - Por que se usa strtod en vez de stod: strtod no lanza excepciones que cierren el programa
//   si una linea del CSV esta corrupta (por ejemplo "120km" falla porque *fin != '\0').
bool aNumero(const std::string& texto, double& resultado) {
    if (texto.empty()) return false;
    char* fin = nullptr;
    resultado = std::strtod(texto.c_str(), &fin); // 'fin' queda apuntando al primer caracter no numerico
    return *fin == '\0';                          // Solo es valido si leyo absolutamente toda la cadena
}

// AGREGAR ARISTA AL FINAL: Inserta una carretera nueva al final de la lista enlazada de una ciudad.
// - Por que al final y no al inicio: Preserva el orden exacto en que aparecen las rutas en el CSV
//   y ademas permite verificar en el mismo recorrido si la carretera ya existia (evita duplicados).
bool agregarAristaAlFinal(Arista*& cabeza, int destino, double peso) {
    Arista* actual = cabeza;
    Arista* ultimo = nullptr;

    // Recorre la lista buscando el final y comprobando que no exista ya una conexion al mismo destino
    while (actual != nullptr) {
        if (actual->destino == destino) {
            return false; // La carretera ya existia: no se duplica
        }
        ultimo = actual;
        actual = actual->siguiente;
    }

    // Crea el nuevo nodo arista en memoria dinamica
    Arista* nueva = new Arista;
    nueva->destino = destino;
    nueva->peso = peso;
    nueva->siguiente = nullptr;

    if (ultimo == nullptr) {
        cabeza = nueva;            // Si la ciudad no tenia carreteras, esta pasa a ser la primera
    } else {
        ultimo->siguiente = nueva; // Si ya tenia, se engancha despues de la ultima
    }
    return true;
}

} // Fin del namespace anonimo


// ============================================================================
// PARTE 1: CONSTRUCCION DEL MAPA, CARGA DESDE CSV Y RECORRIDOS (BFS Y DFS)
// Responsable: Angel Bonilla (Modulo 2 - Parte A)
// ============================================================================

// AGREGAR RUTA: Conecta dos ciudades mediante una carretera con distancia (peso).
// - Validaciones defensivas incluidas:
//   1. Rechaza nombres vacios.
//   2. Rechaza bucles (una ciudad conectada consigo misma).
//   3. Rechaza pesos negativos (requisito matematico indispensable para que Dijkstra funcione).
// - Parametro 'bidireccional': Si es true, crea ida y vuelta (grafo no dirigido).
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

    // Importante: Primero obtenemos ambos indices antes de insertar aristas, porque
    // agregarCiudad() puede llamar a redimencionar() y mover el arreglo en memoria.
    int idxOrigen = agregarCiudad(nombreOrigen);
    int idxDestino = agregarCiudad(nombreDestino);

    agregarAristaAlFinal(ciudades[idxOrigen].cabeza, idxDestino, peso);
    if (bidireccional) {
        agregarAristaAlFinal(ciudades[idxDestino].cabeza, idxOrigen, peso);
    }
}

// CARGAR DESDE CSV: Lee un archivo externo linea por linea y construye toda la red vial.
// - Caracteristicas clave para explicar en exposicion:
//   * Limpia el marcador BOM UTF-8 que agrega Excel automaticamente al guardar CSV.
//   * Detecta automaticamente si el archivo usa coma ',' o punto y coma ';' (Excel en espanol).
//   * Ignora la primera linea si es encabezado de texto (ej. "Origen,Destino,Distancia").
//   * Omite lineas mal formadas sin detener la carga del resto del mapa.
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

        // Limpieza de BOM UTF-8 (bytes invisibles EF BB BF al inicio del archivo en Windows/Excel)
        if (numLinea == 1 && linea.size() >= 3 &&
            (unsigned char)linea[0] == 0xEF && (unsigned char)linea[1] == 0xBB &&
            (unsigned char)linea[2] == 0xBF) {
            linea = linea.substr(3);
        }

        linea = recortar(linea);
        if (linea.empty()) continue; // Salta lineas en blanco

        // Autodeteccion de delimitador: si no hay comas pero si punto y coma, usa ';'
        char separador = (linea.find(',') == std::string::npos && linea.find(';') != std::string::npos) ? ';' : ',';

        // Extrae exactamente 3 columnas: [0]=Origen, [1]=Destino, [2]=Distancia
        std::string campos[3];
        int cantidadCampos = 0;
        std::stringstream ss(linea);
        std::string campo;
        while (std::getline(ss, campo, separador)) {
            if (cantidadCampos < 3) campos[cantidadCampos] = recortar(campo);
            cantidadCampos++;
        }

        // Valida formato y convierte la distancia a numero
        double distancia = 0;
        if (cantidadCampos != 3 || !aNumero(campos[2], distancia)) {
            if (numLinea == 1) continue; // Si falla la linea 1, es el encabezado y se salta silenciosamente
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

// RECORRIDO BFS (Breadth-First Search / Busqueda en Anchura):
// - Como funciona: Explora el mapa por niveles o "ondas" (primero vecinos directos, luego vecinos
//   de vecinos).
// - Estructura utilizada: Una COLA (FIFO - First In, First Out) implementada con un arreglo dinamico
//   y dos indices ('frente' y 'fondo').
// - Complejidad: O(V + E), donde V es el numero de ciudades y E el numero de carreteras.
void GrafoRutas::recorridoBFS(const std::string& inicio) const {
    int origen = buscarIndiceCiudad(recortar(inicio));
    if (origen == -1) {
        std::cout << "La ciudad \"" << inicio << "\" no existe en el mapa." << std::endl;
        return;
    }

    bool* visitado = new bool[numCiudades]; // Arreglo para no visitar dos veces la misma ciudad (evita ciclos infinitos)
    int* cola = new int[numCiudades];       // Cola FIFO; como maximo entran 'numCiudades' elementos
    for (int i = 0; i < numCiudades; ++i) visitado[i] = false;

    int frente = 0;                         // Indice por donde salen elementos de la cola
    int fondo = 0;                          // Indice por donde entran elementos a la cola
    visitado[origen] = true;                // Se marca visitado AL ENCOLAR para evitar duplicados en la cola
    cola[fondo++] = origen;

    std::cout << "BFS desde " << ciudades[origen].nombre << ": ";
    bool primero = true;
    while (frente < fondo) {
        int actual = cola[frente++];        // Extrae la ciudad mas antigua en la cola
        std::cout << (primero ? "" : " -> ") << ciudades[actual].nombre;
        primero = false;

        // Encola todas las ciudades vecinas que aun no han sido visitadas
        for (Arista* a = ciudades[actual].cabeza; a != nullptr; a = a->siguiente) {
            if (!visitado[a->destino]) {
                visitado[a->destino] = true;
                cola[fondo++] = a->destino;
            }
        }
    }
    std::cout << std::endl;

    delete[] cola;     // Libera la memoria temporal de la cola
    delete[] visitado; // Libera el arreglo de visitados
}

// RECORRIDO DFS (Depth-First Search / Busqueda en Profundidad):
// - Como funciona: Avanza por una ruta lo mas profundo posible hasta llegar a un callejon sin salida,
//   y luego retrocede (backtracking) para explorar ramas pendientes.
// - Estructura utilizada: Recursividad (usa la pila de llamadas del sistema, LIFO).
// - Complejidad: O(V + E).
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
    dfsRec(origen, visitado, primero); // Llama a la funcion recursiva auxiliar
    std::cout << std::endl;

    delete[] visitado;
}

// DFS REC: Funcion auxiliar recursiva que ejecuta la inmersion en profundidad.
void GrafoRutas::dfsRec(int v, bool* visitado, bool& primero) const {
    visitado[v] = true; // Marca la ciudad actual como visitada
    std::cout << (primero ? "" : " -> ") << ciudades[v].nombre;
    primero = false;

    // Por cada carretera saliente, si el destino no esta visitado, se sumerge recursivamente en el
    for (Arista* a = ciudades[v].cabeza; a != nullptr; a = a->siguiente) {
        if (!visitado[a->destino]) {
            dfsRec(a->destino, visitado, primero);
        }
    }
}

// MOSTRAR MAPA: Imprime en consola toda la lista de adyacencia (cada ciudad y sus carreteras con km).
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


// ============================================================================
// PARTE 2: ALGORITMO DE DIJKSTRA Y CALCULO DE RUTA OPTIMA
// (Modulo 2 - Parte B)
// ============================================================================

// CALCULAR RUTA OPTIMA (Algoritmo de Dijkstra):
// - Proposito: Encuentra el camino de menor distancia acumulada (peso total) entre 'origen' y 'destino'.
// - Por que BFS no sirve aqui: BFS cuenta cantidad de saltos/ciudades, mientras que Dijkstra
//   considera los kilometros (pesos) de cada carretera.
// - Estructuras auxiliares usadas (todas en memoria dinamica):
//   * dist[i]: Guarda la distancia minima conocida desde 'inicio' hasta la ciudad 'i'.
//   * previo[i]: Guarda el indice de la ciudad anterior para poder reconstruir el camino al final.
//   * visitado[i]: Marca las ciudades cuya distancia minima ya es definitiva.
// - Complejidad: O(V^2) con busqueda lineal del minimo (optimo y limpio sin depender de STL).
ResultadoDijkstra GrafoRutas::calcularRutaOptima(const std::string& origen, const std::string& destino) const {
    // Estructura de retorno inicializada por defecto como "no existe ruta"
    ResultadoDijkstra resultado{false, std::numeric_limits<double>::infinity(), nullptr, 0};

    // Busca los indices limpiando posibles espacios accidentales en los nombres
    int inicio = buscarIndiceCiudad(recortar(origen));
    int fin = buscarIndiceCiudad(recortar(destino));
    if (inicio == -1 || fin == -1 || numCiudades <= 0) {
        return resultado; // Si alguna ciudad no existe en el grafo, retorna sin ruta
    }

    const double INF = std::numeric_limits<double>::infinity();
    double* dist = new double[numCiudades];
    int* previo = new int[numCiudades];
    bool* visitado = new bool[numCiudades];

    // Paso 1 de Dijkstra: Inicializar todas las distancias en Infinito, previos en -1 y visitados en false
    for (int i = 0; i < numCiudades; ++i) {
        dist[i] = INF;
        previo[i] = -1;
        visitado[i] = false;
    }
    dist[inicio] = 0.0; // La distancia desde la ciudad de origen hasta si misma siempre es 0

    // Paso 2 de Dijkstra: Seleccionar iterativamente la ciudad no visitada con menor distancia acumulada
    for (int count = 0; count < numCiudades; ++count) {
        int u = -1;
        double menorDist = INF;

        // Busca el vertice 'u' no visitado con la distancia minima actual
        for (int i = 0; i < numCiudades; ++i) {
            if (!visitado[i] && dist[i] < menorDist) {
                menorDist = dist[i];
                u = i;
            }
        }

        // Si no hay mas nodos alcanzables o ya llegamos al destino 'fin', terminamos antes (optimizacion)
        if (u == -1 || dist[u] == INF || u == fin) {
            break;
        }

        visitado[u] = true; // Fija la distancia minima de 'u' como definitiva

        // Paso 3 de Dijkstra (Relajacion de aristas):
        // Revisa si pasar por 'u' ofrece un camino mas corto hacia sus vecinos 'v'
        Arista* arista = ciudades[u].cabeza;
        while (arista != nullptr) {
            int v = arista->destino;
            if (!visitado[v] && dist[u] + arista->peso < dist[v]) {
                dist[v] = dist[u] + arista->peso; // Actualiza la nueva mejor distancia hacia 'v'
                previo[v] = u;                    // Registra que llegamos a 'v' pasando por 'u'
            }
            arista = arista->siguiente;
        }
    }

    // Paso 4: Reconstruccion de la ruta desde 'fin' hacia atras usando el arreglo 'previo'
    if (dist[fin] != INF) {
        // Primero cuenta cuantas ciudades conforman el camino para reservar el arreglo exacto
        int pasos = 0;
        for (int actual = fin; actual != -1; actual = previo[actual]) {
            pasos++;
        }

        resultado.existeRuta = true;
        resultado.distanciaTotal = dist[fin];
        resultado.cantidadNodos = pasos;
        resultado.ruta = new std::string[pasos]; // Reserva arreglo dinamico con el tamano exacto de la ruta

        // Llena el arreglo de atras hacia adelante (de 'fin' a 'inicio') para que quede en orden correcto
        int idx = pasos - 1;
        for (int actual = fin; actual != -1; actual = previo[actual]) {
            resultado.ruta[idx--] = ciudades[actual].nombre;
        }
    }

    // Libera los tres arreglos auxiliares utilizados durante el calculo de Dijkstra
    delete[] dist;
    delete[] previo;
    delete[] visitado;

    return resultado;
}

// MOSTRAR RUTA OPTIMA: Ejecuta Dijkstra, imprime el recorrido paso a paso con su kilometraje
// y libera automaticamente la memoria del arreglo 'resultado.ruta'.
void GrafoRutas::mostrarRutaOptima(const std::string& origen, const std::string& destino) const {
    ResultadoDijkstra res = calcularRutaOptima(origen, destino);
    if (!res.existeRuta) {
        std::cout << "No existe ruta disponible entre '" << origen << "' y '" << destino << "'.\n";
        return;
    }

    std::cout << "Ruta optima (" << res.distanciaTotal << " km): ";
    for (int i = 0; i < res.cantidadNodos; ++i) {
        std::cout << res.ruta[i];
        if (i < res.cantidadNodos - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << "\n";

    liberarResultado(res); // Evita fuga de memoria tras mostrar el resultado
}

// LIBERAR RESULTADO: Libera la memoria dinamica del arreglo 'ruta' dentro de ResultadoDijkstra.
// - Por que existe: Quien llame a calcularRutaOptima() directamente necesita una funcion limpia
//   para liberar el arreglo dinamico cuando termine de usarlo.
void GrafoRutas::liberarResultado(ResultadoDijkstra& resultado) const {
    delete[] resultado.ruta;
    resultado.ruta = nullptr;
    resultado.cantidadNodos = 0;
}