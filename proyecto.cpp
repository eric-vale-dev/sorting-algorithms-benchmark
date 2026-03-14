/*
PROYECTO DE LA CLASE DE ANÁLISIS Y DISEÑO DE ALGORITMOS
Generar al menos 50 arreglos de tama�o 100 
Y a esos 50 arreglos aplicar algoritmos de selecci�n 
Por inserción 
Kicksort 
Merk

@Eric Alfonso Valera Luciano

*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <chrono>

void selectionSort(std::vector<int>& arr);
void insertionSort(std::vector<int>& arr);
void quickSort(std::vector<int>& arr, int left, int right);
void mergeSort(std::vector<int>& arr, int left, int right);
void merge(std::vector<int>& arr, int left, int mid, int right);
void printArray(const std::vector<int>& arr);
void applySortingAlgorithm(std::vector<std::vector<int>>& arrays, void (*sortFunc)(std::vector<int>&));
void measureAndApplySort(std::vector<std::vector<int>>& arrays, void (*sortFunc)(std::vector<int>&), const std::string& sortName);

int main() {
	const int numArrays = 50;
	const int arraySize = 100;
	std::vector<std::vector<int>> arrays(numArrays, std::vector<int>(arraySize));
	
	std::srand(std::time(nullptr));
	
	// aqui se generan los 50 arreglos de tama�o 100 con valores aleatorios
	for (auto& arr : arrays) {
		for (auto& elem : arr) {
			elem = std::rand() % 1000; // N�meros aleatorios entre 0 y 999
		}
	}
	
	int choice;
	std::cout << "-----------PROYECTO-----------\n";
	std::cout << "Algoritmos disponiles: \n";
	std::cout << "1. Selection\n";
	std::cout << "2. Insertion\n";
	std::cout << "3. Quicksort\n";
	std::cout << "4. Mergesort\n";
	std::cout << "¿Que algoritmo quieres utilizar?: ";
	std::cin >> choice;
	
	switch (choice) {
	case 1:
		measureAndApplySort(arrays, selectionSort, "Selection");
		break;
	case 2:
		measureAndApplySort(arrays, insertionSort, "Insertion");
		break;
	case 3:
		for (auto& arr : arrays) {
			auto start = std::chrono::high_resolution_clock::now();
			quickSort(arr, 0, arraySize - 1);
			auto end = std::chrono::high_resolution_clock::now();
			std::chrono::duration<double> duration = end - start;
			std::cout << "Quicksort tardo: " << duration.count() << " segundos.\n";
		}
		break;
	case 4:
		for (auto& arr : arrays) {
			auto start = std::chrono::high_resolution_clock::now();
			mergeSort(arr, 0, arraySize - 1);
			auto end = std::chrono::high_resolution_clock::now();
			std::chrono::duration<double> duration = end - start;
			std::cout << "Mergesort tardo: " << duration.count() << " segundos.\n";
		}
		break;
	default:
		std::cout << "Opcion no valida.\n";
		return 1;
	}
	
	// Mostramos los rersultados
	for (size_t i = 0; i < arrays.size(); ++i) {
		std::cout << "Arreglo " << i + 1 << " ordenado:\n";
		printArray(arrays[i]);
		std::cout << "------------------------\n";
	}
	
	return 0;
}

void selectionSort(std::vector<int>& arr) {
	int n = arr.size();
	for (int i = 0; i < n - 1; ++i) {
		int minIndex = i;
		for (int j = i + 1; j < n; ++j) {
			if (arr[j] < arr[minIndex]) {
				minIndex = j;
			}
		}
		std::swap(arr[i], arr[minIndex]);
	}
}

void insertionSort(std::vector<int>& arr) {
	int n = arr.size();
	for (int i = 1; i < n; ++i) {
		int key = arr[i];
		int j = i - 1;
		while (j >= 0 && arr[j] > key) {
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;
	}
}

void quickSort(std::vector<int>& arr, int left, int right) {
	if (left >= right) {
		return;
	}
	int pivot = arr[right];
	int i = left - 1;
	for (int j = left; j < right; ++j) {
		if (arr[j] <= pivot) {
			i++;
			std::swap(arr[i], arr[j]);
		}
	}
	std::swap(arr[i + 1], arr[right]);
	quickSort(arr, left, i);
	quickSort(arr, i + 2, right);
}

void mergeSort(std::vector<int>& arr, int left, int right) {
	if (left >= right) {
		return;
	}
	int mid = left + (right - left) / 2;
	mergeSort(arr, left, mid);
	mergeSort(arr, mid + 1, right);
	merge(arr, left, mid, right);
}

void merge(std::vector<int>& arr, int left, int mid, int right) {
	int n1 = mid - left + 1;
	int n2 = right - mid;
	std::vector<int> leftArr(n1);
	std::vector<int> rightArr(n2);
	for (int i = 0; i < n1; ++i) {
		leftArr[i] = arr[left + i];
	}
	for (int i = 0; i < n2; ++i) {
		rightArr[i] = arr[mid + 1 + i];
	}
	int i = 0, j = 0, k = left;
	while (i < n1 && j < n2) {
		if (leftArr[i] <= rightArr[j]) {
			arr[k++] = leftArr[i++];
		} else {
			arr[k++] = rightArr[j++];
		}
	}
	while (i < n1) {
		arr[k++] = leftArr[i++];
	}
	while (j < n2) {
		arr[k++] = rightArr[j++];
	}
}

void printArray(const std::vector<int>& arr) {
	for (int elem : arr) {
		std::cout << elem << " ";
	}
	std::cout << "\n";
}

void applySortingAlgorithm(std::vector<std::vector<int>>& arrays, void (*sortFunc)(std::vector<int>&)) {
	for (auto& arr : arrays) {
		sortFunc(arr);
	}
}

void measureAndApplySort(std::vector<std::vector<int>>& arrays, void (*sortFunc)(std::vector<int>&), const std::string& sortName) {
	auto start = std::chrono::high_resolution_clock::now();
	applySortingAlgorithm(arrays, sortFunc);
	auto end = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> duration = end - start;
	std::cout << sortName << " tardo: " << duration.count() << " segundos.\n";
}
