// Conectamos este archivo .cpp con su declaración en la carpeta include/
#include "../include/GestorCSV.h"
// <fstream> (File Stream): librería estándar necesaria para abrir y leer archivos físicos (.csv o .txt).
#include <fstream>
// <sstream> (String Stream): permite tomar una línea entera de texto y partirla en pedazos usando la coma ','.
#include <sstream>
// <iostream>: necesaria para mostrar mensajes de confirmación o error en la consola (std::cout / std::cerr).
#include <iostream>

std::vector<Paquete> GestorCSV::cargarPaquetes(const std::string& rutaArchivo) 
{
    // Vector dinámico donde almacenaremos todos los paquetes leídos del archivo.
    std::vector<Paquete> lista;
    
    // Intentamos abrir el archivo ubicado en 'rutaArchivo' en modo lectura.
    std::ifstream archivo(rutaArchivo);

    // Validación de seguridad: si el archivo no existe o la ruta está mal, avisamos y salimos sin que el programa colapse.
    if (!archivo.is_open()) 
    {
        std::cerr << "[Error] No se pudo abrir el archivo: " << rutaArchivo << "\n";
        return lista;
    }

    std::string linea;
    // Leemos y descartamos la primera línea del CSV porque contiene los títulos de las columnas (ID,Remitente,etc.).
    std::getline(archivo, linea);

    // Ciclo que lee el archivo línea por línea hasta llegar al final (EOF).
    while (std::getline(archivo, linea)) {
        // Si hay una línea vacía al final del archivo, la saltamos para evitar errores de conversión.
        if (linea.empty()) continue;

        // Convertimos la línea de texto en un flujo (stream) para poder separar cada campo por comas.
        std::stringstream ss(linea);
        std::string dato; // Variable temporal para guardar datos numéricos antes de convertirlos.
        Paquete p;        // Objeto temporal donde armaremos los datos de una fila.

        // Bloque try-catch: protege el programa si una fila del CSV tiene texto donde debería haber un número.
        try {
            // std::getline(ss, variable, ',') lee caracteres hasta encontrar una coma.
            // std::stoi convierte texto a entero (String to Int).
            std::getline(ss, dato, ','); p.idSeguimiento = std::stoi(dato);
            
            // Los campos de texto se guardan directamente en el struct Paquete.
            std::getline(ss, p.remitente, ',');
            std::getline(ss, p.destinatario, ',');
            std::getline(ss, p.ciudadOrigen, ',');
            std::getline(ss, p.ciudadDestino, ',');
            
            // std::stod convierte texto a decimal (String to Double).
            std::getline(ss, dato, ','); p.peso = std::stod(dato);
            std::getline(ss, dato, ','); p.prioridad = std::stoi(dato);
            
            std::getline(ss, p.fecha, ',');
            std::getline(ss, p.estado, ',');

            // Limpia el salto de línea \r invisible si el CSV fue guardado en Windows
            if (!p.estado.empty() && p.estado.back() == '\r') {
                p.estado.pop_back();
            }

            // Agregamos el paquete ya armado al final de nuestro vector dinámico.
            lista.push_back(p);
        } catch (const std::exception& e) {
            std::cerr << "[Aviso] Fila con formato invalido omitida: " << linea << "\n";
        }
    }

    // Cerramos el archivo para liberar los recursos del sistema operativo.
    archivo.close();
    std::cout << "[OK] Se cargaron " << lista.size() << " paquetes correctamente.\n";
    
    // Retornamos la lista completa hacia el main.cpp.
    return lista;
}