#include "../include/Ordenamiento.h"


#include "Ordenamiento.h"

// Librerías necesarias para implementar los algoritmos.
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <cstdio>
#include <iomanip>
#include <utility>

using namespace std;

// ======================================================
// ESPACIO DE NOMBRES PARA FUNCIONES INTERNAS
// ======================================================

// Estas funciones solamente se utilizan dentro de este
// archivo .cpp. No necesitan declararse en el .h.

namespace
{
    // --------------------------------------------------
    // QUICK SORT: IMPLEMENTACIÓN RECURSIVA
    // --------------------------------------------------

    void quickSortRecursivo(
        vector<Paquete>& paquetes,
        int izquierda,
        int derecha,
        CriterioOrdenamiento criterio
    )
    {
        // Se verifica que exista un rango válido.
        if (izquierda >= derecha)
            return;

        // Se selecciona el elemento central como pivote.
        Paquete pivote = paquetes[izquierda + (derecha - izquierda) / 2];

        int i = izquierda;
        int j = derecha;

        // Se recorren los elementos buscando posiciones
        // que deban intercambiarse.
        while (i <= j)
        {
            // Avanza mientras el elemento sea menor
            // que el pivote según el criterio seleccionado.
            while (compararPaquetes(paquetes[i], pivote, criterio))
                i++;

            // Retrocede mientras el pivote sea menor
            // que el elemento actual.
            while (compararPaquetes(pivote, paquetes[j], criterio))
                j--;

            // Si los índices no se han cruzado,
            // se intercambian los elementos.
            if (i <= j)
            {
                swap(paquetes[i], paquetes[j]);

                i++;
                j--;
            }
        }

        // Se ordena recursivamente la parte izquierda.
        if (izquierda < j)
        {
            quickSortRecursivo(
                paquetes, izquierda, j, criterio
            );
        }

        // Se ordena recursivamente la parte derecha.
        if (i < derecha)
        {
            quickSortRecursivo(
                paquetes, i, derecha, criterio
            );
        }
    }

    // --------------------------------------------------
    // MERGE SORT: FUSIÓN DE DOS MITADES
    // --------------------------------------------------

    void fusionar(
        vector<Paquete>& paquetes,
        int izquierda,
        int medio,
        int derecha,
        CriterioOrdenamiento criterio
    )
    {
        // Vectores auxiliares para guardar las dos mitades.
        vector<Paquete> izquierdaVec;
        vector<Paquete> derechaVec;

        // Se copian los elementos de la primera mitad.
        for (int i = izquierda; i <= medio; i++)
            izquierdaVec.push_back(paquetes[i]);

        // Se copian los elementos de la segunda mitad.
        for (int i = medio + 1; i <= derecha; i++)
            derechaVec.push_back(paquetes[i]);

        int i = 0;
        int j = 0;
        int k = izquierda;

        // Se comparan los elementos de ambas mitades
        // para construir el resultado ordenado.
        while (i < static_cast<int>(izquierdaVec.size()) &&
               j < static_cast<int>(derechaVec.size()))
        {
            if (compararPaquetes(
                izquierdaVec[i], derechaVec[j], criterio))
            {
                paquetes[k] = izquierdaVec[i];
                i++;
            }
            else
            {
                paquetes[k] = derechaVec[j];
                j++;
            }

            k++;
        }

        // Se agregan los elementos restantes
        // de la primera mitad, si existen.
        while (i < static_cast<int>(izquierdaVec.size()))
        {
            paquetes[k] = izquierdaVec[i];
            i++;
            k++;
        }

        // Se agregan los elementos restantes
        // de la segunda mitad, si existen.
        while (j < static_cast<int>(derechaVec.size()))
        {
            paquetes[k] = derechaVec[j];
            j++;
            k++;
        }
    }

    // --------------------------------------------------
    // MERGE SORT: IMPLEMENTACIÓN RECURSIVA
    // --------------------------------------------------

    void mergeSortRecursivo(
        vector<Paquete>& paquetes,
        int izquierda,
        int derecha,
        CriterioOrdenamiento criterio
    )
    {
        // Caso base: un solo elemento ya está ordenado.
        if (izquierda >= derecha)
            return;

        // Se calcula el punto medio del vector.
        int medio = izquierda + (derecha - izquierda) / 2;

        // Se ordena la primera mitad.
        mergeSortRecursivo(
            paquetes, izquierda, medio, criterio
        );

        // Se ordena la segunda mitad.
        mergeSortRecursivo(
            paquetes, medio + 1, derecha, criterio
        );

        // Se fusionan ambas mitades ordenadas.
        fusionar(
            paquetes, izquierda, medio, derecha, criterio
        );
    }

    // --------------------------------------------------
    // LECTURA DE UN PAQUETE DESDE UNA LÍNEA
    // --------------------------------------------------

    // Formato de cada registro:
    // ID|Remitente|Destinatario|Origen|Destino|Peso|
    // Prioridad|Fecha|Estado

    bool convertirLinea(
        const string& linea,
        Paquete& paquete
    )
    {
        stringstream flujo(linea);
        string campos[9];

        // Se leen los primeros ocho campos.
        for (int i = 0; i < 8; i++)
        {
            if (!getline(flujo, campos[i], '|'))
                return false;
        }

        // Se lee el último campo.
        if (!getline(flujo, campos[8]))
            campos[8] = "";

        try
        {
            // Se convierten los campos numéricos.
            paquete.idSeguimiento = stoi(campos[0]);
            paquete.peso = stod(campos[5]);
            paquete.prioridad = stoi(campos[6]);

            // Se asignan los campos de texto.
            paquete.remitente = campos[1];
            paquete.destinatario = campos[2];
            paquete.ciudadOrigen = campos[3];
            paquete.ciudadDestino = campos[4];
            paquete.fecha = campos[7];
            paquete.estado = campos[8];
        }
        catch (...)
        {
            // Si algún dato no tiene el formato esperado,
            // se informa que el registro no es válido.
            return false;
        }

        return true;
    }

    // --------------------------------------------------
    // ESCRITURA DE UN PAQUETE EN UN ARCHIVO
    // --------------------------------------------------

    void escribirPaquete(
        ofstream& archivo,
        const Paquete& paquete
    )
    {
        // Se guardan los nueve campos separados por |.
        archivo
            << paquete.idSeguimiento << "|"
            << paquete.remitente << "|"
            << paquete.destinatario << "|"
            << paquete.ciudadOrigen << "|"
            << paquete.ciudadDestino << "|"
            << paquete.peso << "|"
            << paquete.prioridad << "|"
            << paquete.fecha << "|"
            << paquete.estado << "\n";
    }

    // --------------------------------------------------
    // MEZCLA DE DOS ARCHIVOS TEMPORALES
    // --------------------------------------------------

    bool mezclarArchivos(
        const string& archivoA,
        const string& archivoB,
        const string& archivoSalida,
        CriterioOrdenamiento criterio
    )
    {
        // Se abren los dos archivos de entrada.
        ifstream entradaA(archivoA);
        ifstream entradaB(archivoB);

        // Se crea el archivo que recibirá la mezcla.
        ofstream salida(archivoSalida);

        // Se verifica que los archivos se hayan abierto.
        if (!entradaA.is_open() ||
            !entradaB.is_open() ||
            !salida.is_open())
        {
            return false;
        }

        Paquete paqueteA;
        Paquete paqueteB;

        string lineaA;
        string lineaB;

        // Se intenta leer el primer registro de cada archivo.
        bool hayA = false;
        bool hayB = false;

        if (getline(entradaA, lineaA))
        {
            hayA = convertirLinea(lineaA, paqueteA);

            if (!hayA)
                return false;
        }

        if (getline(entradaB, lineaB))
        {
            hayB = convertirLinea(lineaB, paqueteB);

            if (!hayB)
                return false;
        }

        // Se mezclan ambos archivos mientras tengan datos.
        while (hayA && hayB)
        {
            if (compararPaquetes(
                paqueteA, paqueteB, criterio))
            {
                escribirPaquete(salida, paqueteA);

                // Se obtiene el siguiente registro de A.
                if (getline(entradaA, lineaA))
                {
                    hayA = convertirLinea(lineaA, paqueteA);

                    if (!hayA)
                        return false;
                }
                else
                {
                    hayA = false;
                }
            }
            else
            {
                escribirPaquete(salida, paqueteB);

                // Se obtiene el siguiente registro de B.
                if (getline(entradaB, lineaB))
                {
                    hayB = convertirLinea(lineaB, paqueteB);

                    if (!hayB)
                        return false;
                }
                else
                {
                    hayB = false;
                }
            }
        }

        // Si A todavía tiene datos, se copian al resultado.
        if (hayA)
            escribirPaquete(salida, paqueteA);

        while (getline(entradaA, lineaA))
        {
            if (!convertirLinea(lineaA, paqueteA))
                return false;

            escribirPaquete(salida, paqueteA);
        }

        // Si B todavía tiene datos, se copian al resultado.
        if (hayB)
            escribirPaquete(salida, paqueteB);

        while (getline(entradaB, lineaB))
        {
            if (!convertirLinea(lineaB, paqueteB))
                return false;

            escribirPaquete(salida, paqueteB);
        }

        // Se cierran los archivos antes de finalizar.
        entradaA.close();
        entradaB.close();
        salida.close();

        return true;
    }

} // Fin del espacio de nombres interno


// ======================================================
// COMPARACIÓN DE PAQUETES
// ======================================================

bool compararPaquetes(
    const Paquete& a,
    const Paquete& b,
    CriterioOrdenamiento criterio
)
{
    // Se compara utilizando el criterio seleccionado.
    switch (criterio)
    {
        case CriterioOrdenamiento::PESO:

            // Menor peso primero.
            if (a.peso != b.peso)
                return a.peso < b.peso;

            break;

        case CriterioOrdenamiento::PRIORIDAD:

            // Prioridad 1 primero, luego 2 y finalmente 3.
            if (a.prioridad != b.prioridad)
                return a.prioridad < b.prioridad;

            break;

        case CriterioOrdenamiento::FECHA:

            // Formato YYYY-MM-DD permite comparar
            // las fechas cronológicamente como cadenas.
            if (a.fecha != b.fecha)
                return a.fecha < b.fecha;

            break;
    }

    // Si existe empate, se utiliza el ID como segundo criterio.
    return a.idSeguimiento < b.idSeguimiento;
}


// ======================================================
// ALGORITMO QUICKSORT
// ======================================================

void quickSort(
    vector<Paquete>& paquetes,
    CriterioOrdenamiento criterio
)
{
    // Se verifica que existan elementos para ordenar.
    if (paquetes.empty())
        return;

    // Se inicia la ordenación desde el primer
    // hasta el último elemento.
    quickSortRecursivo(
        paquetes,
        0,
        static_cast<int>(paquetes.size()) - 1,
        criterio
    );
}


// ======================================================
// ALGORITMO MERGESORT
// ======================================================

void mergeSort(
    vector<Paquete>& paquetes,
    CriterioOrdenamiento criterio
)
{
    // No es necesario ordenar vectores vacíos.
    if (paquetes.empty())
        return;

    // Se llama al procedimiento recursivo.
    mergeSortRecursivo(
        paquetes,
        0,
        static_cast<int>(paquetes.size()) - 1,
        criterio
    );
}


// ======================================================
// ALGORITMO BURBUJA
// ======================================================

void burbuja(
    vector<Paquete>& paquetes,
    CriterioOrdenamiento criterio
)
{
    int n = static_cast<int>(paquetes.size());

    // Se recorren los elementos varias veces.
    for (int i = 0; i < n - 1; i++)
    {
        // Esta variable permite detectar si hubo cambios.
        bool intercambio = false;

        // Se comparan elementos consecutivos.
        for (int j = 0; j < n - i - 1; j++)
        {
            // Si están en el orden incorrecto,
            // se intercambian sus posiciones.
            if (compararPaquetes(
                paquetes[j + 1], paquetes[j], criterio))
            {
                swap(paquetes[j], paquetes[j + 1]);

                intercambio = true;
            }
        }

        // Si no hubo intercambios, el vector ya está ordenado.
        if (!intercambio)
            break;
    }
}


// ======================================================
// ALGORITMO DE INSERCIÓN
// ======================================================

void insercion(
    vector<Paquete>& paquetes,
    CriterioOrdenamiento criterio
)
{
    int n = static_cast<int>(paquetes.size());

    // Se comienza desde el segundo elemento.
    for (int i = 1; i < n; i++)
    {
        // Se guarda el elemento que se va a insertar.
        Paquete actual = paquetes[i];

        int j = i - 1;

        // Se desplazan los elementos mayores
        // para dejar espacio al elemento actual.
        while (j >= 0 &&
               compararPaquetes(
                   actual, paquetes[j], criterio))
        {
            paquetes[j + 1] = paquetes[j];

            j--;
        }

        // Se coloca el elemento en su posición correcta.
        paquetes[j + 1] = actual;
    }
}


// ======================================================
// MOSTRAR PAQUETES EN PANTALLA
// ======================================================

void mostrarPaquetes(
    const vector<Paquete>& paquetes
)
{
    // Se verifica que existan registros.
    if (paquetes.empty())
    {
        cout << "\nNo existen paquetes para mostrar.\n";
        return;
    }

    cout << "\n========== HISTORIAL DE PAQUETES ==========\n";

    // Se configura la presentación de los decimales.
    cout << fixed << setprecision(2);

    // Se muestran los encabezados de la tabla.
    cout << left
         << setw(10) << "ID"
         << setw(18) << "Remitente"
         << setw(18) << "Destinatario"
         << setw(12) << "Origen"
         << setw(12) << "Destino"
         << setw(10) << "Peso"
         << setw(12) << "Prioridad"
         << setw(13) << "Fecha"
         << "Estado\n";

    cout << string(115, '-') << "\n";

    // Se recorren todos los paquetes.
    for (const Paquete& p : paquetes)
    {
        cout << left
             << setw(10) << p.idSeguimiento
             << setw(18) << p.remitente.substr(0, 17)
             << setw(18) << p.destinatario.substr(0, 17)
             << setw(12) << p.ciudadOrigen.substr(0, 11)
             << setw(12) << p.ciudadDestino.substr(0, 11)
             << setw(10) << p.peso
             << setw(12) << p.prioridad
             << setw(13) << p.fecha
             << p.estado << "\n";
    }

    cout << string(115, '-') << "\n";
    cout << "Total de paquetes: " << paquetes.size() << "\n";
}


// ======================================================
// CARGAR PAQUETES DESDE UN ARCHIVO
// ======================================================

bool cargarPaquetes(
    const string& nombreArchivo,
    vector<Paquete>& paquetes
)
{
    // Se abre el archivo en modo lectura.
    ifstream archivo(nombreArchivo);

    // Se comprueba que el archivo exista y se abra.
    if (!archivo.is_open())
    {
        cerr << "\nError: no se pudo abrir "
             << nombreArchivo << "\n";

        return false;
    }

    // Se limpia el vector para evitar duplicaciones.
    paquetes.clear();

    string linea;
    Paquete paquete;

    // Se lee cada registro del archivo.
    while (getline(archivo, linea))
    {
        // Se ignoran las líneas vacías.
        if (linea.empty())
            continue;

        // Se convierte la línea a una estructura Paquete.
        if (!convertirLinea(linea, paquete))
        {
            cerr << "\nError: registro no valido en el archivo.\n";

            paquetes.clear();
            return false;
        }

        // Se almacena el paquete en el vector.
        paquetes.push_back(paquete);
    }

    archivo.close();

    cout << "\nSe cargaron "
         << paquetes.size()
         << " paquetes correctamente.\n";

    return true;
}


// ======================================================
// GUARDAR PAQUETES EN UN ARCHIVO
// ======================================================

bool guardarPaquetes(
    const string& nombreArchivo,
    const vector<Paquete>& paquetes
)
{
    // Se abre el archivo en modo escritura.
    ofstream archivo(nombreArchivo);

    // Se verifica que se haya creado correctamente.
    if (!archivo.is_open())
    {
        cerr << "\nError: no se pudo crear el archivo.\n";
        return false;
    }

    // Se establece la precisión para el peso.
    archivo << fixed << setprecision(2);

    // Se escriben todos los paquetes.
    for (const Paquete& p : paquetes)
    {
        escribirPaquete(archivo, p);
    }

    archivo.close();

    cout << "\nArchivo guardado correctamente: "
         << nombreArchivo << "\n";

    return true;
}


// ======================================================
// COMPARACIÓN DE TIEMPOS CON CHRONO
// ======================================================

void compararTiempos(
    const vector<Paquete>& paquetes,
    CriterioOrdenamiento criterio
)
{
    // Se verifica que existan datos.
    if (paquetes.empty())
    {
        cout << "\nNo hay datos para realizar la comparacion.\n";
        return;
    }

    // Se crean copias para que cada algoritmo
    // trabaje con los mismos datos originales.
    vector<Paquete> copiaQuick = paquetes;
    vector<Paquete> copiaMerge = paquetes;
    vector<Paquete> copiaBurbuja = paquetes;
    vector<Paquete> copiaInsercion = paquetes;

    using reloj = chrono::high_resolution_clock;

    // ---------------- QUICK SORT ----------------

    auto inicio = reloj::now();

    quickSort(copiaQuick, criterio);

    auto fin = reloj::now();

    auto tiempoQuick =
        chrono::duration_cast<chrono::microseconds>(
            fin - inicio
        ).count();

    // ---------------- MERGE SORT ----------------

    inicio = reloj::now();

    mergeSort(copiaMerge, criterio);

    fin = reloj::now();

    auto tiempoMerge =
        chrono::duration_cast<chrono::microseconds>(
            fin - inicio
        ).count();

    // ---------------- BURBUJA ----------------

    inicio = reloj::now();

    burbuja(copiaBurbuja, criterio);

    fin = reloj::now();

    auto tiempoBurbuja =
        chrono::duration_cast<chrono::microseconds>(
            fin - inicio
        ).count();

    // ---------------- INSERCIÓN ----------------

    inicio = reloj::now();

    insercion(copiaInsercion, criterio);

    fin = reloj::now();

    auto tiempoInsercion =
        chrono::duration_cast<chrono::microseconds>(
            fin - inicio
        ).count();

    // Se muestran los resultados obtenidos.
    cout << "\n========== COMPARACION DE RENDIMIENTO ==========\n";

    cout << "Cantidad de paquetes: "
         << paquetes.size() << "\n\n";

    cout << fixed << setprecision(3);

    cout << "QuickSort:  "
         << tiempoQuick / 1000.0
         << " milisegundos\n";

    cout << "MergeSort:  "
         << tiempoMerge / 1000.0
         << " milisegundos\n";

    cout << "Burbuja:    "
         << tiempoBurbuja / 1000.0
         << " milisegundos\n";

    cout << "Insercion:  "
         << tiempoInsercion / 1000.0
         << " milisegundos\n";

    cout << "\n===============================================\n";
}


// ======================================================
// ORDENAMIENTO EXTERNO: MEZCLA DIRECTA
// ======================================================

bool ordenarArchivoExterno(
    const string& archivoEntrada,
    const string& archivoSalida,
    CriterioOrdenamiento criterio,
    size_t tamanoBloque
)
{
    // Se valida que el tamaño del bloque sea mayor que cero.
    if (tamanoBloque == 0)
    {
        cerr << "\nError: el tamano del bloque debe ser mayor a cero.\n";
        return false;
    }

    // Se abre el archivo histórico de entrada.
    ifstream entrada(archivoEntrada);

    if (!entrada.is_open())
    {
        cerr << "\nError: no se pudo abrir el historial.\n";
        return false;
    }

    cout << "\n========== MEZCLA DIRECTA ==========\n";

    // Se guardan los nombres de los archivos temporales.
    vector<string> archivosTemporales;

    vector<Paquete> bloque;

    string linea;

    int numeroBloque = 0;

    // --------------------------------------------------
    // FASE 1: CREACIÓN DE BLOQUES ORDENADOS (RUNS)
    // --------------------------------------------------

    cout << "\nFase 1: Creando bloques ordenados...\n";

    // Se leen los registros sin cargar todo el archivo
    // en memoria principal.
    while (getline(entrada, linea))
    {
        if (linea.empty())
            continue;

        Paquete paquete;

        // Se convierte la línea a un paquete.
        if (!convertirLinea(linea, paquete))
        {
            cerr << "\nError: registro invalido en historial.\n";

            entrada.close();

            for (const string& archivo : archivosTemporales)
                remove(archivo.c_str());

            return false;
        }

        // Se agrega el paquete al bloque actual.
        bloque.push_back(paquete);

        // Cuando se alcanza el límite, se ordena el bloque.
        if (bloque.size() == tamanoBloque)
        {
            // Se utiliza MergeSort para ordenar el bloque.
            mergeSort(bloque, criterio);

            // Se crea el nombre del archivo temporal.
            string nombreTemporal =
                archivoSalida + ".run_" +
                to_string(numeroBloque) + ".tmp";

            // Se guarda el bloque ordenado.
            if (!guardarPaquetes(nombreTemporal, bloque))
            {
                entrada.close();

                for (const string& archivo : archivosTemporales)
                    remove(archivo.c_str());

                return false;
            }

            // Se registra el archivo temporal.
            archivosTemporales.push_back(nombreTemporal);

            numeroBloque++;

            // Se libera el bloque para cargar nuevos registros.
            bloque.clear();
        }
    }

    entrada.close();

    // Si quedaron registros sin completar un bloque,
    // también deben ordenarse y guardarse.
    if (!bloque.empty())
    {
        mergeSort(bloque, criterio);

        string nombreTemporal =
            archivoSalida + ".run_" +
            to_string(numeroBloque) + ".tmp";

        if (!guardarPaquetes(nombreTemporal, bloque))
        {
            for (const string& archivo : archivosTemporales)
                remove(archivo.c_str());

            return false;
        }

        archivosTemporales.push_back(nombreTemporal);

        bloque.clear();
    }

    cout << "Bloques creados: "
         << archivosTemporales.size() << "\n";

    // Si no hay registros, se genera un archivo vacío.
    if (archivosTemporales.empty())
    {
        ofstream vacio(archivoSalida);

        if (!vacio.is_open())
            return false;

        vacio.close();

        cout << "\nEl historial estaba vacio.\n";

        return true;
    }

    // --------------------------------------------------
    // FASE 2: FUSIÓN DE LOS BLOQUES
    // --------------------------------------------------

    cout << "\nFase 2: Fusionando bloques...\n";

    int numeroPasada = 1;

    // Se repite hasta que solamente quede un archivo.
    while (archivosTemporales.size() > 1)
    {
        vector<string> nuevosArchivos;

        // Se procesan los archivos de dos en dos.
        for (size_t i = 0; i < archivosTemporales.size(); i += 2)
        {
            // Si existe un segundo archivo, se fusionan.
            if (i + 1 < archivosTemporales.size())
            {
                string nuevoArchivo =
                    archivoSalida + ".pasada_" +
                    to_string(numeroPasada) + "_" +
                    to_string(i / 2) + ".tmp";

                // Se fusionan los dos bloques ordenados.
                if (!mezclarArchivos(
                    archivosTemporales[i],
                    archivosTemporales[i + 1],
                    nuevoArchivo,
                    criterio))
                {
                    for (const string& archivo : archivosTemporales)
                        remove(archivo.c_str());

                    for (const string& archivo : nuevosArchivos)
                        remove(archivo.c_str());

                    return false;
                }

                // Se guarda el nombre del nuevo archivo.
                nuevosArchivos.push_back(nuevoArchivo);

                // Se eliminan los archivos anteriores.
                remove(archivosTemporales[i].c_str());
                remove(archivosTemporales[i + 1].c_str());
            }
            else
            {
                // Si queda un archivo sin pareja,
                // se conserva para la siguiente pasada.
                nuevosArchivos.push_back(archivosTemporales[i]);
            }
        }

        // Los nuevos archivos pasan a ser los actuales.
        archivosTemporales = nuevosArchivos;

        cout << "Pasada de fusion completada: "
             << numeroPasada << "\n";

        numeroPasada++;
    }

    // --------------------------------------------------
    // FASE 3: GENERACIÓN DEL ARCHIVO MAESTRO
    // --------------------------------------------------

    // Se abre el archivo final.
    ifstream archivoFinal(archivosTemporales[0], ios::binary);

    ofstream maestro(archivoSalida, ios::binary);

    if (!archivoFinal.is_open() || !maestro.is_open())
    {
        if (archivoFinal.is_open())
            archivoFinal.close();

        if (maestro.is_open())
            maestro.close();

        remove(archivosTemporales[0].c_str());

        return false;
    }

    // Se copia el contenido del último archivo temporal.
    maestro << archivoFinal.rdbuf();

    archivoFinal.close();
    maestro.close();

    // Se elimina el último archivo temporal.
    remove(archivosTemporales[0].c_str());

    cout << "\nOrdenamiento externo completado.\n";

    cout << "Archivo maestro generado: "
         << archivoSalida << "\n";

    cout << "===================================\n";

    return true;
}
