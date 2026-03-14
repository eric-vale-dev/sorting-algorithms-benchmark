# 📊 Sorting Algorithms Benchmark

Este repositorio contiene un proyecto desarrollado para la clase de **Análisis y Diseño de Algoritmos**. Su propósito principal es implementar, ejecutar y comparar el tiempo de ejecución de varios algoritmos de ordenamiento clásicos.

## 📌 Propósito del Proyecto
El programa está diseñado para evaluar el rendimiento de diferentes métodos de ordenamiento bajo las mismas condiciones. Para lograrlo, el sistema:
1. Genera automáticamente **50 arreglos** independientes.
2. Llena cada arreglo con **100 números enteros aleatorios** (entre 0 y 999).
3. Permite al usuario seleccionar un algoritmo para ordenar todos los arreglos.
4. Mide y muestra en consola el tiempo exacto que tardó la CPU en completar la tarea de ordenamiento utilizando la librería `<chrono>`.

## ⚙️ Algoritmos Implementados
El proyecto incluye la lógica manual (sin usar `std::sort`) de los siguientes algoritmos:
* **Selection Sort** * **Insertion Sort** * **Quicksort** * **Mergesort** ## 🛠️ Tecnologías Utilizadas
* **Lenguaje:** C++ (Estándar C++11 o superior recomendado por el uso de `<chrono>`).
* **Librerías estándar:** `<iostream>`, `<vector>`, `<algorithm>`, `<ctime>`, `<cstdlib>`, `<chrono>`.
