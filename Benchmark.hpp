#ifndef BENCHMARK
#define BENCHMARK

#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <functional>

// As três métricas utilizadas, numa única struct para cada algoritmo...
struct Metricas {
    long long comparacoes;
    long long trocas;
    double tempo;
    
    Metricas() : comparacoes(0), trocas(0), tempo(0.0) {}
};

// Funções de benchmark, e suas variáveis de ponteiro.
class Benchmark {
private:
    Metricas metricas;
    std::chrono::high_resolution_clock::time_point inicio;
    
public:
    void iniciar();
    void parar();
    void incrementarComparacoes(int n = 1);
    void incrementarTrocas(int n = 1);
    Metricas getMetricas() const;
    
    static std::vector<int> gerarVetorRandom(int tamanho);
    static std::vector<int> gerarVetorQRandom(int tamanho, double porcentagemDesordenada = 0.1);
    static std::vector<int> gerarVetorOrdered(int tamanho);
};

#endif