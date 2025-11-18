#ifndef GRAFO_H
#define GRAFO_H
#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <sstream>
using namespace std;

class Grafo {
public:
    int numEstaciones;
    int matriz[20][20];
    string nombres[20];

    Grafo(int n);
    void agregarEstacion(int indice, string nombre);
    void agregarRuta(int origen, int destino, int peso);
    void mostrarMatriz();

    // Retornan strings para mostrar en la interfaz
    string dijkstra(int origen, int destino);
    string bfs(int inicio);
    string dfs(int inicio);
    string prim();

private:
    void dfsRecursivo(int v, bool visitado[], stringstream& resultado);
};
#endif