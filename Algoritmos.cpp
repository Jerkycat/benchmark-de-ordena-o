#include "Algoritmos.hpp"
#include <algorithm>
using namespace std;

// Selection Sort...
void SelectionSort(vector<int> &vetor, int tamanho, Benchmark& bench) {
    bench.iniciar();
    
    for (int i = 0; i < tamanho - 1; i++) {
        int min_i = i;
        for (int j = i + 1; j < tamanho; j++) {
            bench.incrementarComparacoes();
            if (vetor[j] < vetor[min_i]) {
                min_i = j;
            }
        }
        if (min_i != i) {
            bench.incrementarTrocas();
            swap(vetor[i], vetor[min_i]);
        }
    }
    
    bench.parar();
}

void SelectionSort(vector<int> &vetor, int tamanho) {
    Benchmark bench;
    SelectionSort(vetor, tamanho, bench);
}

// Bubble Sort...
void BubbleSort(vector<int> &vetor, int tamanho, Benchmark& bench) {
    bench.iniciar();
    
    bool mudou = true;
    int fim = tamanho;

    while (mudou) {
        mudou = false;
        for (int i = 0; i < fim - 1; i++) {
            bench.incrementarComparacoes();
            if (vetor[i] > vetor[i + 1]) {
                bench.incrementarTrocas();
                swap(vetor[i], vetor[i + 1]);
                mudou = true;
            }
        }
        fim--;
    }
    
    bench.parar();
}

void BubbleSort(vector<int> &vetor, int tamanho) {
    Benchmark bench;
    BubbleSort(vetor, tamanho, bench);
}

// Insertion Sort...
void InsertionSort(vector<int> &vetor, int tamanho, Benchmark& bench) {
    bench.iniciar();
    
    for(int i = 1; i < tamanho; i++) {
        int chave = vetor[i];
        int j = i - 1;
        
        while(j >= 0) {
            bench.incrementarComparacoes();
            if (vetor[j] > chave) {
                bench.incrementarTrocas();
                vetor[j + 1] = vetor[j];
                j--;
            } else {
                break;
            }
        }
        bench.incrementarTrocas();
        vetor[j + 1] = chave;
    }
    
    bench.parar();
}

void InsertionSort(vector<int> &vetor, int tamanho) {
    Benchmark bench;
    InsertionSort(vetor, tamanho, bench);
}

// Quick Sort...
int Particionar(vector<int> &vetor, int esquerda, int direita, Benchmark& bench) {
    int pivo = vetor[direita];
    int i = esquerda;
    int j = direita - 1;

    while (j >= i) {
        while(j >= i) {
            bench.incrementarComparacoes();
            if (vetor[i] < pivo) {
                i++;
            } else {
                break;
            }
        }
        
        while(j >= i) {
            bench.incrementarComparacoes();
            if (vetor[j] > pivo) {
                j--;
            } else {
                break;
            }
        }
        
        if (j >= i) {
            bench.incrementarTrocas();
            swap(vetor[i], vetor[j]);
            i++;
            j--;
        }
    }

    bench.incrementarTrocas();
    swap(vetor[i], vetor[direita]);
    return i;
}

void quicksort(vector<int> &vetor, int esquerda, int direita, Benchmark& bench) {
    bench.incrementarComparacoes();
    if (esquerda < direita) {
        int pivo = Particionar(vetor, esquerda, direita, bench);
        quicksort(vetor, esquerda, pivo - 1, bench);
        quicksort(vetor, pivo + 1, direita, bench);
    }
}

void QuickSort(vector<int> &vetor, int tamanho, Benchmark& bench) {
    bench.iniciar();
    quicksort(vetor, 0, tamanho - 1, bench);
    bench.parar();
}

void QuickSort(vector<int> &vetor, int tamanho) {
    Benchmark bench;
    QuickSort(vetor, tamanho, bench);
}

// Merge Sort.
void merge(vector<int> &vetor, int esquerda, int meio, int direita, Benchmark& bench) {
    int n1 = meio - esquerda + 1;
    int n2 = direita - meio;
    
    vector<int> esq(n1), dir(n2);
    
    for (int i = 0; i < n1; i++) {
        esq[i] = vetor[esquerda + i];
    }
    for (int j = 0; j < n2; j++) {
        dir[j] = vetor[meio + 1 + j];
    }
    
    int i = 0, j = 0, k = esquerda;
    
    while (i < n1 && j < n2) {
        bench.incrementarComparacoes();
        if (esq[i] <= dir[j]) {
            bench.incrementarTrocas();
            vetor[k] = esq[i];
            i++;
        } else {
            bench.incrementarTrocas();
            vetor[k] = dir[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        bench.incrementarTrocas();
        vetor[k] = esq[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        bench.incrementarTrocas();
        vetor[k] = dir[j];
        j++;
        k++;
    }
}

void mergesort(vector<int> &vetor, int esquerda, int direita, Benchmark& bench) {
    bench.incrementarComparacoes();
    if (esquerda < direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        
        mergesort(vetor, esquerda, meio, bench);
        mergesort(vetor, meio + 1, direita, bench);
        merge(vetor, esquerda, meio, direita, bench);
    }
}

void MergeSort(vector<int> &vetor, int tamanho, Benchmark& bench) {
    bench.iniciar();
    mergesort(vetor, 0, tamanho - 1, bench);
    bench.parar();
}

void MergeSort(vector<int> &vetor, int tamanho) {
    Benchmark bench;
    MergeSort(vetor, tamanho, bench);
}