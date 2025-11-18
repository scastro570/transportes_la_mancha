#include "User.h"
#include <iostream>
using namespace std;

User::User() {
    id = 0;
    name = "";
    age = 0;
    balance = 0.0;
}

User::User(int i, string n, int a, double b) {
    id = i;
    name = n;
    age = a;
    balance = b;
}

void User::mostrarInfo() {
    cout << "ID: " << id << " | Nombre: " << name << " | Edad: " << age << " | Saldo: $" << balance << endl;
}