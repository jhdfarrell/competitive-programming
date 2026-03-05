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

constexpr int maxn = 9, maxdiv = 15;

int mp[maxn][maxn], presum[maxn][maxn];
int dp[maxn][maxn][maxn][maxn][maxdiv];

int query(int x1, int y1, int x2, int y2) {
    return presum[x2][y2] - presum[x1 - 1][y2] - presum[x2][y1 - 1] + presum[x1 - 1][y1 - 1];
}

int solve(int x1, int y1, int x2, int y2, int cut) {
    int &X = dp[x1][y1][x2][y2][cut];
    if (X) return X;
    if (cut == 1) {
        const int sum = query(x1, y1, x2, y2);
        return X = sum * sum;
    }
    X = presum[maxn - 1][maxn - 1] * presum[maxn - 1][maxn - 1];
    for (int k = x1; k < x2; ++k) {
        const int first_rest = query(k + 1, y1, x2, y2);
        const int second_rest = query(x1, y1, k, y2);
        X = min(solve(x1, y1, k, y2, cut - 1) + first_rest * first_rest, X);
        X = min(solve(k + 1, y1, x2, y2, cut - 1) + second_rest * second_rest, X);
    }
    for (int k = y1; k < y2; ++k) {
        const int first_rest = query(x1, k + 1, x2, y2);
        const int second_rest = query(x1, y1, x2, k);
        X = min(solve(x1, y1, x2, k, cut - 1) + first_rest * first_rest, X);
        X = min(solve(x1, k + 1, x2, y2, cut - 1) + second_rest * second_rest, X);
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
    cin >> cut;
    for (int i = 1; i < maxn; ++i)
        for (int j = 1; j < maxn; ++j)
            cin >> mp[i][j], presum[i][j] = presum[i][j - 1] + presum[i - 1][j] - presum[i - 1][j - 1] + mp[i][j];
    cout << solve(1, 1, maxn - 1, maxn - 1, cut);
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}