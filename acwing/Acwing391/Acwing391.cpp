#include <cstdio>
#include <iostream>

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

constexpr int maxn = 500010, mlg = 20;

struct Edge {
    int v, nxt;
} edges[maxn << 1];
int cnt_edge = 1, head[maxn];
inline void add(int u, int v) {
    edges[++cnt_edge] = { v, head[u] };
    head[u] = cnt_edge;
}

int n, dep[maxn], st[mlg][maxn];

inline void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

int que[maxn], que_fa[maxn];
void construct(int su, int sfa) {
    // st[0][u] = fa;
    // dep[u] = dep[fa] + 1;
    // for (int vw = head[u]; vw; vw = edges[vw].nxt) {
    //     const int v = edges[vw].v;
    //     if (v == fa) continue;
    //     construct(v, u);
    // }
    int lt = 1, rt = 0;
    que[++rt] = su, que_fa[rt] = sfa;
    while (lt <= rt) {
        const int u = que[lt], fa = que_fa[lt++];
        st[0][u] = fa, dep[u] = dep[fa] + 1;
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v;
            if (v == fa) continue;
            que[++rt] = v, que_fa[rt] = u;
        }
    }
}

void initSt() {
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i <= n; ++i)
            st[k][i] = st[k - 1][st[k - 1][i]];
}

inline int getLca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int k = mlg - 1; dep[x] > dep[y]; --k)
        if (dep[st[k][x]] >= dep[y])
            x = st[k][x];
    if (x == y) return x;
    for (int k = mlg - 1; ~k; --k)
        if (st[k][x] != st[k][y])
            x = st[k][x], y = st[k][y];
    return st[0][x];
}

inline bool under(int und, int anc) {
    if (dep[und] <= dep[anc]) return und == anc;
    for (int k = mlg - 1; dep[und] > dep[anc]; --k)
        if (dep[st[k][und]] >= dep[anc])
            und = st[k][und];
    return und == anc;
}

inline int dist(int x, int y) {
    const int lca = getLca(x, y);
    return dep[x] + dep[y] - (dep[lca] << 1);
}

inline void umin(int c, int &x, int &ans, int nx, int nans) {
    nans < ans && (x = nx, ans = nans);
};

int main() {
    // type in your program here
    int q; read(n), read(q);
    for (int i = 1, u, v; i < n; ++i) {
        read(u), read(v);
        add(u, v);
        add(v, u);
    }
    construct(1, 0);
    initSt();
    for (int i = 1, a, b, c; i <= q; ++i) {
        // cin >> a >> b >> c;
        read(a), read(b), read(c);
        const int lca = getLca(a, b);
        const int lca_ac = getLca(a, c);
        const int lca_bc = getLca(b, c);
        int x, ans = 0x3f3f3f3f;
        
        if (dep[lca_ac] >= dep[lca]) umin(c, x, ans, lca_ac, dep[c] - dep[lca_ac]);
        if (dep[lca_bc] >= dep[lca]) umin(c, x, ans, lca_bc, dep[c] - dep[lca_bc]);
        if (ans == 0x3f3f3f3f) x = lca, ans = dist(c, x);
        // cout << x << ' ' << dep[a] + dep[b] - (dep[lca] << 1) + ans << "\n";
        printf("%d %d\n", x, dep[a] + dep[b] - (dep[lca] << 1) + ans);
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}