#include <iostream>
#include "matriz.hpp"
using namespace std;

int main(){
    
    matrix m(3, 2);

    m(2, 0) = 9;
    m(2, 1) = 10;
    m(1, 0) = 3;
    m(0, 1) = 4;

    for(int i=0; i<3; i++){
        for(int j=0; j<2; j++){
            cout<<m(i, j)<<' ';
        }
        cout<<'\n';
    }
    
    return 0;
}