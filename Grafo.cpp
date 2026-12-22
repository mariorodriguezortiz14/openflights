#include "Grafo.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <stack>

using namespace std;

Grafo::Grafo() : totalAristas_(0) {}

void Grafo::limpiar() {
    idACodigo.clear();
    codigoAId.clear();
    ady.clear();
    totalAristas_ = 0;
}

string Grafo::aMayusculas(const string& texto) {
    string res = texto;
    for (size_t i = 0; i < res.size(); ++i) {
        res[i] = static_cast<char>(
            toupper(static_cast<unsigned char>(res[i])));
    }
    return res;
}

int Grafo::obtenerOCrearId(const string& codigo) {
    unordered_map<string, int>::const_iterator it =
        codigoAId.find(codigo);
    if (it != codigoAId.end()) {
        return it->second;
    }
    int nuevoId = static_cast<int>(idACodigo.size());
    idACodigo.push_back(codigo);
    codigoAId[codigo] = nuevoId;
    ady.push_back(std::vector<Arista>());
    return nuevoId;
}

int Grafo::buscarId(const string& codigo) const {
    unordered_map<string, int>::const_iterator it =
        codigoAId.find(codigo);
    if (it == codigoAId.end()) {
        return -1;
    }
    return it->second;
}

bool Grafo::agregarRuta(const string& origen, const string& destino,
                        double peso) {
    string o = aMayusculas(origen);
    string d = aMayusculas(destino);

    if (o.empty() || d.empty() || o == d) {
        return false;
    }
    if (!isfinite(peso) || peso < 0.0) {
        return false;
    }

    int idO = obtenerOCrearId(o);
    int idD = obtenerOCrearId(d);
    Arista a;
    a.destino = idD;
    a.peso = peso;
    ady[static_cast<size_t>(idO)].push_back(a);
    ++totalAristas_;
    return true;
}

void Grafo::normalizar() {
    const size_t n = idACodigo.size();
    vector<std::string> nuevosCodigos = idACodigo;
    sort(nuevosCodigos.begin(), nuevosCodigos.end());

    unordered_map<std::string, int> nuevoCodigoAId;
    nuevoCodigoAId.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        nuevoCodigoAId[nuevosCodigos[i]] = static_cast<int>(i);
    }

    vector<int> mapaId(n, 0);
    for (size_t i = 0; i < n; ++i) {
        mapaId[i] = nuevoCodigoAId[idACodigo[i]];
    }

    vector<std::vector<Arista>> nuevaAdy(n);
    size_t contador = 0;

    for (size_t u = 0; u < n; ++u) {
        size_t nuevoU = static_cast<size_t>(mapaId[u]);
        vector<Arista>& lista = nuevaAdy[nuevoU];
        lista.reserve(ady[u].size());

        for (size_t j = 0; j < ady[u].size(); ++j) {
            Arista a;
            a.destino = mapaId[static_cast<size_t>(ady[u][j].destino)];
            a.peso = ady[u][j].peso;
            lista.push_back(a);
        }

        sort(lista.begin(), lista.end(),
                  [](const Arista& a, const Arista& b) {
                      if (a.destino != b.destino) {
                          return a.destino < b.destino;
                      }
                      return a.peso < b.peso;
                  });

        vector<Arista> unicas;
        unicas.reserve(lista.size());
        for (size_t j = 0; j < lista.size(); ++j) {
            if (unicas.empty() || unicas.back().destino != lista[j].destino) {
                unicas.push_back(lista[j]);
            }
        }
        contador += unicas.size();
        lista.swap(unicas);
    }

    idACodigo.swap(nuevosCodigos);
    codigoAId.swap(nuevoCodigoAId);
    ady.swap(nuevaAdy);
    totalAristas_ = contador;
}

bool Grafo::cargarDesdeArchivo(const string& rutaArchivo) {
    ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) {
        cerr << "Error: no se pudo abrir el archivo '" << rutaArchivo << "'.\n";
        return false;
    }

    limpiar();
    string linea;
    size_t lineasIgnoradas = 0;

    while (getline(archivo, linea)) {
        istringstream iss(linea);
        string origen;
        if (!(iss >> origen) || origen[0] == '#') {
            continue;
        }

        string destino;
        if (!(iss >> destino)) {
            ++lineasIgnoradas;
            continue;
        }

        double peso = 1.0;
        string tokenPeso;
        if (iss >> tokenPeso && tokenPeso[0] != '#') {
            istringstream issPeso(tokenPeso);
            if (!(issPeso >> peso) || !(issPeso >> ws).eof() ||
                !isfinite(peso) || peso < 0.0) {
                ++lineasIgnoradas;
                continue;
            }
        }

        if (!agregarRuta(origen, destino, peso)) {
            ++lineasIgnoradas;
        }
    }

    normalizar();

    if (lineasIgnoradas > 0) {
        cerr << "Aviso: se ignoraron " << lineasIgnoradas
             << " linea(s) invalida(s), con bucle o peso negativo.\n";
    }
    return true;
}

size_t Grafo::numVertices() const { return idACodigo.size(); }

size_t Grafo::numAristas() const { return totalAristas_; }

bool Grafo::existeAeropuerto(const string& codigo) const {
    return buscarId(aMayusculas(codigo)) != -1;
}

// P1: BFS desde origen devolviendo todos los aeropuertos alcanzables ordenados.
vector<string> Grafo::alcanzablesBFS(
    const string& origen) const {
    vector<string> resultado;
    int idOrigen = buscarId(aMayusculas(origen));
    if (idOrigen == -1) {
        return resultado;
    }

    const size_t n = idACodigo.size();
    vector<bool> visitado(n, false);
    queue<int> cola;

    visitado[static_cast<size_t>(idOrigen)] = true;
    cola.push(idOrigen);

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();

        const vector<Arista>& vecinos = ady[static_cast<size_t>(u)];
        for (size_t i = 0; i < vecinos.size(); ++i) {
            int v = vecinos[i].destino;
            if (!visitado[static_cast<size_t>(v)]) {
                visitado[static_cast<size_t>(v)] = true;
                cola.push(v);
                resultado.push_back(idACodigo[static_cast<size_t>(v)]);
            }
        }
    }

    sort(resultado.begin(), resultado.end());
    return resultado;
}

// P2: BFS para encontrar la ruta con menor numero de vuelos.
ResultadoCamino Grafo::caminoMinimoVuelosBFS(
    const string& origen, const string& destino) const {
    ResultadoCamino res = {false, 0.0, -1, {}};
    int idO = buscarId(aMayusculas(origen));
    int idD = buscarId(aMayusculas(destino));
    if (idO == -1 || idD == -1) {
        return res;
    }
    if (idO == idD) {
        res.encontrado = true;
        res.distanciaTotal = 0.0;
        res.numVuelos = 0;
        res.ruta.push_back(idACodigo[static_cast<size_t>(idO)]);
        return res;
    }

    const size_t n = idACodigo.size();
    vector<bool> visitado(n, false);
    vector<int> padre(n, -1);
    vector<double> pesoArista(n, 0.0);
    queue<int> cola;

    visitado[static_cast<std::size_t>(idO)] = true;
    cola.push(idO);

    bool encontrado = false;
    while (!cola.empty() && !encontrado) {
        int u = cola.front();
        cola.pop();

        const vector<Arista>& vecinos = ady[static_cast<size_t>(u)];
        for (size_t i = 0; i < vecinos.size(); ++i) {
            int v = vecinos[i].destino;
            size_t idxV = static_cast<size_t>(v);
            if (!visitado[idxV]) {
                visitado[idxV] = true;
                padre[idxV] = u;
                pesoArista[idxV] = vecinos[i].peso;
                if (v == idD) {
                    encontrado = true;
                    break;
                }
                cola.push(v);
            }
        }
    }

    if (!encontrado) {
        return res;
    }

    double distTotal = 0.0;
    for (int actual = idD; actual != -1;
         actual = padre[static_cast<std::size_t>(actual)]) {
        res.ruta.push_back(idACodigo[static_cast<size_t>(actual)]);
        if (actual != idO) {
            distTotal += pesoArista[static_cast<size_t>(actual)];
        }
    }
    reverse(res.ruta.begin(), res.ruta.end());

    res.encontrado = true;
    res.distanciaTotal = distTotal;
    res.numVuelos = static_cast<int>(res.ruta.size()) - 1;
    return res;
}

// P3: Dijkstra con cola de prioridad (min-heap) para menor distancia total.
ResultadoCamino Grafo::caminoMinimoDistanciaDijkstra(const string& origen, const string& destino) const {
    ResultadoCamino res = {false, 0.0, -1, {}};
    int idO = buscarId(aMayusculas(origen));
    int idD = buscarId(aMayusculas(destino));
    if (idO == -1 || idD == -1) {
        return res;
    }
    if (idO == idD) {
        res.encontrado = true;
        res.distanciaTotal = 0.0;
        res.numVuelos = 0;
        res.ruta.push_back(idACodigo[static_cast<size_t>(idO)]);
        return res;
    }

    struct Estado {
        double dist;
        int nodo;
        bool operator>(const Estado& otro) const {
            if (dist != otro.dist) {
                return dist > otro.dist;
            }
            return nodo > otro.nodo;
        }
    };

    const size_t n = idACodigo.size();
    const double INF = numeric_limits<double>::infinity();
    vector<double> dist(n, INF);
    vector<int> padre(n, -1);
    vector<bool> procesado(n, false);
    priority_queue<Estado, vector<Estado>, greater<Estado>> pq;

    dist[static_cast<size_t>(idO)] = 0.0;
    Estado inicial = {0.0, idO};
    pq.push(inicial);

    while (!pq.empty()) {
        Estado actual = pq.top();
        pq.pop();

        int u = actual.nodo;
        size_t idxU = static_cast<size_t>(u);
        if (procesado[idxU]) {
            continue;
        }
        procesado[idxU] = true;

        if (u == idD) {
            break;
        }

        const vector<Arista>& vecinos = ady[idxU];
        for (size_t i = 0; i < vecinos.size(); ++i) {
            int v = vecinos[i].destino;
            size_t idxV = static_cast<size_t>(v);
            if (procesado[idxV]) {
                continue;
            }
            double nuevaDist = dist[idxU] + vecinos[i].peso;
            if (nuevaDist < dist[idxV]) {
                dist[idxV] = nuevaDist;
                padre[idxV] = u;
                Estado sig = {nuevaDist, v};
                pq.push(sig);
            }
        }
    }

    size_t idxD = static_cast<size_t>(idD);
    if (!isfinite(dist[idxD])) {
        return res;
    }

    for (int actual = idD; actual != -1;
         actual = padre[static_cast<size_t>(actual)]) {
        res.ruta.push_back(idACodigo[static_cast<size_t>(actual)]);
    }
    reverse(res.ruta.begin(), res.ruta.end());

    res.encontrado = true;
    res.distanciaTotal = dist[idxD];
    res.numVuelos = static_cast<int>(res.ruta.size()) - 1;
    return res;
}

// P5: Tarjan iterativo (una sola DFS con pila, indice y bajo) para evitar
// desbordamientos de pila de llamadas en grafos grandes como OpenFlights.
vector<vector<string>>
Grafo::componentesFuertementeConexasTarjan() const {
    const int n = static_cast<int>(idACodigo.size());
    vector<int> indice(static_cast<size_t>(n), -1);
    vector<int> bajo(static_cast<size_t>(n), 0);
    vector<bool> enPila(static_cast<size_t>(n), false);
    stack<int> pila;
    vector<vector<string>> componentes;
    int indiceActual = 0;

    struct Frame {
        int u;
        std::size_t sigVecino;
    };
    stack<Frame> llamada;

    for (int inicio = 0; inicio < n; ++inicio) {
        size_t idxIni = static_cast<size_t>(inicio);
        if (indice[idxIni] != -1) {
            continue;
        }

        indice[idxIni] = indiceActual;
        bajo[idxIni] = indiceActual;
        ++indiceActual;
        pila.push(inicio);
        enPila[idxIni] = true;
        llamada.push(Frame{inicio, 0});

        while (!llamada.empty()) {
            Frame& top = llamada.top();
            int u = top.u;
            size_t idxU = static_cast<size_t>(u);

            if (top.sigVecino < ady[idxU].size()) {
                int v = ady[idxU][top.sigVecino].destino;
                ++top.sigVecino;
                size_t idxV = static_cast<size_t>(v);

                if (indice[idxV] == -1) {
                    indice[idxV] = indiceActual;
                    bajo[idxV] = indiceActual;
                    ++indiceActual;
                    pila.push(v);
                    enPila[idxV] = true;
                    llamada.push(Frame{v, 0});
                } else if (enPila[idxV] && indice[idxV] < bajo[idxU]) {
                    bajo[idxU] = indice[idxV];
                }
            } else {
                if (bajo[idxU] == indice[idxU]) {
                    vector<string> comp;
                    while (true) {
                        int w = pila.top();
                        pila.pop();
                        size_t idxW = static_cast<size_t>(w);
                        enPila[idxW] = false;
                        comp.push_back(idACodigo[idxW]);
                        if (w == u) {
                            break;
                        }
                    }
                    sort(comp.begin(), comp.end());
                    componentes.push_back(comp);
                }

                llamada.pop();
                if (!llamada.empty()) {
                    size_t idxPadre =
                        static_cast<size_t>(llamada.top().u);
                    if (bajo[idxU] < bajo[idxPadre]) {
                        bajo[idxPadre] = bajo[idxU];
                    }
                }
            }
        }
    }

    sort(componentes.begin(), componentes.end(),
              [](const vector<string>& a,
                 const vector<string>& b) {
                  if (a.size() != b.size()) {
                      return a.size() > b.size();
                  }
                  return a < b;
              });

    return componentes;
}
