#include "ArbolInventario.h"
#include <iostream>
#include <fstream>
#include <sstream>

ArbolInventario::ArbolInventario() : raiz(nullptr), totalPaquetes(0) {}

ArbolInventario::~ArbolInventario() {
    liberarMemoria(raiz);
}

void ArbolInventario::liberarMemoria(NodoABB* nodo) {
    if (nodo == nullptr) return;
    liberarMemoria(nodo->izquierdo);
    liberarMemoria(nodo->derecho);
    delete nodo;
}

// --- INSERCIÓN ---
bool ArbolInventario::insertar(const Paquete& p) {
    bool insertado = false;
    raiz = insertarRecursivo(raiz, p, insertado);
    if (insertado) totalPaquetes++;
    return insertado;
}

NodoABB* ArbolInventario::insertarRecursivo(NodoABB* nodo, const Paquete& p, bool& insertado) {
    if (nodo == nullptr) {
        insertado = true;
        return new NodoABB(p);
    }

    if (p.idSeguimiento < nodo->dato.idSeguimiento) {
        nodo->izquierdo = insertarRecursivo(nodo->izquierdo, p, insertado);
    } else if (p.idSeguimiento > nodo->dato.idSeguimiento) {
        nodo->derecho = insertarRecursivo(nodo->derecho, p, insertado);
    } else {
        // Si el ID ya existe, no se duplica
        insertado = false;
    }
    return nodo;
}

// --- BÚSQUEDA ---
Paquete* ArbolInventario::buscar(int id) const {
    NodoABB* encontrado = buscarRecursivo(raiz, id);
    if (encontrado != nullptr) {
        return &(encontrado->dato);
    }
    return nullptr;
}

NodoABB* ArbolInventario::buscarRecursivo(NodoABB* nodo, int id) const {
    if (nodo == nullptr || nodo->dato.idSeguimiento == id) {
        return nodo;
    }
    if (id < nodo->dato.idSeguimiento) {
        return buscarRecursivo(nodo->izquierdo, id);
    }
    return buscarRecursivo(nodo->derecho, id);
}

// --- ELIMINACIÓN ---
bool ArbolInventario::eliminar(int id) {
    bool eliminado = false;
    raiz = eliminarRecursivo(raiz, id, eliminado);
    if (eliminado) totalPaquetes--;
    return eliminado;
}

NodoABB* ArbolInventario::encontrarMinimo(NodoABB* nodo) const {
    while (nodo != nullptr && nodo->izquierdo != nullptr) {
        nodo = nodo->izquierdo;
    }
    return nodo;
}

NodoABB* ArbolInventario::eliminarRecursivo(NodoABB* nodo, int id, bool& eliminado) {
    if (nodo == nullptr) return nullptr;

    if (id < nodo->dato.idSeguimiento) {
        nodo->izquierdo = eliminarRecursivo(nodo->izquierdo, id, eliminado);
    } else if (id > nodo->dato.idSeguimiento) {
        nodo->derecho = eliminarRecursivo(nodo->derecho, id, eliminado);
    } else {
        // Nodo encontrado
        eliminado = true;

        // Caso 1: Sin hijos (hoja)
        if (nodo->izquierdo == nullptr && nodo->derecho == nullptr) {
            delete nodo;
            return nullptr;
        }
        // Caso 2: Un solo hijo
        if (nodo->izquierdo == nullptr) {
            NodoABB* temp = nodo->derecho;
            delete nodo;
            return temp;
        }
        if (nodo->derecho == nullptr) {
            NodoABB* temp = nodo->izquierdo;
            delete nodo;
            return temp;
        }
        // Caso 3: Dos hijos -> reemplazar por el menor del subárbol derecho
        NodoABB* sucesor = encontrarMinimo(nodo->derecho);
        nodo->dato = sucesor->dato;
        bool dummy = false;
        nodo->derecho = eliminarRecursivo(nodo->derecho, sucesor->dato.idSeguimiento, dummy);
    }
    return nodo;
}

// --- RECORRIDOS ---
void ArbolInventario::reporteInOrden() const {
    if (raiz == nullptr) {
        std::cout << "El inventario esta vacio.\n";
        return;
    }
    inOrdenRecursivo(raiz);
}

void ArbolInventario::inOrdenRecursivo(NodoABB* nodo) const {
    if (nodo == nullptr) return;
    inOrdenRecursivo(nodo->izquierdo);
    nodo->dato.mostrar();
    inOrdenRecursivo(nodo->derecho);
}

void ArbolInventario::reportePreOrden() const {
    if (raiz == nullptr) {
        std::cout << "El inventario esta vacio.\n";
        return;
    }
    preOrdenRecursivo(raiz);
}

void ArbolInventario::preOrdenRecursivo(NodoABB* nodo) const {
    if (nodo == nullptr) return;
    nodo->dato.mostrar();
    preOrdenRecursivo(nodo->izquierdo);
    preOrdenRecursivo(nodo->derecho);
}

void ArbolInventario::reportePostOrden() const {
    if (raiz == nullptr) {
        std::cout << "El inventario esta vacio.\n";
        return;
    }
    postOrdenRecursivo(raiz);
}

void ArbolInventario::postOrdenRecursivo(NodoABB* nodo) const {
    if (nodo == nullptr) return;
    postOrdenRecursivo(nodo->izquierdo);
    postOrdenRecursivo(nodo->derecho);
    nodo->dato.mostrar();
}

// --- CARGA DESDE CSV ---
int ArbolInventario::cargarDesdeCSV(const std::string& rutaArchivo) {
    std::ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        std::cout << "Error: No se pudo abrir el archivo " << rutaArchivo << "\n";
        return 0;
    }

    std::string linea;
    std::getline(archivo, linea); // Saltar la primera línea (encabezados)

    int cargados = 0;
    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;

        std::stringstream ss(linea);
        std::string campo;
        Paquete p;

        try {
            std::getline(ss, campo, ','); p.idSeguimiento = std::stoi(campo);
            std::getline(ss, p.cliente, ',');
            std::getline(ss, p.telefono, ',');
            std::getline(ss, campo, ','); p.peso = std::stod(campo);
            std::getline(ss, campo, ','); p.prioridad = std::stoi(campo);
            std::getline(ss, p.fecha, ',');
            std::getline(ss, p.origen, ',');
            std::getline(ss, p.destino, ',');

            if (insertar(p)) {
                cargados++;
            }
        } catch (...) {
            // Ignora líneas mal formateadas si las hubiera
        }
    }

    archivo.close();
    return cargados;
}

int ArbolInventario::getTotalPaquetes() const {
    return totalPaquetes;
}