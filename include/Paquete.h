// #ifndef, #define y #endif son "guardas de inclusión".
// Evitan que el compilador duplique este archivo si varios módulos (.cpp) lo importan al mismo tiempo.
#ifndef PAQUETE_H
#define PAQUETE_H

// Se incluye <string> para poder usar cadenas de texto (std::string) en nombres, ciudades y fechas.
#include <string>

// Estructura principal del sistema. Representa cada envío registrado.
// Se usa en el Módulo 1 (Árboles) y en el Módulo 3 (Ordenación).
struct Paquete 
{
    int idSeguimiento;          // Identificador único; sirve como clave para buscar en el Árbol (ABB/AVL).
    std::string remitente;      // Nombre de quien envía el paquete.
    std::string destinatario;   // Nombre de quien recibe el paquete.
    std::string ciudadOrigen;   // Ciudad de salida (conecta con los nodos del Grafo).
    std::string ciudadDestino;  // Ciudad de llegada (conecta con los nodos del Grafo).
    double peso;                // Peso en kilogramos (se usa decimal 'double' para precisión y para ordenar).
    int prioridad;              // Nivel de urgencia: 1 = Alta, 2 = Media, 3 = Baja (criterio de ordenación).
    std::string fecha;          // Fecha de registro en formato YYYY-MM-DD (permite ordenar cronológicamente).
    std::string estado;         // Estado actual: "En transito", "Entregado" o "Pendiente".
};

// Estructura para el Módulo 4 (Consultas Rápidas de Clientes).
struct Cliente 
{
    std::string idCliente;      // Cédula o ID único; funciona como clave en la Tabla Hash para búsqueda O(1).
    std::string nombre;         // Nombre completo del cliente.
    std::string telefono;       // Número de contacto (segundo criterio de búsqueda).
    std::string ciudad;         // Ciudad de residencia del cliente.
};

// Estructura auxiliar para el Módulo 2 (Red de Distribución y Rutas).
struct Ruta 
{
    std::string origen;         // Nodo de salida en el Grafo.
    std::string destino;        // Nodo de llegada en el Grafo.
    double distanciaKm;         // Peso o costo de la arista (usado por el algoritmo de Dijkstra).
};

#endif // PAQUETE_H