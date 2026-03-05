#include <iostream>
#include <cstdio>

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

constexpr int maxn = 1500, maxs = 10;

constexpr int min(const int a, const int b) { return a < b ? a : b; }

int n, n_side[maxn], in[maxn], dp[maxn][2], V[maxn][maxs];

void read(int &rtn) {
    char c;
    do c = getchar();
    while (c < '0' || c > '9');
    rtn = 0;
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = getchar();
}

void dfs(const int x) {
    dp[x][0] = 0, dp[x][1] = 1;
    for (int i = 0; i < n_side[x]; ++i) {
        const int v = V[x][i];
        dfs(v);
        dp[x][0] += dp[v][1];
        dp[x][1] += min(dp[v][0], dp[v][1]);
    }
}

int main() {
    // type in your program here
    while (scanf("%d", &n) != EOF) {
        for (int i = 0; i < n; ++i)
            n_side[i] = 0, in[i] = 0;
        for (int i = 0, u, s, v; i < n; ++i) {
            read(u), read(s);
            for (int j = 0; j < s; ++j)
                read(v), ++in[v], V[u][n_side[u]++] = v;
        }
        for (int i = 0; i < n; ++i) {
            if (!in[i]) {
                dfs(i);
                printf("%d\n", min(dp[i][0], dp[i][1]));
                break;
            }
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}