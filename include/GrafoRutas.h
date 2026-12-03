#ifndef GRAFORUTAS_H
#define GRAFORUTAS_H
#include<string>

// Red de Rutas y Dijkstra (Grafos)
//Representa una carretera hacia otra ciudad con su distancia o costo
struct Arista {            
    int destino;                // Indice de la ciudad destino dentro del areglo de ciudades.
    double peso;                // Distancia o costo operativo entre ciudades (peso no negativo para Dijkstra).
    Arista* siguiente;          // Puntero a la siguiente arista en la lista de abyacencia de la ciudad.
};

// Representa cada ciudad o centro de distribución dentro del Grafo poderado.
struct NodoCiudad {
    std:: string nombre;        // Nombre de la ciudad o centro de distribución.
    Arista* cabeza;             // Inicio de la lista enlazada de carreteras que salen de esta ciudad.
};

// Guarda las respuestas de calcular la ruta mas corta con el algoritmo de Dijkstra.
struct ResultadoDijkstra {
    bool existeRuta;             // Indica si se encontro un camino valido entre origen y destino.
    double distanciaTotal;       // Suma total de la distancia o costo de la ruta optima.
    std:: string* ruta;          // Arreglo dinamico con los nombres de las ciudades en orden de recorrido.
    int cantidadNodos;           // Cantidad de ciudades que forman la ruta optima.
};    
 
// Clase principal del modulo 2 gestiona el grafo ponderado y el calculo de rutas con Dijkstra.
class GrafoRutas {
    private:                      // Guarda los datos internos del grafo
        NodoCiudad* ciudades;     // Arreglo dinamico de ciudades (nodos) en el mapa de rutas.
        int numCiudades;          // Cantidad actual de ciudades registradas.
        int capacidad;            // Capacidad maxima actual del arreglo dinamico de ciudades.

        void redimencionar();     // Duplica la capacidad del arreglo de ciudades cuando se llena.
        int buscarIndiceCiudad(const std::string& nombre) const;    // Devuelve el indice de una ciudad o -1 si no existe.
        void dfsRec(int v, bool* visitado, bool& primero) const;    // [Angel] Parte recursiva del recorrido DFS.

        public:                   // Carga datos y calcular/mostrar rutas con Dijkstra.
        GrafoRutas(int capacidadInicial = 10);   // Constructor: Inicializa el arreglo dinamico de ciudades.
        ~GrafoRutas();                           // Destructor: Libera toda la memoria dinamica del grafo.

// Funcion para construir el mapa
        int agregarCiudad(const std::string& nombre);   // Agrega una ciudad si no existe y devuelve su indice.
        void agregarRuta(const std::string& origen, const std::string& destino, double peso, bool bidireccional= true); // Conecta dos ciudades con su distancia.
        bool cargarDesdeCSV(const std::string& rutaArchivo, bool bidireccional= true);     // Carga ciudades y distancias desde un archivo .CSV.

// [Angel] Recorridos y vista del mapa (imprimen en consola)
        void recorridoBFS(const std::string& inicio) const;   // Recorrido en anchura (por niveles, usa una cola).
        void recorridoDFS(const std::string& inicio) const;   // Recorrido en profundidad (recursivo).
        void mostrarMapa() const;                             // Imprime cada ciudad con sus carreteras.

//Funciones para consultar el mapa
        ResultadoDijkstra calcularRutaOptima(const std::string& origen, const std::string& destino) const;   // Aplica Dijkstra entre dos ciudades.
        void mostrarRutaOptima(const std::string& origen, const std::string& destino) const;                 // Imprime en consola la ruta optima y su distancia.
        void liberarResultado(ResultadoDijkstra& resultado) const;                                           // Libera el arreglo dinamico de la ruta calculada.
};
#endif
