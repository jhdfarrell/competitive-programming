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

constexpr int maxn = 500010, maxm = 2000010 * 2;

struct Map {
    struct Edge {
        int u, v, nxt;
    } edges[maxm];
    int cnt_edge = 1, head[maxn];
    inline void add(int u, int v) {
        edges[++cnt_edge] = { u, v, head[u] };
        head[u] = cnt_edge;
    }
} mp1;

int n, m;

int cnt_dfn = 0;
int dfn[maxn], low[maxn];
int cnt_conn = 0;
vector<int> conns[maxn * 2];
int top, stk[maxn];
void tarjan(const int u, const int no = 0) {
    low[u] = dfn[u] = ++cnt_dfn;
    stk[++top] = u;

    for (int vw = mp1.head[u]; vw; vw = mp1.edges[vw].nxt) {
        const int v = mp1.edges[vw].v;
        if (!dfn[v]) {
            tarjan(v, vw ^ 1);
            low[u] = min(low[u], low[v]);
            if (low[v] > dfn[u]) {
                ++cnt_conn;
                while (true) {
                    const int tp = stk[top--];
                    conns[cnt_conn].push_back(tp);
                    if (tp == v)
                        break;
                }
            }
        } else if (vw != no) {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    rep(i, 1, m) {
        int u, v;
        cin >> u >> v;
        if (u == v)
            continue;
        mp1.add(u, v);
        mp1.add(v, u);
    }

    rep(i, 1, n)
        if (!dfn[i]) {
            tarjan(i);
            if (top)
                ++cnt_conn;
            while (top) {
                conns[cnt_conn].push_back(stk[top--]);
            }
        }

    // rep(i, 1, n)
    //     conns[low[i]].push_back(i);

    // int j = 1;
    // rep(i, 1, n) {
    //     cerr << i << ' ' << dfn[i] << ' ' << low[i] << '\n';
    //     if (conns[i].empty())
    //         continue;
    //     if (i == j) {
    //         ++j;
    //         continue;
    //     }
    //     conns[j] = conns[i];
    //     ++j;
    // }
    // cnt_conn = j - 1;

    cout << cnt_conn << '\n';
    rep(i, 1, cnt_conn) {
        cout << conns[i].size() << ' ';
        for (int x : conns[i])
            cout << x << ' ';
        cout << '\n';
    }

    return 0;
}