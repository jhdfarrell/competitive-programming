#include <iostream>
#include <cstdio>
#include <iomanip>
#include <cmath>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 110, maxm = 10010, mlg = 31;
constexpr double inf0 = 0.000001;

int n, m, u[maxm], v[maxm], w[maxm], cons[maxn];
double alpha[maxn][maxn];

void eliminate(const int row, const int srow) {
    const double ratio = alpha[row][srow] / alpha[srow][srow];
    for (int i = 1; i <= n + 1; ++i)
        if (i != n)
            alpha[row][i] -= alpha[srow][i] * ratio;
}

void gaussianEliminate() {
    for (int i = 1; i < n; ++i) {
        // for (int j = i; j <= n; ++j) {
        //     if (abs(alpha[j][i]) > inf0) {
        //         swap(alpha[i], alpha[j]);
        //         break;
        //     }
        // }
        for (int j = i + 1; j < n; ++j)
            eliminate(j, i);
        for (int j = i - 1; j; --j)
            eliminate(j, i);
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> u[i] >> v[i] >> w[i];
        ++cons[u[i]];
        if (u[i] != v[i])
            ++cons[v[i]];
    }
    double ans = 0.0;
    for (int k = 0; k < mlg; ++k) {
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n + 1; ++j)
                alpha[i][j] = 0.0;
        for (int i = 1; i <= n; ++i)
            alpha[i][i] = -cons[i];
        for (int i = 1; i <= m; ++i) {
            if (w[i] & 1) {
                alpha[u[i]][v[i]] += -1.0;
                if (u[i] != v[i])
                    alpha[v[i]][u[i]] += -1.0;
                alpha[u[i]][n + 1] += 1.0;
                if (u[i] != v[i])
                    alpha[v[i]][n + 1] += 1.0;
            } else {
                alpha[u[i]][v[i]] += 1.0;
                if (u[i] != v[i])
                    alpha[v[i]][u[i]] += 1.0;
            }
        }
        gaussianEliminate();
        ans += (1 << k) * alpha[1][n + 1] / alpha[1][1];
        for (int i = 1; i <= m; ++i)
            w[i] >>= 1;
    }
    cout << fixed << setprecision(3) << -ans;
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}