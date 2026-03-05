// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
// #define int ll
#define mp make_pair
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int inf_int = 0x3fffffff;
constexpr ll inf_ll = 0x3fffffffffffffffLL;

constexpr int mod = 1000000007;
int fstpow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn = (ll)rtn * base % mod;
        base = (ll)base * base % mod, exp >>= 1;
    }
    return rtn;
}
int rev(int n) {
    return fstpow(n, mod - 2);
}
int supermod(int x) {
    return (x >= mod ? x % mod : x < 0 ? x % mod + mod : x);
}
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

constexpr int maxn = 500010, maxm = 500010 * 2, mlg = 20;

struct Edge {
    int u, v, nxt;
} edges[maxm];
int cnt_edge = 1, head[maxn];
inline void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}

int n, q, rt;

int fa[maxn];
int st[mlg][maxn * 2];

int cnt_dfn = 0;
int dfn[maxn], lst_dfn[maxn], by_dfn[maxn * 2];
int dep[maxn];
void dfs(int u) {
    lst_dfn[u] = dfn[u] = ++cnt_dfn;
    by_dfn[cnt_dfn] = u;
    dep[u] = dep[fa[u]] + 1;
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa[u])
            continue;
        fa[v] = u;
        dfs(v);
        by_dfn[++cnt_dfn] = u;
        lst_dfn[u] = cnt_dfn;
    }
}

int lg2[maxn * 2];
void init() {
    lg2[1] = 0;
    rep(i, 2, maxn * 2 - 1)
        lg2[i] = lg2[i >> 1] + 1;
    rep(i, 1, cnt_dfn)
        st[0][i] = by_dfn[i];
    rep(k, 1, mlg - 1) {
        rep(i, 1, cnt_dfn - (1 << k) + 1) {
            if (dep[st[k - 1][i]] < dep[st[k - 1][i + (1 << k - 1)]])
                st[k][i] = st[k - 1][i];
            else
                st[k][i] = st[k - 1][i + (1 << k - 1)];
        }
    }
}

int get_lca(int u, int v) {
    if (dfn[u] < dfn[v])
        swap(u, v);
    u = dfn[u], v = dfn[v];
    if (u > v)
        swap(u, v);
    const int k = lg2[v - u + 1];
    if (dep[st[k][u]] <= dep[st[k][v - (1 << k) + 1]])
        return st[k][u];
    else
        return st[k][v - (1 << k) + 1];
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> q >> rt;
    rep(i, 2, n) {
        int u, v;
        cin >> u >> v;
        add(u, v), add(v, u);
    }
    dfs(rt);
    init();
    rep(i, 1, q) {
        int u, v;
        cin >> u >> v;
        const int lca_uv = get_lca(u, v);
        cout << lca_uv << '\n';
    }

    return 0;
}