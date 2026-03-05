#include <iostream>
#include <cstdio>
#include <algorithm>
#include <queue>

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

constexpr int maxn = 2010;

int gcd(int x, int y) {
    return !x ? y : gcd(y % x, x);
}

bool conn[maxn][maxn], topConn[maxn][maxn];
int n, a[maxn];

bool vis[maxn];
void dfs(int x) {
    vis[x] = true;
    for (int i = 1; i <= n; ++i)
        if (conn[x][i] && !vis[i])
            topConn[x][i] = true, dfs(i);
}

int in[maxn];
void topoSort() {
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (topConn[i][j]) ++in[j];
    priority_queue<int> que;
    for (int i = 1; i <= n; ++i)
        if (!in[i]) que.push(i);
    while (!que.empty()) {
        const int u = que.top(); que.pop();
        cout << a[u] << " ";
        for (int v = 1; v <= n; ++v)
            if (topConn[u][v])
                if (!--in[v])
                    que.push(v);
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (gcd(a[i], a[j]) != 1)
                conn[i][j] = 1;
    for (int i = 1; i <= n; ++i)
        if (!vis[i]) dfs(i);
    topoSort();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}