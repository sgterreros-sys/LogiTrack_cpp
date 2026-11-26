// <iostream>: librería base para entrada (std::cin) y salida (std::cout) en consola.
#include <iostream>
// <vector>: para almacenar en memoria principal los paquetes cargados desde el CSV.
#include <vector>
// <chrono>: librería OBLIGATORIA según la rúbrica para medir tiempos reales de ejecución en microsegundos/milisegundos.
#include <chrono>
// <limits>: necesaria para limpiar el buffer del teclado si el usuario escribe una letra en lugar de un número en el menú.
#include <limits>

// Incluimos tus archivos de cabecera base desde la carpeta include/.
#include "../include/Paquete.h"
#include "../include/GestorCSV.h"

// ESPACIO DE INTEGRACION: Cuando tus compañeros suban sus archivos .h a include/, solo quitarás los '//'.
// #include "../include/ArbolInventario.h"
// #include "../include/GrafoRutas.h"
// #include "../include/Ordenamiento.h"
// #include "../include/TablaHash.h"

// Función dedicada únicamente a imprimir las opciones visuales en pantalla para mantener el main() limpio y ordenado.
void mostrarMenu() {
    std::cout << "\n=============================================\n";
    std::cout << "      LOGITRACK C++ - SISTEMA LOGISTICO      \n";
    std::cout << "=============================================\n";
    std::cout << "1. Cargar datos desde archivo CSV\n";
    std::cout << "2. Modulo 1: Gestion de Inventario (Arboles)\n";
    std::cout << "3. Modulo 2: Red de Rutas y Dijkstra (Grafos)\n";
    std::cout << "4. Modulo 3: Ordenacion Masiva y Rendimiento\n";
    std::cout << "5. Modulo 4: Consulta Rapida de Clientes (Hash)\n";
    std::cout << "0. Salir\n";
    std::cout << "Seleccione una opcion: ";
}

int main() {
    // Vector maestro que mantendrá los paquetes en memoria durante toda la ejecucion del programa.
    std::vector<Paquete> paquetesCargados;
    int opcion = -1;

    // Bucle principal del programa: se repite hasta que el usuario elija la opcion 0.
    while (opcion != 0) {
        mostrarMenu();
        
        // Validacion: si el usuario ingresa texto en vez de un número, evitamos un bucle infinito.
        if (!(std::cin >> opcion)) {
            std::cin.clear(); // Limpia el estado de error de std::cin.
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Descarta la entrada invalida.
            std::cout << "[Error] Por favor ingrese un numero valido.\n";
            continue;
        }

        switch (opcion) {
            case 1: {
                // Ruta relativa hacia la carpeta data/
                std::string ruta = "data/paquetes_100.csv";
                std::cout << "Cargando archivo (" << ruta << ")...\n";
                
                // Tomamos la marca de tiempo exacta ANTES de ejecutar la carga.
                auto inicio = std::chrono::high_resolution_clock::now();
                
                // Llamamos a tu función del GestorCSV para llenar el vector.
                paquetesCargados = GestorCSV::cargarPaquetes(ruta);
                
                // Tomamos la marca de tiempo exacta DESPUÉS de terminar la carga.
                auto fin = std::chrono::high_resolution_clock::now();
                
                // Calculamos la diferencia entre fin e inicio en microsegundos.
                auto duracion = std::chrono::duration_cast<std::chrono::microseconds>(fin - inicio);
                std::cout << "Tiempo de lectura en disco: " << duracion.count() << " microsegundos.\n";
                break;
            }
            case 2:
                // Aquí llamamos a las funciones del Integrante 2 (Insertar, Buscar, Eliminar, Recorridos).
                std::cout << "\n[Modulo 1 - Arboles] Listo para conectar ArbolInventario.h\n";
                break;
            case 3:
                // Aquí llamamos a las funciones de los Integrantes 3 y 4 (BFS, DFS, Dijkstra).
                std::cout << "\n[Modulo 2 - Grafos] Listo para conectar GrafoRutas.h\n";
                break;
            case 4:
                // Aquí llamamos a las funciones del Integrante 5 (QuickSort vs Burbuja y Mezcla Externa).
                std::cout << "\n[Modulo 3 - Ordenacion] Listo para conectar Ordenamiento.h\n";
                break;
            case 5:
                // Aquí llamamos las funciones del Integrante 6 (Tabla Hash y Búsqueda Binaria).
                std::cout << "\n[Modulo 4 - Hash] Listo para conectar TablaHash.h\n";
                break;
            case 0:
                std::cout << "Cerrando LogiTrack C++. Hasta luego!\n";
                break;
            default:
                std::cout << "Opcion no valida. Intente de nuevo.\n";
        }
    }

    return 0; // Indica al sistema operativo que el programa finalizo sin errores.
}