#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QComboBox>
#include <QTableWidget>
#include <QMessageBox>
#include <QTabWidget>
#include "User.h"
#include "BST.h"
#include "Grafo.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void registrarUsuario();
    void buscarUsuario();
    void eliminarUsuario();
    void mostrarEnOrden();
    void mostrarPreOrden();
    void mostrarPostOrden();
    void mostrarAlfabetico();
    void mostrarRed();
    void buscarRuta();
    void hacerBFS();
    void hacerDFS();
    void hacerPrim();
    void guardarDatos();
    void cargarDatos();
    void hacerReporte();

private:
    QTabWidget* tabs;
    QWidget* tabUsuarios;
    QWidget* tabRed;
    QWidget* tabReportes;

    QLineEdit* txtId;
    QLineEdit* txtNombre;
    QLineEdit* txtEdad;
    QLineEdit* txtSaldo;
    QTextEdit* txtSalida;
    QTableWidget* tablaUsuarios;

    QComboBox* comboOrigen;
    QComboBox* comboDestino;
    QTextEdit* txtSalidaRed;

    QTextEdit* txtReporte;

    BST* arbol;
    Grafo* grafo;

    void crearInterfaz();
    void actualizarTabla();
};

#endif