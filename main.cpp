#include "Grafo.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static string aMinusculas(const string& texto) {
    string res = texto;
    for (size_t i = 0; i < res.size(); ++i) {
        res[i] = static_cast<char>(
            tolower(static_cast<unsigned char>(res[i])));
    }
    return res;
}

static void mostrarRuta(const ResultadoCamino& res) {
    for (size_t i = 0; i < res.ruta.size(); ++i) {
        if (i > 0) {
            cout << " -> ";
        }
        cout << res.ruta[i];
    }
    cout << "\n";
}

static void mostrarInfo(const Grafo& g, const string& archivo) {
    cout << "=== Resumen del grafo ===\n";
    cout << "Archivo: " << archivo << "\n";
    cout << "Aeropuertos (vertices): " << g.numVertices() << "\n";
    cout << "Rutas directas unicas (aristas): " << g.numAristas() << "\n";
}

static void ejecutarP1(const Grafo& g, const string& origen) {
    cout << "=== P1: Aeropuertos alcanzables desde " << origen
              << " (BFS) ===\n";
    if (!g.existeAeropuerto(origen)) {
        cout << "El aeropuerto '" << origen << "' no existe en el grafo.\n";
        return;
    }

    vector<std::string> alcanzables = g.alcanzablesBFS(origen);
    cout << "Total alcanzables (sin contar el origen): "
              << alcanzables.size() << "\n";
    for (size_t i = 0; i < alcanzables.size(); ++i) {
        if (i > 0) {
            cout << " ";
        }
        cout << alcanzables[i];
    }
    if (!alcanzables.empty()) {
        cout << "\n";
    }
}

static void ejecutarP2(const Grafo& g, const string& origen,
                       const string& destino) {
    cout << "=== P2: Menor numero de vuelos " << origen << " -> "
              << destino << " (BFS) ===\n";
    if (!g.existeAeropuerto(origen)) {
        cout << "El aeropuerto de origen '" << origen
                  << "' no existe en el grafo.\n";
        return;
    }
    if (!g.existeAeropuerto(destino)) {
        cout << "El aeropuerto de destino '" << destino
                  << "' no existe en el grafo.\n";
        return;
    }

    ResultadoCamino res = g.caminoMinimoVuelosBFS(origen, destino);
    if (!res.encontrado) {
        cout << "No existe ruta entre " << origen << " y " << destino
                  << ".\n";
        return;
    }

    cout << "Vuelos: " << res.numVuelos << "\n";
    cout << "Distancia acumulada: " << fixed << setprecision(2)
              << res.distanciaTotal << "\n";
    cout << "Ruta: ";
    mostrarRuta(res);
}

static void ejecutarP3(const Grafo& g, const string& origen,
                       const string& destino) {
    cout << "=== P3: Ruta de menor distancia " << origen << " -> "
              << destino << " (Dijkstra) ===\n";
    if (!g.existeAeropuerto(origen)) {
        cout << "El aeropuerto de origen '" << origen
                  << "' no existe en el grafo.\n";
        return;
    }
    if (!g.existeAeropuerto(destino)) {
        cout << "El aeropuerto de destino '" << destino
                  << "' no existe en el grafo.\n";
        return;
    }

    ResultadoCamino res = g.caminoMinimoDistanciaDijkstra(origen, destino);
    if (!res.encontrado) {
        cout << "No existe ruta entre " << origen << " y " << destino
                  << ".\n";
        return;
    }

    cout << "Distancia total: " << fixed << setprecision(2) << res.distanciaTotal << "\n";
    cout << "Vuelos: " << res.numVuelos << "\n";
    cout << "Ruta: ";
    mostrarRuta(res);
}

static void ejecutarP4(const Grafo& g) {
    cout << "=== P4: Componentes fuertemente conexas (Tarjan) ===\n";
    vector<vector<string>> sccs =g.componentesFuertementeConexasTarjan();

    size_t noTriviales = 0;
    size_t maxTam = 0;
    for (size_t i = 0; i < sccs.size(); ++i) {
        if (sccs[i].size() >= 2) {
            ++noTriviales;
        }
        if (sccs[i].size() > maxTam) {
            maxTam = sccs[i].size();
        }
    }

    cout << "Total de componentes: " << sccs.size() << "\n";
    cout << "Componentes con 2 o mas aeropuertos: " << noTriviales << "\n";
    cout << "Tamano de la componente mayor: " << maxTam << "\n";

    for (size_t i = 0; i < sccs.size(); ++i) {
        cout << "C" << (i + 1) << " (tam=" << sccs[i].size() << "): ";
        for (size_t j = 0; j < sccs[i].size(); ++j) {
            if (j > 0) {
                cout << " ";
            }
            cout << sccs[i][j];
        }
        cout << "\n";
    }
}

static void mostrarUso(const char* prog) {
    cerr << "Uso:\n"
              << "  " << prog << " vuelos_grafo.txt                     (menu interactivo)\n"
              << "  " << prog << " vuelos_grafo.txt info\n"
              << "  " << prog << " vuelos_grafo.txt p1 <ORIGEN>\n"
              << "  " << prog << " vuelos_grafo.txt p2 <ORIGEN> <DESTINO>\n"
              << "  " << prog << " vuelos_grafo.txt p3 <ORIGEN> <DESTINO>\n"
              << "  " << prog << " vuelos_grafo.txt p4\n"
              << "  " << prog << " vuelos_grafo.txt all <ORIGEN> <DESTINO>\n";
}

static void menuInteractivo(const Grafo& g, const string& archivo) {
    int opcion = -1;
    while (true) {
        cout << "\n--- OpenFlights ---\n"
                  << "1. Info del grafo\n"
                  << "2. P1: Aeropuertos alcanzables (BFS)\n"
                  << "3. P2: Menor numero de vuelos (BFS)\n"
                  << "4. P3: Ruta de menor distancia (Dijkstra)\n"
                  << "5. P4: Componentes fuertemente conexas (Tarjan)\n"
                  << "0. Salir\n"
                  << "Opcion: ";
        if (!(cin >> opcion) || opcion == 0) {
            break;
        }

        string origen, destino;
        if (opcion == 1) {
            mostrarInfo(g, archivo);
        } else if (opcion == 2) {
            cout << "Aeropuerto origen: ";
            if (cin >> origen) {
                ejecutarP1(g, origen);
            }
        } else if (opcion == 3) {
            cout << "Origen y destino: ";
            if (cin >> origen >> destino) {
                ejecutarP2(g, origen, destino);
            }
        } else if (opcion == 4) {
            cout << "Origen y destino: ";
            if (cin >> origen >> destino) {
                ejecutarP3(g, origen, destino);
            }
        } else if (opcion == 5) {
            ejecutarP4(g);
        } else {
            cout << "Opcion no valida.\n";
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        mostrarUso(argv[0]);
        return 1;
    }

    string archivo = argv[1];
    Grafo grafo;
    if (!grafo.cargarDesdeArchivo(archivo)) {
        return 1;
    }

    if (argc == 2) {
        menuInteractivo(grafo, archivo);
        return 0;
    }

    string modo = aMinusculas(argv[2]);
    if (modo == "info" && argc == 3) {
        mostrarInfo(grafo, archivo);
    } else if (modo == "p1" && argc == 4) {
        ejecutarP1(grafo, argv[3]);
    } else if (modo == "p2" && argc == 5) {
        ejecutarP2(grafo, argv[3], argv[4]);
    } else if (modo == "p3" && argc == 5) {
        ejecutarP3(grafo, argv[3], argv[4]);
    } else if (modo == "p4" && argc == 3) {
        ejecutarP4(grafo);
    } else if (modo == "all" && argc == 5) {
        mostrarInfo(grafo, archivo);
        ejecutarP1(grafo, argv[3]);
        ejecutarP2(grafo, argv[3], argv[4]);
        ejecutarP3(grafo, argv[3], argv[4]);
        ejecutarP4(grafo);
    } else {
        mostrarUso(argv[0]);
        return 1;
    }

    return 0;
}
