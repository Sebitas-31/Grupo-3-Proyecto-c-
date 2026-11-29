#include "GrafoRutas.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <limits>
#include <algorithm>
#include <iomanip>

GrafoRutas::GrafoRutas() {}

int GrafoRutas::registrarCiudad(const std::string& nombreCiudad) {
    auto buscador = mapaIndiceCiudad.find(nombreCiudad);
    if (buscador != mapaIndiceCiudad.end()) {
        return buscador->second;
    }

    int nuevoIndice = static_cast<int>(listaCiudades.size());
    listaCiudades.push_back(nombreCiudad);
    mapaIndiceCiudad[nombreCiudad] = nuevoIndice;
    listaAdyacencia.emplace_back();
    return nuevoIndice;
}

void GrafoRutas::agregarCarretera(const std::string& ciudadOrigen, const std::string& ciudadDestino, double distanciaKilometros, bool dobleVia) {
    int indiceOrigen = registrarCiudad(ciudadOrigen);
    int indiceDestino = registrarCiudad(ciudadDestino);

    listaAdyacencia[indiceOrigen].push_back({indiceDestino, distanciaKilometros});
    if (dobleVia) {
        listaAdyacencia[indiceDestino].push_back({indiceOrigen, distanciaKilometros});
    }
}

int GrafoRutas::cargarRutasDesdeCSV(const std::string& rutaArchivo) {
    std::ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        std::cout << "Error: No se pudo abrir el archivo " << rutaArchivo << "\n";
        return 0;
    }

    listaCiudades.clear();
    mapaIndiceCiudad.clear();
    listaAdyacencia.clear();

    std::string linea;
    std::getline(archivo, linea); // Saltar fila de encabezados

    int carreterasCargadas = 0;
    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;

        std::stringstream flujoLinea(linea);
        std::string ciudadOrigen, ciudadDestino, distanciaTexto;

        std::getline(flujoLinea, ciudadOrigen, ',');
        std::getline(flujoLinea, ciudadDestino, ',');
        std::getline(flujoLinea, distanciaTexto, ',');

        if (!ciudadOrigen.empty() && !ciudadDestino.empty() && !distanciaTexto.empty()) {
            try {
                double distanciaKilometros = std::stod(distanciaTexto);
                agregarCarretera(ciudadOrigen, ciudadDestino, distanciaKilometros, true);
                carreterasCargadas++;
            } catch (...) {
                // Ignorar líneas con formato numérico inválido
            }
        }
    }

    archivo.close();
    return carreterasCargadas;
}

void GrafoRutas::mostrarMapaConexiones() const {
    if (listaCiudades.empty()) {
        std::cout << "El mapa de rutas esta vacio. Cargue primero el archivo CSV.\n";
        return;
    }

    std::cout << "\n--- MAPA COMPLETO DE CARRETERAS (LISTA DE ADYACENCIA) ---\n";
    for (size_t i = 0; i < listaCiudades.size(); ++i) {
        std::cout << "[" << listaCiudades[i] << "] conecta con -> ";
        for (size_t j = 0; j < listaAdyacencia[i].size(); ++j) {
            int destino = listaAdyacencia[i][j].indiceCiudadDestino;
            double kilometros = listaAdyacencia[i][j].distanciaKilometros;
            std::cout << listaCiudades[destino] << " (" << kilometros << " km)";
            if (j + 1 < listaAdyacencia[i].size()) std::cout << ", ";
        }
        std::cout << "\n";
    }
}

// --- BUSQUEDA EN ANCHURA (BFS): CIUDADES ALCANZABLES SEGUN NUMERO DE ESCALAS ---
void GrafoRutas::buscarCiudadesPorEscalasBFS(const std::string& ciudadOrigen, int maximoEscalas) const {
    auto buscador = mapaIndiceCiudad.find(ciudadOrigen);
    if (buscador == mapaIndiceCiudad.end()) {
        std::cout << "La ciudad '" << ciudadOrigen << "' no existe en el mapa.\n";
        return;
    }

    int indiceInicio = buscador->second;
    int totalCiudades = static_cast<int>(listaCiudades.size());
    std::vector<int> escalasNecesarias(totalCiudades, -1);
    std::queue<int> colaCiudades;

    escalasNecesarias[indiceInicio] = 0;
    colaCiudades.push(indiceInicio);

    std::cout << "\n--- CIUDADES ALCANZABLES DESDE " << ciudadOrigen
              << " EN MAXIMO " << maximoEscalas << " ESCALA(S) (BFS) ---\n";

    while (!colaCiudades.empty()) {
        int ciudadActual = colaCiudades.front();
        colaCiudades.pop();

        std::cout << "Escala " << escalasNecesarias[ciudadActual] << ": " << listaCiudades[ciudadActual] << "\n";

        if (escalasNecesarias[ciudadActual] < maximoEscalas) {
            for (const auto& conexion : listaAdyacencia[ciudadActual]) {
                int ciudadVecina = conexion.indiceCiudadDestino;
                if (escalasNecesarias[ciudadVecina] == -1) {
                    escalasNecesarias[ciudadVecina] = escalasNecesarias[ciudadActual] + 1;
                    colaCiudades.push(ciudadVecina);
                }
            }
        }
    }
}

// --- BUSQUEDA EN PROFUNDIDAD (DFS): EXPLORACION COMPLETA DE LA RED ---
void GrafoRutas::explorarRedCompletaDFS(const std::string& ciudadOrigen) const {
    auto buscador = mapaIndiceCiudad.find(ciudadOrigen);
    if (buscador == mapaIndiceCiudad.end()) {
        std::cout << "La ciudad '" << ciudadOrigen << "' no existe en el mapa.\n";
        return;
    }

    std::vector<bool> ciudadesVisitadas(listaCiudades.size(), false);
    std::cout << "\n--- EXPLORACION COMPLETA DE LA RED DESDE " << ciudadOrigen << " (DFS) ---\n";
    explorarRecursivoDFS(buscador->second, ciudadesVisitadas);
    std::cout << "FIN DEL RECORRIDO\n";
}

void GrafoRutas::explorarRecursivoDFS(int indiceActual, std::vector<bool>& ciudadesVisitadas) const {
    ciudadesVisitadas[indiceActual] = true;
    std::cout << listaCiudades[indiceActual] << " -> ";

    for (const auto& conexion : listaAdyacencia[indiceActual]) {
        int ciudadVecina = conexion.indiceCiudadDestino;
        if (!ciudadesVisitadas[ciudadVecina]) {
            explorarRecursivoDFS(ciudadVecina, ciudadesVisitadas);
        }
    }
}

// --- ALGORITMO DE DIJKSTRA: RUTA MAS CORTA EN KILOMETROS ---
void GrafoRutas::calcularRutaMasCortaDijkstra(const std::string& ciudadOrigen, const std::string& ciudadDestino) const {
    auto buscadorOrigen = mapaIndiceCiudad.find(ciudadOrigen);
    auto buscadorDestino = mapaIndiceCiudad.find(ciudadDestino);

    if (buscadorOrigen == mapaIndiceCiudad.end() || buscadorDestino == mapaIndiceCiudad.end()) {
        std::cout << "Error: Verifique que ambas ciudades existan en el mapa.\n";
        return;
    }

    int indiceInicio = buscadorOrigen->second;
    int indiceMeta = buscadorDestino->second;
    int totalCiudades = static_cast<int>(listaCiudades.size());

    const double INFINITO = std::numeric_limits<double>::infinity();
    std::vector<double> distanciasMinimas(totalCiudades, INFINITO);
    std::vector<int> ciudadAnterior(totalCiudades, -1);

    using DistanciaCiudad = std::pair<double, int>;
    std::priority_queue<DistanciaCiudad, std::vector<DistanciaCiudad>, std::greater<DistanciaCiudad>> colaPrioridad;

    distanciasMinimas[indiceInicio] = 0.0;
    colaPrioridad.push({0.0, indiceInicio});

    while (!colaPrioridad.empty()) {
        double distanciaAcumulada = colaPrioridad.top().first;
        int ciudadActual = colaPrioridad.top().second;
        colaPrioridad.pop();

        if (distanciaAcumulada > distanciasMinimas[ciudadActual]) continue;
        if (ciudadActual == indiceMeta) break;

        for (const auto& conexion : listaAdyacencia[ciudadActual]) {
            int ciudadVecina = conexion.indiceCiudadDestino;
            double kilometrosTramo = conexion.distanciaKilometros;

            if (distanciasMinimas[ciudadActual] + kilometrosTramo < distanciasMinimas[ciudadVecina]) {
                distanciasMinimas[ciudadVecina] = distanciasMinimas[ciudadActual] + kilometrosTramo;
                ciudadAnterior[ciudadVecina] = ciudadActual;
                colaPrioridad.push({distanciasMinimas[ciudadVecina], ciudadVecina});
            }
        }
    }

    std::cout << "\n--- RUTA MAS CORTA EN KILOMETROS (DIJKSTRA) ---\n";
    if (distanciasMinimas[indiceMeta] == INFINITO) {
        std::cout << "No existe carretera conectada entre " << ciudadOrigen << " y " << ciudadDestino << ".\n";
        return;
    }

    std::vector<int> rutaOptima;
    for (int indice = indiceMeta; indice != -1; indice = ciudadAnterior[indice]) {
        rutaOptima.push_back(indice);
    }
    std::reverse(rutaOptima.begin(), rutaOptima.end());

    std::cout << "Ciudad de salida  : " << ciudadOrigen << "\n";
    std::cout << "Ciudad de destino : " << ciudadDestino << "\n";
    std::cout << "Distancia total   : " << std::fixed << std::setprecision(1) << distanciasMinimas[indiceMeta] << " km\n";
    std::cout << "Camino sugerido   : ";
    for (size_t i = 0; i < rutaOptima.size(); ++i) {
        std::cout << listaCiudades[rutaOptima[i]];
        if (i + 1 < rutaOptima.size()) std::cout << " -> ";
    }
    std::cout << "\n";
}

int GrafoRutas::getTotalCiudades() const {
    return static_cast<int>(listaCiudades.size());
}