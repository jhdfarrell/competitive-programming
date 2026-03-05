#include <cstdio>
#include <algorithm>
#include <vector>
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

constexpr int maxn = 300010, mlg = 20, inf = 0x3f3f3f3f;

void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

int n, w[maxn], dep[maxn], st[mlg][maxn];
vector<int> V[maxn];
vector<pair<int, int>> diff_pos[maxn], diff_neg[maxn];

void construct(int x, int fa) {
    // dep[x] = dep[fa] + 1;
    // st[0][x] = fa;
    // for (int v : V[x]) {
    //     if (v == fa) continue;
    //     construct(v, x);
    // }
    queue<pair<int, int>> que;
    que.push({ x, fa });
    while (!que.empty()) {
        const int u = que.front().first, fa = que.front().second; que.pop();
        dep[u] = dep[fa] + 1, st[0][u] = fa;
        for (int v : V[u]) {
            if (v == fa) continue;
            que.push({ v, u });
        }
    }
}

void initSt() {
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i <= n; ++i)
            st[k][i] = st[k - 1][st[k - 1][i]];
}

int getLca(int x, int y) {
    if (dep[x] < dep[y])
        swap(x, y);
    for (int k = mlg - 1; ~k; --k)
        if (dep[st[k][x]] >= dep[y])
            x = st[k][x];
    if (x == y) return x;
    for (int k = mlg - 1; ~k; --k)
        if (st[k][x] != st[k][y])
            x = st[k][x], y = st[k][y];
    return st[0][x];
}

void contChain(int low, int up, int val, int weight, vector<pair<int, int>> rec[]) {
    rec[low].push_back({ val, weight });
    rec[st[0][up]].push_back({ val, -weight });
}

int ans[maxn];
int pool_pos[maxn << 2], pool_neg[maxn << 2];
void dfs(int x, int fa) {
    const int minus_pos = pool_pos[w[x] + dep[x] + n];
    const int minus_neg = pool_neg[w[x] - dep[x] + n];
    for (int v : V[x]) {
        if (v == fa) continue;
        dfs(v, x);
    }
    for (auto &pd : diff_pos[x])
        pool_pos[pd.first + n] += pd.second;
    for (auto &nd : diff_neg[x])
        pool_neg[nd.first + n] += nd.second;
    ans[x] = pool_pos[w[x] + dep[x] + n] - minus_pos + pool_neg[w[x] - dep[x] + n] - minus_neg;
}

int main() {
    // type in your program here
    int m; read(n), read(m);
    for (int i = 1, u, v; i < n; ++i) {
        read(u), read(v);
        V[u].push_back(v);
        V[v].push_back(u);
    }
    construct(1, 0);
    initSt();
    for (int i = 1; i <= n; ++i)
        read(w[i]);
    for (int i = 1, u, v; i <= m; ++i) {
        read(u), read(v);
        const int lca = getLca(u, v);
        contChain(u, lca, dep[u], 1, diff_pos);
        contChain(v, lca, dep[u] + dep[v] - (dep[lca] << 1) - dep[v], 1, diff_neg);
        contChain(lca, lca, dep[u], -1, diff_pos);
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%d ", ans[i]);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}