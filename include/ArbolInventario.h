#ifndef ARBOL_INVENTARIO_H
#define ARBOL_INVENTARIO_H

#include "Paquete.h"
#include <string>

struct NodoABB {
    Paquete dato;
    NodoABB* izquierdo;
    NodoABB* derecho;

    NodoABB(const Paquete& p) : dato(p), izquierdo(nullptr), derecho(nullptr) {}
};

class ArbolInventario {
private:
    NodoABB* raiz;
    int totalPaquetes;

    // Métodos recursivos internos
    NodoABB* insertarRecursivo(NodoABB* nodo, const Paquete& p, bool& insertado);
    NodoABB* buscarRecursivo(NodoABB* nodo, int id) const;
    NodoABB* eliminarRecursivo(NodoABB* nodo, int id, bool& eliminado);
    NodoABB* encontrarMinimo(NodoABB* nodo) const;

    void inOrdenRecursivo(NodoABB* nodo) const;
    void preOrdenRecursivo(NodoABB* nodo) const;
    void postOrdenRecursivo(NodoABB* nodo) const;
    void liberarMemoria(NodoABB* nodo);

public:
    ArbolInventario();
    ~ArbolInventario(); // Destructor: libera memoria dinámica al cerrar

    bool insertar(const Paquete& p);
    Paquete* buscar(int id) const;
    bool eliminar(int id);

    void reporteInOrden() const;
    void reportePreOrden() const;
    void reportePostOrden() const;

    int cargarDesdeCSV(const std::string& rutaArchivo);
    int getTotalPaquetes() const;
};

#endif