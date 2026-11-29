#pragma once
#include <vector>
#include <assert.h>

struct matrix;

inline matrix mul(const matrix& a, const matrix& b);

struct matrix{
    int n, m;
    std::vector<double> v;

    matrix(int n_, int m_) : n(n_), m(m_), v(n_*m_, 0.0) {}

    double& operator()(int i, int j){
        return v[i*m+j];
    }

    double operator()(int i, int j) const{
        return v[i*m+j];
    }

    matrix operator * (const matrix& other) const{
        return matrix(mul(*this, other));
    }
    
};

inline matrix mul(const matrix &a, const matrix &b){
    int n, m, p;
    n = a.n;
    p = b.m;
    m = a.m;
    assert(a.m == b.n);
    matrix c(n, p);

    for(int i=0; i<n; i++){
        for(int k=0; k<m; k++){
            for(int j=0; j<p; j++){
                c(i, j) += a(i, k) * b(k, j);
            }
        }
    }

    return c;
}