#include <iostream>
#ifndef ONLINE_JUDGE
#define DEBUG
#endif

using namespace std;

constexpr int maxn = 31;

class Matrix {
private:
    int mp[maxn][maxn] = {};
public:
    static int n, m;
public:
    Matrix() {
        for (int i = 1; i <= n; ++i)
            mp[i][i] = 1;
    }
    constexpr int operator()(const int i, const int j) const {
        return mp[i][j];
    }
    constexpr int &operator()(const int i, const int j) {
        return mp[i][j];
    }
    inline Matrix &operator=(const Matrix &oth) {
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                (*this)(i, j) = oth(i, j);
        return *this;
    }
    inline Matrix operator+(const Matrix &oth) const {
        Matrix rtn;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                rtn(i, j) = ((*this)(i, j) + oth(i, j)) % m;
        return rtn;
    }
    inline Matrix &operator+=(const Matrix &oth) {
        return *this = *this + oth;
    }
    inline Matrix operator*(const Matrix &oth) const {
        Matrix rtn;
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                rtn(i, j) = 0;
                for (int k = 1; k <= n; ++k)
                    rtn(i, j) = (rtn(i, j) + (*this)(i, k) * oth(k, j)) % m;
            }
        }
        return rtn;
    }
    inline Matrix &operator*=(const Matrix &oth) {
        return *this = *this * oth;
    }
    inline Matrix operator^(int exp) const {
        Matrix rtn, base = *this;
        while (exp) {
            if (exp & 1)
                rtn *= base;
            base *= base, exp >>= 1;
        }
        return rtn;
    }
    inline Matrix &operator^=(const int exp) {
        return *this = *this ^ exp;
    }
    friend inline istream &operator>>(istream &is, Matrix &mat) {
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                is >> mat(i, j);
        return is;
    }
    friend inline ostream &operator<<(ostream &os, const Matrix &mat) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j)
                os << mat(i, j) << ' ';
            os << '\n';
        }
        return os;
    }
};
int Matrix::n = 31, Matrix::m = 0;

inline Matrix solve(const Matrix &A, int k) {
    if (k == 1) {
        #ifdef DEBUG
        cout << '\n' << k << '\n' << A;
        #endif
        return A;
    } else if (k & 1) {
        #ifdef DEBUG
        Matrix rtn = A + A * solve(A, k ^ 1);
        cout << '\n' << k << '\n' << rtn;
        return rtn;
        #else
        return A + A * solve(A, k ^ 1);
        #endif
    } else {
        #ifdef DEBUG
        Matrix rtn = (Matrix() + (A ^ (k >> 1))) * solve(A, k >> 1);
        cout << '\n' << k << '\n' << rtn;
        return rtn;
        #else
        return (Matrix() + (A ^ (k >> 1))) * solve(A, k >> 1);
        #endif
    }
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    #endif
    
    int k;
    Matrix A;
    
    cin >> Matrix::n >> k >> Matrix::m >> A;
    cout << solve(A, k);
    
    #ifndef ONLINE_JUDGE
    while (1);
    #endif
    
    return 0;
}