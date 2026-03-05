#include <iostream>
#include <cstdio>
#include <cstring>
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

constexpr int maxn = 100010, maxm = 700010, mlg = 18;

struct Map {
    struct Edge {
        int u, v;
        ll w;
        int nxt;
    } edges[maxm];
    int cnt_edge = 1, head[maxn];
    inline void add(int u, int v, ll w) {
        edges[++cnt_edge] = { u, v, w, head[u] };
        head[u] = cnt_edge;
    }
} org, edi, tree;

int n, m, k, q;

ll dis[maxn];
inline void dijkstra() {
    memset(dis, 0x3f, sizeof dis);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> que;
    dis[0] = 0; que.push({ 0LL, 0 });
    while (!que.empty()) {
        const int u = que.top().second;
        const ll cur = que.top().first;
        que.pop();
        if (cur != dis[u]) continue;
        for (int vw = org.head[u]; vw; vw = org.edges[vw].nxt) {
            const int v = org.edges[vw].v;
            const ll w = org.edges[vw].w;
            if (dis[u] + w < dis[v]) {
                dis[v] = dis[u] + w;
                que.push({ dis[v], v });
            }
        }
    }
}

bool inTree[maxn];
inline void prim() {
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> que;
    que.push({ 0, 0 });
    while (!que.empty()) {
        const int uw = que.top().second; que.pop();
        int u;
        if (uw) {
            const int lst = edi.edges[uw].u;
            u = edi.edges[uw].v;
            if (inTree[u]) continue;
            tree.add(lst, u, edi.edges[uw].w);
            tree.add(u, lst, edi.edges[uw].w);
        } else u = 1;
        inTree[u] = true;
        for (int vw = edi.head[u]; vw; vw = edi.edges[vw].nxt) {
            const int v = edi.edges[vw].v;
            const ll w = edi.edges[vw].w;
            que.push({ w, vw });
        }
    }
}

int dep[maxn], stfa[mlg][maxn];
ll stmx[mlg][maxn];
void construct(int u, int fa) {
    for (int vw = tree.head[u]; vw; vw = tree.edges[vw].nxt) {
        const int v = tree.edges[vw].v;
        const ll w = tree.edges[vw].w;
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        stfa[0][v] = u;
        stmx[0][v] = w;
        construct(v, u);
    }
}

inline void initSt() {
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i <= n; ++i)
            stfa[k][i] = stfa[k - 1][stfa[k - 1][i]],
            stmx[k][i] = max(stmx[k - 1][i], stmx[k - 1][stfa[k - 1][i]]);
}

inline int getLca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int k = mlg - 1; dep[a] > dep[b]; --k)
        if (dep[stfa[k][a]] >= dep[b])
            a = stfa[k][a];
    if (a == b) return a;
    for (int k = mlg - 1; ~k; --k)
        if (stfa[k][a] != stfa[k][b])
            a = stfa[k][a], b = stfa[k][b];
    return stfa[0][a];
}

inline ll mxPath(int x, int anc) {
    ll mx = 0LL;
    for (int k = mlg - 1; dep[x] > dep[anc]; --k)
        if (dep[stfa[k][x]] >= dep[anc])
            mx = max(stmx[k][x], mx), x = stfa[k][x];
    return mx;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> m >> k >> q;
    ll w;
    for (int i = 1, u, v; i <= m; ++i)
        cin >> u >> v >> w, org.add(u, v, w), org.add(v, u, w);
    for (int i = 1; i <= k; ++i)
        org.add(0, i, 0);
    dijkstra();
    for (int i = 2; i <= (m << 1) + 1; ++i)
        edi.add(org.edges[i].u, org.edges[i].v, dis[org.edges[i].u] + dis[org.edges[i].v] + org.edges[i].w);
    prim();
    construct(1, 0);
    initSt();
    for (int i = 1, u, v; i <= q; ++i) {
        cin >> u >> v;
        const int lca = getLca(u, v);
        cout << max(mxPath(u, lca), mxPath(v, lca)) << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}