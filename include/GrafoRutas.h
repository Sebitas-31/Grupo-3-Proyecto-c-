#ifndef GRAFO_RUTAS_H
#define GRAFO_RUTAS_H

#include <string>
#include <vector>
#include <unordered_map>

struct RutaConexion {
    int indiceCiudadDestino;       // Posición numérica de la ciudad destino
    double distanciaKilometros;    // Distancia de la carretera en km
};

class GrafoRutas {
private:
    std::vector<std::string> listaCiudades;
    std::unordered_map<std::string, int> mapaIndiceCiudad;
    std::vector<std::vector<RutaConexion>> listaAdyacencia;

    void explorarRecursivoDFS(int indiceActual, std::vector<bool>& ciudadesVisitadas) const;

public:
    GrafoRutas();

    int registrarCiudad(const std::string& nombreCiudad);
    void agregarCarretera(const std::string& ciudadOrigen, const std::string& ciudadDestino, double distanciaKilometros, bool dobleVia = true);
    int cargarRutasDesdeCSV(const std::string& rutaArchivo);

    void mostrarMapaConexiones() const;
    void buscarCiudadesPorEscalasBFS(const std::string& ciudadOrigen, int maximoEscalas) const;
    void explorarRedCompletaDFS(const std::string& ciudadOrigen) const;
    void calcularRutaMasCortaDijkstra(const std::string& ciudadOrigen, const std::string& ciudadDestino) const;

    int getTotalCiudades() const;
};

#endif