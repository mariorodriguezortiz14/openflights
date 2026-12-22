#ifndef GRAFO_H
#define GRAFO_H

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

struct ResultadoCamino {
    bool encontrado;
    double distanciaTotal;
    int numVuelos;
    std::vector<std::string> ruta;
};

class Grafo {
private:
    struct Arista {
        int destino;
        double peso;
    };

    std::vector<std::string> idACodigo;
    std::unordered_map<std::string, int> codigoAId;
    std::vector<std::vector<Arista>> ady;
    std::size_t totalAristas_;

    int obtenerOCrearId(const std::string& codigo);
    int buscarId(const std::string& codigo) const;
    static std::string aMayusculas(const std::string& texto);

public:
    Grafo();

    void limpiar();
    bool agregarRuta(const std::string& origen, const std::string& destino,
                     double peso = 1.0);
    // Ordena nodos y aristas alfabeticamente y elimina rutas duplicadas
    // (conservando la de menor peso) para garantizar reproducibilidad.
    void normalizar();

    bool cargarDesdeArchivo(const std::string& rutaArchivo);

    std::size_t numVertices() const;
    std::size_t numAristas() const;
    bool existeAeropuerto(const std::string& codigo) const;

    // P1: Aeropuertos alcanzables desde origen (sin incluir el propio origen).
    std::vector<std::string> alcanzablesBFS(const std::string& origen) const;

    // P2: Ruta con menor numero de vuelos (BFS).
    ResultadoCamino caminoMinimoVuelosBFS(const std::string& origen,
                                          const std::string& destino) const;

    // P3: Ruta de menor distancia total (Dijkstra, requiere pesos >= 0).
    ResultadoCamino caminoMinimoDistanciaDijkstra(
        const std::string& origen, const std::string& destino) const;

    // P5: Componentes fuertemente conexas (Tarjan iterativo en 1 DFS).
    std::vector<std::vector<std::string>>
    componentesFuertementeConexasTarjan() const;
};

#endif
