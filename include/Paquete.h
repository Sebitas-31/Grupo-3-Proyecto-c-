#ifndef PAQUETE_H
#define PAQUETE_H

#include <iostream>
#include <string>
#include <iomanip>

struct Paquete {
    int idSeguimiento;      // Clave principal para ordenar en el Árbol
    std::string cliente;    // Nombre del remitente
    std::string telefono;   // Teléfono de contacto
    double peso;            // Peso en kg
    int prioridad;          // 1 = Alta, 2 = Media, 3 = Baja
    std::string fecha;      // Formato YYYY-MM-DD
    std::string origen;     // Ciudad de salida
    std::string destino;    // Ciudad de entrega

    void mostrar() const {
        std::cout << "ID: " << std::setw(6) << idSeguimiento
                  << " | Cliente: " << std::setw(18) << std::left << cliente << std::right
                  << " | Tel: " << std::setw(9) << telefono
                  << " | Peso: " << std::setw(5) << std::fixed << std::setprecision(1) << peso << " kg"
                  << " | Prio: " << prioridad
                  << " | Ruta: " << origen << " -> " << destino << "\n";
    }
};

#endif