#include "MainWindow.h"
#include <QGridLayout>
#include <QGroupBox>
#include <fstream>
#include <ctime>
using namespace std;

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    arbol = new BST();
    grafo = new Grafo(6);

    grafo->agregarEstacion(0, "Terminal Central");
    grafo->agregarEstacion(1, "Plaza Mayor");
    grafo->agregarEstacion(2, "Universidad");
    grafo->agregarEstacion(3, "Hospital");
    grafo->agregarEstacion(4, "Parque Central");
    grafo->agregarEstacion(5, "Mercado Municipal");

    grafo->agregarRuta(0, 1, 5);
    grafo->agregarRuta(0, 2, 8);
    grafo->agregarRuta(1, 2, 3);
    grafo->agregarRuta(1, 3, 6);
    grafo->agregarRuta(2, 4, 4);
    grafo->agregarRuta(3, 4, 2);
    grafo->agregarRuta(3, 5, 7);
    grafo->agregarRuta(4, 5, 5);

    setWindowTitle("Sistema de Transporte La Mancha");
    resize(850, 650);

    crearInterfaz();
    cargarDatos(); // Cargar datos al inicio
}

MainWindow::~MainWindow() {
    delete arbol;
    delete grafo;
}

void MainWindow::crearInterfaz() {
    tabs = new QTabWidget();

    // TAB USUARIOS
    tabUsuarios = new QWidget();
    QVBoxLayout* layoutUsuarios = new QVBoxLayout();

    QGridLayout* formLayout = new QGridLayout();
    formLayout->addWidget(new QLabel("ID:"), 0, 0);
    txtId = new QLineEdit();
    formLayout->addWidget(txtId, 0, 1);

    formLayout->addWidget(new QLabel("Nombre:"), 1, 0);
    txtNombre = new QLineEdit();
    formLayout->addWidget(txtNombre, 1, 1);

    formLayout->addWidget(new QLabel("Edad:"), 2, 0);
    txtEdad = new QLineEdit();
    formLayout->addWidget(txtEdad, 2, 1);

    formLayout->addWidget(new QLabel("Saldo:"), 3, 0);
    txtSaldo = new QLineEdit();
    formLayout->addWidget(txtSaldo, 3, 1);

    layoutUsuarios->addLayout(formLayout);

    QHBoxLayout* botonesLayout = new QHBoxLayout();

    QPushButton* btnRegistrar = new QPushButton("Registrar");
    connect(btnRegistrar, &QPushButton::clicked, this, &MainWindow::registrarUsuario);
    botonesLayout->addWidget(btnRegistrar);

    QPushButton* btnBuscar = new QPushButton("Buscar");
    connect(btnBuscar, &QPushButton::clicked, this, &MainWindow::buscarUsuario);
    botonesLayout->addWidget(btnBuscar);

    QPushButton* btnEliminar = new QPushButton("Eliminar");
    connect(btnEliminar, &QPushButton::clicked, this, &MainWindow::eliminarUsuario);
    botonesLayout->addWidget(btnEliminar);

    layoutUsuarios->addLayout(botonesLayout);

    QHBoxLayout* recorridosLayout = new QHBoxLayout();

    QPushButton* btnEnOrden = new QPushButton("En-Orden");
    connect(btnEnOrden, &QPushButton::clicked, this, &MainWindow::mostrarEnOrden);
    recorridosLayout->addWidget(btnEnOrden);

    QPushButton* btnPreOrden = new QPushButton("Pre-Orden");
    connect(btnPreOrden, &QPushButton::clicked, this, &MainWindow::mostrarPreOrden);
    recorridosLayout->addWidget(btnPreOrden);

    QPushButton* btnPostOrden = new QPushButton("Post-Orden");
    connect(btnPostOrden, &QPushButton::clicked, this, &MainWindow::mostrarPostOrden);
    recorridosLayout->addWidget(btnPostOrden);

    QPushButton* btnAlfabetico = new QPushButton("Alfabetico");
    connect(btnAlfabetico, &QPushButton::clicked, this, &MainWindow::mostrarAlfabetico);
    recorridosLayout->addWidget(btnAlfabetico);

    layoutUsuarios->addLayout(recorridosLayout);

    tablaUsuarios = new QTableWidget();
    tablaUsuarios->setColumnCount(4);
    QStringList headers;
    headers << "ID" << "Nombre" << "Edad" << "Saldo";
    tablaUsuarios->setHorizontalHeaderLabels(headers);
    layoutUsuarios->addWidget(tablaUsuarios);

    txtSalida = new QTextEdit();
    txtSalida->setReadOnly(true);
    txtSalida->setMaximumHeight(120);
    layoutUsuarios->addWidget(txtSalida);

    tabUsuarios->setLayout(layoutUsuarios);
    tabs->addTab(tabUsuarios, "Usuarios");

    // TAB RED
    tabRed = new QWidget();
    QVBoxLayout* layoutRed = new QVBoxLayout();

    QHBoxLayout* estacionesLayout = new QHBoxLayout();
    estacionesLayout->addWidget(new QLabel("Origen:"));
    comboOrigen = new QComboBox();
    for (int i = 0; i < grafo->numEstaciones; i++) {
        comboOrigen->addItem(QString::fromStdString(grafo->nombres[i]));
    }
    estacionesLayout->addWidget(comboOrigen);

    estacionesLayout->addWidget(new QLabel("Destino:"));
    comboDestino = new QComboBox();
    for (int i = 0; i < grafo->numEstaciones; i++) {
        comboDestino->addItem(QString::fromStdString(grafo->nombres[i]));
    }
    estacionesLayout->addWidget(comboDestino);

    QPushButton* btnRuta = new QPushButton("Calcular Ruta");
    connect(btnRuta, &QPushButton::clicked, this, &MainWindow::buscarRuta);
    estacionesLayout->addWidget(btnRuta);

    layoutRed->addLayout(estacionesLayout);

    QHBoxLayout* algoritmosLayout = new QHBoxLayout();

    QPushButton* btnMostrarRed = new QPushButton("Mostrar Red");
    connect(btnMostrarRed, &QPushButton::clicked, this, &MainWindow::mostrarRed);
    algoritmosLayout->addWidget(btnMostrarRed);

    QPushButton* btnBFS = new QPushButton("BFS");
    connect(btnBFS, &QPushButton::clicked, this, &MainWindow::hacerBFS);
    algoritmosLayout->addWidget(btnBFS);

    QPushButton* btnDFS = new QPushButton("DFS");
    connect(btnDFS, &QPushButton::clicked, this, &MainWindow::hacerDFS);
    algoritmosLayout->addWidget(btnDFS);

    QPushButton* btnPrim = new QPushButton("Prim");
    connect(btnPrim, &QPushButton::clicked, this, &MainWindow::hacerPrim);
    algoritmosLayout->addWidget(btnPrim);

    layoutRed->addLayout(algoritmosLayout);

    txtSalidaRed = new QTextEdit();
    txtSalidaRed->setReadOnly(true);
    layoutRed->addWidget(txtSalidaRed);

    tabRed->setLayout(layoutRed);
    tabs->addTab(tabRed, "Red de Transporte");

    // TAB REPORTES
    tabReportes = new QWidget();
    QVBoxLayout* layoutReportes = new QVBoxLayout();

    QHBoxLayout* archivosLayout = new QHBoxLayout();

    QPushButton* btnGuardar = new QPushButton("Guardar Datos");
    connect(btnGuardar, &QPushButton::clicked, this, &MainWindow::guardarDatos);
    archivosLayout->addWidget(btnGuardar);

    QPushButton* btnCargar = new QPushButton("Cargar Datos");
    connect(btnCargar, &QPushButton::clicked, this, &MainWindow::cargarDatos);
    archivosLayout->addWidget(btnCargar);

    QPushButton* btnReporte = new QPushButton("Generar Reporte");
    connect(btnReporte, &QPushButton::clicked, this, &MainWindow::hacerReporte);
    archivosLayout->addWidget(btnReporte);

    layoutReportes->addLayout(archivosLayout);

    txtReporte = new QTextEdit();
    txtReporte->setReadOnly(true);
    layoutReportes->addWidget(txtReporte);

    tabReportes->setLayout(layoutReportes);
    tabs->addTab(tabReportes, "Reportes");

    setCentralWidget(tabs);
}

void MainWindow::registrarUsuario() {
    int id = txtId->text().toInt();
    string nombre = txtNombre->text().toStdString();
    int edad = txtEdad->text().toInt();
    double saldo = txtSaldo->text().toDouble();

    if (arbol->buscar(id) != nullptr) {
        QMessageBox::warning(this, "Error", "Ya existe un usuario con ese ID");
        return;
    }

    User nuevoUsuario(id, nombre, edad, saldo);
    arbol->insertar(nuevoUsuario);

    QMessageBox::information(this, "Exito", "Usuario registrado!");

    txtId->clear();
    txtNombre->clear();
    txtEdad->clear();
    txtSaldo->clear();

    actualizarTabla();
    guardarDatos(); // Auto-guardar
}

void MainWindow::buscarUsuario() {
    int id = txtId->text().toInt();
    User* usuario = arbol->buscar(id);

    if (usuario != nullptr) {
        QString info = "Usuario encontrado:\n";
        info += "ID: " + QString::number(usuario->id) + "\n";
        info += "Nombre: " + QString::fromStdString(usuario->name) + "\n";
        info += "Edad: " + QString::number(usuario->age) + "\n";
        info += "Saldo: $" + QString::number(usuario->balance);
        txtSalida->setText(info);
    }
    else {
        QMessageBox::information(this, "Busqueda", "Usuario no encontrado");
    }
}

void MainWindow::eliminarUsuario() {
    int id = txtId->text().toInt();

    if (arbol->buscar(id) != nullptr) {
        arbol->eliminar(id);
        QMessageBox::information(this, "Exito", "Usuario eliminado!");
        actualizarTabla();
        guardarDatos(); // Auto-guardar
    }
    else {
        QMessageBox::warning(this, "Error", "Usuario no encontrado");
    }
}

void MainWindow::mostrarEnOrden() {
    txtSalida->clear();
    txtSalida->append("=== Recorrido En-Orden (IZQ-RAIZ-DER) ===\n");

    vector<User> usuarios = arbol->enOrden();
    if (usuarios.empty()) {
        txtSalida->append("No hay usuarios registrados");
        return;
    }

    for (int i = 0; i < usuarios.size(); i++) {
        QString linea = QString("ID: %1 | %2 | Edad: %3 | Saldo: $%4")
            .arg(usuarios[i].id)
            .arg(QString::fromStdString(usuarios[i].name))
            .arg(usuarios[i].age)
            .arg(usuarios[i].balance);
        txtSalida->append(linea);
    }
}

void MainWindow::mostrarPreOrden() {
    txtSalida->clear();
    txtSalida->append("=== Recorrido Pre-Orden (RAIZ-IZQ-DER) ===\n");

    vector<User> usuarios = arbol->preOrden();
    if (usuarios.empty()) {
        txtSalida->append("No hay usuarios registrados");
        return;
    }

    for (int i = 0; i < usuarios.size(); i++) {
        QString linea = QString("ID: %1 | %2 | Edad: %3 | Saldo: $%4")
            .arg(usuarios[i].id)
            .arg(QString::fromStdString(usuarios[i].name))
            .arg(usuarios[i].age)
            .arg(usuarios[i].balance);
        txtSalida->append(linea);
    }
}

void MainWindow::mostrarPostOrden() {
    txtSalida->clear();
    txtSalida->append("=== Recorrido Post-Orden (IZQ-DER-RAIZ) ===\n");

    vector<User> usuarios = arbol->postOrden();
    if (usuarios.empty()) {
        txtSalida->append("No hay usuarios registrados");
        return;
    }

    for (int i = 0; i < usuarios.size(); i++) {
        QString linea = QString("ID: %1 | %2 | Edad: %3 | Saldo: $%4")
            .arg(usuarios[i].id)
            .arg(QString::fromStdString(usuarios[i].name))
            .arg(usuarios[i].age)
            .arg(usuarios[i].balance);
        txtSalida->append(linea);
    }
}

void MainWindow::mostrarAlfabetico() {
    txtSalida->setText("Usuarios ordenados alfabeticamente por nombre");

    vector<User> usuarios = arbol->obtenerUsuariosOrdenados();
    tablaUsuarios->setRowCount(usuarios.size());

    for (int i = 0; i < usuarios.size(); i++) {
        tablaUsuarios->setItem(i, 0, new QTableWidgetItem(QString::number(usuarios[i].id)));
        tablaUsuarios->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(usuarios[i].name)));
        tablaUsuarios->setItem(i, 2, new QTableWidgetItem(QString::number(usuarios[i].age)));
        tablaUsuarios->setItem(i, 3, new QTableWidgetItem(QString::number(usuarios[i].balance)));
    }
}

void MainWindow::actualizarTabla() {
    vector<User> usuarios = arbol->enOrden();
    tablaUsuarios->setRowCount(usuarios.size());

    for (int i = 0; i < usuarios.size(); i++) {
        tablaUsuarios->setItem(i, 0, new QTableWidgetItem(QString::number(usuarios[i].id)));
        tablaUsuarios->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(usuarios[i].name)));
        tablaUsuarios->setItem(i, 2, new QTableWidgetItem(QString::number(usuarios[i].age)));
        tablaUsuarios->setItem(i, 3, new QTableWidgetItem(QString::number(usuarios[i].balance)));
    }
}

void MainWindow::mostrarRed() {
    QString salida = "=== MATRIZ DE ADYACENCIA ===\n\n    ";

    for (int i = 0; i < grafo->numEstaciones; i++) {
        salida += QString::number(i) + "   ";
    }
    salida += "\n";

    for (int i = 0; i < grafo->numEstaciones; i++) {
        salida += QString::number(i) + " | ";
        for (int j = 0; j < grafo->numEstaciones; j++) {
            salida += QString::number(grafo->matriz[i][j]) + "   ";
        }
        salida += "\n";
    }

    salida += "\n=== ESTACIONES ===\n";
    for (int i = 0; i < grafo->numEstaciones; i++) {
        salida += QString::number(i) + ": " + QString::fromStdString(grafo->nombres[i]) + "\n";
    }

    txtSalidaRed->setText(salida);
}

void MainWindow::buscarRuta() {
    int origen = comboOrigen->currentIndex();
    int destino = comboDestino->currentIndex();

    if (origen == destino) {
        QMessageBox::warning(this, "Error", "Seleccione estaciones diferentes");
        return;
    }

    string resultado = grafo->dijkstra(origen, destino);
    txtSalidaRed->setText(QString::fromStdString(resultado));
}

void MainWindow::hacerBFS() {
    int inicio = comboOrigen->currentIndex();
    string resultado = grafo->bfs(inicio);
    txtSalidaRed->setText(QString::fromStdString(resultado));
}

void MainWindow::hacerDFS() {
    int inicio = comboOrigen->currentIndex();
    string resultado = grafo->dfs(inicio);
    txtSalidaRed->setText(QString::fromStdString(resultado));
}

void MainWindow::hacerPrim() {
    string resultado = grafo->prim();
    txtSalidaRed->setText(QString::fromStdString(resultado));
}

void MainWindow::guardarDatos() {
    // Guardar usuarios
    ofstream archivoUsuarios("usuarios.txt");
    vector<User> usuarios = arbol->enOrden();

    archivoUsuarios << usuarios.size() << endl;
    for (int i = 0; i < usuarios.size(); i++) {
        archivoUsuarios << usuarios[i].id << " "
            << usuarios[i].name << " "
            << usuarios[i].age << " "
            << usuarios[i].balance << endl;
    }
    archivoUsuarios.close();

    // Guardar rutas
    ofstream archivoRutas("rutas.txt");
    archivoRutas << grafo->numEstaciones << endl;

    for (int i = 0; i < grafo->numEstaciones; i++) {
        archivoRutas << i << " " << grafo->nombres[i] << endl;
    }

    for (int i = 0; i < grafo->numEstaciones; i++) {
        for (int j = 0; j < grafo->numEstaciones; j++) {
            archivoRutas << grafo->matriz[i][j] << " ";
        }
        archivoRutas << endl;
    }
    archivoRutas.close();

    QMessageBox::information(this, "Exito", "Datos guardados en usuarios.txt y rutas.txt");
}

void MainWindow::cargarDatos() {
    // Cargar usuarios
    ifstream archivoUsuarios("usuarios.txt");
    if (archivoUsuarios.is_open()) {
        int cantidad;
        archivoUsuarios >> cantidad;

        for (int i = 0; i < cantidad; i++) {
            int id, edad;
            string nombre;
            double saldo;

            archivoUsuarios >> id >> nombre >> edad >> saldo;

            User usuario(id, nombre, edad, saldo);
            arbol->insertar(usuario);
        }
        archivoUsuarios.close();
        actualizarTabla();
    }

    // Cargar rutas (opcional, ya están hardcodeadas)
    ifstream archivoRutas("rutas.txt");
    if (archivoRutas.is_open()) {
        // Implementar si se necesita cargar rutas dinámicamente
        archivoRutas.close();
    }

    QMessageBox::information(this, "Carga", "Datos cargados exitosamente");
}

void MainWindow::hacerReporte() {
    ofstream archivo("reportes.txt", ios::app);
    time_t ahora = time(0);

    char fecha[26];
    ctime_s(fecha, sizeof(fecha), &ahora);

    archivo << "====================================\n";
    archivo << "Fecha: " << fecha;
    archivo << "REPORTE DEL SISTEMA DE TRANSPORTE\n";
    archivo << "====================================\n\n";

    vector<User> usuarios = arbol->obtenerUsuariosOrdenados();
    archivo << "USUARIOS REGISTRADOS\n";
    archivo << "Total: " << usuarios.size() << "\n\n";

    for (int i = 0; i < usuarios.size(); i++) {
        archivo << "ID: " << usuarios[i].id
            << " | Nombre: " << usuarios[i].name
            << " | Edad: " << usuarios[i].age
            << " | Saldo: $" << usuarios[i].balance << "\n";
    }

    archivo << "\nRED DE TRANSPORTE\n";
    archivo << "Total de estaciones: " << grafo->numEstaciones << "\n\n";

    archivo << "Estaciones:\n";
    for (int i = 0; i < grafo->numEstaciones; i++) {
        archivo << i << ": " << grafo->nombres[i] << "\n";
    }

    archivo << "\n====================================\n\n";
    archivo.close();

    QString resumen = "=== REPORTE GENERADO ===\n\n";
    resumen += "Archivo: reportes.txt\n\n";
    resumen += "Usuarios registrados: " + QString::number(usuarios.size()) + "\n";
    resumen += "Estaciones: " + QString::number(grafo->numEstaciones) + "\n\n";
    resumen += "El reporte completo se guardo en reportes.txt";

    txtReporte->setText(resumen);
    QMessageBox::information(this, "Exito", "Reporte generado en reportes.txt");
}