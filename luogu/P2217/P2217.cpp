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

constexpr int maxn = 11, maxdiv = 11;

int N, M, mp[maxn][maxn], presum[maxn][maxn];
double dp[maxn][maxn][maxn][maxn][maxdiv];

int query(int x1, int y1, int x2, int y2) {
    return presum[x2][y2] - presum[x1 - 1][y2] - presum[x2][y1 - 1] + presum[x1 - 1][y1 - 1];
}

double solve(int x1, int y1, int x2, int y2, int cut, double avr) {
    // if (debug) printf("%d,%d %d,%d %d %lf\n", x1, y1, x2, y2, cut, avr);
    double &X = dp[x1][y1][x2][y2][cut];
    if (X) return X;
    if (cut == 1) {
        const int sum = query(x1, y1, x2, y2);
        return X = (sum - avr) * (sum - avr);
    }
    X = presum[N][M] * presum[N][M];
    for (int k = x1; k < x2; ++k) {
        for (int div_cut = 1; div_cut < cut; ++div_cut)
            X = min(solve(x1, y1, k, y2, div_cut, avr) + solve(k + 1, y1, x2, y2, cut - div_cut, avr), X);
    }
    for (int k = y1; k < y2; ++k) {
        for (int div_cut = 1; div_cut < cut; ++div_cut)
            X = min(solve(x1, y1, x2, k, div_cut, avr) + solve(x1, k + 1, x2, y2, cut - div_cut, avr), X);
    }
    return X;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int cut;
    cin >> N >> M >> cut;
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= M; ++j)
            cin >> mp[i][j], presum[i][j] = presum[i][j - 1] + presum[i - 1][j] - presum[i - 1][j - 1] + mp[i][j];
    cout << fixed << setprecision(2) << round(sqrt(solve(1, 1, N, M, cut, presum[N][M] / (double)cut) / cut) * 100.0) / 100.0;
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}