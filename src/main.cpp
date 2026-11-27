#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <algorithm>
#include <string>
#include <stdexcept>
#include <cctype>
#include "ArbolInventario.h"
#include "GrafoRutas.h"

// 1. Validar estrictamente números enteros con try-catch
int leerEntero(const std::string& mensaje) {
    std::string entrada;
    while (true) {
        std::cout << mensaje;
        std::getline(std::cin, entrada);

        size_t inicio = entrada.find_first_not_of(" \t\r\n");
        if (inicio == std::string::npos) {
            std::cout << "Error: Campo vacio. Solo se acepta caracter de numero entero.\n";
            continue;
        }
        size_t fin = entrada.find_last_not_of(" \t\r\n");
        entrada = entrada.substr(inicio, fin - inicio + 1);

        try {
            size_t procesados = 0;
            int valor = std::stoi(entrada, &procesados);

            if (procesados != entrada.length()) {
                throw std::invalid_argument("Caracteres extra detectados");
            }
            return valor;
        } catch (const std::invalid_argument&) {
            std::cout << "Error: Entrada invalida. Solo se acepta caracter de numero entero.\n";
        } catch (const std::out_of_range&) {
            std::cout << "Error: El numero ingresado es demasiado grande o pequeno.\n";
        }
    }
}

// 2. Validar números decimales (peso o kilómetros) con try-catch
double leerDouble(const std::string& mensaje) {
    std::string entrada;
    while (true) {
        std::cout << mensaje;
        std::getline(std::cin, entrada);

        size_t inicio = entrada.find_first_not_of(" \t\r\n");
        if (inicio == std::string::npos) {
            std::cout << "Error: Campo vacio. Ingrese un valor numerico valido.\n";
            continue;
        }
        size_t fin = entrada.find_last_not_of(" \t\r\n");
        entrada = entrada.substr(inicio, fin - inicio + 1);

        try {
            size_t procesados = 0;
            double valor = std::stod(entrada, &procesados);

            if (procesados != entrada.length()) {
                throw std::invalid_argument("Caracteres extra detectados");
            }
            return valor;
        } catch (const std::invalid_argument&) {
            std::cout << "Error: Entrada invalida. Solo se aceptan valores numericos (ej. 12.5).\n";
        } catch (const std::out_of_range&) {
            std::cout << "Error: El valor numerico esta fuera de rango.\n";
        }
    }
}

// 3. Validar textos que solo deben llevar letras y espacios (Clientes y Ciudades)
std::string leerTextoSoloLetras(const std::string& mensaje) {
    std::string entrada;
    while (true) {
        std::cout << mensaje;
        std::getline(std::cin, entrada);

        size_t inicio = entrada.find_first_not_of(" \t\r\n");
        if (inicio == std::string::npos) {
            std::cout << "Error: El campo no puede quedar vacio.\n";
            continue;
        }
        size_t fin = entrada.find_last_not_of(" \t\r\n");
        entrada = entrada.substr(inicio, fin - inicio + 1);

        try {
            for (unsigned char c : entrada) {
                if (std::isdigit(c)) {
                    throw std::invalid_argument("No se permiten numeros en este campo.");
                }
                if (c == ',' || std::ispunct(c)) {
                    throw std::invalid_argument("No se permiten signos ni simbolos especiales.");
                }
            }
            return entrada;
        } catch (const std::invalid_argument& e) {
            std::cout << "Error: " << e.what() << " Ingrese unicamente letras.\n";
        }
    }
}

// 4. Validar número de teléfono (solo dígitos, entre 8 y 12 números)
std::string leerTelefono(const std::string& mensaje) {
    std::string entrada;
    while (true) {
        std::cout << mensaje;
        std::getline(std::cin, entrada);

        size_t inicio = entrada.find_first_not_of(" \t\r\n");
        if (inicio == std::string::npos) {
            std::cout << "Error: El telefono no puede quedar vacio.\n";
            continue;
        }
        size_t fin = entrada.find_last_not_of(" \t\r\n");
        entrada = entrada.substr(inicio, fin - inicio + 1);

        try {
            if (entrada.length() < 8 || entrada.length() > 12) {
                throw std::invalid_argument("El telefono debe tener entre 8 y 12 digitos.");
            }
            for (unsigned char c : entrada) {
                if (!std::isdigit(c)) {
                    throw std::invalid_argument("El telefono solo acepta numeros enteros.");
                }
            }
            return entrada;
        } catch (const std::invalid_argument& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

void generarCSVPrueba(const std::string& ruta, int cantidad) {
    std::ofstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cout << "No se pudo crear el archivo en " << ruta << "\n";
        return;
    }

    archivo << "ID_Seguimiento,Cliente,Telefono,Peso,Prioridad,Fecha,Origen,Destino\n";

    std::vector<int> ids(cantidad);
    for (int i = 0; i < cantidad; ++i) {
        ids[i] = 1000 + i;
    }
    std::mt19937 rng(42);
    std::shuffle(ids.begin(), ids.end(), rng);

    std::string nombres[] = {"Carlos Perez", "Maria Lopez", "Jose Martinez", "Ana Gomez", "Luis Rivera", "Sofia Castro"};
    std::string ciudades[] = {"Tegucigalpa", "San Pedro Sula", "La Ceiba", "Comayagua", "Choluteca", "Danli"};

    for (int i = 0; i < cantidad; ++i) {
        int id = ids[i];
        std::string cliente = nombres[i % 6] + " " + std::to_string(i + 1);
        std::string tel = "9" + std::to_string(1000000 + (i * 37) % 8999999);
        double peso = 0.5 + (i % 50) * 0.5;
        int prioridad = (i % 3) + 1;
        std::string fecha = "2026-11-" + std::string((i % 28) + 1 < 10 ? "0" : "") + std::to_string((i % 28) + 1);
        std::string origen = ciudades[i % 6];
        std::string destino = ciudades[(i + 2) % 6];

        archivo << id << "," << cliente << "," << tel << ","
                << peso << "," << prioridad << "," << fecha << ","
                << origen << "," << destino << "\n";
    }

    archivo.close();
    std::cout << "Archivo generado con exito: " << ruta << " (" << cantidad << " registros)\n";
}

void generarCSVRutas(const std::string& ruta) {
    std::ofstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cout << "No se pudo crear el archivo en " << ruta << "\n";
        return;
    }

    archivo << "Origen,Destino,Distancia_KM\n";
    archivo << "Tegucigalpa,Comayagua,85\n";
    archivo << "Comayagua,San Pedro Sula,160\n";
    archivo << "San Pedro Sula,La Ceiba,190\n";
    archivo << "Comayagua,La Ceiba,260\n";
    archivo << "Tegucigalpa,Danli,95\n";
    archivo << "Tegucigalpa,Choluteca,135\n";
    archivo << "Danli,Choluteca,180\n";

    archivo.close();
    std::cout << "Archivo de mapa generado con exito: " << ruta << "\n";
}

void menuModulo1(ArbolInventario& inventario) {
    int opcion = 0;
    do {
        std::cout << "\n-------------------------------------------------------------------\n";
        std::cout << "   MODULO 1: INVENTARIO Y CATALOGO (ARBOL BINARIO DE BUSQUEDA)     \n";
        std::cout << "   Paquetes activos en inventario: " << inventario.getTotalPaquetes() << "\n";
        std::cout << "-------------------------------------------------------------------\n";
        std::cout << "1. Generar archivos CSV de prueba (100, 1000 y 10000 paquetes)\n";
        std::cout << "2. Cargar paquetes desde archivo CSV al inventario\n";
        std::cout << "3. Registrar un nuevo paquete manualmente\n";
        std::cout << "4. Buscar paquete por numero de seguimiento\n";
        std::cout << "5. Eliminar paquete entregado del inventario\n";
        std::cout << "6. Listar todos los paquetes ordenados por ID (Recorrido In-Orden)\n";
        std::cout << "7. Listar inventario por jerarquia de raiz (Recorrido Pre-Orden)\n";
        std::cout << "8. Listar inventario desde las hojas (Recorrido Post-Orden)\n";
        std::cout << "0. Volver al Menu Principal\n";

        opcion = leerEntero("Seleccione una opcion: ");

        if (opcion == 1) {
            generarCSVPrueba("data/paquetes_100.csv", 100);
            generarCSVPrueba("data/paquetes_1000.csv", 1000);
            generarCSVPrueba("data/paquetes_10000.csv", 10000);
        }
        else if (opcion == 2) {
            int lote = leerEntero("Que archivo desea cargar? (1 = 100, 2 = 1000, 3 = 10000): ");
            if (lote < 1 || lote > 3) {
                std::cout << "Opcion de lote invalida. Debe elegir 1, 2 o 3.\n";
                continue;
            }
            std::string ruta = "data/paquetes_100.csv";
            if (lote == 2) ruta = "data/paquetes_1000.csv";
            else if (lote == 3) ruta = "data/paquetes_10000.csv";

            int cargados = inventario.cargarDesdeCSV(ruta);
            std::cout << "Se cargaron " << cargados << " paquetes nuevos al inventario.\n";
        }
        else if (opcion == 3) {
            Paquete p;
            p.idSeguimiento = leerEntero("Numero de seguimiento (entero): ");
            p.cliente = leerTextoSoloLetras("Nombre del cliente: ");
            p.telefono = leerTelefono("Telefono (8 a 12 digitos): ");

            do {
                p.peso = leerDouble("Peso (kg): ");
                if (p.peso <= 0) std::cout << "Error: El peso debe ser mayor a 0.\n";
            } while (p.peso <= 0);

            do {
                p.prioridad = leerEntero("Prioridad (1=Alta, 2=Media, 3=Baja): ");
                if (p.prioridad < 1 || p.prioridad > 3) {
                    std::cout << "Error: La prioridad debe ser 1, 2 o 3.\n";
                }
            } while (p.prioridad < 1 || p.prioridad > 3);

            std::cout << "Fecha (YYYY-MM-DD): ";
            std::getline(std::cin, p.fecha);

            p.origen = leerTextoSoloLetras("Ciudad Origen: ");
            p.destino = leerTextoSoloLetras("Ciudad Destino: ");

            if (inventario.insertar(p)) {
                std::cout << "Paquete registrado correctamente.\n";
            } else {
                std::cout << "Error: Ya existe un paquete con ese numero de seguimiento.\n";
            }
        }
        else if (opcion == 4) {
            int id = leerEntero("Ingrese el numero de seguimiento a buscar: ");
            Paquete* encontrado = inventario.buscar(id);
            if (encontrado != nullptr) {
                std::cout << "\n--- Paquete Encontrado ---\n";
                encontrado->mostrar();
            } else {
                std::cout << "No se encontro ningun paquete con ID " << id << ".\n";
            }
        }
        else if (opcion == 5) {
            int id = leerEntero("Ingrese el numero de seguimiento del paquete entregado: ");
            if (inventario.eliminar(id)) {
                std::cout << "Paquete " << id << " eliminado del inventario activo.\n";
            } else {
                std::cout << "No se encontro el paquete con ID " << id << ".\n";
            }
        }
        else if (opcion == 6) {
            std::cout << "\n--- LISTADO DE PAQUETES ORDENADOS POR ID (IN-ORDEN) ---\n";
            inventario.reporteInOrden();
        }
        else if (opcion == 7) {
            std::cout << "\n--- LISTADO JERARQUICO DESDE RAIZ (PRE-ORDEN) ---\n";
            inventario.reportePreOrden();
        }
        else if (opcion == 8) {
            std::cout << "\n--- LISTADO DESDE NODOS HOJA (POST-ORDEN) ---\n";
            inventario.reportePostOrden();
        }
        else if (opcion != 0) {
            std::cout << "Opcion fuera de rango. Seleccione un numero del 0 al 8.\n";
        }

    } while (opcion != 0);
}

void menuModulo2(GrafoRutas& grafo) {
    int opcion = 0;
    do {
        std::cout << "\n-------------------------------------------------------------------\n";
        std::cout << "   MODULO 2: RED DE DISTRIBUCION Y RUTAS (GRAFOS PONDERADOS)       \n";
        std::cout << "   Ciudades registradas en el mapa: " << grafo.getTotalCiudades() << "\n";
        std::cout << "-------------------------------------------------------------------\n";
        std::cout << "1. Generar archivo CSV de carreteras (data/rutas.csv)\n";
        std::cout << "2. Cargar mapa de ciudades desde data/rutas.csv\n";
        std::cout << "3. Agregar una nueva carretera manualmente\n";
        std::cout << "4. Mostrar mapa completo de conexiones entre ciudades\n";
        std::cout << "5. Ver ciudades alcanzables segun numero de escalas (Anchura - BFS)\n";
        std::cout << "6. Verificar conexion completa de toda la red (Profundidad - DFS)\n";
        std::cout << "7. Calcular la ruta mas corta en kilometros (Algoritmo de Dijkstra)\n";
        std::cout << "0. Volver al Menu Principal\n";

        opcion = leerEntero("Seleccione una opcion: ");

        if (opcion == 1) {
            generarCSVRutas("data/rutas.csv");
        }
        else if (opcion == 2) {
            int carreteras = grafo.cargarRutasDesdeCSV("data/rutas.csv");
            std::cout << "Se cargaron " << carreteras << " carreteras (" << grafo.getTotalCiudades() << " ciudades).\n";
        }
        else if (opcion == 3) {
            std::string origen = leerTextoSoloLetras("Ciudad de salida: ");
            std::string destino = leerTextoSoloLetras("Ciudad de destino: ");

            double km = 0;
            do {
                km = leerDouble("Distancia de la carretera (km): ");
                if (km <= 0) std::cout << "Error: La distancia debe ser mayor a 0.\n";
            } while (km <= 0);

            grafo.agregarCarretera(origen, destino, km, true);
            std::cout << "Carretera agregada correctamente al mapa.\n";
        }
        else if (opcion == 4) {
            grafo.mostrarMapaConexiones();
        }
        else if (opcion == 5) {
            std::string origen = leerTextoSoloLetras("Ciudad de partida: ");
            int escalas = leerEntero("Numero maximo de escalas (saltos): ");
            grafo.buscarCiudadesPorEscalasBFS(origen, escalas);
        }
        else if (opcion == 6) {
            std::string origen = leerTextoSoloLetras("Ciudad de partida para verificar la red: ");
            grafo.explorarRedCompletaDFS(origen);
        }
        else if (opcion == 7) {
            std::string origen = leerTextoSoloLetras("Ciudad de salida: ");
            std::string destino = leerTextoSoloLetras("Ciudad de destino: ");
            grafo.calcularRutaMasCortaDijkstra(origen, destino);
        }
        else if (opcion != 0) {
            std::cout << "Opcion fuera de rango. Seleccione un numero del 0 al 7.\n";
        }

    } while (opcion != 0);
}

int main() {
    ArbolInventario inventario;
    GrafoRutas grafo;
    int opcionPrincipal = 0;

    do {
        std::cout << "\n===================================================================\n";
        std::cout << "            LOGITRACK C++ | SISTEMA INTEGRAL DE ENVIOS             \n";
        std::cout << "===================================================================\n";
        std::cout << "1. Modulo 1: Inventario y Catalogo (Arbol Binario de Busqueda - ABB)\n";
        std::cout << "2. Modulo 2: Red de Distribucion y Rutas (Grafos Ponderados)\n";
        std::cout << "0. Salir del sistema\n";

        opcionPrincipal = leerEntero("Seleccione un modulo: ");

        if (opcionPrincipal == 1) {
            menuModulo1(inventario);
        } else if (opcionPrincipal == 2) {
            menuModulo2(grafo);
        } else if (opcionPrincipal != 0) {
            std::cout << "Opcion fuera de rango. Seleccione 0, 1 o 2.\n";
        }

    } while (opcionPrincipal != 0);

    std::cout << "Sistema cerrado correctamente.\n";
    return 0;
}