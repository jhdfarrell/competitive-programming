#include <iostream>
#include <cstdio>
#include <vector>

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

constexpr int maxn = 100010, mlg = 18;

int n, m, dep[maxn], fa[mlg][maxn], diff_pos[maxn], diff_neg[maxn];
vector<int> V[maxn], off[maxn];

void initSt() {
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i <= n; ++i)
            fa[k][i] = fa[k - 1][fa[k - 1][i]];
}

int lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int k = mlg - 1; ~k; --k)
        if (dep[x] - (1 << k) >= dep[y])
            x = fa[k][x];
    if (x == y) return x;
    for (int k = mlg - 1; ~k; --k)
        if (fa[k][x] != fa[k][y])
            x = fa[k][x], y = fa[k][y];
    return fa[0][x];
}

void construct(int x, int fa) {
    dep[x] = dep[fa] + 1;
    ::fa[0][x] = fa;
    for (int v : V[x]) {
        if (v == fa) continue;
        construct(v, x);
    }
}

void addEdges(int x, int fa) {
    for (int v : V[x]) {
        if (v == fa) continue;
        addEdges(v, x);
    }
    for (int v : off[x]) {
        const int xv_lca = lca(x, v);
        ++diff_pos[x], ++diff_pos[v];
        ----diff_neg[xv_lca];
    }
}

int judge(int x, int fa, int &ans) {
    int sum = diff_pos[x] + diff_neg[x];
    for (int v : V[x]) {
        if (v == fa) continue;
        sum += judge(v, x, ans);
    }
    // if (x == 1 && sum) while (1);
    if (!sum && fa) ans += m;
    else if (sum == 1) ++ans;
    return sum;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> m;
    for (int i = 1, u, v; i < n; ++i)
        cin >> u >> v, V[u].push_back(v), V[v].push_back(u);
    for (int i = 1, u, v; i <= m; ++i) {
        cin >> u >> v;
        off[u].push_back(v);
    }
    construct(1, 0);
    initSt();
    addEdges(1, 0);
    int ans = 0;
    judge(1, 0, ans);
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}