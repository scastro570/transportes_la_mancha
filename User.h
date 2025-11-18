#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

// Clase para manejar los datos de un usuario
class User {
public:
    int id;
    string name;
    int age;
    double balance;

    User();
    User(int i, string n, int a, double b);

    void mostrarInfo();
};

#endif