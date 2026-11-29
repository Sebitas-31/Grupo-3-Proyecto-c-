#include "Ordenamiento.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <algorithm>
#include <cstdio>

using namespace std;

vector<Paquete> ModuloOrdenamiento::cargarCSV(const string& ruta) const {
    vector<Paquete> datos;
    ifstream archivo(ruta);
    if (!archivo.is_open()) {
        cout << "Error: no se pudo abrir " << ruta << "\n";
        return datos;
    }
    string linea;
    getline(archivo, linea); // encabezado
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string campo;
        Paquete p{};
        try {
            getline(ss, campo, ','); p.idSeguimiento = stoi(campo);
            getline(ss, p.cliente, ',');
            getline(ss, p.telefono, ',');
            getline(ss, campo, ','); p.peso = stod(campo);
            getline(ss, campo, ','); p.prioridad = stoi(campo);
            getline(ss, p.fecha, ',');
            getline(ss, p.origen, ',');
            getline(ss, p.destino, ',');
            datos.push_back(p);
        } catch (...) {
            // Se omite la fila que no tenga formato valido.
        }
    }
    return datos;
}

bool ModuloOrdenamiento::menor(const Paquete& a, const Paquete& b, int criterio) const {
    if (criterio == 1) return a.peso < b.peso;
    if (criterio == 2) return a.prioridad < b.prioridad;
    if (criterio == 3) return a.fecha < b.fecha; // YYYY-MM-DD permite comparar texto
    return a.idSeguimiento < b.idSeguimiento;
}


int ModuloOrdenamiento::particion(vector<Paquete>& datos, int izquierda, int derecha, int criterio) const {
    Paquete pivote = datos[derecha];
    int i = izquierda - 1;
    for (int j = izquierda; j < derecha; ++j) {
        if (menor(datos[j], pivote, criterio)) {
            ++i;
            swap(datos[i], datos[j]);
        }
    }
    swap(datos[i + 1], datos[derecha]);
    return i + 1;
}

void ModuloOrdenamiento::quickSort(vector<Paquete>& datos, int izquierda, int derecha, int criterio) const {
    if (izquierda < derecha) {
        int pi = particion(datos, izquierda, derecha, criterio);
        quickSort(datos, izquierda, pi - 1, criterio);
        quickSort(datos, pi + 1, derecha, criterio);
    }
}

void ModuloOrdenamiento::burbuja(vector<Paquete>& datos, int criterio) const {
    for (size_t i = 0; i < datos.size(); ++i) {
        bool huboCambio = false;
        for (size_t j = 0; j + 1 < datos.size() - i; ++j) {
            if (menor(datos[j + 1], datos[j], criterio)) {
                swap(datos[j], datos[j + 1]);
                huboCambio = true;
            }
        }
        if (!huboCambio) break;
    }
}

void ModuloOrdenamiento::mostrarPaquetes(const vector<Paquete>& paquetes, size_t limite) const {
    if (paquetes.empty()) {
        cout << "No hay registros para mostrar.\n";
        return;
    }
    cout << "\nMostrando " << min(limite, paquetes.size()) << " de " << paquetes.size() << " paquetes:\n";
    cout << "--------------------------------------------------------------------------------\n";
    cout << "ID       Cliente                 Peso     Prioridad Fecha       Origen -> Destino\n";
    cout << "--------------------------------------------------------------------------------\n";
    for (size_t i = 0; i < min(limite, paquetes.size()); ++i) {
        const Paquete& p = paquetes[i];
        cout << p.idSeguimiento << "  " << p.cliente << "  " << p.peso << " kg  " << p.prioridad
             << "  " << p.fecha << "  " << p.origen << " -> " << p.destino << "\n";
    }
}

void ModuloOrdenamiento::ordenarInterno() {
    cout << "\nArchivo a ordenar: 1=100, 2=1000, 3=10000 registros\n";
    int lote; cout << "Seleccione: "; cin >> lote; cin.ignore(10000, '\n');
    string ruta = lote == 1 ? "data/paquetes_100.csv" : lote == 2 ? "data/paquetes_1000.csv" : lote == 3 ? "data/paquetes_10000.csv" : "";
    if (ruta.empty()) { cout << "Seleccion invalida.\n"; return; }
    vector<Paquete> original = cargarCSV(ruta);
    if (original.empty()) { cout << "No se cargaron datos. Genere o revise los CSV desde el Modulo 1.\n"; return; }
    cout << "Criterio: 1=Peso, 2=Prioridad, 3=Fecha, 4=ID\nSeleccione: ";
    int criterio; cin >> criterio; cin.ignore(10000, '\n');
    if (criterio < 1 || criterio > 4) { cout << "Criterio invalido.\n"; return; }

    vector<Paquete> rapido = original;
    vector<Paquete> lento = original;
    using reloj = chrono::high_resolution_clock;
    auto inicioQ = reloj::now();
    quickSort(rapido, 0, static_cast<int>(rapido.size()) - 1, criterio);
    auto finQ = reloj::now();
    auto inicioB = reloj::now();
    burbuja(lento, criterio);
    auto finB = reloj::now();
    auto tiempoQ = chrono::duration<double, milli>(finQ - inicioQ).count();
    auto tiempoB = chrono::duration<double, milli>(finB - inicioB).count();

    cout << "\n--- COMPARACION DE RENDIMIENTO ---\n";
    cout << "Registros: " << original.size() << "\n";
    cout << "QuickSort: " << tiempoQ << " ms (promedio esperado O(n log n))\n";
    cout << "Burbuja:  " << tiempoB << " ms (O(n^2) en promedio/peor caso)\n";
    cout << "\nResultado ordenado por QuickSort:\n";
    mostrarPaquetes(rapido);
    cout << "\nGuardar resultado ordenado en CSV? (1=Si, 0=No): ";
    int guardar; cin >> guardar; cin.ignore(10000, '\n');
    if (guardar == 1) {
        string salida = "data/ordenado_quicksort.csv";
        ofstream out(salida);
        out << "ID_Seguimiento,Cliente,Telefono,Peso,Prioridad,Fecha,Origen,Destino\n";
        for (const auto& p : rapido)
            out << p.idSeguimiento << ',' << p.cliente << ',' << p.telefono << ',' << p.peso << ',' << p.prioridad << ',' << p.fecha << ',' << p.origen << ',' << p.destino << '\n';
        cout << "Archivo guardado: " << salida << "\n";
    }
}

void ModuloOrdenamiento::ordenarExterno() {
    cout << "\nOrdenamiento externo: se ordenara por PESO usando bloques.\n";
    cout << "Archivo: 1=100, 2=1000, 3=10000 registros\nSeleccione: ";
    int lote; cin >> lote; cin.ignore(10000, '\n');
    string ruta = lote == 1 ? "data/paquetes_100.csv" : lote == 2 ? "data/paquetes_1000.csv" : lote == 3 ? "data/paquetes_10000.csv" : "";
    if (ruta.empty()) { cout << "Seleccion invalida.\n"; return; }

    const size_t TAM_BLOQUE = 500;
    auto leerRegistro = [](const string& linea, Paquete& p) -> bool {
        stringstream ss(linea); string campo;
        try {
            getline(ss, campo, ','); p.idSeguimiento = stoi(campo);
            getline(ss, p.cliente, ','); getline(ss, p.telefono, ',');
            getline(ss, campo, ','); p.peso = stod(campo);
            getline(ss, campo, ','); p.prioridad = stoi(campo);
            getline(ss, p.fecha, ','); getline(ss, p.origen, ','); getline(ss, p.destino, ',');
            return true;
        } catch (...) { return false; }
    };

    // Primera fase: leer el archivo fuente por streaming, en bloques limitados.
    ifstream fuente(ruta);
    if (!fuente.is_open()) { cout << "No se pudo abrir " << ruta << "\n"; return; }
    string linea; getline(fuente, linea); // encabezado
    vector<string> archivosBloque;
    vector<Paquete> bloque;
    bloque.reserve(TAM_BLOQUE);
    size_t totalLeidos = 0;
    while (getline(fuente, linea)) {
        Paquete p{};
        if (linea.empty() || !leerRegistro(linea, p)) continue;
        bloque.push_back(p);
        ++totalLeidos;
        if (bloque.size() == TAM_BLOQUE) {
            quickSort(bloque, 0, static_cast<int>(bloque.size()) - 1, 1);
            string nombre = "data/run_" + to_string(archivosBloque.size()) + ".csv";
            ofstream run(nombre);
            for (const auto& x : bloque)
                run << x.idSeguimiento << ',' << x.cliente << ',' << x.telefono << ',' << x.peso << ',' << x.prioridad << ',' << x.fecha << ',' << x.origen << ',' << x.destino << '\n';
            run.close(); archivosBloque.push_back(nombre); bloque.clear();
        }
    }
    fuente.close();
    if (!bloque.empty()) {
        quickSort(bloque, 0, static_cast<int>(bloque.size()) - 1, 1);
        string nombre = "data/run_" + to_string(archivosBloque.size()) + ".csv";
        ofstream run(nombre);
        for (const auto& x : bloque)
            run << x.idSeguimiento << ',' << x.cliente << ',' << x.telefono << ',' << x.peso << ',' << x.prioridad << ',' << x.fecha << ',' << x.origen << ',' << x.destino << '\n';
        run.close(); archivosBloque.push_back(nombre);
    }

    // Segunda fase: fusionar runs. En memoria solo se mantiene el registro actual de cada run.
    vector<ifstream> entradas;
    vector<Paquete> actual(archivosBloque.size());
    vector<bool> disponible(archivosBloque.size(), false);
    entradas.reserve(archivosBloque.size());
    for (size_t i = 0; i < archivosBloque.size(); ++i) {
        entradas.emplace_back(archivosBloque[i]);
        string fila;
        if (getline(entradas[i], fila)) disponible[i] = leerRegistro(fila, actual[i]);
    }
    ofstream salida("data/ordenado_externo_peso.csv");
    salida << "ID_Seguimiento,Cliente,Telefono,Peso,Prioridad,Fecha,Origen,Destino\n";
    size_t totalFusionado = 0;
    while (true) {
        int mejor = -1;
        for (size_t i = 0; i < disponible.size(); ++i) {
            if (!disponible[i]) continue;
            if (mejor == -1 || actual[i].peso < actual[mejor].peso) mejor = static_cast<int>(i);
        }
        if (mejor == -1) break;
        const Paquete& p = actual[mejor];
        salida << p.idSeguimiento << ',' << p.cliente << ',' << p.telefono << ',' << p.peso << ',' << p.prioridad << ',' << p.fecha << ',' << p.origen << ',' << p.destino << '\n';
        ++totalFusionado;
        string fila;
        if (getline(entradas[mejor], fila)) disponible[mejor] = leerRegistro(fila, actual[mejor]);
        else disponible[mejor] = false;
    }
    salida.close();
    entradas.clear();
    for (const string& nombre : archivosBloque) remove(nombre.c_str());
    cout << "Ordenamiento externo completado. Registros leidos: " << totalLeidos << "\n";
    cout << "Registros fusionados: " << totalFusionado << "\n";
    cout << "Bloques temporales generados: " << archivosBloque.size() << " (" << TAM_BLOQUE << " registros maximo por bloque)\n";
    cout << "Archivo final: data/ordenado_externo_peso.csv\n";
}

void ModuloOrdenamiento::menu() {
    int opcion;
    do {
        cout << "\n==============================================================\n";
        cout << " MODULO 3: PROCESAMIENTO Y ORDENAMIENTO DE HISTORIALES\n";
        cout << "==============================================================\n";
        cout << "1. Ordenamiento interno (QuickSort vs Burbuja) y cronometro\n";
        cout << "2. Ordenamiento externo por bloques y fusion (por peso)\n";
        cout << "0. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion; cin.ignore(10000, '\n');
        if (opcion == 1) ordenarInterno();
        else if (opcion == 2) ordenarExterno();
        else if (opcion != 0) cout << "Opcion invalida.\n";
    } while (opcion != 0);
}
