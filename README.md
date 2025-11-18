# Sistema de Transporte La Mancha

## Descripción General
Sistema de gestión de rutas de transporte público desarrollado como Proyecto 2 del curso de Estructuras de Datos II. Implementa árboles binarios de búsqueda para gestión de usuarios y grafos ponderados para representación de la red de transporte.

## Objetivos del Proyecto
- Implementar estructuras de datos (árboles y grafos) en un caso real
- Diseñar algoritmos eficientes para búsqueda, recorrido y análisis de datos
- Desarrollar habilidades en persistencia de datos mediante archivos de texto
- Aplicar técnicas de resolución de problemas en el contexto de rutas de transporte

## Tecnologías Utilizadas
- Lenguaje: C++
- Framework de interfaz gráfica: Qt
- Estructuras de datos: Binary Search Tree, Graph (Adjacency Matrix)
- Control de versiones: Git

## Estructura del Proyecto

### Clases Principales

**User (User.h, User.cpp)**
Representa un usuario del sistema con atributos de identificación, nombre, edad y saldo de tarjeta electrónica.

**BST (BST.h, BST.cpp)**
Árbol binario de búsqueda que permite:
- Inserción, búsqueda y eliminación de usuarios
- Recorridos en-orden, pre-orden y post-orden
- Ordenamiento alfabético de usuarios

**Grafo (Grafo.h, Grafo.cpp)**
Representación de la red de transporte mediante matriz de adyacencia con implementación de:
- Algoritmo de Dijkstra para rutas más cortas
- Recorridos BFS y DFS
- Algoritmo de Prim para árbol de expansión mínima

**MainWindow (MainWindow.h, MainWindow.cpp)**
Interfaz gráfica del sistema con tres módulos:
- Gestión de usuarios
- Análisis de red de transporte
- Generación de reportes

## Funcionalidades Implementadas

### Gestión de Usuarios
- Registro de nuevos usuarios
- Búsqueda por identificación
- Eliminación de usuarios
- Visualización mediante diferentes recorridos del árbol
- Ordenamiento alfabético

### Red de Transporte
- Visualización de matriz de adyacencia
- Cálculo de ruta más corta entre estaciones
- Recorridos de la red en amplitud y profundidad
- Generación de árbol de expansión mínima

### Sistema de Archivos
- usuarios.txt: Almacenamiento de información de usuarios
- rutas.txt: Configuración de la red de transporte
- reportes.txt: Generación de reportes del sistema

## Estaciones del Sistema
- Terminal Central
- Plaza Mayor
- Universidad
- Hospital
- Parque Central
- Mercado Municipal

## Algoritmos Implementados
- Dijkstra: Cálculo de caminos más cortos
- BFS (Breadth-First Search): Recorrido en amplitud
- DFS (Depth-First Search): Recorrido en profundidad
- Prim: Árbol de expansión mínima

## Requisitos del Sistema
- Compilador C++ compatible con C++11 o superior
- Qt Framework (versión 5.x o 6.x)
- Sistema operativo: Windows, Linux o macOS

## Compilación y Ejecución
El proyecto puede compilarse utilizando Qt Creator o mediante línea de comandos con qmake.

## Información del Proyecto

**Autor:** Santiago Castro Abarca

**Institución:** Universidad Nacional de Costa Rica  
**Sede:** Regional Brunca  
**Campus:** PZ  
**Curso:** Estructuras de Datos II  
**Ciclo:** II - 2025  

**Profesores:**  
- Prof. Saray Castro  
- Prof. Hairol Romero  

**Fechas:**  
- Asignación: 21 de octubre de 2025  
- Entrega: 14 de noviembre de 2025  

## Notas
Este proyecto fue desarrollado con fines académicos como parte del curso de Estructuras de Datos II.