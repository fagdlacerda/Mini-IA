#include <iostream>
using namespace std;

struct neuronio{
    double w1, w2, b;
    neuronio() : w1(0), w2(0), b(0) {}
};

void ajuste(int &e, int &x1, int &x2, neuronio &caba){
    double eta = 1;
    caba.b += e*eta;
    caba.w1 += x1*e*eta;
    caba.w2 += x2*e*eta;
}

int calc_y(int i, int x1[], int x2[], neuronio &caba){
    double z = x1[i]*caba.w1 + x2[i]*caba.w2 + caba.b;
    int y = (z>0 ? 1 : 0);
    return y;
}

void treino(neuronio &caba, int t[], int x1[], int x2[]){
    int it = 0;
    while(1){
        bool ok = 1;
        for(int i=0; i<4; i++){
            int y = calc_y(i, x1, x2, caba);
            if(y != t[i]){
                int e = t[i] - y;
                ajuste(e, x1[i], x2[i], caba);
                ok = 0;
            }
        }
        if(ok) break;
        it++;
    }
    cout<<it<<'\n';
}

int main(){

    neuronio AND, OR, XOR;
    int t1[4] = {0, 0, 0, 1};
    int t2[4] = {0, 1, 1, 1};
    int x1[4] = {0, 1, 0, 1};
    int x2[4] = {0, 0, 1, 1};
    // int t3[4] = {0, 1, 1, 0};
    treino(AND, t1, x1, x2);
    cout<<"and: "<<AND.w1<<' '<<AND.w2<<' '<<AND.b<<'\n';
    treino(OR, t2, x1, x2);
    // treino(XOR, t3, x1, x2);
    cout<<"or: "<<OR.w1<<' '<<OR.w2<<' '<<OR.b<<'\n';

    return 0;
}