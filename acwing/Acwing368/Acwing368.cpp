#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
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

constexpr int maxn = 100010, maxm = 100010;

struct Map {
    struct Edge {
        int u, v, w, nxt;
    } edges[(maxm << 1) + maxn];
    int cnt_edge = 1, head[maxn];
    void add(int u, int v, int w) {
        edges[++cnt_edge] = { u, v, w, head[u] };
        head[u] = cnt_edge;
    }
} mp, shk;

int n_comp, in_comp[maxn];
vector<int> comps[maxn];

bool in_stk[maxn];
int dfn_ord, dfn[maxn], low[maxn], top, stk[maxn];
void tarjan(int u) {
    dfn[u] = low[u] = ++dfn_ord;
    stk[++top] = u, in_stk[u] = true;
    for (int vw = mp.head[u]; vw; vw = mp.edges[vw].nxt) {
        const int v = mp.edges[vw].v;
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (in_stk[v]) low[u] = min(low[u], dfn[v]); 
    }
    if (low[u] == dfn[u]) {
        ++n_comp;
        int v;
        do {
            v = stk[top--];
            in_stk[v] = false;
            in_comp[v] = n_comp;
            comps[n_comp].push_back(v);
        } while (v != u);
    }
}

bool vis[maxn];
int in[maxn], val[maxn];
void topo() {
    queue<int> que;
    for (int i = 2; i <= shk.cnt_edge; ++i)
        ++in[shk.edges[i].v];
    for (int i = 1; i <= n_comp; ++i)
        if (!in[i]) que.push(i), val[i] = 1;
    while (!que.empty()) {
        const int u = que.front(); que.pop();
        for (int vw = shk.head[u]; vw; vw = shk.edges[vw].nxt) {
            const int v = shk.edges[vw].v, w = shk.edges[vw].w;
            if (!--in[v]) que.push(v);
            val[v] = max(val[v], val[u] + w);
        }
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, m; cin >> n >> m;
    for (int i = 1, T, u, v; i <= m; ++i) {
        cin >> T >> u >> v;
        switch (T) {
        case 1:
            // l[u]>=l[v], l[v]>=l[u]
            mp.add(v, u, 0), mp.add(u, v, 0);
            break;
        case 2:
            // l[u]<l[v] => l[v]>=l[u]+1
            mp.add(u, v, 1);
            break;
        case 3:
            // l[u]>=l[v]
            mp.add(v, u, 0);
            break;
        case 4:
            // l[u]>l[v] => l[u]>=l[v]+1
            mp.add(v, u, 1);
            break;
        case 5:
            // l[v]>=l[u]
            mp.add(u, v, 0);
            break;
        }
    }
    for (int i = 1; i <= n; ++i)
        mp.add(0, i, 0);
    tarjan(0);
    for (int i = 2; i <= mp.cnt_edge; ++i) {
        const int u = mp.edges[i].u, v = mp.edges[i].v, w = mp.edges[i].w;
        const int cu = in_comp[u], cv = in_comp[v];
        if (cu != cv) {
            shk.add(cu, cv, w);
        } else if (w != 0) {
            cout << "-1";
            return 0;
        }
    }
    topo();
    ll ans = 0;
    for (int i = 1; i <= n_comp; ++i)
        ans += comps[i].size() * val[i];
    cout << ans - 1;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}