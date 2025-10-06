#include "Benchmark.hpp"

void Benchmark::iniciar() {
    metricas = Metricas();
    inicio = std::chrono::high_resolution_clock::now();
}

void Benchmark::parar() {
    auto fim = std::chrono::high_resolution_clock::now();
    metricas.tempo = std::chrono::duration<double, std::milli>(fim - inicio).count();
}

void Benchmark::incrementarComparacoes(int n) { 
    metricas.comparacoes += n; 
}

void Benchmark::incrementarTrocas(int n) { 
    metricas.trocas += n; 
}

Metricas Benchmark::getMetricas() const { 
    return metricas; 
}

std::vector<int> Benchmark::gerarVetorRandom(int tamanho) {
    std::vector<int> vetor(tamanho);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, tamanho * 10);
    
    for (int i = 0; i < tamanho; i++) {
        vetor[i] = dis(gen);
    }
    return vetor;
}

std::vector<int> Benchmark::gerarVetorQRandom(int tamanho, double porcentagemDesordenada) {
    std::vector<int> vetor(tamanho);
    for (int i = 0; i < tamanho; i++) {
        vetor[i] = i + 1;
    }
    
    int numTrocas = tamanho * porcentagemDesordenada;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, tamanho - 1);
    
    for (int i = 0; i < numTrocas; i++) {
        int idx1 = dis(gen);
        int idx2 = dis(gen);
        std::swap(vetor[idx1], vetor[idx2]);
    }
    return vetor;
}

std::vector<int> Benchmark::gerarVetorOrdered(int tamanho) {
    std::vector<int> vetor(tamanho);
    for (int i = 0; i < tamanho; i++) {
        vetor[i] = tamanho - i;
    }
    return vetor;
}