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

constexpr int maxn = 5010, maxm = 20000;

struct Edge {
    int u, v, nxt;
} edges[maxm];
int cnt_edge = 1, head[maxn];
void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}

int fa[maxn];
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
void merge(int x, int y) {
    fa[find(x)] = find(y);
}

bool bridge[maxm];
int ord, by_dfn[maxn], low[maxn];
void tarjan(int u, int fa) {
    by_dfn[u] = low[u] = ++ord;
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (vw == fa) continue;
        if (by_dfn[v]) low[u] = min(low[u], by_dfn[v]);
        else {
            tarjan(v, vw ^ 1), low[u] = min(low[u], low[v]);
            if (low[v] > by_dfn[u]) bridge[vw] = true;
        }
    }
}

int conn[maxn];

int main() {
#ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
#endif

    // type in your program here
    int n, m; cin >> n >> m;
    for (int i = 1, u, v; i <= m; ++i)
        cin >> u >> v, add(u, v), add(v, u);
    for (int i = 1; i <= n; ++i)
        fa[i] = i;
    tarjan(1, 0);
    for (int i = 2; i <= cnt_edge; ++i)
        if (!bridge[i] && !bridge[i ^ 1])
            merge(edges[i].u, edges[i].v);
    for (int i = 2; i <= cnt_edge; ++i)
        if (bridge[i])
            ++conn[find(edges[i].u)], ++conn[find(edges[i].v)];
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        cnt += (conn[i] == 1);
    cout << (cnt + 1 >> 1);

#ifndef TEST
    while (true);
#endif

    return 0;
}