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

constexpr int maxn = 500010, mlg = 20;

int n, fa[maxn];

inline void myAssert(bool exp, const char *out) {
    if (!exp) {
        cout << out;
        exit(0);
    }
}

struct Edge {
    int u, v, nxt;
} edges[maxn << 1];
int cnt_edge = 1, head[maxn];
inline void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}

int it_id[maxn], vis[maxn];
void findCirc(int x, int it) {
    // if (vis[x] == 2) return;
    // if (it_id[x] && it_id[x] != it) return;
    // it_id[x] = it, ++vis[x];
    // findCirc(fa[x], it);
    while (!(vis[x] == 2 || it_id[x] && it_id[x] != it)) {
        it_id[x] = it, ++vis[x];
        x = fa[x];
    }
}

bool vis_circ[maxn];
int circ_pre[maxn], circ_bel[maxn], circ_ln[maxn];

int tree_bel[maxn], tree_dep[maxn], tree_fa[mlg][maxn];
int que[maxn][2];
void construct(int source, int bel) {
    // tree_fa[0][x] = fr;
    // tree_bel[x] = bel;
    // tree_dep[x] = tree_dep[fr] + 1;
    // for (int vw = head[x]; vw; vw = edges[vw].nxt) {
    //     const int v = edges[vw].v;
    //     if (v == fr || circ_bel[v]) continue;
    //     construct(v, x, bel);
    // }
    int lt = 1, rt = 0;
    que[++rt][0] = source, que[rt][1] = 0;
    while (lt <= rt) {
        const int u = que[lt][0], fa = que[lt++][1];
        tree_fa[0][u] = fa, tree_bel[u] = bel, tree_dep[u] = tree_dep[fa] + 1;
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v;
            if (v == fa || circ_bel[v]) continue;
            que[++rt][0] = v, que[rt][1] = u;
        }
    }
}

void initSt() {
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i <= n; ++i)
            tree_fa[k][i] = tree_fa[k - 1][tree_fa[k - 1][i]];
}

inline int getLca(int x, int y) {
    myAssert(tree_bel[x] == tree_bel[y], "lca: not the same tree");
    if (tree_dep[x] < tree_dep[y]) swap(x, y);
    for (int k = mlg - 1; tree_dep[x] > tree_dep[y]; --k)
        if (tree_dep[tree_fa[k][x]] >= tree_dep[y])
            x = tree_fa[k][x];
    if (x == y) return x;
    for (int k = mlg - 1; ~k; --k)
        if (tree_fa[k][x] != tree_fa[k][y])
            x = tree_fa[k][x], y = tree_fa[k][y];
    return tree_fa[0][x];
}

inline int distCirc(int x, int y) {
    myAssert(circ_bel[x] == circ_bel[y], "distCirc: not the same circ");
    const int rtn = circ_pre[y] - circ_pre[x];
    return rtn >= 0 ? rtn : rtn + circ_ln[circ_bel[x]];
}

inline pair<int, int> bstMove(int x, int y, int step_x, int step_y) {
    int cha, chb;
    myAssert(circ_bel[x] == circ_bel[y], "bstMove: not the same circ");
    const int disxy = distCirc(x, y), disyx = distCirc(y, x);
    cha = max(step_x + disxy, step_y);
    chb = max(step_x, step_y + disyx);
    if (cha < chb) return { step_x + disxy, step_y };
    if (chb < cha) return { step_x, step_y + disyx };
    cha = min(step_x + disxy, step_y);
    chb = min(step_x, step_y + disyx);
    if (cha < chb) return { step_x + disxy, step_y };
    if (chb < cha) return { step_x, step_y + disyx };
    return { step_x + disxy, step_y };
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int q; cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> fa[i], add(fa[i], i), add(i, fa[i]);
    for (int i = 1; i <= n; ++i)
        if (!it_id[i]) findCirc(i, i);
    for (int i = 1; i <= n; ++i) {
        if (!vis_circ[i] && vis[i] == 2) {
            int j = i;
            do {
                vis_circ[j] = true;
                circ_bel[j] = i;
                circ_pre[j] = circ_ln[i]++;
                j = fa[j];
            } while (j != i);
        }
        if (vis[i] == 2) construct(i, i);
    }
    for (int i = 1; i <= n; ++i) myAssert(tree_bel[i], "tree uncovered");
    initSt();
    for (int i = 1, a, b; i <= q; ++i) {
        cin >> a >> b;
        if (tree_bel[a] == tree_bel[b]) {
            const int lca = getLca(a, b);
            myAssert(a == b || tree_dep[a] - tree_dep[lca] != 0 || tree_dep[b] - tree_dep[lca] != 0, "tree_dep 0");
            cout << tree_dep[a] - tree_dep[lca] << ' ' << tree_dep[b] - tree_dep[lca] << '\n';
        } else if (circ_bel[tree_bel[a]] == circ_bel[tree_bel[b]]) {
            const auto bst = bstMove(tree_bel[a], tree_bel[b], tree_dep[a] - 1, tree_dep[b] - 1);
            myAssert(a == b || bst.first != 0 || bst.second != 0, "circ zero error");
            cout << bst.first << ' ' << bst.second << '\n';
        } else cout << "-1 -1\n";
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}