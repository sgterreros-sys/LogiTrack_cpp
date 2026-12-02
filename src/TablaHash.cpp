#include "TablaHash.h" // Traemos la definición de la clase TablaHash y las estructuras Cliente, NodoCliente y Paquete
#include <iostream>    // Para poder imprimir cosas en consola (std::cout)
#include <iomanip>     // Para darle formato a los decimales, como fijar cuántos decimales mostrar

// Constructor: arma la tabla hash desde cero.
// Si le pasas una capacidad mayor a 0 usa esa, y si no, arranca con 101 espacios (un número primo ayuda a repartir mejor).
// De entrada la tabla está vacía (puros nullptr), con 0 elementos y 0 colisiones.
TablaHash::TablaHash(std::size_t capacidad)
    : tabla(capacidad > 0 ? capacidad : 101, nullptr),
      numElementos(0),
      totalColisionesInsercion(0) {}

// Destructor: cuando el objeto se destruye, limpia toda la memoria dinámica para no dejar fugas.
TablaHash::~TablaHash() {
    limpiar();
}

// Convierte un texto (la clave, como el idCliente) en un índice válido dentro de la tabla.
std::size_t TablaHash::funcionHash(const std::string& clave) const {
    // Usamos FNV-1a de 64 bits: va mezclando cada carácter con números grandes para dispersar bien las claves
    // y evitar que textos parecidos caigan siempre en el mismo lugar.
    const std::size_t FNV_OFFSET = 14695981039346656037ULL;
    const std::size_t FNV_PRIME  = 1099511628211ULL;

    std::size_t hash = FNV_OFFSET;
    for (unsigned char c : clave) {
        hash ^= static_cast<std::size_t>(c);
        hash *= FNV_PRIME;
    }
    // Al final aplicamos módulo con el tamaño de la tabla para asegurarnos de que el índice quede dentro del rango.
    return hash % tabla.size();
}

// Inserta un cliente en la tabla. Devuelve true si hubo colisión al meterlo y false si no.
bool TablaHash::insertar(const Cliente& cliente) {
    // Calculamos en qué casilla (bucket) le toca ir según su ID.
    std::size_t idx = funcionHash(cliente.idCliente);
    NodoCliente* actual = tabla[idx];

    // Primero revisamos si ese idCliente ya existe en la cadena de esa casilla.
    // Si ya está, actualizamos sus datos ahí mismo y regresamos false (no es una inserción nueva ni una colisión nueva).
    while (actual != nullptr) {
        if (actual->datos.idCliente == cliente.idCliente) {
            actual->datos = cliente;
            return false;
        }
        actual = actual->siguiente;
    }

    // Si la casilla ya tenía algo, significa que dos claves distintas cayeron en el mismo índice: hubo colisión.
    bool huboColision = (tabla[idx] != nullptr);
    if (huboColision) {
        ++totalColisionesInsercion;
    }

    // Creamos el nuevo nodo apuntando a lo que antes estaba al inicio de la casilla, y lo ponemos al frente.
    NodoCliente* nuevo = new NodoCliente(cliente, tabla[idx]);
    tabla[idx] = nuevo;
    ++numElementos;

    return huboColision;
}

// Busca un cliente usando su ID (que es la clave con la que calculamos el hash).
const Cliente* TablaHash::buscarPorId(const std::string& idCliente) const {
    // Vamos directo a la casilla correspondiente; esto hace que en promedio sea súper rápido, O(1).
    std::size_t idx = funcionHash(idCliente);
    NodoCliente* actual = tabla[idx];

    // Recorremos la lista enlazada de esa casilla hasta encontrar el ID exacto.
    while (actual != nullptr) {
        if (actual->datos.idCliente == idCliente) {
            return &(actual->datos); // Regresamos el puntero a los datos encontrados
        }
        actual = actual->siguiente;
    }
    return nullptr; // Si no estaba, devolvemos nullptr
}

// Busca un cliente por su teléfono.
const Cliente* TablaHash::buscarPorTelefono(const std::string& telefono) const {
    // Como el hash se calculó con el ID y no con el teléfono, no podemos ir directo a una casilla:
    // tenemos que revisar casilla por casilla y nodo por nodo hasta dar con el teléfono.
    for (NodoCliente* bucket : tabla) {
        NodoCliente* actual = bucket;
        while (actual != nullptr) {
            if (actual->datos.telefono == telefono) {
                return &(actual->datos);
            }
            actual = actual->siguiente;
        }
    }
    return nullptr;
}

// Elimina un cliente por su ID. Devuelve true si logró borrarlo y false si no lo encontró.
bool TablaHash::eliminar(const std::string& idCliente) {
    std::size_t idx = funcionHash(idCliente);
    NodoCliente* actual = tabla[idx];
    NodoCliente* anterior = nullptr;

    while (actual != nullptr) {
        if (actual->datos.idCliente == idCliente) {
            // Si iba primero en la casilla, el siguiente pasa a ser la cabeza.
            // Si iba en medio o al final, saltamos el nodo actual conectando el anterior con el siguiente.
            if (anterior == nullptr) {
                tabla[idx] = actual->siguiente;
            } else {
                anterior->siguiente = actual->siguiente;
            }
            delete actual; // Liberamos la memoria de ese nodo
            --numElementos;
            return true;
        }
        anterior = actual;
        actual = actual->siguiente;
    }
    return false;
}

// Vacía toda la tabla y libera la memoria de cada nodo creado con new.
void TablaHash::limpiar() {
    for (NodoCliente*& bucket : tabla) {
        NodoCliente* actual = bucket;
        while (actual != nullptr) {
            NodoCliente* temp = actual->siguiente; // Guardamos el siguiente antes de borrar el actual
            delete actual;
            actual = temp;
        }
        bucket = nullptr; // Dejamos la casilla limpia
    }
    // Reiniciamos contadores
    numElementos = 0;
    totalColisionesInsercion = 0;
}

// Calcula el factor de carga (alfa): qué tan llena está la tabla en promedio (elementos entre capacidad).
double TablaHash::factorCarga() const {
    if (tabla.empty()) return 0.0; // Evita dividir entre cero si la tabla está vacía
    return static_cast<double>(numElementos) / static_cast<double>(tabla.size());
}

// Imprime métricas rápidas para revisar qué tal está funcionando la tabla (útil para pruebas o diagnóstico).
void TablaHash::imprimirResumenQA() const {
    std::size_t bucketsUsados = 0;
    std::size_t maxCadena = 0;

    // Recorre todas las casillas para contar cuántas tienen al menos un elemento
    // y cuál es la cadena más larga de colisiones.
    for (NodoCliente* bucket : tabla) {
        if (bucket != nullptr) {
            ++bucketsUsados;
            std::size_t len = 0;
            NodoCliente* curr = bucket;
            while (curr != nullptr) {
                ++len;
                curr = curr->siguiente;
            }
            if (len > maxCadena) {
                maxCadena = len;
            }
        }
    }

    // Muestra el reporte en consola con 4 decimales en el factor de carga.
    std::cout << "=== Resumen QA Tabla Hash ===\n"
              << "Elementos:              " << numElementos << "\n"
              << "Buckets totales:        " << tabla.size() << "\n"
              << "Buckets ocupados:       " << bucketsUsados << "\n"
              << "Colisiones al insertar: " << totalColisionesInsercion << "\n"
              << "Longitud max de cadena: " << maxCadena << "\n"
              << "Factor de carga (alfa): " << std::fixed << std::setprecision(4)
              << factorCarga() << "\n";
}

// Busca un paquete por su idSeguimiento dentro de un vector que YA viene ordenado de menor a mayor.
// Regresa el índice donde está, o -1 si no existe.
int busquedaBinariaPaquete(const std::vector<Paquete>& paquetesOrdenados, int idBuscado) {
    if (paquetesOrdenados.empty()) {
        return -1; // Si no hay paquetes, no hay nada que buscar
    }

    // Definimos los límites actuales de búsqueda: inicio y fin del vector.
    int izquierda = 0;
    int derecha = static_cast<int>(paquetesOrdenados.size()) - 1;

    while (izquierda <= derecha) {
        // Sacamos el punto medio evitando desbordamiento si izquierda y derecha son muy grandes.
        int medio = izquierda + (derecha - izquierda) / 2;
        int idActual = paquetesOrdenados[medio].idSeguimiento;

        if (idActual == idBuscado) {
            return medio; // ¡Lo encontramos!
        } else if (idActual < idBuscado) {
            // Como el vector está ordenado, si el del medio es menor, buscamos en la mitad derecha.
            izquierda = medio + 1;
        } else {
            // Si el del medio es mayor, descartamos la mitad derecha y buscamos a la izquierda.
            derecha = medio - 1;
        }
    }

    return -1; // Si se cruzaron los límites y no apareció, no está en la lista
}