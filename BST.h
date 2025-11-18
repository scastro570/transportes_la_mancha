#ifndef BST_H
#define BST_H
#include "User.h"
#include <vector>
#include <iostream>
using namespace std;

struct Nodo {
    User usuario;
    Nodo* izq;
    Nodo* der;
    Nodo(User u) {
        usuario = u;
        izq = nullptr;
        der = nullptr;
    }
};

class BST {
public:
    Nodo* raiz;
    BST();
    void insertar(User u);
    User* buscar(int id);
    void eliminar(int id);

    // Recorridos que retornan vectores
    vector<User> enOrden();
    vector<User> preOrden();
    vector<User> postOrden();
    vector<User> obtenerUsuariosOrdenados();

private:
    void insertarNodo(Nodo*& nodo, User u);
    Nodo* buscarNodo(Nodo* nodo, int id);
    Nodo* eliminarNodo(Nodo* nodo, int id);
    Nodo* encontrarMin(Nodo* nodo);

    // Funciones recursivas para recorridos
    void enOrdenRec(Nodo* nodo, vector<User>& usuarios);
    void preOrdenRec(Nodo* nodo, vector<User>& usuarios);
    void postOrdenRec(Nodo* nodo, vector<User>& usuarios);
    void obtenerTodos(Nodo* nodo, vector<User>& usuarios);
};
#endif