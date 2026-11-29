#pragma once
#include "autograd.hpp"
#include <random>
#include <cassert>

inline double sorteia(){
    static std::mt19937 gen(42);
    static std::uniform_real_distribution<double> dist(-1, 1);
    return dist(gen);
}

class neuronio{
    std::vector<node> pesos;
    node b;

    public:
    neuronio(int n) : b(sorteia()) {
        // um push_back por peso: cada um chama sorteia() de novo e cria
        // um nó próprio. pesos(n, sorteia()) sortearia UMA vez e colocaria
        // n cópias do mesmo node, ou seja, n ponteiros para o mesmo nó.
        for(int i=0; i<n; i++){
            pesos.push_back(node(sorteia()));
        }
    }

    node calc(std::vector<node> v){
        assert(v.size() == pesos.size());
        node acc = b;
        int n = v.size();
        for(int i=0; i<n; i++){
            acc = acc + (v[i] * pesos[i]);
        }
        return tanh(acc);
    }

    std::vector<node> parametros(){
        std::vector<node> v;
        for(int i=0; i<(int)pesos.size(); i++){
            v.push_back(pesos[i]);
        }
        v.push_back(b);
        return v;
    }
};

class camada{
    std::vector<neuronio> neuron;
    
    public:
    camada(int n_, int m_) { // quantidade de entradas e de neuronios
        for(int i=0; i<m_; i++){
            neuronio a(n_);
            neuron.push_back(a);
        }
    }
    
    std::vector<node> calc(std::vector<node> x){
        std::vector<node> v;
        int m = neuron.size();
        for(int i=0; i<m; i++){
            v.push_back(neuron[i].calc(x));
        }
        return v;
    }
    
    std::vector<node> parametros(){
        std::vector<node> v;
        int m = neuron.size();
        for(int i=0; i<m; i++){
            auto tmp = neuron[i].parametros();
            for(auto j:tmp) v.push_back(j);
        }
        return v;
    }
};

class mlp{
    std::vector<camada> camadas;

    public:
    mlp(int n, std::vector<int> lista) {
        // numero de camadas e de neuronios por camada
        int tmp = n;
        for(int i: lista){
            camada a(tmp, i);
            camadas.push_back(a);
            tmp = i;
        }
    }

    std::vector<node> calc(std::vector<node> x){
        int n = camadas.size();

        for(int i=0; i<n; i++){
            x = camadas[i].calc(x);
        }
        return x;
    }

    std::vector<node> parametros(){
        std::vector<node> v;
        int n = camadas.size();
        for(int i=0; i<n; i++){
            auto tmp = camadas[i].parametros();
            for(auto j: tmp) v.push_back(j);
        }
        return v;
    }
};