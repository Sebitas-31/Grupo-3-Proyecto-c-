#ifndef ORDENAMIENTO_H
#define ORDENAMIENTO_H

#include "Paquete.h"
#include <string>
#include <vector>

class ModuloOrdenamiento {
public:
    void menu();

private:
    std::vector<Paquete> cargarCSV(const std::string& ruta) const;
    void mostrarPaquetes(const std::vector<Paquete>& paquetes, std::size_t limite = 20) const;
    void quickSort(std::vector<Paquete>& datos, int izquierda, int derecha, int criterio) const;
    int particion(std::vector<Paquete>& datos, int izquierda, int derecha, int criterio) const;
    void burbuja(std::vector<Paquete>& datos, int criterio) const;
    bool menor(const Paquete& a, const Paquete& b, int criterio) const;
    void ordenarInterno();
    void ordenarExterno();
};

#endif
