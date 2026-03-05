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

constexpr int maxn = 10010, maxm = 100010;

struct Map {
    struct Edge {
        int u, v, nxt;
    } edges[maxm];
    int cnt_edge = 0, head[maxn];
    inline void add(int u, int v) {
        edges[++cnt_edge] = { u, v, head[u] };
        head[u] = cnt_edge;
    }
} mp1, mp2;

int n, m;
int a[maxn];

int cnt_dfn = 0;
int dfn[maxn], low[maxn], bel[maxn];
int cnt_conn = 0;
bool in_stk[maxn];
int top, stk[maxn];
ll s[maxn];
void tarjan(const int u) {
    low[u] = dfn[u] = ++cnt_dfn;
    stk[++top] = u, in_stk[u] = true;
    for (int vw = mp1.head[u]; vw; vw = mp1.edges[vw].nxt) {
        const int v = mp1.edges[vw].v;
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (in_stk[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u]) {
        ++cnt_conn;
        while (true) {
            const int x = stk[top--];
            bel[x] = cnt_conn;
            in_stk[x] = false;
            s[cnt_conn] += a[x];
            if (x == u)
                break;
        }
    }
}

int deg[maxn];

ll dp[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    rep(i, 1, n) cin >> a[i];
    rep(i, 1, m) {
        int u, v;
        cin >> u >> v;
        mp1.add(u, v);
    }

    rep(i, 1, n)
        if (!dfn[i])
            tarjan(i);
    rep(i, 1, m) {
        const int u = mp1.edges[i].u, v = mp1.edges[i].v;
        if (bel[u] != bel[v])
            mp2.add(bel[u], bel[v]);
    }

    ll ans = 0LL;
    queue<int> que;
    rep(i, 1, mp2.cnt_edge)
        ++deg[mp2.edges[i].v];
    rep(i, 1, cnt_conn)
        if (!deg[i])
            que.push(i);
    while (!que.empty()) {
        const int u = que.front();
        que.pop();
        const ll cont = dp[u] + s[u];
        ans = max(ans, cont);
        for (int vw = mp2.head[u]; vw; vw = mp2.edges[vw].nxt) {
            const int v = mp2.edges[vw].v;
            dp[v] = max(dp[v], cont);
            if (!--deg[v])
                que.push(v);
        }
    }

    cout << ans << '\n';

    return 0;
}