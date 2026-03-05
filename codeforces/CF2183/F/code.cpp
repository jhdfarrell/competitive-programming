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

constexpr int mod = 998244353;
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

constexpr int maxn = 5010;

struct Edge {
    int u, v, nxt;
} edges[maxn * 2];
int cnt_edge = 1, head[maxn];
inline void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}

int n;
int cnt_dfn;
int fa[maxn], by_dfn[maxn], idx[maxn][2];
void construct(int u) {
    by_dfn[++cnt_dfn] = u;
    idx[u][0] = cnt_dfn;
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa[u])
            continue;
        fa[v] = u;
        construct(v);
    }
    idx[u][1] = cnt_dfn;
}

int cont[maxn][maxn];

string s;

int square(int x1, int y1, int x2, int y2) {
    return (((cont[x1][y1] + cont[x2 + 1][y2 + 1]) % mod - cont[x1][y2 + 1]) % mod - cont[x2 + 1][y1]) % mod;
}

void solve() {
    for (int ix = cnt_dfn; ix; --ix) {
        const int x = by_dfn[ix];
        for (int iy = cnt_dfn; iy; --iy) {
            const int y = by_dfn[iy];

            if (s[x] == s[y]) {
                cont[ix][iy] = (1 + square(ix + 1, iy + 1, idx[x][1], idx[y][1])) % mod;
            } else {
                cont[ix][iy] = 0;
            }
            cont[ix][iy] = (((cont[ix][iy] + cont[ix + 1][iy]) % mod + cont[ix][iy + 1]) % mod - cont[ix + 1][iy + 1]) % mod;
        }
    }
}

int ans[maxn];

void calc_ans(int u) {
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa[u])
            continue;
        calc_ans(v);
    }

    const int rtn = square(idx[u][0], idx[u][0], idx[u][1], idx[u][1]);

    ans[u] = (rtn % mod + mod) % mod;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        cin >> n;

        cin >> s;
        s = " " + s;

        cnt_dfn = 0;
        for (int i = 1; i <= n; ++i) {
            head[i] = 0;
        }
        cnt_edge = 1;

        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }

        fa[1] = 0;
        construct(1);

        solve();

        calc_ans(1);

        for (int i = 1; i <= n; ++i)
            cout << ans[i] << ' ';
        cout << '\n';
    }

    return 0;
}



