#include <iostream>
#include "rede.hpp"
using namespace std;

int main(){
    
    mlp teste(2, {3, 1});

    vector<vector<double>> entrada = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    vector<double> alvo = {-1, 1, 1, -1};
    
    double eta = 0.05;

    for(int t=1; t<=500; t++){
        node perda(0);
        
        for(int i=0; i<4; i++){
            vector<node> x = {node(entrada[i][0]), node(entrada[i][1])};
            auto tmp = teste.calc(x);
            auto sla = tmp[0] - node(alvo[i]);
            sla = sla * sla;
            perda = perda + sla;
        }
        auto fds = teste.parametros();
        for(auto j:fds){
            j.get_node()->grad = 0;
        }
        backward(perda.get_node());
        for(auto j:fds){
            j.get_node()->val = j.get_node()->val - eta * j.get_node()->grad;
        }
        if(t % (50) == 0){
            cout<<perda.get_node()->val<<'\n';
        }
    }
    
    return 0;
}