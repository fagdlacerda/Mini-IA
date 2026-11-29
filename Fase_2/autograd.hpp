#pragma once
#include <vector>
#include <memory>
#include <set>
#include <math.h>

struct node_data{
    double val, grad; // val: valor do nó
                      // grad: quanto o nó final muda para cada pouquinho que val aumenta.
                      // Ex.: grad == 6 -> val + 0.001 faz o nó final mudar +0.006
    std::vector<std::shared_ptr<node_data>> prev;//pais do nó atual
    char op;//operação usada pra chegar no no atual
    node_data(double v) : val(v), grad(0), op('0') {}
    // v: valor do nó, grad inicia em 0, pois estou montando o grafo
    //op == '0' significa que esse cara é uma folha
};

inline std::shared_ptr<node_data> create(double val){
    auto b = std::make_shared<node_data>(val);
    return b;
}

inline std::shared_ptr<node_data> sum(std::shared_ptr<node_data> a, std::shared_ptr<node_data> b){
    // sum: cria o nó c = a + b e guarda a e b como pais.
    // Regra local (backward): cada pai recebe o grad de c sem alterar,
    // porque se a (ou b) aumenta um pouquinho, c aumenta o mesmo tanto.
    auto c = create(a->val + b->val);
    c->prev.push_back(a);
    c->prev.push_back(b);
    c->op = '+';
    return c;
}

inline std::shared_ptr<node_data> mul(std::shared_ptr<node_data> a, std::shared_ptr<node_data> b){
    // mul: cria o nó c = a * b e guarda a e b como pais.
    // Regra local (backward): cada pai recebe grad de c vezes o val do OUTRO pai,
    // porque se a aumenta um pouquinho h, c aumenta b * h (e vice-versa).
    auto c = create(a->val * b->val);
    c->prev.push_back(a);
    c->prev.push_back(b);
    c->op = '*';
    return c;
}

inline std::shared_ptr<node_data> tanh_node(std::shared_ptr<node_data> a){
    // tanh: função de ativação. Espreme qualquer número para o intervalo (-1, 1):
    // entrada muito negativa -> perto de -1; perto de 0 -> quase a própria entrada;
    // muito positiva -> perto de 1.
    // É a versão suave do degrau da fase 1 (z > 0 ? 1 : 0). Tem que ser suave
    // porque o degrau tem grad 0 em todo lugar e o backward não teria o que repassar.
    // Regra local (backward): o pai recebe grad * (1 - t*t), com t = val deste nó.
    auto b = create(std::tanh(a->val));
    b->prev.push_back(a);
    b->op = 't';
    return b;
}

inline std::shared_ptr<node_data> exp_node(std::shared_ptr<node_data> a){
    // exp: calcula e^x (e ~ 2.718). O resultado é sempre positivo e cresce muito rápido.
    // Vai servir mais tarde no softmax, que transforma números em probabilidades.
    // Regra local (backward): o pai recebe grad * y, com y = val deste nó.
    auto b = create(std::exp(a->val));
    b->prev.push_back(a);
    b->op = 'e';
    return b;
}

// node: "embrulho" em volta do shared_ptr<node_data>. Existe só para dar conforto:
// permite escrever tanh(a * b + c) em vez de tanh_node(sum(mul(a, b), c)).
// Não guarda número nenhum; quem guarda val e grad é o node_data.
// Copiar um node copia só o ponteiro: as duas cópias apontam para o MESMO nó.
class node{
    std::shared_ptr<node_data> data; // o nó do grafo que este node representa

    public:
        // cria uma folha nova com o número v
        // (também é o que deixa escrever a * 2.0: o 2.0 vira um node sozinho)
        node(double v) : data(create(v)) {}
        // embrulha um nó que já existe (usado pelos operadores abaixo)
        node(std::shared_ptr<node_data> p) : data(p) {}
        // a + b: cria o nó de soma no grafo e devolve embrulhado
        node operator + (const node& other) const{
            return node(sum(data, other.data));
        }
        // a * b: cria o nó de multiplicação no grafo e devolve embrulhado
        node operator * (const node& other) const{
            return node(mul(data, other.data));
        }
        node operator - (const node& other) const{
            node negative(-1);
            return node(sum(data, mul(other.data, negative.data)));
        }
        // friend: deixa as funções tanh e exp (definidas fora da classe)
        // acessarem o campo privado data
        friend node tanh(const node& a);
        friend node exp(const node& a);
        // devolve o nó de dentro, para ler val/grad ou chamar o backward
        std::shared_ptr<node_data> get_node() const {
            return data;
        }
};

// tanh(a) e exp(a) para node: criam o nó correspondente e devolvem embrulhado.
// As explicações das operações estão em tanh_node e exp_node.
inline node tanh (const node& a){
    return node(tanh_node(a.data));
}

inline node exp (const node& a){
    return node(exp_node(a.data));
}

// set_grad: passo local do backward. Recebe um nó cujo grad já está completo
// e distribui a contribuição dele para os PAIS (o grad do próprio nó só é lido).
// Regra da cadeia: pai recebe (grad do nó) * (quanto o nó muda quando o pai muda).
// Sempre com +=, porque um pai usado em vários lugares soma as contribuições
// de todos os caminhos.
inline void set_grad(std::shared_ptr<node_data> a){
    if(a->op == '0') return; // folha: não tem pais
    char op = a->op;
    if(op == '+'){
        auto b = a->prev[0];
        auto c = a->prev[1];
        b->grad += a->grad;
        c->grad += a->grad;
    }
    else if(op == '*'){
        auto b = a->prev[0];
        auto c = a->prev[1];
        b->grad += a->grad * c->val;
        c->grad += a->grad * b->val;
    }
    else if(op == 't'){
        auto b = a->prev[0];
        b->grad += a->grad * (1 - (a->val * a->val));
    }
    else if(op == 'e'){
        auto b = a->prev[0];
        b->grad += a->grad*a->val;
    }
}

// topsort: DFS em pós-ordem a partir de um nó, seguindo os pais.
// Um nó só entra em ord depois de todos os seus pais, então ord fica com
// os pais antes dos filhos (folhas no começo, nó final no fim).
// vis evita visitar duas vezes um nó alcançável por mais de um caminho.
inline void topsort(std::shared_ptr<node_data> act, std::set<std::shared_ptr<node_data>> &vis, std::vector<std::shared_ptr<node_data>> &ord){
    if(vis.count(act)) return;
    vis.insert(act);
    for(auto i:act->prev){
        topsort(i, vis, ord);
    }

    ord.push_back(act);
}

// backward: calcula o grad de todos os nós dos quais ini depende.
// Percorre ord de trás para frente (do nó final até as folhas): assim, quando
// chega a vez de um nó, todos os filhos dele já contribuíram e o grad está
// completo. Cada nó passa por set_grad uma única vez: custo O(nós + arestas).
// Atenção: os grads são acumulados com +=, então chamar backward duas vezes
// sem zerar os grads antes soma tudo em dobro.
inline void backward(std::shared_ptr<node_data> ini){
    std::set<std::shared_ptr<node_data>> vis;
    std::vector<std::shared_ptr<node_data>> ord;
    topsort(ini, vis, ord);
    ini->grad = 1; // o nó final muda 1 quando ele mesmo muda 1
    while(ord.size()){
        auto a = ord.back();
        ord.pop_back();
        set_grad(a);
    }
}