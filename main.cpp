#include <iostream>
#include <vector>
#include <iomanip>
#include <functional>
#include "Benchmark.hpp"
#include "Algoritmos.hpp"
using namespace std;

void executarTeste(const string& nome, 
                   function<void(vector<int>&, int, Benchmark&)> algoritmo, 
                   const vector<int>& dados) {
    
    vector<int> copia = dados;
    Benchmark bench;
    int tamanho = dados.size();
    
    algoritmo(copia, tamanho, bench);
    Metricas m = bench.getMetricas();
    
    // Verificação para ver se os vetores estão ordenados e depois impressão de resultados...
    bool ordenado = is_sorted(copia.begin(), copia.end());
    
    cout << left << setw(20) << nome 
         << " | Tempo: " << setw(8) << fixed << setprecision(2) << m.tempo << " ms"
         << " | Comparacoes: " << setw(10) << m.comparacoes
         << " | Trocas: " << setw(8) << m.trocas
         << " | " << (ordenado ? "OK" : "ERRO") << endl;
}

int main() {
    cout << "=== BENCHMARK DE ALGORITMOS DE ORDENACAO ===" << endl;
    cout << "=============================================" << endl;
    
    // Tamanhos dos vetores que vão ser testados...
    vector<int> tamanhos = {100, 500, 1000, 5000, 10000};
    
    // Tipos dos vetores...
    vector<pair<string, function<vector<int>(int)>>> tiposDados = {
        {"Aleatorio", Benchmark::gerarVetorRandom},
        {"Quase Ordenado", [](int n) { return Benchmark::gerarVetorQRandom(n, 0.1); }},
        {"Inversamente Ordenado", Benchmark::gerarVetorOrdered}
    };
    
    // Algoritmos que serão testados...
    vector<pair<string, function<void(vector<int>&, int, Benchmark&)>>> algoritmos = {
        {"Selection Sort", [](vector<int>& v, int t, Benchmark& b) { SelectionSort(v, t, b); }},
        {"Bubble Sort", [](vector<int>& v, int t, Benchmark& b) { BubbleSort(v, t, b); }},
        {"Insertion Sort", [](vector<int>& v, int t, Benchmark& b) { InsertionSort(v, t, b); }},
        {"Quick Sort", [](vector<int>& v, int t, Benchmark& b) { QuickSort(v, t, b); }},
        {"Merge Sort", [](vector<int>& v, int t, Benchmark& b) { MergeSort(v, t, b); }}
    };
    
    // Para cada tipo de dado, serão realizados os testes...
    for (auto& tipo : tiposDados) {
        cout << "\n TIPO DE DADOS: " << tipo.first << endl;
        cout << "=============================================" << endl;
        
        for (int tamanho : tamanhos) {
            cout << "\n TAMANHO DO VETOR: " << tamanho << " elementos" << endl;
            cout << "---------------------------------------------" << endl;
            
            vector<int> dados = tipo.second(tamanho);
            
            for (auto& algo : algoritmos) {
                executarTeste(algo.first, algo.second, dados);
            }
        }
    }
    
    cout << "\n Benchmark concluido!" << endl;
    return 0;
}