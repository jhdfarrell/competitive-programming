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

constexpr int maxn = 200010 * 2, maxm = 400010 * 4;

struct Edge {
    int u, v, nxt;
} edges[maxm];
int cnt_edge = 1, head[maxn];
inline void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}

int n, m, s[maxn];
string str;

int fa[maxn], sz[maxn];
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
inline void merge(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return;
    fa[x] = y;
    sz[y] += sz[x];
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    cin >> str;
    str = " " + str;
    rep(i, 1, m) {
        int u, v;
        cin >> u >> v;
        if (u == v) continue;
        else if (u > v) swap(u, v);
        add(u, v);
    }

    rep(u, 1, n) {
        if (str[u] == '1') {
            add(u, n + u);
            for (int vw = head[u]; vw; vw = edges[vw].nxt) {
                const int v = edges[vw].v;
                add(v, n + u);
            }
        }
    }

    rep(u, 1, n * 2) fa[u] = u;

    rep(u, n + 1, n * 2) {
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v;
            merge(u, v);
        }
    }

    ll ans = 0LL;
    auto cancel = [&ans](int f) {
        const int s = sz[f];
        ans -= (ll)s * (s - 1LL) >> 1LL;
    };
    auto cont = [&ans](int f) {
        const int s = sz[f];
        ans += (ll)s * (s - 1LL) >> 1LL;
    };

    stack<ll> stk;
    per(u, n, 1) {
        const int fu = find(u);
        cancel(fu);
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v;
            const int fv = find(v);
            if (fu == fv) continue;
            cancel(fv);
            merge(fv, fu);
        }
        sz[fu] += 1;
        cont(fu);

        // ans = 0;
        // rep(i, 1, n * 2)
        //     if (fa[i] == i)
        //         cont(i);

        stk.push(ans);
    }

    while (!stk.empty()) {
        cout << stk.top() << '\n';
        stk.pop();
    }

    return 0;
}