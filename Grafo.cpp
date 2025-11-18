#include "Grafo.h"
#include <climits>
#include <vector>
#include <queue>
#include <sstream>
using namespace std;

Grafo::Grafo(int n) {
    numEstaciones = n;
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            matriz[i][j] = 0;
        }
    }
}

void Grafo::agregarEstacion(int indice, string nombre) {
    if (indice >= 0 && indice < numEstaciones) {
        nombres[indice] = nombre;
    }
}

void Grafo::agregarRuta(int origen, int destino, int peso) {
    if (origen >= 0 && origen < numEstaciones && destino >= 0 && destino < numEstaciones) {
        matriz[origen][destino] = peso;
        matriz[destino][origen] = peso;
    }
}

void Grafo::mostrarMatriz() {
    cout << "\n=== Matriz de Adyacencia ===" << endl;
    cout << "    ";
    for (int i = 0; i < numEstaciones; i++) {
        cout << i << "   ";
    }
    cout << endl;

    for (int i = 0; i < numEstaciones; i++) {
        cout << i << " | ";
        for (int j = 0; j < numEstaciones; j++) {
            cout << matriz[i][j] << "   ";
        }
        cout << endl;
    }

    cout << "\nEstaciones:" << endl;
    for (int i = 0; i < numEstaciones; i++) {
        cout << i << ": " << nombres[i] << endl;
    }
}

string Grafo::dijkstra(int origen, int destino) {
    int distancia[20];
    bool visitado[20];
    int padre[20];

    for (int i = 0; i < numEstaciones; i++) {
        distancia[i] = INT_MAX;
        visitado[i] = false;
        padre[i] = -1;
    }

    distancia[origen] = 0;

    for (int count = 0; count < numEstaciones - 1; count++) {
        int minDist = INT_MAX;
        int u = -1;

        for (int v = 0; v < numEstaciones; v++) {
            if (!visitado[v] && distancia[v] < minDist) {
                minDist = distancia[v];
                u = v;
            }
        }

        if (u == -1) break;
        visitado[u] = true;

        for (int v = 0; v < numEstaciones; v++) {
            if (!visitado[v] && matriz[u][v] != 0) {
                if (distancia[u] != INT_MAX && distancia[u] + matriz[u][v] < distancia[v]) {
                    distancia[v] = distancia[u] + matriz[u][v];
                    padre[v] = u;
                }
            }
        }
    }

    stringstream resultado;
    resultado << "=== Ruta mas corta ===" << endl;
    resultado << "Origen: " << nombres[origen] << endl;
    resultado << "Destino: " << nombres[destino] << endl << endl;

    if (distancia[destino] == INT_MAX) {
        resultado << "No existe ruta entre estas estaciones" << endl;
        return resultado.str();
    }

    vector<int> camino;
    int actual = destino;
    while (actual != -1) {
        camino.insert(camino.begin(), actual);
        actual = padre[actual];
    }

    resultado << "Ruta: ";
    int distTotal = 0;
    for (int i = 0; i < camino.size(); i++) {
        resultado << nombres[camino[i]];
        if (i < camino.size() - 1) {
            resultado << " -> ";
            distTotal += matriz[camino[i]][camino[i + 1]];
        }
    }
    resultado << endl;
    resultado << "Distancia total: " << distTotal << " km" << endl;

    return resultado.str();
}

string Grafo::bfs(int inicio) {
    bool visitado[20];
    for (int i = 0; i < numEstaciones; i++) {
        visitado[i] = false;
    }

    queue<int> cola;
    visitado[inicio] = true;
    cola.push(inicio);

    stringstream resultado;
    resultado << "=== Recorrido BFS ===" << endl;
    resultado << "Inicio: " << nombres[inicio] << endl << endl;
    resultado << "Orden de visita: ";

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();
        resultado << nombres[actual] << " -> ";

        for (int i = 0; i < numEstaciones; i++) {
            if (matriz[actual][i] != 0 && !visitado[i]) {
                visitado[i] = true;
                cola.push(i);
            }
        }
    }
    resultado << "FIN" << endl;

    return resultado.str();
}

string Grafo::dfs(int inicio) {
    bool visitado[20];
    for (int i = 0; i < numEstaciones; i++) {
        visitado[i] = false;
    }

    stringstream resultado;
    resultado << "=== Recorrido DFS ===" << endl;
    resultado << "Inicio: " << nombres[inicio] << endl << endl;
    resultado << "Orden de visita: ";

    dfsRecursivo(inicio, visitado, resultado);
    resultado << "FIN" << endl;

    return resultado.str();
}

void Grafo::dfsRecursivo(int v, bool visitado[], stringstream& resultado) {
    visitado[v] = true;
    resultado << nombres[v] << " -> ";

    for (int i = 0; i < numEstaciones; i++) {
        if (matriz[v][i] != 0 && !visitado[i]) {
            dfsRecursivo(i, visitado, resultado);
        }
    }
}

string Grafo::prim() {
    int padre[20];
    int peso[20];
    bool incluido[20];

    for (int i = 0; i < numEstaciones; i++) {
        peso[i] = INT_MAX;
        incluido[i] = false;
    }

    peso[0] = 0;
    padre[0] = -1;

    for (int count = 0; count < numEstaciones - 1; count++) {
        int min = INT_MAX;
        int u = -1;

        for (int v = 0; v < numEstaciones; v++) {
            if (!incluido[v] && peso[v] < min) {
                min = peso[v];
                u = v;
            }
        }

        if (u == -1) break;
        incluido[u] = true;

        for (int v = 0; v < numEstaciones; v++) {
            if (matriz[u][v] != 0 && !incluido[v] && matriz[u][v] < peso[v]) {
                padre[v] = u;
                peso[v] = matriz[u][v];
            }
        }
    }

    stringstream resultado;
    resultado << "=== Arbol de Expansion Minima (Prim) ===" << endl << endl;
    resultado << "Conexion                    Peso" << endl;
    resultado << "--------------------------------" << endl;

    int pesoTotal = 0;
    for (int i = 1; i < numEstaciones; i++) {
        if (padre[i] != -1) {
            resultado << nombres[padre[i]] << " - " << nombres[i]
                << "        " << matriz[i][padre[i]] << " km" << endl;
            pesoTotal += matriz[i][padre[i]];
        }
    }

    resultado << "--------------------------------" << endl;
    resultado << "Peso total: " << pesoTotal << " km" << endl;

    return resultado.str();
}