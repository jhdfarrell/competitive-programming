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

constexpr int maxn = 100010;
constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3f;

struct Edge {
    int u, v, w, nxt;
} edges[maxn];
int cnt_edge = 1, head[maxn];
void add(int u, int v, int w) {
    edges[++cnt_edge] = { u, v, w, head[u] };
    head[u] = cnt_edge;
}

int n, fa[maxn], w[maxn];

int vis[maxn], mark[maxn];
void findCirc(int x, int id) {
    while (!(vis[x] == 2 || mark[x] && mark[x] != id)) {
        mark[x] = id;
        ++vis[x];
        x = fa[x];
    }
}

int mx_out[maxn], que[maxn];
ll sum_out[maxn];
void bfs(int source, ll &ans) {
    int lt = 1, rt = 0;
    que[++rt] = source;
    while (lt <= rt) {
        const int u = que[lt++];
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v, w = edges[vw].w;
            if (vis[v] == 2) continue;
            que[++rt] = v;
            sum_out[u] += w;
            mx_out[u] = max(mx_out[u], w);
        }
        ans += sum_out[u] - mx_out[u];
    }
}

bool consid[maxn];
int nxt[maxn], w_circ[maxn];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> fa[i] >> w[i], add(fa[i], i, w[i]);
    for (int i = 1; i <= n; ++i)
        if (!vis[i]) findCirc(i, i);
    int circs = 0;
    for (int i = 1; i <= n; ++i) if (vis[i] == 2 && mark[i] == mark[1]) ++circs;
    if (circs == n) {
        cout << 0;
        return 0;
    }
    ll ans = 0LL;
    for (int i = 1; i <= n; ++i)
        if (vis[i] == 2) bfs(i, ans);
    for (int i = 1; i <= n; ++i)
        if (vis[i] == 2) w_circ[fa[i]] = w[i], nxt[fa[i]] = i;
    for (int i = 1; i <= n; ++i) {
        if (consid[i] || vis[i] != 2) continue;

        ll cut0 = 0LL, cut1 = inf_ll;
        int x = i;
        do {
            consid[x] = true;
            cut1 = min(min(cut1 + mx_out[x], cut1 + w_circ[x]), cut0 + w_circ[x]);
            cut0 = cut0 + mx_out[x];
            x = nxt[x];
        } while (x != i);

        ans += cut1;
    }
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}