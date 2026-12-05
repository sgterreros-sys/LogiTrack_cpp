#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <limits>
#include <algorithm>

#include "../include/Paquete.h"
#include "../include/GestorCSV.h"
#include "../include/ArbolInventario.h"
#include "../include/GrafoRutas.h"
#include "../include/Ordenamiento.h"
#include "../include/TablaHash.h"

// Limpia el buffer de entrada para evitar problemas al mezclar cin >> y std::getline
void limpiarBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Lee un entero de forma segura sin que el programa entre en bucle infinito si escriben letras
int leerEntero(const std::string& mensaje) {
    int valor;
    while (true) {
        std::cout << mensaje;
        if (std::cin >> valor) {
            limpiarBuffer();
            return valor;
        }
        limpiarBuffer();
        std::cout << "[Error] Ingrese un numero entero valido.\n";
    }
}

// Lee un decimal de forma segura
double leerDouble(const std::string& mensaje) {
    double valor;
    while (true) {
        std::cout << mensaje;
        if (std::cin >> valor) {
            limpiarBuffer();
            return valor;
        }
        limpiarBuffer();
        std::cout << "[Error] Ingrese un numero decimal valido.\n";
    }
}

// Lee una linea completa de texto (incluyendo espacios como "San Pedro Sula")
std::string leerLinea(const std::string& mensaje) {
    std::string texto;
    std::cout << mensaje;
    std::getline(std::cin, texto);
    return texto;
}

void mostrarMenuPrincipal() {
    std::cout << "\n=============================================\n";
    std::cout << "      LOGITRACK C++ - SISTEMA LOGISTICO      \n";
    std::cout << "=============================================\n";
    std::cout << "1. Cargar datos desde archivo CSV\n";
    std::cout << "2. Modulo 1: Gestion de Inventario (Arboles)\n";
    std::cout << "3. Modulo 2: Red de Rutas y Dijkstra (Grafos)\n";
    std::cout << "4. Modulo 3: Ordenacion Masiva y Rendimiento\n";
    std::cout << "5. Modulo 4: Consulta Rapida de Clientes (Hash)\n";
    std::cout << "0. Salir\n";
}

// ============================================================================
// SUBMENU MODULO 1: ARBOL BINARIO DE BUSQUEDA (INVENTARIO)
// ============================================================================
void menuModulo1(ArbolInventario& arbol, std::vector<Paquete>& paquetesCargados) {
    int sub = -1;
    while (sub != 0) {
        std::cout << "\n--- MODULO 1: GESTION DE INVENTARIO (ABB) ---\n";
        std::cout << "1. Insertar nuevo paquete\n";
        std::cout << "2. Buscar paquete por ID de seguimiento\n";
        std::cout << "3. Eliminar paquete por ID\n";
        std::cout << "4. Recorrido In-Orden (ordenado por ID)\n";
        std::cout << "5. Recorrido Pre-Orden\n";
        std::cout << "6. Recorrido Post-Orden\n";
        std::cout << "0. Volver al menu principal\n";
        sub = leerEntero("Seleccione una opcion: ");

        switch (sub) {
            case 1: {
                Paquete p;
                p.idSeguimiento = leerEntero("ID de seguimiento: ");
                p.remitente = leerLinea("Remitente: ");
                p.destinatario = leerLinea("Destinatario: ");
                p.ciudadOrigen = leerLinea("Ciudad de origen: ");
                p.ciudadDestino = leerLinea("Ciudad de destino: ");
                p.peso = leerDouble("Peso (kg): ");
                p.prioridad = leerEntero("Prioridad (1=Alta, 2=Media, 3=Baja): ");
                p.fecha = leerLinea("Fecha (YYYY-MM-DD): ");
                p.estado = leerLinea("Estado (En transito/Pendiente/Entregado): ");

                if (arbol.insertar(p)) {
                    paquetesCargados.push_back(p);
                    std::cout << "[OK] Paquete insertado en el arbol y sincronizado en memoria.\n";
                } else {
                    std::cout << "[Aviso] Ya existe un paquete con el ID " << p.idSeguimiento << ".\n";
                }
                break;
            }
            case 2: {
                int id = leerEntero("Ingrese el ID de seguimiento a buscar: ");
                auto inicio = std::chrono::high_resolution_clock::now();
                Paquete* encontrado = arbol.buscar(id);
                auto fin = std::chrono::high_resolution_clock::now();
                auto duracion = std::chrono::duration_cast<std::chrono::nanoseconds>(fin - inicio);

                if (encontrado != nullptr) {
                    std::cout << "[Encontrado en " << duracion.count() << " ns]\n"
                              << "  ID: " << encontrado->idSeguimiento
                              << " | Remitente: " << encontrado->remitente
                              << " | Destinatario: " << encontrado->destinatario
                              << " | Ruta: " << encontrado->ciudadOrigen << " -> " << encontrado->ciudadDestino
                              << " | Peso: " << encontrado->peso << " kg"
                              << " | Prioridad: " << encontrado->prioridad
                              << " | Fecha: " << encontrado->fecha
                              << " | Estado: " << encontrado->estado << "\n";
                } else {
                    std::cout << "[No encontrado] No existe paquete con ID " << id << ".\n";
                }
                break;
            }
            case 3: {
                int id = leerEntero("Ingrese el ID de seguimiento a eliminar: ");
                if (arbol.eliminar(id)) {
                    paquetesCargados.erase(
                        std::remove_if(paquetesCargados.begin(), paquetesCargados.end(),
                            [id](const Paquete& p) { return p.idSeguimiento == id; }),
                        paquetesCargados.end()
                    );
                    std::cout << "[OK] Paquete " << id << " eliminado correctamente.\n";
                } else {
                    std::cout << "[No encontrado] No se pudo eliminar el ID " << id << ".\n";
                }
                break;
            }
            case 4:
                std::cout << "\n--- RECORRIDO IN-ORDEN ---\n";
                arbol.recorridoInOrden();
                break;
            case 5:
                std::cout << "\n--- RECORRIDO PRE-ORDEN ---\n";
                arbol.recorridoPreOrden();
                break;
            case 6:
                std::cout << "\n--- RECORRIDO POST-ORDEN ---\n";
                arbol.recorridoPostOrden();
                break;
            case 0:
                break;
            default:
                std::cout << "Opcion no valida.\n";
        }
    }
}

// ============================================================================
// SUBMENU MODULO 2: RED DE RUTAS Y DIJKSTRA (GRAFOS)
// ============================================================================
void cargarRedBaseHonduras(GrafoRutas& grafo) {
    grafo.agregarRuta("Tegucigalpa", "Comayagua", 85.0);
    grafo.agregarRuta("Comayagua", "San Pedro Sula", 160.0);
    grafo.agregarRuta("San Pedro Sula", "La Ceiba", 190.0);
    grafo.agregarRuta("Tegucigalpa", "Choluteca", 135.0);
    grafo.agregarRuta("Tegucigalpa", "Danli", 95.0);
    grafo.agregarRuta("San Pedro Sula", "Puerto Cortes", 55.0);
    grafo.agregarRuta("Comayagua", "Santa Rosa de Copan", 210.0);
    grafo.agregarRuta("San Pedro Sula", "Santa Rosa de Copan", 155.0);
}

void menuModulo2(GrafoRutas& grafo, bool& redInicializada) {
    if (!redInicializada) {
        if (!grafo.cargarDesdeCSV("data/rutas.csv", true)) {
            std::cout << "[Info] Cargando red vial base de Honduras en memoria...\n";
            cargarRedBaseHonduras(grafo);
        }
        redInicializada = true;
    }

    int sub = -1;
    while (sub != 0) {
        std::cout << "\n--- MODULO 2: RED DE RUTAS Y DIJKSTRA ---\n";
        std::cout << "1. Mostrar mapa completo de ciudades y carreteras\n";
        std::cout << "2. Agregar nueva ruta entre ciudades\n";
        std::cout << "3. Cargar rutas desde archivo CSV\n";
        std::cout << "4. Recorrido en Anchura (BFS)\n";
        std::cout << "5. Recorrido en Profundidad (DFS)\n";
        std::cout << "6. Calcular ruta optima (Algoritmo de Dijkstra)\n";
        std::cout << "0. Volver al menu principal\n";
        sub = leerEntero("Seleccione una opcion: ");

        switch (sub) {
            case 1:
                std::cout << "\n";
                grafo.mostrarMapa();
                break;
            case 2: {
                std::string origen = leerLinea("Ciudad origen: ");
                std::string destino = leerLinea("Ciudad destino: ");
                double km = leerDouble("Distancia (km): ");
                grafo.agregarRuta(origen, destino, km, true);
                std::cout << "[OK] Ruta procesada.\n";
                break;
            }
            case 3: {
                std::string rutaArchivo = leerLinea("Ruta del archivo CSV (ej. data/rutas.csv): ");
                if (grafo.cargarDesdeCSV(rutaArchivo, true)) {
                    std::cout << "[OK] Rutas cargadas exitosamente.\n";
                }
                break;
            }
            case 4: {
                std::string inicio = leerLinea("Ciudad de inicio para BFS: ");
                grafo.recorridoBFS(inicio);
                break;
            }
            case 5: {
                std::string inicio = leerLinea("Ciudad de inicio para DFS: ");
                grafo.recorridoDFS(inicio);
                break;
            }
            case 6: {
                std::string origen = leerLinea("Ciudad de origen: ");
                std::string destino = leerLinea("Ciudad de destino: ");
                auto inicio = std::chrono::high_resolution_clock::now();
                grafo.mostrarRutaOptima(origen, destino);
                auto fin = std::chrono::high_resolution_clock::now();
                auto duracion = std::chrono::duration_cast<std::chrono::microseconds>(fin - inicio);
                std::cout << "Tiempo de calculo Dijkstra: " << duracion.count() << " microsegundos.\n";
                break;
            }
            case 0:
                break;
            default:
                std::cout << "Opcion no valida.\n";
        }
    }
}

// ============================================================================
// SUBMENU MODULO 3: ORDENACION MASIVA Y RENDIMIENTO
// ============================================================================
CriterioOrdenamiento seleccionarCriterio() {
    std::cout << "Criterio de ordenacion:\n";
    std::cout << "  1. Peso (kg)\n";
    std::cout << "  2. Prioridad (1=Alta, 2=Media, 3=Baja)\n";
    std::cout << "  3. Fecha (YYYY-MM-DD)\n";
    int c = leerEntero("Elija criterio: ");
    if (c == 1) return CriterioOrdenamiento::PESO;
    if (c == 3) return CriterioOrdenamiento::FECHA;
    return CriterioOrdenamiento::PRIORIDAD;
}

void menuModulo3(std::vector<Paquete>& paquetesCargados) {
    int sub = -1;
    while (sub != 0) {
        std::cout << "\n--- MODULO 3: ORDENACION MASIVA Y RENDIMIENTO ---\n";
        std::cout << "1. Comparar tiempos (QuickSort vs MergeSort vs Burbuja vs Insercion)\n";
        std::cout << "2. Ordenar paquetes con QuickSort y mostrar\n";
        std::cout << "3. Ordenar paquetes con MergeSort y mostrar\n";
        std::cout << "4. Ordenamiento Externo por Mezcla Directa (archivo a archivo)\n";
        std::cout << "0. Volver al menu principal\n";
        sub = leerEntero("Seleccione una opcion: ");

        switch (sub) {
            case 1: {
                if (paquetesCargados.empty()) {
                    std::cout << "[Aviso] Primero cargue los paquetes en la Opcion 1 del menu principal.\n";
                    break;
                }
                CriterioOrdenamiento crit = seleccionarCriterio();
                compararTiempos(paquetesCargados, crit);
                break;
            }
            case 2: {
                if (paquetesCargados.empty()) {
                    std::cout << "[Aviso] Primero cargue los paquetes en la Opcion 1 del menu principal.\n";
                    break;
                }
                CriterioOrdenamiento crit = seleccionarCriterio();
                quickSort(paquetesCargados, crit);
                mostrarPaquetes(paquetesCargados);
                break;
            }
            case 3: {
                if (paquetesCargados.empty()) {
                    std::cout << "[Aviso] Primero cargue los paquetes en la Opcion 1 del menu principal.\n";
                    break;
                }
                CriterioOrdenamiento crit = seleccionarCriterio();
                mergeSort(paquetesCargados, crit);
                mostrarPaquetes(paquetesCargados);
                break;
            }
            case 4: {
                std::string entrada = leerLinea("Archivo de entrada (ej. data/paquetes_100.csv): ");
                std::string salida = leerLinea("Archivo de salida (ej. data/paquetes_ordenados.txt): ");
                CriterioOrdenamiento crit = seleccionarCriterio();
                int bloque = leerEntero("Tamano de bloque en memoria (ej. 25): ");
                if (ordenarArchivoExterno(entrada, salida, crit, static_cast<std::size_t>(bloque > 0 ? bloque : 25))) {
                    std::cout << "[OK] Archivo ordenado generado en: " << salida << "\n";
                } else {
                    std::cout << "[Error] No se pudo completar el ordenamiento externo.\n";
                }
                break;
            }
            case 0:
                break;
            default:
                std::cout << "Opcion no valida.\n";
        }
    }
}

// ============================================================================
// SUBMENU MODULO 4: TABLA HASH DE CLIENTES Y BUSQUEDA BINARIA
// ============================================================================
void menuModulo4(TablaHash& tablaClientes, const std::vector<Paquete>& paquetesCargados) {
    int sub = -1;
    while (sub != 0) {
        std::cout << "\n--- MODULO 4: CONSULTA RAPIDA DE CLIENTES (TABLA HASH) ---\n";
        std::cout << "1. Registrar o actualizar cliente\n";
        std::cout << "2. Buscar cliente por ID (O(1))\n";
        std::cout << "3. Buscar cliente por telefono\n";
        std::cout << "4. Eliminar cliente por ID\n";
        std::cout << "5. Mostrar metricas QA (Factor de carga y colisiones)\n";
        std::cout << "6. Busqueda Binaria de paquete por ID (O(log n))\n";
        std::cout << "0. Volver al menu principal\n";
        sub = leerEntero("Seleccione una opcion: ");

        switch (sub) {
            case 1: {
                Cliente c;
                c.idCliente = leerLinea("ID / Cedula del cliente: ");
                c.nombre = leerLinea("Nombre completo: ");
                c.telefono = leerLinea("Telefono: ");
                c.ciudad = leerLinea("Ciudad: ");
                bool colision = tablaClientes.insertar(c);
                std::cout << "[OK] Cliente guardado."
                          << (colision ? " (Se resolvio colision por encadenamiento).\n" : "\n");
                break;
            }
            case 2: {
                std::string id = leerLinea("ID del cliente a buscar: ");
                auto inicio = std::chrono::high_resolution_clock::now();
                const Cliente* c = tablaClientes.buscarPorId(id);
                auto fin = std::chrono::high_resolution_clock::now();
                auto duracion = std::chrono::duration_cast<std::chrono::nanoseconds>(fin - inicio);

                if (c != nullptr) {
                    std::cout << "[Encontrado en " << duracion.count() << " ns]\n"
                              << "  ID: " << c->idCliente
                              << " | Nombre: " << c->nombre
                              << " | Tel: " << c->telefono
                              << " | Ciudad: " << c->ciudad << "\n";
                } else {
                    std::cout << "[No encontrado] No existe cliente con ID " << id << ".\n";
                }
                break;
            }
            case 3: {
                std::string tel = leerLinea("Telefono del cliente a buscar: ");
                const Cliente* c = tablaClientes.buscarPorTelefono(tel);
                if (c != nullptr) {
                    std::cout << "[Encontrado] ID: " << c->idCliente
                              << " | Nombre: " << c->nombre
                              << " | Tel: " << c->telefono
                              << " | Ciudad: " << c->ciudad << "\n";
                } else {
                    std::cout << "[No encontrado] No existe cliente con telefono " << tel << ".\n";
                }
                break;
            }
            case 4: {
                std::string id = leerLinea("ID del cliente a eliminar: ");
                if (tablaClientes.eliminar(id)) {
                    std::cout << "[OK] Cliente eliminado.\n";
                } else {
                    std::cout << "[No encontrado] No existe cliente con ese ID.\n";
                }
                break;
            }
            case 5:
                std::cout << "\n";
                tablaClientes.imprimirResumenQA();
                break;
            case 6: {
                if (paquetesCargados.empty()) {
                    std::cout << "[Aviso] Primero cargue los paquetes en la Opcion 1 del menu principal.\n";
                    break;
                }
                // Preparamos una copia ordenada por idSeguimiento como exige busquedaBinariaPaquete
                std::vector<Paquete> ordenadosPorId = paquetesCargados;
                std::sort(ordenadosPorId.begin(), ordenadosPorId.end(),
                    [](const Paquete& a, const Paquete& b) {
                        return a.idSeguimiento < b.idSeguimiento;
                    });

                int idBuscado = leerEntero("ID de seguimiento del paquete a buscar: ");
                auto inicio = std::chrono::high_resolution_clock::now();
                int idx = busquedaBinariaPaquete(ordenadosPorId, idBuscado);
                auto fin = std::chrono::high_resolution_clock::now();
                auto duracion = std::chrono::duration_cast<std::chrono::nanoseconds>(fin - inicio);

                if (idx != -1) {
                    const Paquete& p = ordenadosPorId[idx];
                    std::cout << "[Encontrado en posicion " << idx << " en " << duracion.count() << " ns]\n"
                              << "  ID: " << p.idSeguimiento
                              << " | Destinatario: " << p.destinatario
                              << " | Destino: " << p.ciudadDestino
                              << " | Estado: " << p.estado << "\n";
                } else {
                    std::cout << "[No encontrado] El ID " << idBuscado << " no existe.\n";
                }
                break;
            }
            case 0:
                break;
            default:
                std::cout << "Opcion no valida.\n";
        }
    }
}

// ============================================================================
// FUNCION PRINCIPAL
// ============================================================================
int main() {
    std::vector<Paquete> paquetesCargados;
    ArbolInventario arbolInventario;
    GrafoRutas grafoRutas;
    TablaHash tablaClientes(101);
    bool redInicializada = false;

    int opcion = -1;
    while (opcion != 0) {
        mostrarMenuPrincipal();
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: {
                std::string ruta = "data/paquetes_100.csv";
                std::cout << "Cargando archivo (" << ruta << ")...\n";

                auto inicio = std::chrono::high_resolution_clock::now();
                paquetesCargados = GestorCSV::cargarPaquetes(ruta);
                auto fin = std::chrono::high_resolution_clock::now();
                auto duracion = std::chrono::duration_cast<std::chrono::microseconds>(fin - inicio);
                std::cout << "Tiempo de lectura en disco: " << duracion.count() << " microsegundos.\n";

                // Sincroniza el Arbol de Inventario y registra clientes base en la Tabla Hash
                int insertadosArbol = 0;
                for (std::size_t i = 0; i < paquetesCargados.size(); ++i) {
                    if (arbolInventario.insertar(paquetesCargados[i])) {
                        insertadosArbol++;
                    }
                    Cliente cRem{"CLI-" + std::to_string(paquetesCargados[i].idSeguimiento),
                                 paquetesCargados[i].remitente,
                                 "9000-" + std::to_string(1000 + (i % 9000)),
                                 paquetesCargados[i].ciudadOrigen};
                    tablaClientes.insertar(cRem);
                }
                std::cout << "[OK] Sincronizados " << insertadosArbol << " paquetes en el Arbol y "
                          << tablaClientes.tamano() << " clientes en la Tabla Hash.\n";
                break;
            }
            case 2:
                menuModulo1(arbolInventario, paquetesCargados);
                break;
            case 3:
                menuModulo2(grafoRutas, redInicializada);
                break;
            case 4:
                menuModulo3(paquetesCargados);
                break;
            case 5:
                menuModulo4(tablaClientes, paquetesCargados);
                break;
            case 0:
                std::cout << "Cerrando LogiTrack C++. Hasta luego!\n";
                break;
            default:
                std::cout << "Opcion no valida. Intente de nuevo.\n";
        }
    }

    return 0;
}