#ifndef GRAFORUTAS_H
#define GRAFORUTAS_H

#include <string>

// ============================================================================
// ESTRUCTURA BASE: NODOS Y ARISTAS DEL GRAFO
// ============================================================================
// Se usa una lista de adyacencia basada en arreglos dinamicos y listas enlazadas porque el mapa de rutas es disperso:
// cada ciudad conecta solo con unas pocas rutas cercanas, ahorrando memoria frente a una matriz.
struct Arista {
    int destino;                // Indice de la ciudad destino dentro del arreglo de ciudades.
    double peso;                // Distancia o costo operativo entre ciudades (no negativo para Dijkstra).
    Arista* siguiente;          // Puntero a la siguiente arista en la lista de adyacencia de la ciudad.
};

// Representa cada ciudad o centro de distribucion dentro del grafo ponderado.
struct NodoCiudad {
    std::string nombre;         // Nombre de la ciudad o centro de distribucion.
    Arista* cabeza;             // Inicio de la lista enlazada de carreteras que salen de esta ciudad.
};

// ============================================================================
// PARTE 2 (ESTRUCTURA DE SALIDA): RESULTADO DEL ALGORITMO DE DIJKSTRA
// ============================================================================
// Encapsula el calculo del camino de menor costo acumulado en un grafo con pesos no negativos y separa los datos del resultado de su presentacion.
// Estructura de salida para devolver el camino minimo encontrado y su costo total sin acoplar el calculo a la impresion en consola.
struct ResultadoDijkstra {
    bool existeRuta;            // Indica si se encontro un camino valido entre origen y destino.
    double distanciaTotal;      // Suma total de la distancia o costo de la ruta optima.
    std::string* ruta;          // Arreglo dinamico con los nombres de las ciudades en orden de recorrido.
    int cantidadNodos;          // Cantidad de ciudades que forman la ruta optima.
};

// Clase principal que administra el grafo ponderado, los recorridos base y la resolucion de rutas optimas.
class GrafoRutas {
private:
    // --- Estado interno y gestion de memoria (Estructura Base) ---
    // Se usa un arreglo dinamico de nodos para acceder por indice en O(1) y crecer bajo demanda sin fijar un limite rigido de ciudades.
    NodoCiudad* ciudades;       // Arreglo dinamico de ciudades (nodos) en el mapa de rutas.
    int numCiudades;            // Cantidad actual de ciudades registradas.
    int capacidad;              // Capacidad maxima actual del arreglo dinamico de ciudades.

    // Duplica la capacidad del arreglo de ciudades cuando se llena, evitando fallos por desbordamiento y amortizando el costo de copia.
    void redimencionar();
    // Traduce el nombre de una ciudad a su indice interno o devuelve -1 si no existe, permite validar entradas y enlazar aristas por indice.
    int buscarIndiceCiudad(const std::string& nombre) const;

    // --- Auxiliar privado Parte 1 (Angel Bonilla) ---
    // Funcion auxiliar recursiva del recorrido DFS: avanza por una rama hasta el fondo usando la pila de llamadas y marca visitados para evitar ciclos.
    void dfsRec(int v, bool* visitado, bool& primero) const;

public:
    // --- Ciclo de vida (Estructura Base) ---
    // Constructor: inicializa el arreglo dinamico y el estado vacio del grafo.
    GrafoRutas(int capacidadInicial = 10);
    // Destructor: libera toda la memoria dinamica (listas de aristas y arreglo de ciudades) para evitar fugas de memoria al destruir el objeto.
    ~GrafoRutas();
    // Agrega una ciudad si aun no existe y devuelve su indice; evita duplicados en el grafo.
    int agregarCiudad(const std::string& nombre);

    // ========================================================================
    // PARTE 1: CONSTRUCCION DEL MAPA, CARGA CSV Y RECORRIDOS (Angel Bonilla)
    // ========================================================================
    // Conecta dos ciudades con su distancia; si es bidireccional, agrega la ruta en ambos sentidos (ida y vuelta).
    // Rechaza nombres vacios, una ciudad unida consigo misma y distancias negativas (Dijkstra no las admite).
    void agregarRuta(const std::string& origen, const std::string& destino, double peso, bool bidireccional = true);
    // Carga el mapa desde un .CSV con el formato: origen,destino,distancia (acepta coma o punto y coma).
    // Omite las lineas invalidas sin detener la carga; devuelve true solo si cargo al menos una ruta.
    bool cargarDesdeCSV(const std::string& rutaArchivo, bool bidireccional = true);

    // Recorrido en anchura (BFS): visita primero las ciudades mas cercanas, por niveles. Usa una COLA (FIFO). Complejidad O(V + E).
    void recorridoBFS(const std::string& inicio) const;
    // Recorrido en profundidad (DFS): sigue un camino hasta el fondo y luego retrocede. Usa RECURSIVIDAD (dfsRec). Complejidad O(V + E).
    void recorridoDFS(const std::string& inicio) const;
    // Imprime cada ciudad con sus carreteras y distancias para verificar que el grafo se construyo bien.
    void mostrarMapa() const;

    // ========================================================================
    // PARTE 2: ALGORITMO DE DIJKSTRA Y CONSULTA DE RUTAS OPTIMAS
    // ========================================================================
    // Aplica el algoritmo de Dijkstra entre dos ciudades para obtener la ruta de menor costo acumulado y devuelve un ResultadoDijkstra estructurado.
    ResultadoDijkstra calcularRutaOptima(const std::string& origen, const std::string& destino) const;
    // Imprime en consola la ruta optima y su distancia total de forma legible para el usuario o para pruebas en terminal.
    void mostrarRutaOptima(const std::string& origen, const std::string& destino) const;
    // Libera el arreglo dinamico de nombres dentro de ResultadoDijkstra, manteniendo la responsabilidad de memoria bien controlada.
    void liberarResultado(ResultadoDijkstra& resultado) const;
};

#endif