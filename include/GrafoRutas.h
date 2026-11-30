#ifndef GRAFORUTAS_H
#define GRAFORUTAS_H
#include<string>
// Modulo 2: Red de Rutas y Dijkstra (Grafos)
//Representa una carretera hacia otra ciudadcon su distancia o costo
struct Arista {
    int destino;
    double peso;
    Arista* siguiente;
};

// Representa cada ciudad en el mapa
struct NodoCiudad {
    std:: string nombre;
    Arista* cabeza;
};

// Guarda las respuestas que devuelve Dijkstra
struct ResultadoDijkstra {
    bool existeRuta;
    double distanciaTotal;
    std:: string* ruta; 
    int cantidadNodos;
};
 
class GrafoRutas {
    private:
        NodoCiudad* ciudades;
        int numCiudades;
        int capacidad;

        void redimencionar();
        int buscarIndiceCiudad(const std::string& nombre) const;

        public:
        GrafoRutas(int capacidadInicial = 10);
        ~GrafoRutas();

// Funcion para construir el mapa
        int agregarCiudad(const std::string& nombre);
        void agregarRuta(const std::string& origen, const std::string& destino, double peso, bool bidireccional= true);
        bool cargarDesdeCSV(const std::string& rutaArchivo, bool bidireccional= true);

//Funciones para consultar el mapa
        ResultadoDijkstra calcularRutaOptima(const std::string& origen, const std::string& destino) const;
        void mostrarRutaOptima(const std::string& origen, const std::string& destino) const;
        void liberarResultado(ResultadoDijkstra& resultado) const;
};
#endif