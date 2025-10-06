#ifndef ALGORITMOS
#define ALGORITMOS

#include <vector>
#include "Benchmark.hpp"

// Funções de cada algorítmo com o benchmark...
void SelectionSort(std::vector<int> &vetor, int tamanho, Benchmark& bench);
void BubbleSort(std::vector<int> &vetor, int tamanho, Benchmark& bench);
void InsertionSort(std::vector<int> &vetor, int tamanho, Benchmark& bench);
void QuickSort(std::vector<int> &vetor, int tamanho, Benchmark& bench);
void MergeSort(std::vector<int> &vetor, int tamanho, Benchmark& bench);

// Funções de cada algorítmo sem o benchmark.
void SelectionSort(std::vector<int> &vetor, int tamanho);
void BubbleSort(std::vector<int> &vetor, int tamanho);
void InsertionSort(std::vector<int> &vetor, int tamanho);
void QuickSort(std::vector<int> &vetor, int tamanho);
void MergeSort(std::vector<int> &vetor, int tamanho);

#endif