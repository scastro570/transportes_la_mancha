#include "BST.h"

BST::BST() {
    raiz = nullptr;
}

void BST::insertar(User u) {
    insertarNodo(raiz, u);
}

void BST::insertarNodo(Nodo*& nodo, User u) {
    if (nodo == nullptr) {
        nodo = new Nodo(u);
        return;
    }
    if (u.id < nodo->usuario.id) {
        insertarNodo(nodo->izq, u);
    }
    else if (u.id > nodo->usuario.id) {
        insertarNodo(nodo->der, u);
    }
}

User* BST::buscar(int id) {
    Nodo* resultado = buscarNodo(raiz, id);
    if (resultado != nullptr) {
        return &(resultado->usuario);
    }
    return nullptr;
}

Nodo* BST::buscarNodo(Nodo* nodo, int id) {
    if (nodo == nullptr) {
        return nullptr;
    }
    if (id == nodo->usuario.id) {
        return nodo;
    }
    else if (id < nodo->usuario.id) {
        return buscarNodo(nodo->izq, id);
    }
    else {
        return buscarNodo(nodo->der, id);
    }
}

void BST::eliminar(int id) {
    raiz = eliminarNodo(raiz, id);
}

Nodo* BST::eliminarNodo(Nodo* nodo, int id) {
    if (nodo == nullptr) {
        return nullptr;
    }
    if (id < nodo->usuario.id) {
        nodo->izq = eliminarNodo(nodo->izq, id);
    }
    else if (id > nodo->usuario.id) {
        nodo->der = eliminarNodo(nodo->der, id);
    }
    else {
        if (nodo->izq == nullptr && nodo->der == nullptr) {
            delete nodo;
            return nullptr;
        }
        else if (nodo->izq == nullptr) {
            Nodo* temp = nodo->der;
            delete nodo;
            return temp;
        }
        else if (nodo->der == nullptr) {
            Nodo* temp = nodo->izq;
            delete nodo;
            return temp;
        }
        else {
            Nodo* temp = encontrarMin(nodo->der);
            nodo->usuario = temp->usuario;
            nodo->der = eliminarNodo(nodo->der, temp->usuario.id);
        }
    }
    return nodo;
}

Nodo* BST::encontrarMin(Nodo* nodo) {
    while (nodo->izq != nullptr) {
        nodo = nodo->izq;
    }
    return nodo;
}

// RECORRIDO EN-ORDEN (izq, raiz, der)
vector<User> BST::enOrden() {
    vector<User> usuarios;
    enOrdenRec(raiz, usuarios);
    return usuarios;
}

void BST::enOrdenRec(Nodo* nodo, vector<User>& usuarios) {
    if (nodo != nullptr) {
        enOrdenRec(nodo->izq, usuarios);
        usuarios.push_back(nodo->usuario);
        enOrdenRec(nodo->der, usuarios);
    }
}

// RECORRIDO PRE-ORDEN (raiz, izq, der)
vector<User> BST::preOrden() {
    vector<User> usuarios;
    preOrdenRec(raiz, usuarios);
    return usuarios;
}

void BST::preOrdenRec(Nodo* nodo, vector<User>& usuarios) {
    if (nodo != nullptr) {
        usuarios.push_back(nodo->usuario);
        preOrdenRec(nodo->izq, usuarios);
        preOrdenRec(nodo->der, usuarios);
    }
}

// RECORRIDO POST-ORDEN (izq, der, raiz)
vector<User> BST::postOrden() {
    vector<User> usuarios;
    postOrdenRec(raiz, usuarios);
    return usuarios;
}

void BST::postOrdenRec(Nodo* nodo, vector<User>& usuarios) {
    if (nodo != nullptr) {
        postOrdenRec(nodo->izq, usuarios);
        postOrdenRec(nodo->der, usuarios);
        usuarios.push_back(nodo->usuario);
    }
}

// ORDENAMIENTO ALFABETICO
vector<User> BST::obtenerUsuariosOrdenados() {
    vector<User> usuarios;
    obtenerTodos(raiz, usuarios);

    // Ordenamiento burbuja por nombre
    for (int i = 0; i < usuarios.size(); i++) {
        for (int j = 0; j < usuarios.size() - 1; j++) {
            if (usuarios[j].name > usuarios[j + 1].name) {
                User temp = usuarios[j];
                usuarios[j] = usuarios[j + 1];
                usuarios[j + 1] = temp;
            }
        }
    }
    return usuarios;
}

void BST::obtenerTodos(Nodo* nodo, vector<User>& usuarios) {
    if (nodo != nullptr) {
        obtenerTodos(nodo->izq, usuarios);
        usuarios.push_back(nodo->usuario);
        obtenerTodos(nodo->der, usuarios);
    }
}